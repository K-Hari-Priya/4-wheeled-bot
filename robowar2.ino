#include <WiFi.h>
#include <WebServer.h>

const char* ssid     = "IQOO";
const char* password = "12345678";

// Motor pins
const int motorFL_A = 2;  const int motorFL_B = 4;
const int motorBL_A = 5;  const int motorBL_B = 18;
const int motorFR_A = 25; const int motorFR_B = 26;
const int motorBR_A = 33; const int motorBR_B = 32;

// PWM pins
const int ENA = 21; const int ENB = 22;
const int ENC = 19; const int END = 23;

const int pwmFreq = 5000;
const int pwmResolution = 8;

// Speed modes
int normalSpeed  = 180;
int turboSpeed   = 255;
int precisionSpd = 110;
int currentSpeed = 180;
int turnSpd      = 200;

WebServer server(80);

// ── Motor Functions ───────────────────────────
void setSpeed(int ls, int rs) {
  ledcWrite(ENA, ls); ledcWrite(ENB, ls);
  ledcWrite(ENC, rs); ledcWrite(END, rs);
}

void moveForward() {
  setSpeed(currentSpeed, currentSpeed);
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void moveBackward() {
  setSpeed(currentSpeed, currentSpeed);
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void turnRight() {
  setSpeed(turnSpd, turnSpd);
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
}

void turnLeft() {
  setSpeed(turnSpd, turnSpd);
  digitalWrite(motorFL_A, LOW);  digitalWrite(motorFL_B, HIGH);
  digitalWrite(motorBL_A, LOW);  digitalWrite(motorBL_B, HIGH);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

void stopMotors() {
  setSpeed(0, 0);
  digitalWrite(motorFL_A, LOW); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, LOW); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, LOW); digitalWrite(motorBR_B, LOW);
}

// Turbo burst — full speed push for sumo
void turboForward() {
  setSpeed(255, 255);
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, HIGH); digitalWrite(motorFR_B, LOW);
  digitalWrite(motorBR_A, HIGH); digitalWrite(motorBR_B, LOW);
}

// 360° spin attack
void spinAttack() {
  setSpeed(255, 255);
  digitalWrite(motorFL_A, HIGH); digitalWrite(motorFL_B, LOW);
  digitalWrite(motorBL_A, HIGH); digitalWrite(motorBL_B, LOW);
  digitalWrite(motorFR_A, LOW);  digitalWrite(motorFR_B, HIGH);
  digitalWrite(motorBR_A, LOW);  digitalWrite(motorBR_B, HIGH);
  delay(700); // full 360° — tune this!
  stopMotors();
}

