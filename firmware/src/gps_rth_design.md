# GPS / Return-to-Home design

Status: design specification only; not an autonomous navigation implementation.

## State machine
1. GPS_UNAVAILABLE: no valid fix; RTH prohibited.
2. HOME_PENDING: wait for stable fix and operator confirmation to record home.
3. HOME_SET: store home latitude/longitude, altitude estimate, timestamp and fix quality.
4. RTH_REQUESTED: validate GNSS freshness, home validity, battery state, receiver failsafe policy and geofence.
5. RTH_NAVIGATION: calculate bearing/distance to home and request a controlled navigation setpoint from a separately validated attitude/position controller.
6. ARRIVAL: enter a separately configured landing/loiter procedure; never assume that reaching a coordinate guarantees safe landing.
7. ABORT/FAILSAFE: if GNSS becomes stale, position uncertainty grows, battery is critical or navigation is inconsistent, transition to a documented safe response.

## Required safeguards
- Reject stale, invalid or low-quality GNSS fixes.
- Require explicit home capture and verify home is not accidentally updated in flight.
- Bound speed, acceleration, altitude and geofence.
- Define behaviour for compass failure, GNSS loss, RC loss and low battery.
- Test in software simulation and with motors physically disconnected before any powered test.

The current firmware does not implement these states or command motors.
