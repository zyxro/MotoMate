#include <WiFi.h>
#include <HTTPClient.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

#define WIFI_SSID "Deadpool"
#define WIFI_PASSWORD "pppppppp"
#define FIREBASE_HOST "https://iot-based-smart-helmet-project-default-rtdb.firebaseio.com"
#define FIREBASE_API_KEY "AIzaSyAvGLlyqGOK78aIvwQlStxVPGeqc6JEBvA"

// Time client setup
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000); // IST = UTC + 5.5 hrs = 19800s

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi!");

  timeClient.begin();
  timeClient.update();

  randomSeed(analogRead(0));
}

String getReadableTime() {
  timeClient.update();
  time_t rawTime = timeClient.getEpochTime();

  struct tm *timeinfo = localtime(&rawTime);
  char buffer[25];
  sprintf(buffer, "%04d-%02d-%02d %02d:%02d:%02d",
          timeinfo->tm_year + 1900,
          timeinfo->tm_mon + 1,
          timeinfo->tm_mday,
          timeinfo->tm_hour,
          timeinfo->tm_min,
          timeinfo->tm_sec);
  return String(buffer);
}

void sendDataToFirebase() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String path = FIREBASE_HOST;
    path += "/helmet.json?auth=" + String(FIREBASE_API_KEY);

    float speed = random(10, 120);
    float latitude = 17.385044 + (random(-1000, 1000) / 100000.0);
    float longitude = 78.486671 + (random(-1000, 1000) / 100000.0);
    bool collisionStatus = random(0, 2);
    String timestamp = getReadableTime();

    String json = "{";
    json += "\"speed\":" + String(speed, 2) + ",";
    json += "\"latitude\":" + String(latitude, 5) + ",";
    json += "\"longitude\":" + String(longitude, 5) + ",";
    json += "\"collisionStatus\":" + String(collisionStatus ? "true" : "false") + ",";
    json += "\"timestamp\":\"" + timestamp + "\"";
    json += "}";

    http.begin(path);
    http.addHeader("Content-Type", "application/json");

    int httpResponseCode = http.POST(json);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("Data sent: " + response);
    } else {
      Serial.println("HTTP error: " + String(httpResponseCode));
    }

    http.end();
  } else {
    Serial.println("WiFi disconnected");
  }
}

void loop() {
  sendDataToFirebase();
  delay(5000); // every 5 seconds
}