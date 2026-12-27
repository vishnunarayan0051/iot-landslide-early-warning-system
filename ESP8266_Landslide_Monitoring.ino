
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Landslide Alert System"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

// Libraries
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// Timer
BlynkTimer timer;

// ---------------- SENSOR PINS ----------------

#define SOIL_AO   A0
#define SOIL_DO   D4
#define RAIN_DO   D3
#define TILT_DO   D2
#define SHOCK_DO  D1

#define BUZZER_PIN D5

// ---------------- CONFIGURATION ----------------

// Set HIGH if sensor detects danger at HIGH.
// Set LOW if sensor detects danger at LOW.

#define SOIL_DANGER_LEVEL  LOW
#define RAIN_DANGER_LEVEL  LOW
#define TILT_DANGER_LEVEL  LOW
#define SHOCK_DANGER_LEVEL LOW

// Number of digital sensors that must detect danger.
// Default 4 preserves your original warning logic.
#define WARNING_SENSOR_COUNT 4

// Connection retry interval
#define WIFI_RETRY_INTERVAL 10000L
#define BLYNK_RETRY_INTERVAL 5000L

// Previous warning state
bool previousWarning = false;

// Connection timers
unsigned long lastWiFiAttempt = 0;
unsigned long lastBlynkAttempt = 0;

// ---------------- SENSOR READING ----------------

bool sensorIsDangerous(int pin, int dangerLevel) {
  return digitalRead(pin) == dangerLevel;
}

void monitorSensors() {

  // Read sensor values
  int soilValue = analogRead(SOIL_AO);

  int soilDigital = digitalRead(SOIL_DO);
  int rain = digitalRead(RAIN_DO);
  int tilt = digitalRead(TILT_DO);
  int shock = digitalRead(SHOCK_DO);

  // Check individual danger conditions
  bool soilDanger =
      (soilDigital == SOIL_DANGER_LEVEL);

  bool rainDanger =
      (rain == RAIN_DANGER_LEVEL);

  bool tiltDanger =
      (tilt == TILT_DANGER_LEVEL);

  bool shockDanger =
      (shock == SHOCK_DANGER_LEVEL);

  // Count dangerous sensor readings
  int dangerCount = 0;

  if (soilDanger) dangerCount++;
  if (rainDanger) dangerCount++;
  if (tiltDanger) dangerCount++;
  if (shockDanger) dangerCount++;

  // Warning condition
  bool warning =
      (dangerCount >= WARNING_SENSOR_COUNT);

  // ---------------- BUZZER CONTROL ----------------

  digitalWrite(BUZZER_PIN, warning ? HIGH : LOW);

  // ---------------- SERIAL MONITOR ----------------

  Serial.println("\n------ SENSOR STATUS ------");

  Serial.print("Soil Analog: ");
  Serial.println(soilValue);

  Serial.print("Soil Digital: ");
  Serial.println(soilDigital);

  Serial.print("Rain: ");
  Serial.println(rain);

  Serial.print("Tilt: ");
  Serial.println(tilt);

  Serial.print("Shock: ");
  Serial.println(shock);

  Serial.print("Danger Sensors: ");
  Serial.println(dangerCount);

  Serial.println(warning ? "WARNING DETECTED!" : "NORMAL");

  // ---------------- BLYNK UPDATE ----------------

  if (Blynk.connected()) {

    Blynk.virtualWrite(V0, soilValue);
    Blynk.virtualWrite(V1, soilDigital);
    Blynk.virtualWrite(V2, rain);
    Blynk.virtualWrite(V3, tilt);
    Blynk.virtualWrite(V4, shock);

    // Send status only when it changes
    if (warning != previousWarning) {

      if (warning) {
        Blynk.virtualWrite(V5, "LANDSLIDE WARNING!");
      } else {
        Blynk.virtualWrite(V5, "NORMAL");
      }
    }
  }

  previousWarning = warning;
}

// ---------------- CONNECTION MANAGEMENT ----------------

void maintainConnections() {

  unsigned long currentTime = millis();

  // Reconnect WiFi when disconnected
  if (WiFi.status() != WL_CONNECTED) {

    if (currentTime - lastWiFiAttempt >= WIFI_RETRY_INTERVAL) {

      lastWiFiAttempt = currentTime;

      Serial.println("Reconnecting to WiFi...");
      WiFi.begin(ssid, pass);
    }

    return;
  }

  // Reconnect Blynk when disconnected
  if (!Blynk.connected()) {

    if (currentTime - lastBlynkAttempt >= BLYNK_RETRY_INTERVAL) {

      lastBlynkAttempt = currentTime;

      Serial.println("Reconnecting to Blynk...");
      Blynk.connect(100);
    }
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  // Configure sensor pins
  pinMode(SOIL_DO, INPUT);
  pinMode(RAIN_DO, INPUT);
  pinMode(TILT_DO, INPUT);
  pinMode(SHOCK_DO, INPUT);

  // Configure buzzer
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Configure Blynk
  Blynk.config(BLYNK_AUTH_TOKEN);

  // Start WiFi connection
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);

  Serial.println("Landslide Monitoring System Started");

  // Start periodic tasks
  timer.setInterval(2000L, monitorSensors);
  timer.setInterval(1000L, maintainConnections);
}

// ---------------- MAIN LOOP ----------------

void loop() {

  if (Blynk.connected()) {
    Blynk.run();
  }

  timer.run();
}
