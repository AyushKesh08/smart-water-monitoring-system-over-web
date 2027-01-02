
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

const char* WIFI_SSID = "LAVA LXX504";
const char* WIFI_PASSWORD = "17081708";

const char* SERVER_URL =
  "https://smart-water-monitoring-system-over-web.onrender.com/api/sensors/data";

#define TDS_PIN 34
#define PH_PIN 35
#define TEMP_PIN 4

// ---------------- TEMPERATURE SENSOR ----------------

OneWire oneWire(TEMP_PIN);
DallasTemperature temperatureSensor(&oneWire);

// ---------------- SETTINGS ----------------

const int ADC_MAX = 4095;
const float ADC_VOLTAGE = 3.3;

unsigned long lastSendTime = 0;
const unsigned long SEND_INTERVAL = 5000;

// ---------------- WIFI CONNECTION ----------------

void connectWiFi() {

  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
}

// ---------------- TDS READING ----------------

float readTDS(float temperature) {

  int rawValue = 0;

  for (int i = 0; i < 10; i++) {
    rawValue += analogRead(TDS_PIN);
    delay(10);
  }

  float averageRaw = rawValue / 10.0;

  float voltage =
    averageRaw * ADC_VOLTAGE / ADC_MAX;

  float compensationCoefficient =
    1.0 + 0.02 * (temperature - 25.0);

  float compensationVoltage =
    voltage / compensationCoefficient;

  float tdsValue =
    (133.42 * compensationVoltage *
     compensationVoltage * compensationVoltage
     - 255.86 * compensationVoltage *
     compensationVoltage
     + 857.39 * compensationVoltage) * 0.5;

  if (tdsValue < 0) {
    tdsValue = 0;
  }

  return tdsValue;
}

// ---------------- PH READING ----------------

float readPH() {

  int rawValue = 0;

  for (int i = 0; i < 10; i++) {
    rawValue += analogRead(PH_PIN);
    delay(10);
  }

  float averageRaw = rawValue / 10.0;

  float voltage =
    averageRaw * ADC_VOLTAGE / ADC_MAX;

  float phValue = 7.0 + ((2.5 - voltage) / 0.18);

  if (voltage <= 0 || voltage > 3.3) {
    return 0;
  }

  if (phValue < 0 || phValue > 14) {
    return 0;
  }

  return phValue;
}

// ---------------- TEMPERATURE READING ----------------

float readTemperature() {

  temperatureSensor.requestTemperatures();

  float temperature =
    temperatureSensor.getTempCByIndex(0);

  if (temperature == DEVICE_DISCONNECTED_C) {
    Serial.println("Temperature sensor error!");
    return -127.0;
  }

  return temperature;
}

// ---------------- SEND DATA TO BACKEND ----------------

void sendData(float ph, float tds, float temp) {

  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure client;

    // HTTPS certificate verification disabled for testing
    client.setInsecure();

    HTTPClient http;

    if (http.begin(client, SERVER_URL)) {

      http.addHeader("Content-Type", "text/plain");

      String payload =
        String(ph, 2) + "," +
        String(tds, 2) + "," +
        String(temp, 2);

      Serial.println();
      Serial.println("Sending data to backend:");
      Serial.println(payload);

      int httpResponseCode = http.POST(payload);

      Serial.print("HTTP Response Code: ");
      Serial.println(httpResponseCode);

      if (httpResponseCode > 0) {

        String response = http.getString();

        Serial.print("Backend Response: ");
        Serial.println(response);

      } else {

        Serial.print("HTTPS Error: ");
        Serial.println(http.errorToString(httpResponseCode));
      }

      http.end();

    } else {

      Serial.println("Unable to connect to HTTPS server!");
    }

  } else {

    Serial.println("WiFi disconnected!");
    connectWiFi();
  }
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  analogSetPinAttenuation(TDS_PIN, ADC_11db);
  analogSetPinAttenuation(PH_PIN, ADC_11db);

  temperatureSensor.begin();

  connectWiFi();

  Serial.println();
  Serial.println("Smart Water Monitoring System Started!");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  if (millis() - lastSendTime >= SEND_INTERVAL) {

    lastSendTime = millis();

    float temperature = readTemperature();

    float tds = 0;

    if (temperature != -127.0) {
      tds = readTDS(temperature);
    }

    float ph = readPH();

    Serial.println();
    Serial.println("------ SENSOR READINGS ------");

    Serial.print("pH: ");
    Serial.println(ph);

    Serial.print("TDS: ");
    Serial.print(tds);
    Serial.println(" ppm");

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" C");

    Serial.println("-----------------------------");

    if (temperature != -127.0) {
      sendData(ph, tds, temperature);
    } else {
      Serial.println("Invalid temperature. Data not sent.");
    }
  }
}
