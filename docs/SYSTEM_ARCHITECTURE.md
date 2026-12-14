# System architecture

## Intended system
- STM32F405-based custom flight-controller PCB
- SPI IMU and barometer
- UART GNSS receiver
- RC receiver input
- Four ESC signal interfaces
- Independent Raspberry Pi camera computer for live preview and recording
- Regulated power distribution with separate sensor and compute rails

## Separation of concerns
The flight controller handles stabilization and safety-critical control. The Raspberry Pi handles camera capture, streaming and storage. Camera software must never block or delay the real-time control loop.

## Current status
This repository contains an early parametric frame concept, PCB architecture specification, firmware safety scaffold and camera prototype. It does not yet contain a complete custom PCB, functioning stabilization, working GPS/RTH, or flight-validated assembly.
