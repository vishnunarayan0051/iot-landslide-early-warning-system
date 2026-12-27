
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Landslide Alert System"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

// Libraries
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// Blynk timer
BlynkTimer timer;

// ---------------- SENSOR PINS ----------------

// NodeMCU pin assignments
#define SOIL_AO   A0
#define SOIL_DO   D1
#define RAIN_DO   D2
#define TILT_DO   D5
#define SHOCK_DO  D6

// ---------------- CONFIGURATION ----------------

// Digital sensor danger states
#define SOIL_DANGER_LEVEL  LOW
#define RAIN_DANGER_LEVEL  LOW
#define TILT_DANGER_LEVEL  LOW
#define SHOCK_DANGER_LEVEL LOW

// Number of sensors required for warning
#define WARNING_SENSOR_COUNT 2

// Connection retry intervals
#define WIFI_RETRY_INTERVAL 10000UL
#define BLYNK_RETRY_INTERVAL 5000UL

// ---------------- GLOBAL VARIABLES ----------------

int soilValue = 0;
int soilDigital = HIGH;
int rainValue = HIGH;
int tiltValue = HIGH;
int shockValue = HIGH;

int dangerCount = 0;
bool warning = false;

unsigned long lastWiFiAttempt = 0;
unsigned long lastBlynkAttempt = 0;

// ---------------- BLYNK DATA UPDATE ----------------

void sendBlynkData() {

  if (!Blynk.connected()) {
    return;
  }

  Blynk.virtualWrite(V0, soilValue);
  Blynk.virtualWrite(V1, soilDigital);
  Blynk.virtualWrite(V2, rainValue);
  Blynk.virtualWrite(V3, tiltValue);
  Blynk.virtualWrite(V4, shockValue);

  Blynk.virtualWrite(
    V5,
    warning ? "WARNING - CHECK SLOPE" : "NORMAL"
  );

  Blynk.virtualWrite(V6, dangerCount);
}

// Synchronise current readings after reconnection
BLYNK_CONNECTED() {
  sendBlynkData();
}

// ---------------- SENSOR MONITORING ----------------

void monitorSensors() {

  // Read sensors
  soilValue = analogRead(SOIL_AO);
  soilDigital = digitalRead(SOIL_DO);
  rainValue = digitalRead(RAIN_DO);
  tiltValue = digitalRead(TILT_DO);
  shockValue = digitalRead(SHOCK_DO);

  // Determine danger conditions
  bool soilDanger =
    (soilDigital == SOIL_DANGER_LEVEL);

  bool rainDanger =
    (rainValue == RAIN_DANGER_LEVEL);

  bool tiltDanger =
    (tiltValue == TILT_DANGER_LEVEL);

  bool shockDanger =
    (shockValue == SHOCK_DANGER_LEVEL);

  // Count dangerous sensors
  dangerCount = 0;

  if (soilDanger) dangerCount++;
  if (rainDanger) dangerCount++;
  if (tiltDanger) dangerCount++;
  if (shockDanger) dangerCount++;

  // Warning decision
  warning = (dangerCount >= WARNING_SENSOR_COUNT);

  // Serial monitoring
  Serial.println("\n===== LANDSLIDE MONITORING =====");

  Serial.print("Soil Analog: ");
  Serial.println(soilValue);

  Serial.print("Soil Digital: ");
  Serial.println(soilDigital);

  Serial.print("Rain: ");
  Serial.println(rainValue);

  Serial.print("Tilt: ");
  Serial.println(tiltValue);

  Serial.print("Shock: ");
  Serial.println(shockValue);

  Serial.print("Danger Count: ");
  Serial.println(dangerCount);

  Serial.print("System Status: ");
  Serial.println(warning ? "WARNING" : "NORMAL");

  // Update Blynk
  sendBlynkData();
}

// ---------------- CONNECTION MANAGEMENT ----------------

void maintainConnections() {

  unsigned long currentTime = millis();

  // WiFi reconnection
  if (WiFi.status() != WL_CONNECTED) {

    if (currentTime - lastWiFiAttempt >=
        WIFI_RETRY_INTERVAL) {

      lastWiFiAttempt = currentTime;

      Serial.println("Reconnecting WiFi...");
      WiFi.begin(ssid, pass);
    }

    return;
  }

  // Blynk reconnection
  if (!Blynk.connected()) {

    if (currentTime - lastBlynkAttempt >=
        BLYNK_RETRY_INTERVAL) {

      lastBlynkAttempt = currentTime;

      Serial.println("Reconnecting Blynk...");
      Blynk.connect(100);
    }
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  // Sensor configuration
  pinMode(SOIL_DO, INPUT);
  pinMode(RAIN_DO, INPUT);
  pinMode(TILT_DO, INPUT);
  pinMode(SHOCK_DO, INPUT);

  // WiFi configuration
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pass);

  // Blynk configuration
  Blynk.config(BLYNK_AUTH_TOKEN);

  Serial.println("Landslide Monitoring Started");

  // Periodic monitoring
  timer.setInterval(2000L, monitorSensors);
  timer.setInterval(1000L, maintainConnections);
}

// ---------------- MAIN LOOP ----------------

void loop() {

  Blynk.run();
  timer.run();

}
