# PCB implementation status and review

The pin map is a first-pass interface proposal, **not a valid final MCU pin assignment**. It deliberately exposes a timer/I2C conflict: PB8/PB9 are assigned to I2C1 and also shown as TIM4 channels. Do not route from this table. Resolve all alternate-function conflicts against the STM32F405 datasheet and reserve pins for boot, USB/UART, LEDs, buzzer and failsafe inputs.

## Required before KiCad capture
- Freeze exact MCU ordering code/package and obtain official datasheet + reference manual.
- Freeze IMU/barometer/GNSS/receiver exact part numbers and electrical levels.
- Select buck and LDO using input range, peak load, thermal and EMI calculations.
- Add USB/SWD, reset/boot, decoupling, protection, test points and connector pinouts.
- Validate all alternate functions with STM32CubeMX or equivalent.
- Review schematic independently before PCB layout.

## Deliverable status
No manufacturing schematic, routed PCB or Gerbers are claimed by this branch. The files here are design inputs for the next KiCad capture iteration.
