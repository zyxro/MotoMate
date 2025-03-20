#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "Deapool";
const char* password = "pppppppp";
const char* serverUrl = "http://your-server-ip:5000/data"; // Replace with your backend URL

int accelPin = 34; // Accelerometer
int vibPin = 35;   // Vibration sensor
int irPin = 32;    // IR sensor

void setup() {
    Serial.begin(115200);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting...");
    }
    Serial.println("Connected to WiFi");
}

void sendData() {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(serverUrl);
        http.addHeader("Content-Type", "application/json");

        int accelValue = analogRead(accelPin);
        int vibValue = analogRead(vibPin);
        int irValue = digitalRead(irPin);

        StaticJsonDocument<200> jsonDoc;
        jsonDoc["accel"] = accelValue;
        jsonDoc["vibration"] = vibValue;
        jsonDoc["ir"] = irValue;

        String jsonStr;
        serializeJson(jsonDoc, jsonStr);

        int httpResponseCode = http.POST(jsonStr);
        Serial.println("Data Sent: " + jsonStr);

        http.end();
    }
}

void loop() {
    sendData();
    delay(5000); // Send data every 5 seconds
}