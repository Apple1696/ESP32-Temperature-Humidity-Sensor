/***************************************************
 * ESP32 + 2× DHT22 + REST API (Physical Hardware)
 * Sends each sensor's data with its own iotId
 ***************************************************/

#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

// 🛜 WiFi credentials
const char* ssid = "NCK";
const char* pass = "123456789";

// 🌡️ DHT Sensor Configuration
#define DHTPIN1 4
#define DHTPIN2 5
#define DHTTYPE DHT22

DHT dht1(DHTPIN1, DHTTYPE);
DHT dht2(DHTPIN2, DHTTYPE);

// 🌐 Backend API endpoint
const char* serverUrl = "http://13.229.102.172:9090/api/temperature";

// 🔖 Unique IoT IDs for each sensor
const char* iotId1 = "iot001";
const char* iotId2 = "iot002";

// ⏱️ Timer variables
unsigned long previousMillis = 0;
const long interval = 500; // 0.5 seconds

void setup() {
  Serial.begin(115200);
  delay(100);

  dht1.begin();
  dht2.begin();

  // Connect to WiFi
  Serial.println("\n🔌 Connecting to WiFi...");
  WiFi.begin(ssid, pass);

  int wifi_attempts = 0;
  while (WiFi.status() != WL_CONNECTED && wifi_attempts < 20) {
    delay(500);
    Serial.print(".");
    wifi_attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi Connected!");
    Serial.print("📶 IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ Failed to connect to WiFi!");
  }
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    sendSensorData();
  }
}

// 📤 Function: read from both sensors & send data
void sendSensorData() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️ WiFi disconnected! Reconnecting...");
    WiFi.reconnect();
    return;
  }

  // Read both sensors
  float temp1 = dht1.readTemperature();
  float hum1  = dht1.readHumidity();
  float temp2 = dht2.readTemperature();
  float hum2  = dht2.readHumidity();

  if (isnan(temp1) || isnan(hum1) || isnan(temp2) || isnan(hum2)) {
    Serial.println("⚠️ Failed to read from one or more DHT sensors!");
    return;
  }

  Serial.println("📡 Sending data to backend API...");
  Serial.printf("→ [%s] Temp: %.2f°C | Hum: %.2f%%\n", iotId1, temp1, hum1);
  Serial.printf("→ [%s] Temp: %.2f°C | Hum: %.2f%%\n", iotId2, temp2, hum2);

  sendToServer(iotId1, temp1, hum1);
  sendToServer(iotId2, temp2, hum2);
}

// 🌐 Function: POST sensor data to backend
void sendToServer(const char* iotId, float temperature, float humidity) {
  HTTPClient http;
  http.begin(serverUrl);
  http.addHeader("Content-Type", "application/json");

  String jsonData = String("{\"iotId\":\"") + iotId + 
                    "\",\"temperature\":" + String(temperature, 2) +
                    ",\"humidity\":" + String(humidity, 2) + "}";

  int httpResponseCode = http.POST(jsonData);

  if (httpResponseCode > 0) {
    Serial.printf("✅ [%s] POST success, response code: %d\n", iotId, httpResponseCode);
  } else {
    Serial.printf("❌ [%s] POST failed, error code: %d\n", iotId, httpResponseCode);
  }

  http.end();
}
