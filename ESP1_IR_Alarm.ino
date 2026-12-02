#define IR_LED_PIN 5      // D1 - IR LED
#define IR_SENSOR_PIN A0  // Analog input for 2-pin IR sensor
#define BUZZER_PIN 0      // Passive buzzer
#define PIEZO_SIGNAL_PIN D6  // Input from Piezo ESP (digital)
#define IR_THRESHOLD 20   // Adjust after testing
#define BUZZER_DURATION 5000 // 5 seconds in milliseconds
unsigned long buzzerEndTime = 0; // Timestamp when buzzer should stop
void setup() {
  Serial.begin(9600);
  pinMode(IR_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PIEZO_SIGNAL_PIN, INPUT);
  digitalWrite(IR_LED_PIN, HIGH); // Turn IR LED ON
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("IR + Piezo Guard System Started");
}
void loop() {
  int irVal = analogRead(IR_SENSOR_PIN);      // Read IR sensor
  int piezoSignal = digitalRead(PIEZO_SIGNAL_PIN); // Read piezo ESP signal
  Serial.print("IR value: ");
  Serial.print(irVal);
  Serial.print("\tPiezoSignal: ");
  Serial.println(piezoSignal);
  // Check if buzzer should be triggered
  if ((irVal < IR_THRESHOLD || piezoSignal == HIGH) && millis() > buzzerEndTime) {
    // Start 5-second buzz
    tone(BUZZER_PIN, 2000); 
    buzzerEndTime = millis() + BUZZER_DURATION;
    Serial.println("ALERT! Beam interrupted or object moved — buzzer ON for 5 sec");
  }
  // Stop buzzer if 5 seconds passed
  if (millis() > buzzerEndTime) {
    noTone(BUZZER_PIN);
    Serial.println("Safe");
  }
  delay(100); // Small delay for readability
}
