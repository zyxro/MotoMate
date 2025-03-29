// Define sensor and buzzer pins
#define IR_SENSOR_PIN 34
#define BUZZER_PIN 33
#define VIBRATION_SENSOR_1 16
#define VIBRATION_SENSOR_2 4

void setup() {
  Serial.begin(115200);

  // Set pin modes
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATION_SENSOR_1, INPUT);
  pinMode(VIBRATION_SENSOR_2, INPUT);
}

void loop() {
  // Read the IR sensor value
  int helmetWorn = digitalRead(IR_SENSOR_PIN);  // LOW = Helmet is worn

  if (helmetWorn == LOW) {
    Serial.println("✅ Helmet is Worn. Checking for vibrations...");

    // Read vibration sensors only if helmet is worn
    int vibration1 = digitalRead(VIBRATION_SENSOR_1);
    int vibration2 = digitalRead(VIBRATION_SENSOR_2);

    Serial.print("Vibration1: "); Serial.print(vibration1);
    Serial.print(" | Vibration2: "); Serial.println(vibration2);

    // If both vibration sensors detect impact, activate the buzzer
    if (vibration1 == HIGH || vibration2 == HIGH) {
      Serial.println("🚨 Fall Detected! Activating buzzer...");

      // Beep effect - ON/OFF for 100 cycles
      for (int i = 0; i < 10; i++) {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(200);  // Buzzer ON for 0.2 seconds
        digitalWrite(BUZZER_PIN, LOW);
        delay(200);  // Buzzer OFF for 0.2 seconds
      }

      Serial.println("🛑 Buzzer Stopped. Waiting 5 seconds before rechecking...");
      digitalWrite(BUZZER_PIN, HIGH);
      delay(2000);  // Prevent immediate retriggering
    }
  } else {
    Serial.println("❌ Helmet Not Worn. Skipping vibration checks.");
  }

  // Ensure buzzer is OFF when no fall is detected
  digitalWrite(BUZZER_PIN, HIGH);
  delay(300);  // Small delay for stability
}
