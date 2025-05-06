/**
 * Smart Helmet System with GPS Integration
 * 
 * This system combines MPU6050 accelerometer/gyroscope, GPS module,
 * temperature sensor, and vibration sensors to create a safety monitoring
 * helmet that detects crashes, monitors temperature, and tracks location.
 * 
 * Data is sent to both Arduino IoT Cloud and Firebase for monitoring.
 */

// === Library Imports ===
#include <ArduinoIoTCloud.h>           // Arduino Cloud connectivity
#include <Arduino_ConnectionHandler.h>  // Manages cloud connection
#include <TinyGPS++.h>                  // GPS parsing library
#include <HardwareSerial.h>             // For GPS serial communication
#include <Wire.h>                       // I2C communication
#include <WiFi.h>                       // WiFi connectivity
#include <HTTPClient.h>                 // For Firebase HTTP requests
#include <NTPClient.h>                  // Network Time Protocol client
#include <WiFiUdp.h>                    // UDP for NTP
#include <Adafruit_MPU6050.h>           // MPU6050 sensor library
#include <Adafruit_Sensor.h>            // Adafruit unified sensor library
#include <ThingSpeak.h>
// === Arduino Cloud Credentials ===
const char DEVICE_LOGIN_NAME[] = "cf18c5ba-5e5d-4709-bd26-5a7bbb1f269b";
const char SSID[] = SECRET_SSID;
const char PASS[] = SECRET_OPTIONAL_PASS;
const char DEVICE_KEY[] = SECRET_DEVICE_KEY;
// ThingSpeak Code
WiFiClient client;
unsigned long myChannelNumber = 2925712;
const char * myWriteAPIKey = "Y752AJ8VOZCPQ3ZG";
// === GPS Configuration ===
TinyGPSPlus gps;                // GPS parser instance
HardwareSerial gpsSerial(1);    // Use UART1 for GPS communication
#define GPS_RX_PIN 16           // GPS module TX connects to this ESP32 RX pin
#define GPS_TX_PIN 17           // GPS module RX connects to this ESP32 TX pin
// IMPORTANT: GPS VCC connects to ESP32 3V3, GPS GND connects to ESP32 GND
unsigned long lastGpsDisplayTime = 0;  // For limiting "Waiting for GPS" messages

// === Wi-Fi and Firebase Configuration ===
#define WIFI_SSID "iQOO Neo6"
#define WIFI_PASSWORD "Manan123"
#define FIREBASE_HOST "https://iot-based-smart-helmet-p-2b564-default-rtdb.firebaseio.com"
#define FIREBASE_API_KEY "AIzaSyCfezbgGl-4K9SIao5JuRzQlVtSA0jgMRs"

// === MPU6050 Pins for ESP32 ===
#define MPU6050_SDA_PIN 21
#define MPU6050_SCL_PIN 22

// === Sensor Pins ===
#define IR_SENSOR_PIN 34        // IR sensor for helmet detection
#define BUZZER_PIN 33           // Buzzer for alerts
#define VIBRATION_SENSOR_1 12   // First vibration sensor (changed from 16 to 12)
#define VIBRATION_SENSOR_2 4    // Second vibration sensor
#define VCC_CONTROL_PIN 25      // Power control pin

// === Thresholds and Constants ===
#define TEMPERATURE_THRESHOLD 40.0  // Temperature threshold in Celsius
#define SPEED_THRESHOLD 30.0

// === Cloud Variables ===
float latitude;        // Current GPS latitude
float longitude;       // Current GPS longitude
float speed_kmph;      // Current speed from GPS
bool crashDetected = false;    // Crash detection status
bool helmetWorn;       // Helmet wearing status

// === Time Services ===
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000); // IST timezone offset (5.5 hours)

// === Sensor Instances ===
Adafruit_MPU6050 mpu;
bool mpuConnected = false;
bool gpsHasLock = false;  // Flag to track whether GPS has acquired satellite lock

/**
 * Structure to hold all sensor data for thread-safe sharing
 * between different tasks
 */
struct SensorData {
  // MPU6050 data
  float ax, ay, az;    // Acceleration values (X, Y, Z)
  float gx, gy, gz;    // Gyroscope values (X, Y, Z)
  float temperature;   // Temperature in Celsius
  
