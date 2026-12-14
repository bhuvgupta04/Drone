# Flight-controller firmware

Portable reference algorithms are under `include/`: attitude estimator, bounded PID, CRSF packed-channel decoder, NMEA GGA parser and GPS-to-home guidance/state manager.

Build native smoke tests:
```sh
cmake -S . -B build
cmake --build build
./build/test_algorithms
```

The PlatformIO target is still a hardware scaffold with outputs inhibited. The portable modules are not yet integrated with STM32 UART/SPI/I2C/DMA/timer drivers or a deterministic flight loop. GPS guidance is not a complete autonomous RTH implementation. Do not connect propellers or fly this code.
