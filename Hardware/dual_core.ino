// === Arduino Cloud Integration ===
#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
const char DEVICE_LOGIN_NAME[] = "cf18c5ba-5e5d-4709-bd26-5a7bbb1f269b";
const char SSID[] = SECRET_SSID;
const char PASS[] = SECRET_OPTIONAL_PASS;
const char DEVICE_KEY[] = SECRET_DEVICE_KEY;

float latitude;
float longitude;
float temperatureCloud;
bool crashDetected;
bool helmetWorn;

void initProperties() {
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.addProperty(latitude, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(longitude, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(temperatureCloud, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(crashDetected, READ, 5 * SECONDS, NULL);
  ArduinoCloud.addProperty(helmetWorn, READ, 5 * SECONDS, NULL);
}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);
// === End of Arduino Cloud Integration ===


#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Wi-Fi and Firebase
#define WIFI_SSID "Deadpool"
#define WIFI_PASSWORD "pppppppp"
#define FIREBASE_HOST "https://iot-based-smart-helmet-p-2b564-default-rtdb.firebaseio.com"
#define FIREBASE_API_KEY "AIzaSyCfezbgGl-4K9SIao5JuRzQlVtSA0jgMRs"

// MPU6050 Pins for ESP32
#define MPU6050_SDA_PIN 21
#define MPU6050_SCL_PIN 22

// Sensor pins
#define IR_SENSOR_PIN 34
#define BUZZER_PIN 33
#define VIBRATION_SENSOR_1 16
#define VIBRATION_SENSOR_2 4
#define VCC_CONTROL_PIN 25

#define TEMPERATURE_THRESHOLD 40.0

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000); // IST

Adafruit_MPU6050 mpu;
bool mpuConnected = false;

struct SensorData {
  float ax, ay, az;
  float gx, gy, gz;
  float temperature;
  int vib1, vib2;
  bool crash;
  bool tempExceeded;
};

SensorData sensorData;
SemaphoreHandle_t dataMutex;

void connectMPU() {
  Serial.println("Trying to connect to MPU6050...");
  if (mpu.begin()) {
    Serial.println("MPU6050 connected!");
    mpuConnected = true;
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  } else {
    Serial.println("MPU6050 not found.");
    mpuConnected = false;
  }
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

void sendDataToFirebase(float ax, float ay, float az,
                        float gx, float gy, float gz,
                        float tempC, bool crash, int vib1, int vib2, bool tempExceeded) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String path = FIREBASE_HOST;
    path += "/helmet.json?auth=" + String(FIREBASE_API_KEY);
    String timestamp = getReadableTime();

    String json = "{";
    json += "\"accelX\":" + String(ax, 2) + ",";
    json += "\"accelY\":" + String(ay, 2) + ",";
    json += "\"accelZ\":" + String(az, 2) + ",";
    json += "\"gyroX\":" + String(gx, 2) + ",";
    json += "\"gyroY\":" + String(gy, 2) + ",";
    json += "\"gyroZ\":" + String(gz, 2) + ",";
    json += "\"temperature\":" + String(tempC, 1) + ",";
    json += "\"vibration1\":" + String(vib1) + ",";
    json += "\"vibration2\":" + String(vib2) + ",";
    json += "\"crashDetected\":" + String(crash ? "true" : "false") + ",";
    json += "\"tempExceeded\":" + String(tempExceeded ? "true" : "false") + ",";
    json += "\"timestamp\":\"" + timestamp + "\"";
    json += "}";

    http.begin(path);
    http.addHeader("Content-Type", "application/json");
    int code = http.POST(json);

    if (code > 0) {
      String response = http.getString();
      Serial.println("✅ Sent to Firebase: " + response);
    } else {
      Serial.println("❌ Firebase Error: " + String(code));
    }
    http.end();
  } else {
    Serial.println("❌ WiFi not connected.");
  }
}

void sendDataToFirebaseNow() {
  SensorData data;
  if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
    data = sensorData;
    xSemaphoreGive(dataMutex);

    sendDataToFirebase(data.ax, data.ay, data.az, data.gx, data.gy, data.gz,
                       data.temperature, data.crash, data.vib1, data.vib2, data.tempExceeded);
  }
}