  // Vibration sensor data
  int vib1, vib2;      // Vibration sensor states
  
  // Status flags
  bool crash;          // Crash detected flag
  bool tempExceeded;   // Temperature exceeded threshold flag
  
  // GPS data
  float lat;           // Latitude
  float lng;           // Longitude
  float speed;         // Speed in km/h
  float distance;      // Distance from previous point in meters
  int satellites;      // Number of satellites
  int day, month, year; // Date
  int hour, minute, second; // Time (UTC)
  int hourIST, minuteIST, secondIST; // Time (IST)
  bool hasLock;        // Whether GPS has acquired satellite lock
};

// Shared data structure and mutex for thread safety
SensorData sensorData;
SemaphoreHandle_t dataMutex;

/**
 * Initialize Arduino Cloud properties
 */
void initProperties() {
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  
  // Define cloud properties with their update policies
  ArduinoCloud.addProperty(latitude, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(longitude, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(speed_kmph, READ, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(crashDetected, READ, 5 * SECONDS, NULL);
  ArduinoCloud.addProperty(helmetWorn, READ, 5 * SECONDS, NULL);
}

// WiFi connection handler for Arduino Cloud
WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);

/**
 * Attempt to connect to the MPU6050 sensor
 */
void connectMPU() {
  Serial.println("Trying to connect to MPU6050...");

  if (mpu.begin()) {
    Serial.println("MPU6050 reconnected successfully!");
    mpuConnected = true;

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    delay(100);
  } else {
    Serial.println("MPU6050 not found. Retrying...");
    mpuConnected = false;
  }
}

/**
 * Get formatted date and time string from NTP
 * @return Formatted date/time string
 */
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

/**
 * Process incoming GPS data from serial port
 */
void processGPS() {
  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    gps.encode(c);
  }
}

/**
 * Calculate distance between two GPS points using Haversine formula
 * @param lat1 Previous latitude
 * @param lon1 Previous longitude
 * @param lat2 Current latitude
 * @param lon2 Current longitude
 * @return Distance in meters
 */
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
  const double R = 6371000; // Earth's radius in meters
  double lat1Rad = radians(lat1);
  double lat2Rad = radians(lat2);
  double deltaLatRad = radians(lat2 - lat1);
  double deltaLonRad = radians(lon2 - lon1);

  double a = sin(deltaLatRad / 2) * sin(deltaLatRad / 2) +
             cos(lat1Rad) * cos(lat2Rad) *
             sin(deltaLonRad / 2) * sin(deltaLonRad / 2);
  double c = 2 * atan2(sqrt(a), sqrt(1 - a));
  return R * c; // Distance in meters
}

/**
 * Send sensor data to Firebase
 * 
 * @param ax Acceleration X
 * @param ay Acceleration Y
 * @param az Acceleration Z
 * @param gx Gyroscope X
 * @param gy Gyroscope Y
 * @param gz Gyroscope Z
 * @param tempC Temperature in Celsius
 * @param crash Crash detection status
 * @param vib1 Vibration sensor 1 status
 * @param vib2 Vibration sensor 2 status
 * @param tempExceeded Temperature exceeded threshold flag
 * @param lat Latitude
 * @param lng Longitude
 * @param speed Speed in km/h
 * @param distance Distance from previous point in meters
 */
void sendDataToFirebase(float ax, float ay, float az,
                        float gx, float gy, float gz,
                        float tempC, bool crash, int vib1, int vib2, bool tempExceeded, 
                        float lat, float lng, float speed, float distance) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String path = FIREBASE_HOST;
    path += "/helmet.json?auth=" + String(FIREBASE_API_KEY);
    String timestamp = getReadableTime();

    // Build JSON payload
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
    json += "\"crashDetected\":" + String(crashDetected ? "true" : "false") + ",";
    json += "\"tempExceeded\":" + String(tempExceeded ? "true" : "false") + ",";
    json += "\"latitude\":" + String(lat, 6) + ",";
    json += "\"longitude\":" + String(lng, 6) + ",";
    json += "\"speed\":" + String(speed, 2) + ",";
    json += "\"distance\":" + String(distance, 2) + ",";
    json += "\"timestamp\":\"" + timestamp + "\"";
    json += "}";

    // Send HTTP POST request
    http.begin(path);
    http.addHeader("Content-Type", "application/json");
    int code = http.POST(json);

    // Check response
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

