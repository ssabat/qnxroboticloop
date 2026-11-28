# QNX robotic control loop

This example simulates proportional control of one robot joint on QNX
Neutrino. The source is
[`robotic_control.c`](https://github.com/ssabat/adftest/blob/main/robotic_control.c).
It does not control real hardware.

## Build and run

On a QNX Neutrino system with a native GCC toolchain installed, run:

```sh
gcc robotic_control.c
./a.out
```

The program requires QNX-specific headers and APIs; it cannot be compiled
with a standard Linux GCC installation. An SDP cross-compiler builds for a
QNX target, where the resulting executable must be run.

## How it works

The program attempts to set `SCHED_FIFO` priority 60. If that fails, it
reports the error and continues without the requested scheduling priority.
It creates a channel and connection, then arms a monotonic timer to send a
pulse every 1 ms (1 kHz). For each matching pulse, it updates the simulated
joint toward 90 degrees using a proportional gain of 12.5. It prints the
angle every 100 ticks and exits after 500 ticks (nominally 0.5 seconds),
deleting the timer and detaching and destroying the IPC resources.
Actual timing depends on the system and scheduling; the example does not
guarantee real-time behavior.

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

Channel, connection, or timer setup errors are reported and terminate the
program.
