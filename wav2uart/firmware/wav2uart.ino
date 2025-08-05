const int BUZZER_PIN = 9;

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == '1') {
      digitalWrite(LED_BUILTIN, HIGH);
      tone(BUZZER_PIN, 1000);
    } else if (c == '0') {
      digitalWrite(LED_BUILTIN, LOW);
      noTone(BUZZER_PIN);
    }
  }
}