# Flight-controller firmware

This is a safe development scaffold, not operational flight firmware.

## Planned modules
- IMU acquisition and calibration
- sensor filtering and attitude estimation
- receiver protocol decoding and signal-loss detection
- rate/attitude PID controller
- motor mixer and output driver
- GPS parsing, home capture and navigation state machine
- blackbox logging and telemetry

## Current implemented behaviour
- Serial startup banner
- Explicit motor-output inhibition
- Placeholder self-test state
- Fault-state selection scaffold

No IMU driver, attitude estimator, PID loop, receiver decoder, motor mixer or GPS navigation is implemented yet. Do not connect propellers or attempt flight.

## Build
Install PlatformIO, open this folder as a PlatformIO project and run `pio run`. The board definition is a starting assumption and must be checked against the exact MCU/module before compiling for hardware.
