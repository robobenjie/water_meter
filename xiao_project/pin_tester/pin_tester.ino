// Simple Pin 9 Tester - 2 second pulses
// Use multimeter to verify Pin 9 (MISO) toggles between 0V and 3.3V

void setup() {
  Serial.begin(115200);
  pinMode(9, OUTPUT);
  Serial.println("=== Pin 9 (MISO) Tester ===");
  Serial.println("Pin 9 will toggle every 2 seconds");
  Serial.println("Use multimeter to measure Pin 9 voltage");
}

void loop() {
  Serial.println("Pin 9: HIGH (should read ~3.3V)");
  digitalWrite(9, HIGH);
  delay(2000);
  
  Serial.println("Pin 9: LOW (should read ~0V)");
  digitalWrite(9, LOW);
  delay(2000);
}