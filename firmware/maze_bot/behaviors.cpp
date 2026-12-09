#include "behaviors.h"
#include "config.h"
#include "sensors.h"
#include "motors.h"
#include "telemetry.h"

float lastLeft  = NO_ECHO_CM;
float lastFront = NO_ECHO_CM;
float lastRight = NO_ECHO_CM;

void avoidObstacles() {
  float left_distance  = HAS_LEFT_SENSOR  ? readDistanceOrLast(LEFT_TRIG, LEFT_ECHO, lastLeft)    : NO_ECHO_CM;
  delay(SENSOR_GAP_MS);
  float front_distance = HAS_FRONT_SENSOR ? readDistanceOrLast(FRONT_TRIG, FRONT_ECHO, lastFront) : NO_ECHO_CM;
  delay(SENSOR_GAP_MS);
  float right_distance = HAS_RIGHT_SENSOR ? readDistanceOrLast(RIGHT_TRIG, RIGHT_ECHO, lastRight) : NO_ECHO_CM;

  if (front_distance < FRONT_STOP_CM) {
    if (left_distance > right_distance) {
      sendTelemetry(left_distance, front_distance, right_distance, "TURN_L");
      turnDegrees(90, false);
    } else {
      sendTelemetry(left_distance, front_distance, right_distance, "TURN_R");
      turnDegrees(90, true);
    }
    return;
  }

  driveStraight();
  sendTelemetry(left_distance, front_distance, right_distance, "FWD");
}

void turnRight90() {
  turnDegrees(90, true);
}

void turnLeftCorner() {
  drive(DRIVE_SPEED, DRIVE_SPEED);
  delay(CORNER_FWD_MS);
  stopMotors();
  delay(100);
  turnDegrees(90, false);
  drive(DRIVE_SPEED, DRIVE_SPEED);
  delay(CORNER_FWD_MS);
  stopMotors();
}

void followStraight(float leftDist) {
  float error = leftDist - TARGET_LEFT_CM;
  float steer = constrain(KP * error, -MAX_CORR, MAX_CORR);
  drive(DRIVE_SPEED - steer, DRIVE_SPEED + steer);
}

void keepDistance() {
  float front = HAS_FRONT_SENSOR ? readDistanceOrLast(FRONT_TRIG, FRONT_ECHO, lastFront) : NO_ECHO_CM;
  if (front < 12) {
    drive(-200, -200);
    delay(3000);
    stopMotors();
  } else if (front < 20) {
    stopMotors();
  } else {
    drive(DRIVE_SPEED, DRIVE_SPEED);
  }
}

void followLeftWall() {
  float left_distance  = HAS_LEFT_SENSOR  ? readDistanceOrLast(LEFT_TRIG, LEFT_ECHO, lastLeft)    : NO_ECHO_CM;
  delay(SENSOR_GAP_MS);
  float front_distance = HAS_FRONT_SENSOR ? readDistanceOrLast(FRONT_TRIG, FRONT_ECHO, lastFront) : NO_ECHO_CM;
  delay(SENSOR_GAP_MS);
  float right_distance = HAS_RIGHT_SENSOR ? readDistanceOrLast(RIGHT_TRIG, RIGHT_ECHO, lastRight) : NO_ECHO_CM;

  if (left_distance > OPEN_CM) {
    turnLeftCorner();
  } else if (front_distance > FRONT_STOP_CM) {
    followStraight(left_distance);
  } else {
    turnRight90();
  }
}
