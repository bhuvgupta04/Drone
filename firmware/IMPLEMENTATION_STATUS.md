# Firmware implementation status

Implemented as portable C++ reference modules:
- Quaternion attitude estimator with accelerometer correction (Mahony-style).
- Bounded PID primitive with derivative-on-measurement and integral clamp.
- CRSF packed 16-channel frame decoder (CRC8 polynomial 0xD5).
- GPS home/validity state and local tangent-plane bearing/distance calculation for RTH guidance.
- Native algorithm smoke tests.

Not implemented or validated:
- ICM-42688-P and BMP388 register-level drivers, calibration, timestamping and vibration filtering.
- Hardware timer/DMA integration and measured deterministic loop scheduling.
- Receiver link-loss/ failsafe-frame handling beyond frame parsing and timeout supervision.
- GPS NMEA/UBX parser and GNSS module configuration.
- Full attitude/rate cascaded controller, motor mixer, ESC protocol and arming logic.
- Navigation controller, altitude hold, geofence, landing, obstacle avoidance and failsafe policy integration.

The RTH module computes a guidance solution only. It does not control motors or provide a complete autonomous return-to-home capability. All modules require unit, hardware-in-loop and independent review before use.
