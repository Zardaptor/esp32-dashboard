#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <time.h>
#define WIFI_SSID     "*****"
#define WIFI_PASSWORD "*****"
#define FIREBASE_URL "https://esp-dht11-472d5-default-rtdb.firebaseio.com/sensor.json"
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

float temperature = 0.0;
float humidity = 0.0;
unsigned long lastRead = 0;

void sendToFirebase(float t, float h) {
  if (WiFi.status() != WL_CONNECTED) return;

  time_t now;
  time(&now);

  HTTPClient http;
  http.begin(FIREBASE_URL);
  http.addHeader("Content-Type", "application/json");

  String payload = "{";
  payload += "\"temperature\":" + String(t, 1) + ",";
  payload += "\"humidity\":" + String(h, 1) + ",";
  payload += "\"lastSeen\":" + String((unsigned long)now);
  payload += "}";

  http.PUT(payload);
  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  /* -------- NTP TIME -------- */
  Serial.println("Syncing time...");
  configTime(0, 0, "pool.ntp.org");

  time_t now;
  while (time(&now) < 100000) {  
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Time synchronized");

  dht.begin();
}

void loop() {
  if (millis() - lastRead >= 2000) {
    lastRead = millis();

    humidity = dht.readHumidity();
    temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("Failed to read from DHT sensor");
      return;
    }

    Serial.print("Temp: ");
    Serial.print(temperature);
    Serial.print(" °C  |  Hum: ");
    Serial.print(humidity);
    Serial.println(" %");

    sendToFirebase(temperature, humidity);
  }
}
