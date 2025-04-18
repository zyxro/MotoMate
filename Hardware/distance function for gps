#include <SoftwareSerial.h>
#include <TinyGPS++.h>

TinyGPSPlus gps;
SoftwareSerial gpsSerial(4, 3); // RX, TX

void trackDistanceAndTime() {
  static unsigned long lastUpdateTime = 0;
  static double lastLat = 0.0, lastLon = 0.0;
  static double totalDistance = 0.0;
  static unsigned long startTime = millis();

  static const int maxPoints = 100;
  static double timeArray[maxPoints];
  static double distanceArray[maxPoints];
  static int pointIndex = 0;

  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());

    if (gps.location.isUpdated()) {
      unsigned long currentTime = millis();

      if (currentTime - lastUpdateTime >= 5000 && gps.speed.isValid()) {
        double currentLat = gps.location.lat();
        double currentLon = gps.location.lng();
        double distance = 0.0;

        if (lastLat != 0.0 && lastLon != 0.0) {
          // Haversine formula
          const double R = 6371000; // Earth radius in meters
          double dLat = radians(currentLat - lastLat);
          double dLon = radians(currentLon - lastLon);
          double a = sin(dLat / 2) * sin(dLat / 2) +
                     cos(radians(lastLat)) * cos(radians(currentLat)) *
                     sin(dLon / 2) * sin(dLon / 2);
          double c = 2 * atan2(sqrt(a), sqrt(1 - a));
          distance = R * c;

          totalDistance += distance;
        }

        lastLat = currentLat;
        lastLon = currentLon;

        double elapsedTime = (currentTime - startTime) / 1000.0;

        if (pointIndex < maxPoints) {
          timeArray[pointIndex] = elapsedTime;
          distanceArray[pointIndex] = totalDistance;
          pointIndex++;
        }

        Serial.print("Time: ");
        Serial.print(elapsedTime, 2);
        Serial.print(" s | Distance: ");
        Serial.print(totalDistance, 2);
        Serial.println(" m");

        lastUpdateTime = currentTime;
      }
    }
  }
}

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);
  Serial.println("Smart Helmet Distance Tracker Started...");
}

void loop() {
  trackDistanceAndTime(); // Everything runs from here
}
