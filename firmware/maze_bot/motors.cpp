#include "motors.h"
#include "config.h"
#include "gyro.h"

void setMotor(int in_x, int in_y, int speed) {
  speed = constrain(speed, -MAX_PWM, MAX_PWM);
  if (speed > 0) {
    analogWrite(in_x, speed);
    digitalWrite(in_y, LOW);
  } else if (speed < 0) {
    digitalWrite(in_x, LOW);
    analogWrite(in_y, -speed);
  } else {
    digitalWrite(in_x, LOW);
    digitalWrite(in_y, LOW);
  }
}

void drive(int leftSpeed, int rightSpeed) {
  setMotor(LEFT_IN1, LEFT_IN2, (int)(leftSpeed * LEFT_SCALE));
  setMotor(RIGHT_IN3, RIGHT_IN4, (int)(rightSpeed * RIGHT_SCALE));
}

void stopMotors() {
  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, LOW);
  digitalWrite(RIGHT_IN3, LOW);
  digitalWrite(RIGHT_IN4, LOW);
}

void turnDegrees(float degrees, bool toRight) {
  if (!mpuOk) {
    // MPU6050 yoksa zaman bazlı dönüş
    if (toRight) drive(TURN_SPEED, -TURN_SPEED);
    else         drive(-TURN_SPEED, TURN_SPEED);
    delay(TURN_90_MS);
    stopMotors();
    return;
  }

  resetHeading();
  float target = toRight ? -degrees : degrees;
  unsigned long startMs = millis();

  while (millis() - startMs < TURN_TIMEOUT_MS) {
    updateHeading();
    float error = target - heading;
    if (abs(error) <= TURN_TOLERANCE_DEG) break;

    int spd = constrain((int)(abs(error) * TURN_KP) + TURN_MIN_SPEED, TURN_MIN_SPEED, TURN_SPEED);
    if (error > 0) drive(-spd, spd); // Sola dön
    else           drive(spd, -spd); // Sağa dön
    delay(10);
  }
  stopMotors();
}

void driveStraight() {
  if (!mpuOk) {
    drive(DRIVE_SPEED, DRIVE_SPEED);
    return;
  }
  updateHeading();
  float corr = constrain(heading * HEADING_KP, -MAX_CORR, MAX_CORR);
  drive(DRIVE_SPEED + corr, DRIVE_SPEED - corr);
}
