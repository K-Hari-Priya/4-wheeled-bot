#include <Arduino.h>

// ================= IR SENSOR PINS =================
const int irLeft   = 14;
const int irMiddle = 13;
const int irRight  = 12;

// ================= MOTOR DIRECTION PINS =================
const int motorFL_A = 2;
const int motorFL_B = 4;
const int motorBL_A = 5;
const int motorBL_B = 18;
const int motorFR_A = 25;
const int motorFR_B = 26;
const int motorBR_A = 33;
const int motorBR_B = 32;

// ================= MOTOR SPEED PINS =================
const int ENA = 21;
const int ENB = 22;
const int ENC = 19;
const int END = 23;

// ================= PWM CONFIG =================
const int pwmFreq       = 5000;
const int pwmResolution = 8;

int speedForward = 160;
int speedTurn    = 175;

// ================= TIMING CONSTANTS =================
const int DELAY_REVERSE  = 170;
const int DELAY_45_DEG   = 150;
const int DELAY_80_DEG   = 500;
const int ARC_TIMEOUT_MS = 2000;

// ================= SENSOR CONFIG =================
const bool INVERT_SENSORS = false;

// ================= FUNCTION DECLARATIONS =================
bool isSensorTriggered(int pin);
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void arcRight();
void restoreSpeed();
void stopMotors();

// ========================================================
void setup() {
  pinMode(irLeft,   INPUT);
  pinMode(irMiddle, INPUT);
  pinMode(irRight,  INPUT);

  pinMode(motorFL_A, OUTPUT); pinMode(motorFL_B, OUTPUT);
  pinMode(motorBL_A, OUTPUT); pinMode(motorBL_B, OUTPUT);
  pinMode(motorFR_A, OUTPUT); pinMode(motorFR_B, OUTPUT);
  pinMode(motorBR_A, OUTPUT); pinMode(motorBR_B, OUTPUT);

  ledcAttachChannel(ENA, pwmFreq, pwmResolution, 0);
  ledcAttachChannel(ENB, pwmFreq, pwmResolution, 1);
  ledcAttachChannel(ENC, pwmFreq, pwmResolution, 2);
  ledcAttachChannel(END, pwmFreq, pwmResolution, 3);

  restoreSpeed();
  delay(1000);
}

// ========================================================
void loop() {
  bool rightDetected  = isSensorTriggered(irRight);
  bool centerDetected = isSensorTriggered(irMiddle);

  if (centerDetected) {
    moveBackward();
    delay(DELAY_REVERSE);

    turnLeft();
    delay(DELAY_80_DEG);

    unsigned long arcStart = millis();
    while (true) {
      arcRight();
      if (isSensorTriggered(irRight) || isSensorTriggered(irMiddle)) break;
      if (millis() - arcStart > ARC_TIMEOUT_MS) break;
      delay(10);
    }
    restoreSpeed();
  }

  else if (rightDetected) {
    turnLeft();
    delay(DELAY_45_DEG);

    unsigned long arcStart = millis();
    while (true) {
      arcRight();
      if (isSensorTriggered(irRight) || isSensorTriggered(irMiddle)) break;
      if (millis() - arcStart > ARC_TIMEOUT_MS) break;
      delay(10);
    }
    restoreSpeed();
  }

  else {
    arcRight();
  }
}

// ========================================================
bool isSensorTriggered(int pin) {
  int reading = digitalRead(pin);
  return INVERT_SENSORS ? (reading == LOW) : (reading == HIGH);
}

void restoreSpeed() {
  ledcWrite(ENA, speedForward);
  ledcWrite(ENB, speedForward);
  ledcWrite(ENC, speedForward);
  ledcWrite(END, speedForward);
}

void moveForward() {
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void moveBackward() {
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void turnLeft() {
  ledcWrite(ENA, speedTurn); ledcWrite(ENB, speedTurn);
  ledcWrite(ENC, speedTurn); ledcWrite(END, speedTurn);

  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void turnRight() {
  ledcWrite(ENA, speedTurn); ledcWrite(ENB, speedTurn);
  ledcWrite(ENC, speedTurn); ledcWrite(END, speedTurn);

  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void arcRight() {
  ledcWrite(ENA, speedForward);
  ledcWrite(ENB, speedForward);
  ledcWrite(ENC, speedForward / 2);
  ledcWrite(END, speedForward / 2);

  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void stopMotors() {
  digitalWrite(motorFL_A, LOW); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, LOW); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, LOW); digitalWrite(motorBR_B, LOW);
}