void sensorTask(void *parameter) {
  while (true) {
    if (!mpuConnected) {
      connectMPU();
      delay(1000);
      continue;
    }

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    float ax = a.acceleration.x;
    float ay = a.acceleration.y;
    float az = a.acceleration.z;
    float gx = g.gyro.x;
    float gy = g.gyro.y;
    float gz = g.gyro.z;
    float tempC = temp.temperature;

    int helmetStatus = digitalRead(IR_SENSOR_PIN);
    int vib1 = digitalRead(VIBRATION_SENSOR_1);
    int vib2 = digitalRead(VIBRATION_SENSOR_2);

    bool crash = (helmetStatus == LOW) && (vib1 == HIGH || vib2 == HIGH || abs(gx) > 4 || abs(gy) > 4 || abs(gz) > 5);
    bool tempExceeded = (tempC > TEMPERATURE_THRESHOLD);

    Serial.println("--------- SMART HELMET LOG ---------");
    Serial.println("Helmet Worn: " + String(helmetWorn == LOW ? "Yes" : "No"));
    Serial.printf("Accel: X=%.2f, Y=%.2f, Z=%.2f\n", ax, ay, az);
    Serial.printf("Gyro:  X=%.2f, Y=%.2f, Z=%.2f\n", gx, gy, gz);
    Serial.printf("Temp: %.1f °C\n", tempC);
    Serial.printf("Vibration1: %d | Vibration2: %d\n", vib1, vib2);
    Serial.println("Crash Detected: " + String(crash ? "YES 🚨" : "No"));
    Serial.println("Temp Exceeded: " + String(tempExceeded ? "YES 🔥" : "No"));
    Serial.println("------------------------------------");
    
    // === Update Arduino Cloud variables ===
    temperatureCloud = tempC;
    crashDetected = crash;
    helmetWorn = (helmetStatus == LOW);
    latitude = 17.385044 + (random(-1000, 1000) / 100000.0);
    longitude = 78.486671 + (random(-1000, 1000) / 100000.0);
    // === End Cloud Update ===

    // 🔥 Temperature check even if helmet is not worn
    if (tempExceeded) {
      for (int i = 0; i < 10; i++) {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(100);
        digitalWrite(BUZZER_PIN, LOW);
        delay(100);
      }
    }

    if (tempExceeded) {
        sendDataToFirebaseNow();  // Send immediately
      }

    if (helmetWorn == LOW) {
      digitalWrite(VCC_CONTROL_PIN, HIGH);

      if (crash) {
        for (int i = 0; i < 10; i++) {
          digitalWrite(BUZZER_PIN, HIGH);
          delay(200);
          digitalWrite(BUZZER_PIN, LOW);
          delay(200);
        }
      }

      digitalWrite(BUZZER_PIN, HIGH);

      if (crash) {
        sendDataToFirebaseNow();  // Send immediately
      }

    } else {
      digitalWrite(VCC_CONTROL_PIN, LOW);
      digitalWrite(BUZZER_PIN, HIGH);
      Serial.println("Helmet not worn.");
    }
    
    if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
      sensorData = {ax, ay, az, gx, gy, gz, tempC, vib1, vib2, crash, tempExceeded};
      xSemaphoreGive(dataMutex);
    }

    delay(100);
  }
}

void firebaseTask(void *parameter) {
  while (true) {
    sendDataToFirebaseNow();
    delay(5000);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(MPU6050_SDA_PIN, MPU6050_SCL_PIN);

  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(VIBRATION_SENSOR_1, INPUT);
  pinMode(VIBRATION_SENSOR_2, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VCC_CONTROL_PIN, OUTPUT);
  digitalWrite(VCC_CONTROL_PIN, LOW);
  digitalWrite(BUZZER_PIN, HIGH);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("WiFi connected!");

  timeClient.begin();

  dataMutex = xSemaphoreCreateMutex();

  connectMPU();

  // === Initialize Arduino Cloud ===
  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
  // === End Arduino Cloud ===

  xTaskCreatePinnedToCore(sensorTask, "Sensor Task", 10000, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(firebaseTask, "Firebase Task", 10000, NULL, 1, NULL, 1);
}

void loop() {
  // === Arduino Cloud Loop ===
  ArduinoCloud.update();
   if (!mpu.begin()) {
    if (mpuConnected) {
      Serial.println("MPU6050 lost connection. Waiting to reconnect...");
      mpuConnected = false;
    }
    delay(1000);
    connectMPU();
    return;
  }
  // === End Arduino Cloud Loop ===
}
