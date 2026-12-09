#include "telemetry.h"
#include "config.h"
#include "sensors.h"
#include "behaviors.h"

void sendTelemetry(float left, float front, float right, const char* action) {
  Serial.print("L:");
  Serial.print((int)left);
  Serial.print(" F:");
  Serial.print((int)front);
  Serial.print(" R:");
  Serial.println((int)right);
}

void telemetryOnlyTest() {
  float left  = HAS_LEFT_SENSOR  ? readDistanceOrLast(LEFT_TRIG, LEFT_ECHO, lastLeft)    : NO_ECHO_CM;
  delay(SENSOR_GAP_MS);
  float front = HAS_FRONT_SENSOR ? readDistanceOrLast(FRONT_TRIG, FRONT_ECHO, lastFront) : NO_ECHO_CM;
  delay(SENSOR_GAP_MS);
  float right = HAS_RIGHT_SENSOR ? readDistanceOrLast(RIGHT_TRIG, RIGHT_ECHO, lastRight) : NO_ECHO_CM;

  sendTelemetry(left, front, right, "TEST");
  delay(200);
}
