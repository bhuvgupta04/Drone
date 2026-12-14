# Custom flight-controller PCB — design specification

Status: architecture specification only. No production-ready schematic, routed PCB or Gerbers are included yet.

## Target architecture
- MCU: STM32F405 family (exact package/part number to be selected before schematic capture).
- IMU: 6-axis SPI IMU with interrupt and documented driver support.
- Barometer: I2C/SPI barometer for altitude estimation.
- GNSS: UART interface with dedicated power filtering and antenna placement.
- RC input: UART receiver input (protocol to be selected).
- Motor outputs: four timer/PWM outputs with safe boot defaults.
- Power: protected battery input, regulated logic rails, brownout monitoring and separate low-noise sensor supply.
- Debug: SWD header, UART telemetry and accessible reset/boot controls.
- Optional: microSD/blackbox logging, buzzer and status LEDs.

## Layout constraints
1. Keep IMU away from switching regulators, high-current paths and vibration sources.
2. Provide a continuous ground reference and carefully plan return-current paths.
3. Keep GNSS antenna away from noisy digital and RF circuitry.
4. Add input protection, decoupling at every IC supply pin and test points.
5. Size copper, connectors and power paths from measured current and thermal calculations.
6. Hand-route the PCB and run KiCad ERC/DRC; document all exceptions.

## Deliverables still required
- `FlightController.kicad_sch`
- `FlightController.kicad_pcb` with hand-routed tracks
- project file and any custom symbols/footprints
- manufacturing Gerbers in `gerbers.zip`
- annotated schematic/PCB screenshots and ERC/DRC reports

Do not order this board from this specification alone. Component selection, schematic review, power analysis and layout review are still required.
