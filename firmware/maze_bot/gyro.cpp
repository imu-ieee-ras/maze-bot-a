#include "gyro.h"
#include "config.h"

bool  mpuOk       = false;
float gyroZOffset = 0.0;
float heading     = 0.0;
unsigned long headingLastUs = 0;

bool mpuInit() {
  Wire.begin();
  Wire.setWireTimeout(3000, true);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1B);
  Wire.write(0x08);
  return (Wire.endTransmission() == 0);
}

float readGyroZRaw() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x47);
  if (Wire.endTransmission(false) != 0) return 0;
  if (Wire.requestFrom(MPU_ADDR, (uint8_t)2) != 2) return 0;
  uint8_t high = Wire.read();
  uint8_t low  = Wire.read();
  int16_t raw  = (high << 8) | low;
  return raw / 65.5;
}

float readGyroZ() {
  return readGyroZRaw() - gyroZOffset;
}

void calibrateGyro() {
  float sum = 0;
  for (int i = 0; i < 500; i++) {
    sum += readGyroZRaw();
    delay(2);
  }
  gyroZOffset = sum / 500;
}

void gyroTest() {
  static float angle = 0;
  static unsigned long lastUs = micros();
  unsigned long now = micros();
  float dt = (now - lastUs) / 1000000.0;
  lastUs = now;
  angle += readGyroZ() * dt;
  delay(20);
}

void resetHeading() {
  heading = 0.0;
  headingLastUs = micros();
}

void updateHeading() {
  unsigned long now = micros();
  float dt = (now - headingLastUs) / 1000000.0;
  headingLastUs = now;
  heading += readGyroZ() * dt;
}
