// Connects ESP32 to Wi-Fi.
// Reads GPS speed + location.
// Reads Accelerometer speed.
// Sends speed & accident alerts to Firebase



#include <Wire.h>
#include <FirebaseESP32.h>
#include <TinyGPS++.h>
#include <WiFi.h>

#define FIREBASE_HOST "your-project-id.firebaseio.com"
#define FIREBASE_AUTH "your-firebase-secret-key"
#define WIFI_SSID "your-WiFi-SSID"
#define WIFI_PASSWORD "your-WiFi-Password"

FirebaseData firebaseData;
TinyGPSPlus gps;

const int xPin = 32, yPin = 33, zPin = 34; // ADXL-335 Accelerometer
const int buttonPin = 18; // SOS Button
float prevLat = 0.0, prevLon = 0.0, prevTime = 0;
float threshold = 1.5; // Acceleration threshold for crashes

void setup() {
    Serial.begin(115200);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
    Serial.println("Connected to WiFi");

    Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
    Firebase.reconnectWiFi(true);
}

void loop() {
    int ax = analogRead(xPin);
    int ay = analogRead(yPin);
    int az = analogRead(zPin);
    int buttonState = digitalRead(buttonPin);
    
    // Calculate acceleration
    float acceleration = sqrt(ax * ax + ay * ay + az * az);
    int crash = (acceleration > threshold) ? 1 : 0; // Crash detection

    // GPS Data for Speed Calculation
    if (gps.location.isUpdated()) {
        float latitude = gps.location.lat();
        float longitude = gps.location.lng();
        float currentTime = millis() / 1000.0;

        float distance = getDistance(prevLat, prevLon, latitude, longitude);
        float timeDiff = currentTime - prevTime;
        float speed = (timeDiff > 0) ? (distance / timeDiff) * 3.6 : 0; // Speed in km/h

        prevLat = latitude;
        prevLon = longitude;
        prevTime = currentTime;

        // Upload to Firebase
        String jsonData = "{";
        jsonData += "\"ax\":" + String(ax) + ",";
        jsonData += "\"ay\":" + String(ay) + ",";
        jsonData += "\"az\":" + String(az) + ",";
        jsonData += "\"crash\":" + String(crash) + ",";
        jsonData += "\"SOS\":" + String(buttonState) + ",";
        jsonData += "\"speed\":" + String(speed) + ",";
        jsonData += "\"latitude\":" + String(latitude) + ",";
        jsonData += "\"longitude\":" + String(longitude);
        jsonData += "}";

        Firebase.pushJSON(firebaseData, "/helmet/data", jsonData);
    }

    delay(2000);
}

// Function to Calculate Distance Between Two GPS Coordinates
float getDistance(float lat1, float lon1, float lat2, float lon2) {
    float R = 6371e3; // Earth's radius in meters
    float phi1 = radians(lat1), phi2 = radians(lat2);
    float deltaPhi = radians(lat2 - lat1);
    float deltaLambda = radians(lon2 - lon1);

    float a = sin(deltaPhi / 2) * sin(deltaPhi / 2) +
              cos(phi1) * cos(phi2) * sin(deltaLambda / 2) * sin(deltaLambda / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c / 1000; // Convert meters to kilometers
}
