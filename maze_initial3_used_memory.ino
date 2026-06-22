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

int speedForward = 145;
int speedTurn    = 165;

// ================= TIMING CONSTANTS =================
const int DELAY_REVERSE  = 170;
const int DELAY_45_DEG   = 150;
const int DELAY_80_DEG   = 500;
const int ARC_TIMEOUT_MS = 2000;

// ================= SENSOR CONFIG =================
const bool INVERT_SENSORS = false;

// ================= MEMORY =================
// Stores what was tried at each junction
// 0 = fresh
// 1 = tried left turn (from center detected)
// 2 = tried left turn (from right detected)
// 3 = both tried = dead end
#define MAX_MEM 30
int mem[MAX_MEM];
int memIndex = 0;

// Tracks if we just handled a junction
// prevents same junction being counted twice
bool justHandledJunction = false;
unsigned long lastJunctionTime = 0;
const int JUNCTION_COOLDOWN = 1500; // ms between junctions

// ================= FUNCTION DECLARATIONS =================
bool isSensorTriggered(int pin);
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void arcRight();
void restoreSpeed();
void stopMotors();
bool isJunctionCooldownOver();
void advanceMemory();
void retreatMemory();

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

  // Clear memory
  for (int i = 0; i < MAX_MEM; i++) mem[i] = 0;

  restoreSpeed();
  delay(1000);
}

// ========================================================
void loop() {
  bool rightDetected  = isSensorTriggered(irRight);
  bool centerDetected = isSensorTriggered(irMiddle);

  // ── CENTER DETECTED ──────────────────────────────────
  if (centerDetected) {

    if (isJunctionCooldownOver()) {

      Serial.print("CENTER hit | Junction #");
      Serial.print(memIndex);
      Serial.print(" | mem=");
      Serial.println(mem[memIndex]);

      // Check memory for this junction
      if (mem[memIndex] == 0 || mem[memIndex] == 2) {
        // Fresh or only tried right-correction before
        // → do the normal left turn + arc right
        Serial.println("→ Trying LEFT arc");
        mem[memIndex] = 1; // mark left tried

        moveBackward();
        delay(DELAY_REVERSE);
        turnLeft();
        delay(DELAY_80_DEG);

        unsigned long arcStart = millis();
        while (true) {
          arcRight();
          if (isSensorTriggered(irRight) || isSensorTriggered(irMiddle)) break;
          if (millis() - arcStart > ARC_TIMEOUT_MS) {
            // Arc timed out = path not found this way
            // Mark as dead end for this junction
            Serial.println("→ Arc timeout! Dead end.");
            mem[memIndex] = 3;
            retreatMemory();
            break;
          }
          delay(10);
        }
        restoreSpeed();

      } else if (mem[memIndex] == 1) {
        // Already tried left → this is a dead end
        // Go back to previous junction
        Serial.println("→ Already tried left! Going back.");
        mem[memIndex] = 3;
        retreatMemory();

        // U-turn to go back
        moveBackward();
        delay(DELAY_REVERSE);
        turnLeft();
        delay(DELAY_80_DEG * 2); // full 180°
        restoreSpeed();

      } else {
        // mem == 3 → confirmed dead end
        // Reset and retreat further
        Serial.println("→ Confirmed dead end. Retreating.");
        mem[memIndex] = 0;
        retreatMemory();

        moveBackward();
        delay(DELAY_REVERSE);
        turnLeft();
        delay(DELAY_80_DEG * 2);
        restoreSpeed();
      }

      lastJunctionTime = millis();
    }
  }

  // ── RIGHT DETECTED ───────────────────────────────────
  else if (rightDetected) {

    if (isJunctionCooldownOver()) {

      Serial.print("RIGHT hit | Junction #");
      Serial.print(memIndex);
      Serial.print(" | mem=");
      Serial.println(mem[memIndex]);

      if (mem[memIndex] != 3) {
        // Normal correction — turn left slightly + arc right
        if (mem[memIndex] == 0) mem[memIndex] = 2;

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

      } else {
        // This junction is dead end → go back
        Serial.println("→ Dead end junction! Going back.");
        retreatMemory();
        moveBackward();
        delay(DELAY_REVERSE);
        turnLeft();
        delay(DELAY_80_DEG * 2);
        restoreSpeed();
      }

      lastJunctionTime = millis();
    }
  }

  // ── ALL CLEAR ────────────────────────────────────────
  else {
    arcRight();
  }
}

// ========================================================
// MEMORY HELPERS
// ========================================================
bool isJunctionCooldownOver() {
  return (millis() - lastJunctionTime > JUNCTION_COOLDOWN);
}

void advanceMemory() {
  memIndex = min(memIndex + 1, MAX_MEM - 1);
  Serial.print("Memory advanced to: ");
  Serial.println(memIndex);
}

void retreatMemory() {
  memIndex = max(memIndex - 1, 0);
  Serial.print("Memory retreated to: ");
  Serial.println(memIndex);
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
