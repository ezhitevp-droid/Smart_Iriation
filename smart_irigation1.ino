
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Irrigation"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

// OpenWeatherMap settings
String apiKey = "YOUR_OPENWEATHERMAP_API_KEY";
String city = "Chennai";
String countryCode = "IN";

// ESP32 pins
#define SOIL_PIN 34
#define RELAY_PIN 26

// Relay: LOW activates a typical active-LOW relay
#define PUMP_ON LOW
#define PUMP_OFF HIGH

// Adjust these after calibrating your sensor
#define DRY_VALUE 3000
#define WET_VALUE 1300

// Irrigation threshold
#define MOISTURE_THRESHOLD 35

BlynkTimer timer;

bool autoMode = true;
bool manualPump = false;
bool rainExpected = false;
bool pumpState = false;

int moisture = 0;
String weatherStatus = "Waiting for weather";

void controlPump(bool state) {
  pumpState = state;
  digitalWrite(RELAY_PIN, state ? PUMP_ON : PUMP_OFF);

  Blynk.virtualWrite(V3, state ? 1 : 0);

  Serial.println(state ? "Pump ON" : "Pump OFF");
}

// Blynk V0: Mode switch
BLYNK_WRITE(V0) {
  autoMode = param.asInt();

  if (!autoMode) {
    controlPump(manualPump);
  }
}

// Blynk V1: Manual pump button
BLYNK_WRITE(V1) {
  manualPump = param.asInt();

  if (!autoMode) {
    controlPump(manualPump);
  }
}

// Read soil moisture
void readSoilMoisture() {
  int rawValue = analogRead(SOIL_PIN);

  moisture = map(
    rawValue,
    DRY_VALUE,
    WET_VALUE,
    0,
    100
  );

  moisture = constrain(moisture, 0, 100);

  Serial.print("Soil Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  Blynk.virtualWrite(V2, moisture);
}

// Get weather information
void getWeatherData() {

  if (WiFi.status() != WL_CONNECTED) {
    weatherStatus = "WiFi disconnected";
    return;
  }

  HTTPClient http;

  String url =
    "http://api.openweathermap.org/data/2.5/forecast?q="
    + city + "," + countryCode
    + "&appid=" + apiKey;

  http.begin(url);

  int httpCode = http.GET();

  if (httpCode == 200) {

    String payload = http.getString();

    JsonDocument doc;

    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {

      // First forecast period (approximately 3 hours)
      float rainProbability = doc["list"][0]["pop"] | 0.0;

      String condition =
        doc["list"][0]["weather"][0]["main"] | "Unknown";

      rainExpected =
        rainProbability >= 0.40 ||
        condition == "Rain" ||
        condition == "Drizzle" ||
        condition == "Thunderstorm";

      weatherStatus =
        condition + " | Rain probability: " +
        String(rainProbability * 100, 0) + "%";

      Serial.println(weatherStatus);
    }
  }
  else {
    Serial.print("Weather API error: ");
    Serial.println(httpCode);
    weatherStatus = "Weather API unavailable";
  }

  http.end();

  Blynk.virtualWrite(V4, weatherStatus);
}

// Automatic irrigation logic
void automaticControl() {

  if (autoMode) {

    if (moisture < MOISTURE_THRESHOLD &&
        !rainExpected) {

      controlPump(true);
    }
    else {

      controlPump(false);
    }
  }
}

// Send monitoring information
void sendDashboardData() {

  Blynk.virtualWrite(V2, moisture);
  Blynk.virtualWrite(V3, pumpState);
  Blynk.virtualWrite(V4, weatherStatus);
}

void setup() {

  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, PUMP_OFF);

  analogReadResolution(12);

  Serial.println("Smart Irrigation System Starting...");

  WiFi.begin(ssid, pass);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  readSoilMoisture();
  getWeatherData();

  timer.setInterval(3000L, readSoilMoisture);
  timer.setInterval(60000L, getWeatherData);
  timer.setInterval(5000L, automaticControl);
  timer.setInterval(5000L, sendDashboardData);
}

void loop() {

  Blynk.run();
  timer.run();
}
