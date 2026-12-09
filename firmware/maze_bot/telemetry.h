#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <Arduino.h>

void sendTelemetry(float left, float front, float right, const char* action);
void telemetryOnlyTest();

#endif
