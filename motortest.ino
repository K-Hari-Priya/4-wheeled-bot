// ===== MOTOR TEST CODE =====
// Tests each motor one by one

#define L_IN1 26
#define L_IN2 27
#define L_IN3 14
#define L_IN4 12
#define L_ENA 25
#define L_ENB 33

#define R_IN1 19
#define R_IN2 18
#define R_IN3 5
#define R_IN4 17
#define R_ENA 23
#define R_ENB 16

void setup() {
  Serial.begin(115200);
  pinMode(L_IN1, OUTPUT); pinMode(L_IN2, OUTPUT);
  pinMode(L_IN3, OUTPUT); pinMode(L_IN4, OUTPUT);
  pinMode(R_IN1, OUTPUT); pinMode(R_IN2, OUTPUT);
  pinMode(R_IN3, OUTPUT); pinMode(R_IN4, OUTPUT);
  analogWrite(L_ENA, 150);
  analogWrite(L_ENB, 150);
  analogWrite(R_ENA, 150);
  analogWrite(R_ENB, 150);
}

void loop() {
  Serial.println("Testing Front Left Motor...");
  digitalWrite(L_IN1, HIGH); digitalWrite(L_IN2, LOW);
  delay(2000);
  digitalWrite(L_IN1, LOW); digitalWrite(L_IN2, LOW);
  delay(1000);

  Serial.println("Testing Rear Left Motor...");
  digitalWrite(L_IN3, HIGH); digitalWrite(L_IN4, LOW);
  delay(2000);
  digitalWrite(L_IN3, LOW); digitalWrite(L_IN4, LOW);
  delay(1000);

  Serial.println("Testing Front Right Motor...");
  digitalWrite(R_IN1, HIGH); digitalWrite(R_IN2, LOW);
  delay(2000);
  digitalWrite(R_IN1, LOW); digitalWrite(R_IN2, LOW);
  delay(1000);

  Serial.println("Testing Rear Right Motor...");
  digitalWrite(R_IN3, HIGH); digitalWrite(R_IN4, LOW);
  delay(2000);
  digitalWrite(R_IN3, LOW); digitalWrite(R_IN4, LOW);
  delay(1000);
}