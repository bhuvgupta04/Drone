# Drone — custom camera quadcopter

This is the working repository for a custom-built camera quadcopter intended as a Hack Club Fabricate Tier 2 engineering project.

## Current status

This repository now includes **upstream reference material** from the project linked below. It is not a completed or flight-ready aircraft. The imported flight-control sketches are early-stage examples and are explicitly described by their author as untested/incomplete. Do not connect propellers or attempt flight using these sketches.

## Upstream reference project

[ BombasticBomb/Custom-Flight-Controller-Quadcopter-With-RaspberryPI-Cam ](https://github.com/BombasticBomb/Custom-Flight-Controller-Quadcopter-With-RaspberryPI-Cam)

Copied reference files are kept under `reference/upstream/` under the upstream project's MIT license. Copyright and attribution are retained in `reference/upstream/LICENSE`. These files are for study and adaptation; they are not original work by this repository's owner.

## Imported files

- `reference/upstream/Flight-Controller.ino` — early Arduino flight-controller sketch.
- `reference/upstream/Brushless_Esc.ino` — early ESC/motor-output sketch.
- `reference/upstream/BOM.csv` — upstream BOM, retained for reference only.
- `reference/upstream/README.md` — upstream documentation.
- `reference/upstream/LICENSE` — upstream MIT license.

The upstream repository also contains CAD, PCB, RC, IMU and Raspberry Pi camera folders, a demo video and a journal. Those additional assets have not been transferred in this initial import; see `reference/IMPORT_STATUS.md`.

## Intended project features

The planned design direction is:
- custom flight-controller PCB and original stabilization firmware;
- RC transmitter/receiver input and radio-loss failsafe;
- IMU-based attitude estimation and stabilization;
- GPS positioning and return-to-home;
- camera live-view and onboard recording;
- vibration-isolated fixed camera mounting (no 3-axis gimbal requirement).

These are project goals, not claims that the features are already implemented.

## Safety

The imported flight-controller code is not flight-ready. It contains provisional control logic and has not been validated for safe motor operation. Before any powered motor test, remove propellers, verify motor order/direction, calibrate sensors, implement arming interlocks and radio-loss failsafe, validate outputs on a test rig, and obtain an experienced review. Never test an unverified aircraft near people.

## Original work and documentation

Add your own CAD, schematic, hand-routed PCB, Gerbers, firmware changes, test results, photos and progress journal as they are actually created. Clearly distinguish original work from upstream reference material. Do not copy the upstream author's journal or claim their tests as your own.
