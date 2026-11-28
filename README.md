# QNX Robotic Control Loop

A self-contained C example that simulates proportional control of a robot joint on **QNX Neutrino**. The program does not control real hardware.

[`robotic_control.c`](robotic_control.c) creates a 1 kHz timer-driven control loop using QNX real-time scheduling and IPC APIs. It moves a simulated joint toward a target angle of 90 degrees, prints progress, and exits after 500 control ticks.

## Requirements

- QNX Neutrino system or QNX Software Development Platform (SDP)
- A QNX native or cross-compilation C toolchain
- Permission to use `SCHED_FIFO` scheduling

The example uses QNX-specific headers and APIs, including `sys/neutrino.h`, `sys/netmgr.h`, `ChannelCreate`, `ConnectAttach`, and `MsgReceivePulse`. It cannot be compiled with a standard Linux GCC installation unless the QNX toolchain and headers are available.

## Build and run

On a QNX target with a native GCC toolchain, build and run the executable:

```sh
gcc -o robotic_control robotic_control.c
./robotic_control
```

With the QNX compiler from an SDP development environment, you can use `qcc` instead:

```sh
qcc -Vgcc_ntox86_64 -O2 -o robotic_control robotic_control.c
./robotic_control
```

For cross-compilation, build on your development host with the applicable SDP architecture target, copy the resulting executable to the QNX target, and run it there.

## Example output

```text
Starting 1 kHz QNX robotics control loop...
Tick 100 | Current Angle:  90.00 deg
Tick 200 | Current Angle:  90.00 deg
Tick 300 | Current Angle:  90.00 deg
Tick 400 | Current Angle:  90.00 deg
Tick 500 | Current Angle:  90.00 deg
```

The same results are produced when the executable is run from the project directory or copied to `/tmp` on the QNX target.

## How it works

1. Attempts to set the thread to `SCHED_FIFO` with priority 60.
2. Creates a QNX channel and local side-channel connection.
3. Configures a monotonic timer to emit a control pulse every 1 ms.
4. Receives timer pulses and updates the simulated joint with proportional control:

   ```text
   error = target_angle - current_angle
   torque = proportional_gain * error
   current_angle += torque * 0.01
   ```

5. Prints the angle every 100 ticks and stops after 500 ticks.
6. Deletes the timer and releases the IPC channel and connection.

| Setting | Value |
| --- | --- |
| Loop period | 1 ms (1 kHz) |
| Target angle | 90 degrees |
| Proportional gain (`kp`) | 12.5 |
| Scheduling policy | `SCHED_FIFO` |
| Requested priority | 60 |
| Maximum ticks | 500 |

```mermaid
flowchart TD
    A[Start] --> B[Attempt SCHED_FIFO priority 60]
    B --> C[Create channel and side connection]
    C --> D[Arm monotonic 1 ms pulse timer]
    D --> E[Wait for a pulse]
    E --> F{Matching control pulse?}
    F -- No --> E
    F -- Yes --> G[Update simulated joint and increment tick]
    G --> H{Every 100 ticks?}
    H -- Yes --> I[Print current angle]
    H -- No --> J{500 ticks reached?}
    I --> J
    J -- No --> E
    J -- Yes --> K[Delete timer and release IPC resources]
    K --> L[Exit]
```

The scheduling, channel, connection, or timer setup determines whether the program can run. If `SCHED_FIFO` cannot be assigned, the program reports the error and continues with the current scheduling policy. Channel, connection, and timer failures terminate the program.

Actual timing depends on system load and scheduling; this example demonstrates the control structure but does not guarantee real-time or safety-critical behavior.
