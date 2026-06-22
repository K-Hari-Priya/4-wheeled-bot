// IR Sensor Pins
const int irFrontLeft  = 12;
const int irFrontRight = 14;
const int irBackLeft   = 27;
const int irBackRight  = 15;

// Motor Direction Pins
const int motorFL_A = 2;   
const int motorFL_B = 4;
const int motorBL_A = 5;   
const int motorBL_B = 18;
const int motorFR_A = 25;  
const int motorFR_B = 26;
const int motorBR_A = 33;  
const int motorBR_B = 32;

// Motor Enable/Speed Pins (PWM)
const int ENA = 21; // Front Left Speed
const int ENB = 22; // Back Left Speed
const int ENC = 19; // Front Right Speed
const int END = 34; // Back Right Speed (Note: On ESP32, GPIO 34 is input-only! See note below)

// PWM Settings
const int pwmFreq = 5000;     // 5 kHz frequency works well for most DC motors
const int pwmResolution = 8;  // 8-bit resolution (values from 0 to 255)
const int halfSpeed = 180;    // 128 is roughly 50% of 255 (half speed)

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

  // Set up ESP32 PWM Channels and attach to Enable Pins
  // Parameters: (pin, frequency, resolution)
  ledcAttachChannel(ENA, pwmFreq, pwmResolution, 0); // Channel 0
  ledcAttachChannel(ENB, pwmFreq, pwmResolution, 1); // Channel 1
  ledcAttachChannel(ENC, pwmFreq, pwmResolution, 2); // Channel 2
  ledcAttachChannel(END, pwmFreq, pwmResolution, 3); // Channel 3

  // Apply half speed to all motor channels permanently
  ledcWrite(ENA, halfSpeed);
  ledcWrite(ENB, halfSpeed);
  ledcWrite(ENC, halfSpeed);
  ledcWrite(END, halfSpeed);
}

void loop() {
  int fl = digitalRead(irFrontLeft);
  int fr = digitalRead(irFrontRight);
  int bl = digitalRead(irBackLeft);
  int br = digitalRead(irBackRight);

  // --- BOUNDARY AVOIDANCE LOGIC ---
  if (fl == HIGH && fr == HIGH) {
    moveBackward();
    delay(400); 
    turnRight(); 
    delay(300);
  } 
  else if (fl == HIGH) {
    moveBackward(); 
    delay(100);
    turnRight();
    delay(250);
  } 
  else if (fr == HIGH) {
    moveBackward();
    delay(100);
    turnLeft();
    delay(250);
  } 
  else if (bl == HIGH || br == HIGH) {
    moveForward();
    delay(200);
  } 
  else {
    moveForward();
  }

  delay(20); 
}

// --- MOTOR DIRECTION FUNCTIONS ---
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

void turnRight() {
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void turnLeft() {
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void stopMotors() {
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, LOW);
}
