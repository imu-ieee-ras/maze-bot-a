#ifndef GYRO_H
#define GYRO_H

#include <Arduino.h>
#include <Wire.h>

extern bool  mpuOk;
extern float gyroZOffset;
extern float heading;

bool  mpuInit();
float readGyroZRaw();
float readGyroZ();
void  calibrateGyro();
void  gyroTest();
void  resetHeading();
void  updateHeading();

#endif