/**
 * Send sensor data to ThingSpeak
 * 
 * @param ax Acceleration X
 * @param ay Acceleration Y
 * @param az Acceleration Z
 * @param gx Gyroscope X
 * @param gy Gyroscope Y
 * @param gz Gyroscope Z
 * @param tempC Temperature in Celsius
 * @param crash Crash detection status
 * @param vib1 Vibration sensor 1 status
 * @param vib2 Vibration sensor 2 status (replaced with distance)
 * @param tempExceeded Temperature exceeded threshold flag
 * @param lat Latitude
 * @param lng Longitude
 * @param speed Speed in km/h
 * @param distance Distance from previous point in meters
 */
void sendDataToThingSpeak(float ax, float ay, float az,
                          float gx, float gy, float gz,
                          float tempC, bool crash, int vib1, int vib2, bool tempExceeded, 
                          float lat, float lng, float speed, float distance) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = "http://api.thingspeak.com/update?api_key=Y752AJ8VOZCPQ3ZG";

    // Since ThingSpeak allows only 8 fields, we replace vib2 with distance
    url += "&field1=" + String(ax, 2);        // Accelerometer X
    url += "&field2=" + String(ay, 2);        // Accelerometer Y
    url += "&field3=" + String(az, 2);        // Accelerometer Z
    url += "&field4=" + String(tempC, 1);     // Temperature
    url += "&field5=" + String(vib1);         // Vibration Sensor 1
    url += "&field6=" + String(distance, 2);  // Distance (replaces vib2)
    url += "&field7=" + String(crash ? 1 : 0); // Crash detected (1/0)
    url += "&field8=" + String(speed, 2);     // Speed

    http.begin(url);
    int code = http.GET();

    if (code > 0) {
      String response = http.getString();
      Serial.println("✅ Sent to ThingSpeak: " + response);
    } else {
      Serial.println("❌ ThingSpeak Error: " + String(code));
    }

    http.end();
  }
}

/**
 * Get current sensor data and send it to Firebase and ThingSpeak
 */
void sendDataToFirebaseNow() {
  SensorData data;
  if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
    data = sensorData;
    xSemaphoreGive(dataMutex);

    sendDataToFirebase(data.ax, data.ay, data.az, data.gx, data.gy, data.gz,
                       data.temperature, data.crash, data.vib1, data.vib2, data.tempExceeded,
                       data.lat, data.lng, data.speed, data.distance);
    sendDataToThingSpeak(data.ax, data.ay, data.az, data.gx, data.gy, data.gz,
                         data.temperature, data.crash, data.vib1, data.vib2, data.tempExceeded,
                         data.lat, data.lng, data.speed, data.distance);
  }
}

/**
 * GPS processing task - runs as a separate thread
 * Continuously reads and processes GPS data
 * 
 * @param parameter Task parameters (unused)
 */
