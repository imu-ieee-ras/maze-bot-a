#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// TAKIM A DONANIM DURUMU (Takılı olmayan sensörleri false bırakın)
const bool HAS_LEFT_SENSOR  = false;
const bool HAS_FRONT_SENSOR = true;
const bool HAS_RIGHT_SENSOR = false;

// ULTRASONIK SENSÖR PINLERI (Mevcut ön sensör: 3 ve 12)
const int LEFT_TRIG  = 4;
const int LEFT_ECHO  = 11;

const int FRONT_TRIG = 3;
const int FRONT_ECHO = 12;

const int RIGHT_TRIG = 7;
const int RIGHT_ECHO = 8;

// MOTOR PINLERI (Fatma'nın mevcut bağlantıları)
const int LEFT_IN1  = 5;
const int LEFT_IN2  = 6;
const int RIGHT_IN3 = 9;
const int RIGHT_IN4 = 10;

// MPU6050 Jiroskop I2C Adresi (A4 = SDA, A5 = SCL)
const uint8_t MPU_ADDR = 0x68;

// AYARLAR
const float NO_ECHO_CM      = 400.0;
const long  ECHO_TIMEOUT_US = 15000;
const int   MAX_RETRIES     = 3;
const int   RETRY_DELAY_MS  = 10;
const int   SENSOR_GAP_MS   = 20;
const float US_PER_CM       = 58.0;

const int   MAX_PWM         = 160;
const int   TEST_SPEED      = 140;
const int   FRONT_STOP_CM   = 20;
const int   DRIVE_SPEED     = 135;
const int   TURN_SPEED      = 120;
const int   TURN_90_MS      = 400;
const int   OPEN_CM         = 30;
const int   CORNER_FWD_MS   = 300;
const int   TARGET_LEFT_CM  = 10;
const float KP              = 5.0;
const int   MAX_CORR        = 60;
const float LEFT_SCALE      = 1.0;
const float RIGHT_SCALE     = 1.0;

// Jiroskop dönüş ayarları
const int   TURN_MIN_SPEED          = 75;
const float TURN_KP                 = 1.0;
const float TURN_TOLERANCE_DEG      = 2.0;
const unsigned long TURN_TIMEOUT_MS = 4000;
const float HEADING_KP              = 5.0;

// true: Motorlar durur, sadece CLI telemetri testi yapılır | false: Normal sürüş
const bool TELEMETRY_TEST_MODE = true;

#endif
