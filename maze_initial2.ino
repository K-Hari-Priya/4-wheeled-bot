// --- IR Sensor Pins ---
const int irFrontLeft  = 12;
const int irFrontRight = 14;
const int irBackLeft   = 27;
const int irBackRight  = 15;

// --- Motor Direction Pins ---
const int motorFL_A = 2;   
const int motorFL_B = 4;
const int motorBL_A = 5;   
const int motorBL_B = 18;
const int motorFR_A = 25;  
const int motorFR_B = 26;
const int motorBR_A = 33;  
const int motorBR_B = 32;

// --- Motor Enable/Speed Pins (PWM) ---
const int ENA = 21; // Front Left
const int ENB = 22; // Back Left
const int ENC = 19; // Front Right
const int END = 23; // Back Right

// --- PWM Settings ---
const int pwmFreq = 5000;
const int pwmResolution = 8;
const int maxSpeed = 255;
const int halfSpeed = 160;

// --- DDK: Left and Right wheel speeds ---
int leftSpeed = halfSpeed;
int rightSpeed = halfSpeed;

void setup() {
  Serial.begin(9600);

  // Configure IR Sensors
  pinMode(irFrontLeft, INPUT);
  pinMode(irFrontRight, INPUT);
  pinMode(irBackLeft, INPUT);
  pinMode(irBackRight, INPUT);

  // Configure Motor Direction Pins
  pinMode(motorFL_A, OUTPUT);
  pinMode(motorFL_B, OUTPUT);
  pinMode(motorBL_A, OUTPUT);
  pinMode(motorBL_B, OUTPUT);
  pinMode(motorFR_A, OUTPUT);
  pinMode(motorFR_B, OUTPUT);
  pinMode(motorBR_A, OUTPUT);
  pinMode(motorBR_B, OUTPUT);

  // Set up PWM channels
  ledcAttachChannel(ENA, pwmFreq, pwmResolution, 0);
  ledcAttachChannel(ENB, pwmFreq, pwmResolution, 1);
  ledcAttachChannel(ENC, pwmFreq, pwmResolution, 2);
  ledcAttachChannel(END, pwmFreq, pwmResolution, 3);

  // Start all motors at half speed
  setMotorSpeeds(halfSpeed, halfSpeed);
}

void loop() {
  int fl = digitalRead(irFrontLeft);
  int fr = digitalRead(irFrontRight);
  int bl = digitalRead(irBackLeft);
  int br = digitalRead(irBackRight);

  // --- BOUNDARY AVOIDANCE USING DDK ---
  if (fl == HIGH && fr == HIGH) {
    // Both front sensors: move backward + turn right
    setMotorSpeeds(-halfSpeed, -halfSpeed);
    delay(400);
    setMotorSpeeds(halfSpeed, -halfSpeed); // turn right
    delay(300);
  }
  else if (fl == HIGH) {
    setMotorSpeeds(-halfSpeed, -halfSpeed); // back a little
    delay(100);
    setMotorSpeeds(halfSpeed, -halfSpeed); // turn right
    delay(250);
  }
  else if (fr == HIGH) {
    setMotorSpeeds(-halfSpeed, -halfSpeed); // back a little
    delay(100);
    setMotorSpeeds(-halfSpeed, halfSpeed); // turn left
    delay(250);
  }
  else if (bl == HIGH || br == HIGH) {
    setMotorSpeeds(halfSpeed, halfSpeed); // move forward
    delay(200);
  }
  else {
    setMotorSpeeds(halfSpeed, halfSpeed); // default move forward
  }

  delay(20);
}

// --- DDK MOTOR FUNCTION ---
// Positive speed = forward, Negative speed = backward
void setMotorSpeeds(int leftSpeed, int rightSpeed) {
  // Left Motors
  if (leftSpeed >= 0) {
    digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
    digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  } else {
    digitalWrite(motorFL_A, LOW); digitalWrite(motorFL_B, HIGH);
    digitalWrite(motorBL_A, LOW); digitalWrite(motorBL_B, HIGH);
    leftSpeed = -leftSpeed; // make speed positive for PWM
  }

  // Right Motors
  if (rightSpeed >= 0) {
    digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
    digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
  } else {
    digitalWrite(motorFR_A, LOW); digitalWrite(motorFR_B, HIGH);
    digitalWrite(motorBR_A, LOW); digitalWrite(motorBR_B, HIGH);
    rightSpeed = -rightSpeed;
  }

  // Write PWM
  ledcWrite(ENA, constrain(leftSpeed, 0, maxSpeed));
  ledcWrite(ENB, constrain(leftSpeed, 0, maxSpeed));
  ledcWrite(ENC, constrain(rightSpeed, 0, maxSpeed));
  ledcWrite(END, constrain(rightSpeed, 0, maxSpeed));
}
