#include <WiFi.h>
#include <WebServer.h>

// WiFi credentials
const char* ssid     = "RoboFighter";
const char* password = "12345678";

// Motor Direction Pins - FRIEND'S PINS
const int motorFL_A = 2;
const int motorFL_B = 4;
const int motorBL_A = 5;
const int motorBL_B = 18;
const int motorFR_A = 25;
const int motorFR_B = 26;
const int motorBR_A = 33;
const int motorBR_B = 32;

// Motor Enable/Speed Pins
const int ENA = 21;
const int ENB = 22;
const int ENC = 19;
const int END = 23;

// PWM Settings
const int pwmFreq       = 5000;
const int pwmResolution = 8;
const int driveSpeed    = 200;
const int turnSpeed     = 170;

WebServer server(80);

// ── Speed Helper ─────────────────────────────
void setSpeed(int leftSpd, int rightSpd) {
  ledcWrite(ENA, leftSpd);
  ledcWrite(ENB, leftSpd);
  ledcWrite(ENC, rightSpd);
  ledcWrite(END, rightSpd);
}

void setSpeed(int spd) {
  setSpeed(spd, spd);
}

// ── Movement Functions ───────────────────────
void moveForward() {
  setSpeed(driveSpeed);
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void moveBackward() {
  setSpeed(driveSpeed);
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void turnRight() {
  setSpeed(turnSpeed);
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void turnLeft() {
  setSpeed(turnSpeed);
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void stopMotors() {
  digitalWrite(motorFL_A, LOW); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, LOW); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, LOW); digitalWrite(motorBR_B, LOW);
}

// ── Web Page ─────────────────────────────────
void handleRoot() {
  String html = R"rawhtml(
<!DOCTYPE html>
<html>
<head>
  <meta name='viewport' content='width=device-width, initial-scale=1'>
  <title>Robot Control</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; }
    body {
      background: #1a1a2e;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      min-height: 100vh;
      font-family: Arial, sans-serif;
    }
    h2 {
      color: #e94560;
      margin-bottom: 30px;
      font-size: 24px;
      letter-spacing: 2px;
    }
    .grid {
      display: grid;
      grid-template-columns: repeat(3, 100px);
      grid-template-rows: repeat(3, 100px);
      gap: 10px;
    }
    .btn {
      background: #16213e;
      color: white;
      border: 2px solid #e94560;
      border-radius: 12px;
      font-size: 32px;
      cursor: pointer;
      display: flex;
      align-items: center;
      justify-content: center;
      user-select: none;
      transition: background 0.1s;
      -webkit-tap-highlight-color: transparent;
    }
    .btn:active {
      background: #e94560;
    }
    .empty { background: transparent; border: none; }
    #status {
      margin-top: 20px;
      color: #aaa;
      font-size: 14px;
    }
  </style>
</head>
<body>
  <h2>ROBOT CONTROL</h2>
  <div class='grid'>
    <div class='empty'></div>
    <button class='btn'
      ontouchstart="send('F')" ontouchend="send('S')"
      onmousedown="send('F')"  onmouseup="send('S')">▲</button>
    <div class='empty'></div>

    <button class='btn'
      ontouchstart="send('L')" ontouchend="send('S')"
      onmousedown="send('L')"  onmouseup="send('S')">◀</button>
    <button class='btn'
      ontouchstart="send('S')" ontouchend="send('S')"
      onmousedown="send('S')"  onmouseup="send('S')">⏹</button>
    <button class='btn'
      ontouchstart="send('R')" ontouchend="send('S')"
      onmousedown="send('R')"  onmouseup="send('S')">▶</button>

    <div class='empty'></div>
    <button class='btn'
      ontouchstart="send('B')" ontouchend="send('S')"
      onmousedown="send('B')"  onmouseup="send('S')">▼</button>
    <div class='empty'></div>
  </div>
  <div id='status'>Connected ✓</div>

  <script>
    function send(cmd) {
      fetch('/' + cmd).catch(() => {
        document.getElementById('status').innerText = 'Connection lost!';
      });
    }
  </script>
</body>
</html>
)rawhtml";
  server.send(200, "text/html", html);
}

// ── Route Handlers ───────────────────────────
void handleF() { moveForward();  server.send(200, "text/plain", "F"); }
void handleB() { moveBackward(); server.send(200, "text/plain", "B"); }
void handleL() { turnLeft();     server.send(200, "text/plain", "L"); }
void handleR() { turnRight();    server.send(200, "text/plain", "R"); }
void handleS() { stopMotors();   server.send(200, "text/plain", "S"); }

// ── Setup ────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // Motor pins
  pinMode(motorFL_A, OUTPUT); pinMode(motorFL_B, OUTPUT);
  pinMode(motorBL_A, OUTPUT); pinMode(motorBL_B, OUTPUT);
  pinMode(motorFR_A, OUTPUT); pinMode(motorFR_B, OUTPUT);
  pinMode(motorBR_A, OUTPUT); pinMode(motorBR_B, OUTPUT);

  // PWM
  ledcAttachChannel(ENA, pwmFreq, pwmResolution, 0);
  ledcAttachChannel(ENB, pwmFreq, pwmResolution, 1);
  ledcAttachChannel(ENC, pwmFreq, pwmResolution, 2);
  ledcAttachChannel(END, pwmFreq, pwmResolution, 3);
  setSpeed(driveSpeed);
  stopMotors();

  // Start hotspot
  WiFi.softAP(ssid, password);
  IPAddress ip = WiFi.softAPIP();
  Serial.print("Hotspot IP: ");
  Serial.println(ip);  // will print 192.168.4.1

  // Routes
  server.on("/",  handleRoot);
  server.on("/F", handleF);
  server.on("/B", handleB);
  server.on("/L", handleL);
  server.on("/R", handleR);
  server.on("/S", handleS);
  server.begin();

  Serial.println("Server started!");
}

// ── Loop ─────────────────────────────────────
void loop() {
  server.handleClient();
}