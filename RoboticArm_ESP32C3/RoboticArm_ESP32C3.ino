#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <ESP32Servo.h>

#include "config.h"
#include "web_ui.h"

// ============================================================================
// Servo Axis State (Non-blocking smooth motion)
// ============================================================================
struct ServoAxis {
  uint8_t pin;
  int currentPos;
  int targetPos;
  int minAngle;
  int maxAngle;
  int homePos;
  bool attached;
};

constexpr size_t NUM_SERVOS = 4;

Servo servos[NUM_SERVOS];

ServoAxis axes[NUM_SERVOS] = {
  { PIN_SERVO_BASE,   SERVO1_HOME_ANGLE, SERVO1_HOME_ANGLE, SERVO1_MIN_ANGLE, SERVO1_MAX_ANGLE, SERVO1_HOME_ANGLE, false },
  { PIN_SERVO_JOINT1, SERVO2_HOME_ANGLE, SERVO2_HOME_ANGLE, SERVO2_MIN_ANGLE, SERVO2_MAX_ANGLE, SERVO2_HOME_ANGLE, false },
  { PIN_SERVO_JOINT2, SERVO3_HOME_ANGLE, SERVO3_HOME_ANGLE, SERVO3_MIN_ANGLE, SERVO3_MAX_ANGLE, SERVO3_HOME_ANGLE, false },
  { PIN_SERVO_CLAW,   SERVO4_HOME_ANGLE, SERVO4_HOME_ANGLE, SERVO4_MIN_ANGLE, SERVO4_MAX_ANGLE, SERVO4_HOME_ANGLE, false }
};

int stepDelayMs = DEFAULT_STEP_DELAY_MS;
bool magnetsEnabled = false;
bool isApMode = false;

unsigned long lastStepMs = 0;
unsigned long lastWifiCheckMs = 0;

WebServer server(80);

// ============================================================================
// Status LED Helper
// ============================================================================
void setStatusLed(bool on) {
#if PIN_STATUS_LED >= 0
  digitalWrite(PIN_STATUS_LED, STATUS_LED_ACTIVE_LOW ? !on : on);
#else
  (void)on;
#endif
}

// ============================================================================
// Servo Control Helpers
// ============================================================================
void attachAxis(size_t idx) {
  if (idx >= NUM_SERVOS || axes[idx].attached) return;
  servos[idx].setPeriodHertz(SERVO_FREQ_HZ);
  servos[idx].attach(axes[idx].pin, SERVO_MIN_US, SERVO_MAX_US);
  servos[idx].write(axes[idx].currentPos);
  axes[idx].attached = true;
}

void attachAllAxes() {
  for (size_t i = 0; i < NUM_SERVOS; i++) {
    attachAxis(i);
  }
}

void detachAllAxes() {
  for (size_t i = 0; i < NUM_SERVOS; i++) {
    if (axes[i].attached) {
      servos[i].detach();
      axes[i].attached = false;
    }
  }
}

bool setAxisTarget(size_t idx, int angle) {
  if (idx >= NUM_SERVOS) return false;
  // Servo 4 (index 3) is the Claw; block movement when Magnets Mode is enabled
  if (idx == 3 && magnetsEnabled) return false;

  int clamped = constrain(angle, axes[idx].minAngle, axes[idx].maxAngle);
  if (!axes[idx].attached) {
    attachAxis(idx);
  }
  axes[idx].targetPos = clamped;
  return true;
}

// Non-blocking simultaneous servo stepping — keeps single-core ESP32-C3 responsive
void updateServos() {
  unsigned long now = millis();
  if (now - lastStepMs < static_cast<unsigned long>(stepDelayMs)) {
    return;
  }
  lastStepMs = now;

  for (size_t i = 0; i < NUM_SERVOS; i++) {
    if (!axes[i].attached) continue;
    if (axes[i].currentPos < axes[i].targetPos) {
      axes[i].currentPos++;
      servos[i].write(axes[i].currentPos);
    } else if (axes[i].currentPos > axes[i].targetPos) {
      axes[i].currentPos--;
      servos[i].write(axes[i].currentPos);
    }
  }
}

