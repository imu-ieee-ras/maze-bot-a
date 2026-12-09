#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

void  sendTrigPulse(int trigPin);
long  readEchoTime(int trigPin, int echoPin);
float readDistance(int trigPin, int echoPin);
float readDistanceOrLast(int trigPin, int echoPin, float &lastValue);
void  printSensors();

#endif
