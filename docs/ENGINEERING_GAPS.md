# Engineering gaps before physical build

1. **Freeze electrical design:** exact MCU package, regulator, IMU, barometer, GNSS and receiver part numbers. Resolve alternate-function conflicts in PINMAP.csv.
2. **Schematic capture:** create all power, MCU, reset/boot, SWD, sensor, GNSS, receiver, ESC signal and debug circuits. Run ERC.
3. **PCB layout:** use exact footprints, stackup, current/thermal calculations, sensor placement, return paths and RF keepouts. Hand-route and run DRC.
4. **Manufacturing outputs:** generate Gerbers, drill files and BOM only after ERC/DRC and independent review.
5. **CAD integration:** replace placeholder component envelopes with vendor STEP models and update CG/clearance checks.
6. **Firmware hardware layer:** write and test sensor/receiver drivers, fixed-rate scheduler and failsafe supervision.
7. **Verification:** native unit tests, SITL/HIL, current-limited power-up and propeller-free bench tests. Never flight-test an unreviewed controller.
