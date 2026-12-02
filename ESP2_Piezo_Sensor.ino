#define PIEZO_PIN A0
#define PIEZO_THRESHOLD 5
#define PIEZO_SIGNAL_PIN D2  // Output to ESP2
void setup() {
  pinMode(PIEZO_PIN, INPUT);
  pinMode(PIEZO_SIGNAL_PIN, OUTPUT);
  digitalWrite(PIEZO_SIGNAL_PIN, LOW);
  Serial.begin(9600);
}
void loop() {
  int piezoVal = analogRead(PIEZO_PIN);
  Serial.print("Piezo: ");
  Serial.println(piezoVal);
  if (piezoVal > PIEZO_THRESHOLD) {
    digitalWrite(PIEZO_SIGNAL_PIN, HIGH);  // Trigger buzzer on ESP2
  } else {
    digitalWrite(PIEZO_SIGNAL_PIN, LOW);   // No vibration
  }
  delay(100);
}