// ============================================================================
// JSON State Builder
// ============================================================================
String buildStateJson() {
  bool anyAttached = false;
  for (size_t i = 0; i < NUM_SERVOS; i++) {
    if (axes[i].attached) anyAttached = true;
  }

  String json;
  json.reserve(224);
  json += "{\"s1\":";  json += axes[0].currentPos;
  json += ",\"s2\":";  json += axes[1].currentPos;
  json += ",\"s3\":";  json += axes[2].currentPos;
  json += ",\"s4\":";  json += axes[3].currentPos;
  json += ",\"t1\":";  json += axes[0].targetPos;
  json += ",\"t2\":";  json += axes[1].targetPos;
  json += ",\"t3\":";  json += axes[2].targetPos;
  json += ",\"t4\":";  json += axes[3].targetPos;
  json += ",\"pins\":[";
  json += axes[0].pin; json += ",";
  json += axes[1].pin; json += ",";
  json += axes[2].pin; json += ",";
  json += axes[3].pin; json += "]";
  json += ",\"magnets\":"; json += (magnetsEnabled ? "true" : "false");
  json += ",\"speed\":";   json += stepDelayMs;
  json += ",\"attached\":"; json += (anyAttached ? "true" : "false");
  json += ",\"rssi\":";    json += (isApMode ? 0 : WiFi.RSSI());
  json += ",\"heap\":";    json += ESP.getFreeHeap();
  json += "}";
  return json;
}

// ============================================================================
// HTTP Route Handlers (with CORS for standalone Web Control App)
// ============================================================================
void sendJson(int code, const String &body) {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(code, "application/json", body);
}

void handleRoot() {
  server.send_P(200, "text/html", WEB_UI_HTML);
}

void handleState() {
  sendJson(200, buildStateJson());
}

void handleServo() {
  if (!server.hasArg("id") || !server.hasArg("angle")) {
    sendJson(400, "{\"ok\":false,\"error\":\"missing id or angle\"}");
    return;
  }

  int id = server.arg("id").toInt();
  int angle = server.arg("angle").toInt();
  if (id < 1 || id > static_cast<int>(NUM_SERVOS)) {
    sendJson(400, "{\"ok\":false,\"error\":\"invalid id\"}");
    return;
  }

  bool ok = setAxisTarget(static_cast<size_t>(id - 1), angle);
  sendJson(200, ok ? "{\"ok\":true}" : "{\"ok\":false,\"reason\":\"locked\"}");
}

// Batch move multiple axes at once: /api/move?s1=90&s2=120&s3=60&s4=30
void handleMove() {
  for (size_t i = 0; i < NUM_SERVOS; i++) {
    String key = "s" + String(i + 1);
    if (server.hasArg(key)) {
      setAxisTarget(i, server.arg(key).toInt());
    }
  }
  sendJson(200, buildStateJson());
}

void handleMagnets() {
  if (server.hasArg("state")) {
    String s = server.arg("state");
    magnetsEnabled = (s == "on" || s == "1" || s == "true");
  }
  sendJson(200, buildStateJson());
}

void handleSpeed() {
  if (server.hasArg("delay")) {
    stepDelayMs = constrain(server.arg("delay").toInt(), MIN_STEP_DELAY_MS, MAX_STEP_DELAY_MS);
  }
  sendJson(200, buildStateJson());
}

void handleHome() {
  for (size_t i = 0; i < NUM_SERVOS; i++) {
    setAxisTarget(i, axes[i].homePos);
  }
  sendJson(200, buildStateJson());
}

void handleDetach() {
  detachAllAxes();
  sendJson(200, buildStateJson());
}

// Backwards-compatible handler for original URLs (/servo1=90, /magnets=on, /speed=10)
void handleNotFound() {
  if (server.method() == HTTP_OPTIONS) {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    server.send(204);
    return;
  }

  String uri = server.uri();

  for (size_t i = 0; i < NUM_SERVOS; i++) {
    String prefix = "/servo" + String(i + 1) + "=";
    if (uri.startsWith(prefix)) {
      int angle = uri.substring(prefix.length()).toInt();
      setAxisTarget(i, angle);
      sendJson(200, "{\"ok\":true}");
      return;
    }
  }

  if (uri.startsWith("/magnets=")) {
    magnetsEnabled = uri.endsWith("on");
    sendJson(200, "{\"ok\":true}");
    return;
  }

  if (uri.startsWith("/speed=")) {
    stepDelayMs = constrain(uri.substring(7).toInt(), MIN_STEP_DELAY_MS, MAX_STEP_DELAY_MS);
    sendJson(200, "{\"ok\":true}");
    return;
  }

  sendJson(404, "{\"ok\":false,\"error\":\"not found\"}");
}