// ── Web Page ──────────────────────────────────
void handleRoot() {
  String html = R"rawhtml(
<!DOCTYPE html>
<html>
<head>
<meta name='viewport' content='width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no'>
<title>Robo War</title>
<style>
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
body{background:#0a0a0f;color:white;font-family:Arial,sans-serif;display:flex;flex-direction:column;align-items:center;min-height:100vh;padding:16px;gap:14px;touch-action:none}
h1{font-size:22px;letter-spacing:3px;color:#e94560;font-weight:500}
.sub{font-size:12px;color:#444;letter-spacing:1px}

/* Mode buttons */
.modes{display:flex;gap:8px}
.mode{padding:6px 14px;border-radius:20px;border:1px solid #333;background:transparent;color:#666;font-size:12px;cursor:pointer;transition:all 0.2s}
.mode.active{background:#e94560;border-color:#e94560;color:white}

/* Speed display */
.spd-row{display:flex;align-items:center;gap:10px;width:100%;max-width:320px}
.spd-lbl{font-size:12px;color:#666;width:48px}
.spd-bar{flex:1;height:5px;background:#1a1a2e;border-radius:3px;overflow:hidden}
.spd-fill{height:100%;background:linear-gradient(90deg,#e94560,#ff6b00);border-radius:3px;transition:width 0.3s}
.spd-val{font-size:13px;color:#e94560;width:32px;text-align:right}

/* D-pad */
.dpad{display:grid;grid-template-columns:repeat(3,85px);grid-template-rows:repeat(3,85px);gap:8px;margin:4px 0}
.btn{background:#0f1020;border:1.5px solid #1e1e35;border-radius:14px;font-size:26px;display:flex;align-items:center;justify-content:center;cursor:pointer;transition:transform 0.08s,background 0.08s;user-select:none;touch-action:none}
.btn:active{transform:scale(0.93);background:#e94560;border-color:#e94560}
.btn.fwd{border-color:#e94560;box-shadow:0 0 12px rgba(233,69,96,0.2)}
.btn.empty{background:transparent;border:none;pointer-events:none}
.btn.stp{background:#12121f;border-color:#2a2a3a;font-size:16px;color:#555}

/* Special buttons */
.specials{display:flex;gap:10px;width:100%;max-width:280px}
.sp-btn{flex:1;padding:14px 0;border-radius:14px;border:1.5px solid #333;background:#0f1020;color:white;cursor:pointer;text-align:center;transition:all 0.1s;touch-action:none}
.sp-btn:active{transform:scale(0.95)}
.sp-btn.turbo{border-color:#ff6b00}
.sp-btn.turbo:active{background:#ff6b00}
.sp-btn.spin{border-color:#00b4ff}
.sp-btn.spin:active{background:#00b4ff}
.sp-icon{font-size:20px;display:block}
.sp-lbl{font-size:11px;opacity:0.7;margin-top:3px;display:block}

/* Status bar */
.status{display:flex;gap:20px;margin-top:4px}
.st{display:flex;flex-direction:column;align-items:center;gap:3px}
.dot{width:7px;height:7px;border-radius:50%}
.st-lbl{font-size:11px;color:#555}
.connected{background:#1D9E75;box-shadow:0 0 6px rgba(29,158,117,0.5)}
.battery{background:#BA7517}
.ping{background:#378ADD}

.tip{font-size:11px;color:#333;text-align:center;max-width:280px;line-height:1.6}
</style>
</head>
<body>
<h1>ROBO WAR</h1>
<p class='sub'>BATTLE CONTROLLER</p>

<div class='modes'>
  <div class='mode active' onclick='setMode("normal",180)'>Normal</div>
  <div class='mode' onclick='setMode("turbo",255)'>Turbo</div>
  <div class='mode' onclick='setMode("precision",100)'>Precision</div>
</div>

<div class='spd-row'>
  <span class='spd-lbl'>Speed</span>
  <div class='spd-bar'><div class='spd-fill' id='sbar' style='width:70%'></div></div>
  <span class='spd-val' id='sval'>180</span>
</div>

<div class='dpad'>
  <div class='btn empty'></div>
  <div class='btn fwd' id='btnF'
    ontouchstart='hold("F")' ontouchend='release()'
    onmousedown='hold("F")' onmouseup='release()'>▲</div>
  <div class='btn empty'></div>

  <div class='btn' id='btnL'
    ontouchstart='hold("L")' ontouchend='release()'
    onmousedown='hold("L")' onmouseup='release()'>◀</div>
 
  <div class='btn stp' id='btnS'
    ontouchstart='stopAll()' ontouchend='stopAll()'
    onmousedown='stopAll()' onmouseup='stopAll()'>■</div>


 
  <div class='btn' id='btnR'
    ontouchstart='hold("R")' ontouchend='release()'
    onmousedown='hold("R")' onmouseup='release()'>▶</div>

  <div class='btn empty'></div>
  <div class='btn' id='btnB'
    ontouchstart='hold("B")' ontouchend='release()'
    onmousedown='hold("B")' onmouseup='release()'>▼</div>
  <div class='btn empty'></div>
</div>

<div class='specials'>
  <div class='sp-btn turbo'
    ontouchstart='hold("T")' ontouchend='release()'
    onmousedown='hold("T")' onmouseup='release()'>
    <span class='sp-icon'>⚡</span>
    <span class='sp-lbl'>TURBO PUSH</span>
  </div>
  <div class='sp-btn spin'
    ontouchstart='send("X")' ontouchend='send("X")'
    onmousedown='send("X")' onmouseup='send("X")'>
    <span class='sp-icon'>↺</span>
    <span class='sp-lbl'>SPIN ATTACK</span>
  </div>
</div>

<div class='status'>
  <div class='st'><div class='dot connected' id='cdot'></div><div class='st-lbl' id='cst'>Connected</div></div>
  <div class='st'><div class='dot ping'></div><div class='st-lbl' id='ping'>Ping: --</div></div>
</div>

<p class='tip'>Hold = move · Release = stop<br>Turbo for sumo push · Spin for 360° attack</p>

<script>
var holdInterval = null;
var currentCmd = null;
var modeEls = document.querySelectorAll('.mode');

function setMode(name, spd) {
  modeEls.forEach(m => m.classList.remove('active'));
  event.target.classList.add('active');
  fetch('/MODE?spd=' + spd);
  document.getElementById('sbar').style.width = Math.round((spd/255)*100) + '%';
  document.getElementById('sval').textContent = spd;
}

function send(cmd) {
  var t0 = Date.now();
  fetch('/' + cmd).then(function() {
    document.getElementById('ping').textContent = 'Ping: ' + (Date.now()-t0) + 'ms';
    document.getElementById('cdot').style.background = '#1D9E75';
    document.getElementById('cst').textContent = 'Connected';
  }).catch(function() {
    document.getElementById('cdot').style.background = '#E24B4A';
    document.getElementById('cst').textContent = 'Lost!';
  });
}

function hold(cmd) {
  if (holdInterval) return;
  send(cmd);
  holdInterval = setInterval(function() { send(cmd); }, 100);
}

function release() {
  if (holdInterval) { clearInterval(holdInterval); holdInterval = null; }
  send('S');
}


function stopAll() {
  if (holdInterval) { clearInterval(holdInterval); holdInterval = null; }
  send('S');
  send('S'); // send twice to make sure it registers
}


// Prevent page scroll while using buttons
document.addEventListener('touchmove', function(e) { e.preventDefault(); }, {passive: false});
</script>
</body>
</html>
)rawhtml";
  server.send(200, "text/html", html);
}

// ── Route Handlers ────────────────────────────
void handleF() { moveForward();  server.send(200, "text/plain", "OK"); }
void handleB() { moveBackward(); server.send(200, "text/plain", "OK"); }
void handleL() { turnLeft();     server.send(200, "text/plain", "OK"); }
void handleR() { turnRight();    server.send(200, "text/plain", "OK"); }
void handleS() { stopMotors();   server.send(200, "text/plain", "OK"); }
void handleT() { turboForward(); server.send(200, "text/plain", "OK"); }
void handleX() { server.send(200, "text/plain", "OK"); spinAttack(); }

void handleMode() {
  if (server.hasArg("spd")) {
    currentSpeed = server.arg("spd").toInt();
    Serial.print("Speed changed to: "); Serial.println(currentSpeed);
  }
  server.send(200, "text/plain", "OK");
}

// ── Setup ─────────────────────────────────────
void setup() {
  Serial.begin(115200);

  pinMode(motorFL_A, OUTPUT); pinMode(motorFL_B, OUTPUT);
  pinMode(motorBL_A, OUTPUT); pinMode(motorBL_B, OUTPUT);
  pinMode(motorFR_A, OUTPUT); pinMode(motorFR_B, OUTPUT);
  pinMode(motorBR_A, OUTPUT); pinMode(motorBR_B, OUTPUT);

  ledcAttachChannel(ENA, pwmFreq, pwmResolution, 0);
  ledcAttachChannel(ENB, pwmFreq, pwmResolution, 1);
  ledcAttachChannel(ENC, pwmFreq, pwmResolution, 2);
  ledcAttachChannel(END, pwmFreq, pwmResolution, 3);

  stopMotors();

  WiFi.softAP(ssid, password);
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  server.on("/",     handleRoot);
  server.on("/F",    handleF);
  server.on("/B",    handleB);
  server.on("/L",    handleL);
  server.on("/R",    handleR);
  server.on("/S",    handleS);
  server.on("/T",    handleT);  // turbo
  server.on("/X",    handleX);  // spin attack
  server.on("/MODE", handleMode);
  server.begin();

  Serial.println("Server ready!");
}

void loop() {
  server.handleClient();
}