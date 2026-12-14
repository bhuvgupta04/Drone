/*
 * Drone Tier-2 flight-controller development scaffold.
 * SAFETY: This scaffold intentionally does not arm motors or generate ESC commands.
 * It is not a flight controller and must not be connected to propellers for flight.
 */
#include <Arduino.h>

static constexpr uint32_t SERIAL_BAUD = 115200;
static bool sensors_ok = false;
static bool receiver_ok = false;
static bool gps_ok = false;

enum class FlightState : uint8_t {
  BOOT, SELF_TEST, DISARMED, SENSOR_FAULT, RECEIVER_FAULT, GPS_WAIT
};

static FlightState state = FlightState::BOOT;

static void setAllMotorOutputsSafe() {
  // Deliberately no motor output implementation in this starter.
  // Add hardware-specific output only after independent design and bench review.
}

static void runSelfTest() {
  sensors_ok = false;   // Replace with validated IMU/barometer driver checks.
  receiver_ok = false;  // Replace with receiver protocol + failsafe validation.
  gps_ok = false;       // GPS is optional for manual bench work, required for RTH.
  state = FlightState::DISARMED;
}

void setup() {
  setAllMotorOutputsSafe();
  Serial.begin(SERIAL_BAUD);
  delay(250);
  Serial.println("Drone FC development scaffold - OUTPUTS INHIBITED");
  state = FlightState::SELF_TEST;
  runSelfTest();
}

void loop() {
  setAllMotorOutputsSafe();
  if (!sensors_ok) state = FlightState::SENSOR_FAULT;
  else if (!receiver_ok) state = FlightState::RECEIVER_FAULT;
  else if (!gps_ok) state = FlightState::GPS_WAIT;
  else state = FlightState::DISARMED;

  Serial.print("state=");
  Serial.println(static_cast<unsigned>(state));
  delay(100);
}