void gpsTask(void *parameter) {
  // Initialize GPS lock status
  bool hasLock = false;
  unsigned long lastGpsStatusTime = 0;
  // Variables for previous coordinates
  static double prevLat = 0.0;
  static double prevLng = 0.0;
  static bool firstFix = true; // Flag for first valid GPS fix
  
  while (true) {
    // Process incoming GPS data
    processGPS();
    
    // Check if new GPS location data is available
    if (gps.location.isUpdated() && gps.location.isValid()) {
      float lat = gps.location.lat();
      float lng = gps.location.lng();
      float speed = gps.speed.kmph();
      int satellites = gps.satellites.value();
      
      // Calculate distance
      float distance = 0.0;
      if (!firstFix) {
        distance = calculateDistance(prevLat, prevLng, lat, lng);
      } else {
        firstFix = false; // First valid fix obtained
      }
      
      // Update previous coordinates
      prevLat = lat;
      prevLng = lng;
      
      // Extract date and time
      int day = gps.date.day();
      int month = gps.date.month();
      int year = gps.date.year();
      int hour = gps.time.hour();
      int minute = gps.time.minute();
      int second = gps.time.second();
      
      // Convert to IST (UTC + 5:30)
      int hourIST = hour;
      int minuteIST = minute;
      int secondIST = second;
      
      minuteIST += 30;
      hourIST += 5 + (minuteIST / 60);
      minuteIST = minuteIST % 60;
      hourIST = hourIST % 24;
      
      // Update shared data structure with mutex protection
      if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
        sensorData.lat = lat;
        sensorData.lng = lng;
        sensorData.speed = speed;
        sensorData.distance = distance;
        sensorData.satellites = satellites;
        sensorData.day = day;
        sensorData.month = month;
        sensorData.year = year;
        sensorData.hour = hour;
        sensorData.minute = minute;
        sensorData.second = second;
        sensorData.hourIST = hourIST;
        sensorData.minuteIST = minuteIST;
        sensorData.secondIST = secondIST;
        sensorData.hasLock = true;
        xSemaphoreGive(dataMutex);
      }
      
      // Update global GPS lock status
      gpsHasLock = true;
      
      // Log GPS data to serial monitor
      Serial.println("\n--- GPS DATA ---");
      Serial.print("Latitude: ");
      Serial.println(lat, 6);
      Serial.print("Longitude: ");
      Serial.println(lng, 6);
      Serial.print("Speed (km/h): ");
      Serial.println(speed);
      Serial.print("Distance (m): ");
      Serial.println(distance, 2);
      Serial.print("Satellites: ");
      Serial.println(satellites);
      
      // Print Date and Time information
      Serial.print("Date (UTC): ");
      Serial.print(day);
      Serial.print("/");
      Serial.print(month);
      Serial.print("/");
      Serial.println(year);
      
      Serial.print("Time (UTC): ");
      Serial.print(hour);
      Serial.print(":");
      Serial.print(minute);
      Serial.print(":");
      Serial.println(second);
      
      Serial.print("Time (IST): ");
      Serial.print(hourIST);
      Serial.print(":");
      Serial.print(minuteIST);
      Serial.print(":");
      Serial.println(secondIST);
      Serial.println("---------------");
      
      // Reset the timer for "Waiting for GPS" messages
      lastGpsStatusTime = millis();
    } else {
      // Check if we should display "Waiting for GPS" message (once per second)
      unsigned long currentMillis = millis();
      if (currentMillis - lastGpsStatusTime > 2000) {
        Serial.println("Waiting for GPS signal...");
        
        // Update shared data structure to indicate no GPS lock
        if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
          sensorData.hasLock = false;
          sensorData.distance = 0.0; // Reset distance when no lock
          xSemaphoreGive(dataMutex);
        }
        
        // Update global GPS lock status
        gpsHasLock = false;
        
        // Reset the timer
        lastGpsStatusTime = currentMillis;
      }
    }
    
    delay(100);  // Check GPS data frequently
  }
}

/**
 * Sensor processing task - runs as a separate thread
 * Reads MPU6050 and other sensors, processes data
 * 
 * @param parameter Task parameters (unused)
 */