// ============================================================================
// Wi-Fi Initialization (STA with AP Fallback + mDNS)
// ============================================================================
void startAccessPoint() {
  isApMode = true;
  WiFi.disconnect(true);
  WiFi.mode(WIFI_AP);
#if ESP32C3_SUPERMINI_WIFI_FIX
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
#endif
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.println("\n[WiFi] Started Access Point mode");
  Serial.print("[WiFi] SSID: ");     Serial.println(AP_SSID);
  Serial.print("[WiFi] Password: "); Serial.println(AP_PASSWORD);
  Serial.print("[WiFi] IP: ");       Serial.println(WiFi.softAPIP());
}

void setupWiFi() {
  WiFi.persistent(false);
  WiFi.setSleep(false); // Lower latency for real-time slider control

  bool hasCredentials = (strcmp(WIFI_SSID, "YOUR_WIFI_SSID") != 0 && strlen(WIFI_SSID) > 0);
  if (!hasCredentials) {
    startAccessPoint();
    return;
  }

  WiFi.mode(WIFI_STA);
#if ESP32C3_SUPERMINI_WIFI_FIX
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
#endif
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("[WiFi] Connecting to ");
  Serial.print(WIFI_SSID);

  unsigned long startMs = millis();
  bool ledState = false;
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
    ledState = !ledState;
    setStatusLed(ledState);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    isApMode = false;
    setStatusLed(true);
    Serial.println("\n[WiFi] Connected!");
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n[WiFi] Connection timed out, falling back to AP mode.");
    startAccessPoint();
    setStatusLed(true);
  }
}

void setupMDNS() {
  if (MDNS.begin(MDNS_HOSTNAME)) {
    MDNS.addService("http", "tcp", 80);
    Serial.printf("[mDNS] Ready: http://%s.local\n", MDNS_HOSTNAME);
  } else {
    Serial.println("[mDNS] Failed to start");
  }
}

// ============================================================================
// Setup & Loop
// ============================================================================
void setup() {
  Serial.begin(115200);
  // Brief wait for ESP32-C3 Native USB CDC Serial (non-blocking if unplugged)
  unsigned long serialWait = millis();
  while (!Serial && (millis() - serialWait) < 1500) {
    delay(10);
  }

#if PIN_STATUS_LED >= 0
  pinMode(PIN_STATUS_LED, OUTPUT);
  setStatusLed(false);
#endif

  Serial.println("\n=== Robotic Arm 3-Axis (ESP32-C3 Optimized) ===");

  // Allocate LEDC timers for ESP32-C3 (4 timers / 6 channels available)
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  attachAllAxes();
  Serial.printf("[Servo] Attached pins: Base=%d, Joint1=%d, Joint2=%d, Claw=%d\n",
                PIN_SERVO_BASE, PIN_SERVO_JOINT1, PIN_SERVO_JOINT2, PIN_SERVO_CLAW);

  setupWiFi();
  setupMDNS();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/servo", HTTP_GET, handleServo);
  server.on("/api/move", HTTP_GET, handleMove);
  server.on("/api/magnets", HTTP_GET, handleMagnets);
  server.on("/api/speed", HTTP_GET, handleSpeed);
  server.on("/api/home", HTTP_GET, handleHome);
  server.on("/api/detach", HTTP_GET, handleDetach);
  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("[HTTP] Web server started on port 80");
}

void loop() {
  server.handleClient();
  updateServos();

  // Periodic Wi-Fi reconnect check in STA mode
  if (!isApMode) {
    unsigned long now = millis();
    if (now - lastWifiCheckMs >= 30000) {
      lastWifiCheckMs = now;
      if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[WiFi] Lost connection, reconnecting...");
        WiFi.reconnect();
      }
    }
  }
}
