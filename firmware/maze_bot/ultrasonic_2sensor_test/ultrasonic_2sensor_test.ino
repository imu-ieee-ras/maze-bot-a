// ==========================================
// Otonom Engelden Kacan Robot - Test Surumu
// Donanim: 2x HC-SR04 (On: D7/D8, Yan: D4/D5) + L298N (6, 9, 10, 11)
// ==========================================

const int ON_TRIG = 7;
const int ON_ECHO = 8;

const int YAN_TRIG = 4;
const int YAN_ECHO = 5;

const int SOL_IN1 = 6;
const int SOL_IN2 = 9;
const int SAG_IN1 = 10;
const int SAG_IN2 = 11;

const long ON_ENGEL_ESIGI = 18;
const long YAN_BOSLUK_ESIGI = 22;
const long YAN_DUVAR_YAKIN_ESIGI = 10;

long mesafeOlcCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long sure = pulseIn(echoPin, HIGH, 20000);
  if (sure == 0) {
    return 300;
  }

  long cm = (sure * 34) / 2000;
  if (cm <= 0 || cm > 300) {
    return 300;
  }

  return cm;
}

void ileriGit() {
  digitalWrite(SOL_IN1, HIGH);
  digitalWrite(SOL_IN2, LOW);
  digitalWrite(SAG_IN1, HIGH);
  digitalWrite(SAG_IN2, LOW);
}

void solaDon() {
  digitalWrite(SOL_IN1, LOW);
  digitalWrite(SOL_IN2, HIGH);
  digitalWrite(SAG_IN1, HIGH);
  digitalWrite(SAG_IN2, LOW);
}

void sagaDon() {
  digitalWrite(SOL_IN1, HIGH);
  digitalWrite(SOL_IN2, LOW);
  digitalWrite(SAG_IN1, LOW);
  digitalWrite(SAG_IN2, HIGH);
}

void dur() {
  digitalWrite(SOL_IN1, LOW);
  digitalWrite(SOL_IN2, LOW);
  digitalWrite(SAG_IN1, LOW);
  digitalWrite(SAG_IN2, LOW);
}

void setup() {
  pinMode(ON_TRIG, OUTPUT);
  pinMode(ON_ECHO, INPUT);
  pinMode(YAN_TRIG, OUTPUT);
  pinMode(YAN_ECHO, INPUT);

  pinMode(SOL_IN1, OUTPUT);
  pinMode(SOL_IN2, OUTPUT);
  pinMode(SAG_IN1, OUTPUT);
  pinMode(SAG_IN2, OUTPUT);

  dur();
  delay(2000);
}

void loop() {
  long onMesafe = mesafeOlcCm(ON_TRIG, ON_ECHO);
  delay(20);
  long yanMesafe = mesafeOlcCm(YAN_TRIG, YAN_ECHO);

  if (onMesafe < ON_ENGEL_ESIGI) {
    dur();
    delay(180);

    if (yanMesafe > YAN_BOSLUK_ESIGI) {
      sagaDon();
    } else {
      solaDon();
    }
    delay(350);

    dur();
    delay(120);
  } else {
    if (yanMesafe < YAN_DUVAR_YAKIN_ESIGI) {
      solaDon();
      delay(80);
    }
    ileriGit();
  }

  delay(35);
}