void sensorTask(void *parameter) {
  while (true) {
    // Check if MPU is connected, if not try to reconnect
    if (!mpu.begin()) {
      if (mpuConnected) {
        Serial.println("MPU6050 lost connection. Waiting to reconnect...");
        mpuConnected = false;
      }
      delay(1000);
      connectMPU();
      return;
    }

    // Read accelerometer, gyroscope and temperature from MPU6050
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    // Extract sensor values
    float ax = a.acceleration.x;
    float ay = a.acceleration.y;
    float az = a.acceleration.z;
    float gx = g.gyro.x;
    float gy = g.gyro.y;
    float gz = g.gyro.z;
    float tempC = temp.temperature;
    // Read other sensors
    int helmetStatus = digitalRead(IR_SENSOR_PIN);
    int vib1 = analogRead(VIBRATION_SENSOR_1);
    int vib2 = analogRead(VIBRATION_SENSOR_2);

    // Detect crash condition based on sensor readings
    bool crash = (helmetStatus == LOW) && (abs(gx) > 4 || abs(gy) > 4 || abs(gz) > 5);
    bool tempExceeded = (tempC > TEMPERATURE_THRESHOLD);

    // Get current GPS values from shared data structure
    float currentLat = 0.0;
    float currentLng = 0.0;
    float currentSpeed = 0.0;
    float currentDistance = 0.0;
    int currentSatellites = 0;
    int currentHourIST = 0, currentMinuteIST = 0, currentSecondIST = 0;
    bool gpsLock = false;
    
    if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
      currentLat = sensorData.lat;
      currentLng = sensorData.lng;
      currentSpeed = sensorData.speed;
      currentDistance = sensorData.distance;
      currentSatellites = sensorData.satellites;
      currentHourIST = sensorData.hourIST;
      currentMinuteIST = sensorData.minuteIST;
      currentSecondIST = sensorData.secondIST;
      gpsLock = sensorData.hasLock;
      xSemaphoreGive(dataMutex);
    }

    // Update sensor data in shared structure with mutex protection
    if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
        // Update sensor data but preserve GPS values
        sensorData.ax = ax;
        sensorData.ay = ay;
        sensorData.az = az;
        sensorData.gx = gx;
        sensorData.gy = gy;
        sensorData.gz = gz;
        sensorData.temperature = tempC;
        sensorData.vib1 = vib1;
        sensorData.vib2 = vib2;
        sensorData.crash = crash;
        sensorData.tempExceeded = tempExceeded;
        xSemaphoreGive(dataMutex);
      }

      if((helmetStatus == LOW) && (abs(gx) > 4 || abs(gy) > 4 || abs(gz) > 5)){
        if(vib1 == 1 || vib2 == 1){
          crash = true;
        }
      }

    // Log sensor data to serial monitor
    Serial.println("--------- SMART HELMET LOG ---------");
    Serial.println("Helmet Worn: " + String(helmetStatus == LOW ? "Yes" : "No"));
    Serial.printf("Accel: X=%.2f, Y=%.2f, Z=%.2f\n", ax, ay, az);
    Serial.printf("Gyro:  X=%.2f, Y=%.2f, Z=%.2f\n", gx, gy, gz);
    Serial.printf("Temp: %.1f °C\n", tempC);
    Serial.printf("Vibration1: %d | Vibration2: %d\n", vib1, vib2);
    Serial.println("Crash Detected: " + String(crash ? "YES 🚨" : "No"));
    Serial.println("Temp Exceeded: " + String(tempExceeded ? "YES 🔥" : "No"));
    
    // Print GPS data only if we have a lock
    if (gpsLock) {
      Serial.printf("GPS: Lat=%.6f, Lng=%.6f, Speed=%.2f km/h, Distance=%.2f m\n", 
                    currentLat, currentLng, currentSpeed, currentDistance);
      Serial.printf("Satellites: %d\n", currentSatellites);
      Serial.printf("Current Time (IST): %02d:%02d:%02d\n", currentHourIST, currentMinuteIST, currentSecondIST);
    } else {
      Serial.println("GPS: No satellite lock");
    }
    Serial.println("------------------------------------");
    
    // === Update Arduino Cloud variables ===
    crashDetected = crash;
    helmetWorn = (helmetStatus == LOW);
    
    // Update with real GPS data if available
    if (gpsLock) {
      latitude = currentLat;
      longitude = currentLng;
      speed_kmph = currentSpeed;
    } else {
      // Keep previous values if no GPS lock
      Serial.println("GPS lock not acquired yet");
    }
    // === End Cloud Update ===

    // Handle temperature alert even if helmet is not worn
    if (tempExceeded) {
      // Sound temperature alert pattern
      for (int i = 0; i < 10; i++) {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(100);
        digitalWrite(BUZZER_PIN, LOW);
        delay(100);
      }
      digitalWrite(BUZZER_PIN, HIGH);
      // Send data immediately on temperature alert
      sendDataToFirebaseNow();
    }

    // Only check speed if we have GPS lock
    if (gpsLock) {
      if (helmetWorn == HIGH && currentSpeed > 10) {
        Serial.println("Helmet not worn and vehicle moving!!");
        for (int i = 0; i < 20; i++) {
          digitalWrite(BUZZER_PIN, HIGH);
          delay(50);
          digitalWrite(BUZZER_PIN, LOW);
          delay(50);
        }
        sendDataToFirebaseNow();
      }

      if (currentSpeed > SPEED_THRESHOLD) {
        Serial.println("Speed threshold exceeded. Reduce the speed of the vehicle!!");
        for (int i = 0; i < 30; i++) {
          digitalWrite(BUZZER_PIN, HIGH);
          delay(20);
          digitalWrite(BUZZER_PIN, LOW);
          delay(20);
        }
        sendDataToFirebaseNow();
      }
    }

    // Handle helmets worn state
    if (helmetStatus == LOW) {
      digitalWrite(VCC_CONTROL_PIN, HIGH);  // Power on related components

      // Handle crash detection
      if (crash) {
        // Sound crash alert pattern
        for (int i = 0; i < 10; i++) {
          digitalWrite(BUZZER_PIN, HIGH);
          delay(200);
          digitalWrite(BUZZER_PIN, LOW);
          delay(200);
        }
        digitalWrite(BUZZER_PIN, HIGH);  // Reset buzzer state
        sendDataToFirebaseNow();
        crashDetected = false;
      }
    } else {
      // Helmet not worn
      digitalWrite(VCC_CONTROL_PIN, LOW);  // Power off related components
      digitalWrite(BUZZER_PIN, HIGH);      // Reset buzzer state
      Serial.println("Helmet not worn.");
    }
    
    delay(100);  // Sampling rate for sensor readings
  }
}

