#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#include <time.h>
#include <signal.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <sys/netmgr.h>

#define CONTROL_PULSE_CODE   (_PULSE_CODE_MINAVAIL + 1)
#define LOOP_PERIOD_NS       1000000L  /* 1 ms (1 kHz) control loop */
#define CTRL_THREAD_PRIORITY 60        /* High real-time priority (1-63 non-root) */

typedef struct {
    double target_angle;
    double current_angle;
    double kp;
} JointController;

/* Simulated hardware actuator/sensor update */
void update_joint_hardware(JointController *ctrl) {
    double error = ctrl->target_angle - ctrl->current_angle;
    double command_torque = ctrl->kp * error;
    
    /* Integrate simulated dynamics */
    ctrl->current_angle += command_torque * 0.01;
}

int main(void) {
    int chid, coid;
    struct sigevent event;
    struct itimerspec itime;
    timer_t timer_id;
    struct _pulse pulse;

    /* 1. Elevate thread priority for deterministic scheduling */
    struct sched_param param = { .sched_priority = CTRL_THREAD_PRIORITY };
    if (pthread_setschedparam(pthread_self(), SCHED_FIFO, &param) != EOK) {
        perror("pthread_setschedparam");
    }

    /* 2. Create a QNX IPC channel and self-connection for timer pulses */
    chid = ChannelCreate(0);
    if (chid == -1) {
        perror("ChannelCreate");
        return EXIT_FAILURE;
    }

    coid = ConnectAttach(ND_LOCAL_NODE, 0, chid, _NTO_SIDE_CHANNEL, 0);
    if (coid == -1) {
        perror("ConnectAttach");
        return EXIT_FAILURE;
    }

    /* 3. Configure a high-resolution monotonic timer to deliver a pulse */
    SIGEV_PULSE_INIT(&event, coid, CTRL_THREAD_PRIORITY, CONTROL_PULSE_CODE, 0);
    if (timer_create(CLOCK_MONOTONIC, &event, &timer_id) == -1) {
        perror("timer_create");
        return EXIT_FAILURE;
    }

    itime.it_value.tv_sec = 0;
    itime.it_value.tv_nsec = LOOP_PERIOD_NS;
    itime.it_interval.tv_sec = 0;
    itime.it_interval.tv_nsec = LOOP_PERIOD_NS;

    if (timer_settime(timer_id, 0, &itime, NULL) == -1) {
        perror("timer_settime");
        return EXIT_FAILURE;
    }

    JointController arm_joint = { .target_angle = 90.0, .current_angle = 0.0, .kp = 12.5 };
    uint32_t tick_count = 0;

    printf("Starting 1 kHz QNX robotics control loop...\n");

    /* 4. Deterministic Receive Loop */
    while (tick_count < 500) {
        int rcvid = MsgReceivePulse(chid, &pulse, sizeof(pulse), NULL);
        if (rcvid == 0 && pulse.code == CONTROL_PULSE_CODE) {
            update_joint_hardware(&arm_joint);
            tick_count++;

            if (tick_count % 100 == 0) {
                printf("Tick %3u | Current Angle: %6.2f deg\n",
                       tick_count, arm_joint.current_angle);
            }
        }
    }

    timer_delete(timer_id);
    ConnectDetach(coid);
    ChannelDestroy(chid);
    return EXIT_SUCCESS;
}
