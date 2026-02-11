#define BLYNK_TEMPLATE_ID   "enter the id "
#define BLYNK_TEMPLATE_NAME "enter the template name "
#define BLYNK_AUTH_TOKEN    "enter the token id "

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <WiFiManager.h>      //

// -------- Pin Setup --------
#define PIR_PIN    D5
#define RELAY_PIN  D1
#define LDR_PIN    A0

// -------- Virtual Pins --------
#define VPIN_MANUAL_SWITCH   V1   // manual ON/OFF
#define VPIN_AUTO_MODE       V2   // auto=1 / manual=0
#define VPIN_PIR_STATUS      V3   // PIR LED
#define VPIN_LIGHT_STATUS    V4   // Relay LED
#define VPIN_LDR_VALUE       V5   // LDR value

// -------- Settings --------
int LDR_THRESHOLD = 450;                 // tune after reading serial
const unsigned long HOLD_TIME_MS = 2000; // keep ON after last motion
unsigned long lastMotionMs = 0;

bool relayState = false;
bool autoMode   = true;

BlynkTimer timer;

// -------- Helpers --------
void setRelay(bool on) {
  relayState = on;

  // Active-LOW relay (common on modules)
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);

  // Push status to app
  Blynk.virtualWrite(VPIN_LIGHT_STATUS, on ? 1 : 0);
}

void sendSensorData() {
  int pir = digitalRead(PIR_PIN);
  int ldr = analogRead(LDR_PIN);

  Blynk.virtualWrite(VPIN_PIR_STATUS, pir ? 1 : 0);
  Blynk.virtualWrite(VPIN_LDR_VALUE, ldr);
}

// -------- Blynk Handlers --------
BLYNK_WRITE(VPIN_MANUAL_SWITCH) { // Manual ON/OFF
  if (!autoMode) {
    int v = param.asInt(); // 0/1
    setRelay(v == 1);
  }
}

BLYNK_WRITE(VPIN_AUTO_MODE) {     // Auto/Manual toggle
  autoMode = (param.asInt() == 1);
}
// to reset the wifi service
BLYNK_WRITE(V6) {
  WiFi.disconnect();
  ESP.restart();
}

// -------- Setup / Loop --------
void setup() {
  pinMode(PIR_PIN,   INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  setRelay(false);

  Serial.begin(9600);
  Serial.println("\nBooting…");

  // --- WiFiManager Setup ---
  WiFiManager wifiManager;

  // Optional: Clear previous WiFi credentials (uncomment only if needed ONCE)
  // wifiManager.resetSettings();

  // Create temporary WiFi hotspot for setup
  wifiManager.autoConnect("SMART-LIGHT-CONFIG", "set the password");

  Serial.println("Connected to WiFi Successfully!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Connect to Blynk using stored WiFi
  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();

  // Send sensor updates every 1 second
  timer.setInterval(1000, sendSensorData);

  Serial.println("System Ready.");
}
void loop() {
  // Keep services running
  if (WiFi.status() == WL_CONNECTED) {
    if (!Blynk.connected()) Blynk.connect(1000); // lightweight retry
    Blynk.run();
  }
  timer.run();

  // ----- Auto logic -----
  if (!autoMode) return; // manual mode: ignore sensors

  int pir = digitalRead(PIR_PIN); // HIGH on motion
  int ldr = analogRead(LDR_PIN);
  bool isDark = (ldr < LDR_THRESHOLD);

  if (pir == HIGH) lastMotionMs = millis();

  bool motionRecent = (millis() - lastMotionMs) < HOLD_TIME_MS;
  bool shouldOn = isDark && motionRecent;

  if (shouldOn != relayState) {
    setRelay(shouldOn);
  }
}
