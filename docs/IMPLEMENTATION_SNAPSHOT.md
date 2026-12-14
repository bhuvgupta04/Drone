# Tier 2 implementation snapshot

## Present in this branch
- FreeCAD macro source for an editable concept assembly and STEP export.
- Parametric OpenSCAD frame layout retained as an alternate quick geometry preview.
- First-pass PCB component selection, interface pin map and electrical review checklist.
- Portable quaternion attitude estimator, PID primitive, CRSF 16-channel decoder, GGA parser and GPS-to-home bearing/distance/RTH state manager.
- Native CMake smoke-test target.

## Not yet a completed deliverable
- The CAD macro has not been run in FreeCAD here; generated .FCStd/.STEP outputs are not yet checked into the repo.
- No final KiCad schematic, routed PCB, ERC/DRC report or Gerber package has been generated. PCB files remain design inputs, not manufacturing data.
- The exact MCU pin assignment, regulator topology, sensor footprints and connector details need datasheet-level review.
- Sensor register drivers, calibration, receiver timeout supervision, control-loop scheduling, cascaded flight controller, motor mixer and real ESC protocol remain unimplemented.
- GPS parsing and guidance primitives are present, but no complete autonomous RTH flight mode, altitude control, landing or failsafe integration exists.
- No hardware-in-loop or flight testing has been performed.

## Safe next actions
1. Run CAD macro in FreeCAD and inspect the editable document and STEP.
2. Freeze exact part numbers and confirm the STM32 alternate-function map.
3. Capture schematic and PCB in KiCad; run ERC/DRC and independent review before ordering.
4. Compile and run native tests; then implement and test hardware drivers on a current-limited bench with propellers removed.
