#include <Wire.h>
#include "config.h"
#include "sensors.h"
#include "gyro.h"
#include "motors.h"
#include "behaviors.h"
#include "telemetry.h"

void setup() {
  Serial.begin(9600);

  if (HAS_LEFT_SENSOR)  { pinMode(LEFT_TRIG, OUTPUT);  pinMode(LEFT_ECHO, INPUT); }
  if (HAS_FRONT_SENSOR) { pinMode(FRONT_TRIG, OUTPUT); pinMode(FRONT_ECHO, INPUT); }
  if (HAS_RIGHT_SENSOR) { pinMode(RIGHT_TRIG, OUTPUT); pinMode(RIGHT_ECHO, INPUT); }

  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(RIGHT_IN3, OUTPUT);
  pinMode(RIGHT_IN4, OUTPUT);
  stopMotors();

  if (TELEMETRY_TEST_MODE) return;

  mpuOk = mpuInit();
  if (mpuOk) {
    delay(500);
    calibrateGyro();
    resetHeading();
  }
}

void loop() {
  if (TELEMETRY_TEST_MODE) {
    telemetryOnlyTest();
    return;
  }

  avoidObstacles();
}