/**
 * Firebase data sending task - runs as a separate thread
 * Periodically sends data to Firebase
 * 
 * @param parameter Task parameters (unused)
 */
void firebaseTask(void *parameter) {
  while (true) {
    sendDataToFirebaseNow();
    delay(5000);  // Send data every 5 seconds
  }
}

/**
 * Main setup function - runs once at startup
 */
void setup() {
  Serial.begin(115200);
  
  // Initialize GPS on UART1 with defined pins
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  Serial.println("GPS Module is starting...");
  
  // Initialize I2C for MPU6050
  Wire.begin(MPU6050_SDA_PIN, MPU6050_SCL_PIN);

  // Configure pin modes
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(VIBRATION_SENSOR_1, INPUT);
  pinMode(VIBRATION_SENSOR_2, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VCC_CONTROL_PIN, OUTPUT);
  
  // Set initial pin states
  digitalWrite(VCC_CONTROL_PIN, LOW);
  digitalWrite(BUZZER_PIN, HIGH);

  // Connect to WiFi
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("WiFi connected!");

  // Initialize NTP client for time synchronization
  timeClient.begin();

  // Create mutex for thread-safe data sharing
  dataMutex = xSemaphoreCreateMutex();

  // Connect to MPU6050 sensor
  connectMPU();

  // === Initialize Arduino Cloud ===
  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
  // === End Arduino Cloud ===

  // Initialize sensor data structure
  if (xSemaphoreTake(dataMutex, portMAX_DELAY)) {
    sensorData = {0};  // Zero initialize all fields
    sensorData.hasLock = false;  // Initially, no GPS lock
    xSemaphoreGive(dataMutex);
  }

  // Global GPS lock status
  gpsHasLock = false;
  ThingSpeak.begin(client);
  // Create FreeRTOS tasks
  xTaskCreatePinnedToCore(gpsTask, "GPS Task", 10000, NULL, 1, NULL, 1);         // GPS task on Core 1
  xTaskCreatePinnedToCore(sensorTask, "Sensor Task", 10000, NULL, 1, NULL, 1);   // Sensor task on Core 1
  xTaskCreatePinnedToCore(firebaseTask, "Firebase Task", 10000, NULL, 1, NULL, 0); // Firebase task on Core 0
}

/**
 * Main loop function - runs repeatedly
 */
void loop() {
  // === Arduino Cloud Loop ===
  ArduinoCloud.update();
  // === End Arduino Cloud Loop ===
}
