#include "sensors.h"
#include "config.h"

void sendTrigPulse(int trigPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
}

long readEchoTime(int trigPin, int echoPin) {
  for (int i = 0; i < MAX_RETRIES; i++) {
    sendTrigPulse(trigPin);
    long duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);
    if (duration > 0) return duration;
    delay(RETRY_DELAY_MS);
  }
  return 0;
}

float readDistance(int trigPin, int echoPin) {
  long duration = readEchoTime(trigPin, echoPin);
  if (duration == 0) return NO_ECHO_CM;
  return duration / US_PER_CM;
}

float readDistanceOrLast(int trigPin, int echoPin, float &lastValue) {
  float d = readDistance(trigPin, echoPin);
  if (d > 0) {
    lastValue = d;
    return d;
  }
  return (lastValue > 0) ? lastValue : NO_ECHO_CM;
}

void printSensors() {
  float l = HAS_LEFT_SENSOR  ? readDistance(LEFT_TRIG, LEFT_ECHO)   : NO_ECHO_CM;
  float f = HAS_FRONT_SENSOR ? readDistance(FRONT_TRIG, FRONT_ECHO) : NO_ECHO_CM;
  float r = HAS_RIGHT_SENSOR ? readDistance(RIGHT_TRIG, RIGHT_ECHO) : NO_ECHO_CM;
  Serial.print("L:"); Serial.print((int)l);
  Serial.print(" F:"); Serial.print((int)f);
  Serial.print(" R:"); Serial.println((int)r);
}
