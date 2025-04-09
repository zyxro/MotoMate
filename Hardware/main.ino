#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// I2C Pins for ESP32
#define MPU6050_SDA_PIN 21
#define MPU6050_SCL_PIN 22

// Sensor and actuator pins
#define IR_SENSOR_PIN 34
#define BUZZER_PIN 33
#define VIBRATION_SENSOR_1 16
#define VIBRATION_SENSOR_2 4
#define VCC_CONTROL_PIN 25

const float accelX_offset = 0;
const float accelY_offset = 0;
const float accelZ_offset = 0;

const float gyroX_offset = 0;
const float gyroY_offset = 0;
const float gyroZ_offset = 0;

Adafruit_MPU6050 mpu;
bool mpuConnected = false;

void setup() {
  Serial.begin(115200);
  Wire.begin(MPU6050_SDA_PIN, MPU6050_SCL_PIN);

  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATION_SENSOR_1, INPUT);
  pinMode(VIBRATION_SENSOR_2, INPUT);
  pinMode(VCC_CONTROL_PIN, OUTPUT);
  digitalWrite(VCC_CONTROL_PIN, LOW);

  connectMPU();
}


void loop() {
  // Reconnect MPU6050 if not connected

  digitalWrite(BUZZER_PIN, HIGH);

  if (!mpu.begin()) {
    if (mpuConnected) {
      Serial.println("MPU6050 lost connection. Waiting to reconnect...");
      mpuConnected = false;
    }
    delay(1000);
    connectMPU();
    return;
  }

  float gx = 0, gy = 0, gz = 0;
  if (mpuConnected) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    // Apply offset compensation
    float ax = a.acceleration.x + accelX_offset;
    float ay = a.acceleration.y + accelY_offset;
    float az = a.acceleration.z + accelZ_offset;

    gx = g.gyro.x + gyroX_offset;
    gy = g.gyro.y + gyroY_offset;
    gz = g.gyro.z + gyroZ_offset;

    Serial.print("Accel X: "); Serial.print(ax); Serial.print(" m/s^2, ");
    Serial.print("Y: "); Serial.print(ay); Serial.print(" m/s^2, ");
    Serial.print("Z: "); Serial.print(az); Serial.println(" m/s^2");

    Serial.print("Gyro X: "); Serial.print(gx); Serial.print(" rad/s, ");
    Serial.print("Y: "); Serial.print(gy); Serial.print(" rad/s, ");
    Serial.print("Z: "); Serial.print(gz); Serial.println(" rad/s");

    Serial.print("Temp: "); Serial.print(temp.temperature); Serial.println(" °C");
  }

  // digitalWrite(VCC_CONTROL_PIN, LOW);

  int helmetWorn = digitalRead(IR_SENSOR_PIN);
  if (helmetWorn == LOW) {
    digitalWrite(VCC_CONTROL_PIN, HIGH);
    Serial.println("✅ Helmet worn. Checking vibrations and gyro...");

    int vib1 = digitalRead(VIBRATION_SENSOR_1);
    int vib2 = digitalRead(VIBRATION_SENSOR_2);

    Serial.print("Vibration1: "); Serial.print(vib1);
    Serial.print(" | Vibration2: "); Serial.println(vib2);

    bool vibrationTriggered = (vib1 == HIGH || vib2 == HIGH);
    bool gyroTriggered = (abs(gx) > 4 || abs(gy) > 4 || abs(gz) > 5);

    if (vibrationTriggered || gyroTriggered) {
      Serial.println("🚨 Fall or Gyro Threshold Exceeded! Activating buzzer...");
      for (int i = 0; i < 10; i++) {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(200);
        digitalWrite(BUZZER_PIN, LOW);
        delay(200);
      }
      Serial.println("🛑 Buzzer Stopped. Delay 2s...");
      delay(2000);
    }

  } else {
    digitalWrite(VCC_CONTROL_PIN, LOW);
    Serial.println("❌ Helmet not worn. Skipping checks.");
  }


  Serial.println("-----------------------------------");
  delay(100);
}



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
