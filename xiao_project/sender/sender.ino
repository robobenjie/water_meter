void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("=== XIAO SAMD21 Sender ===");
  Serial.println("Board initialized as SENDER");
  Serial.print("Compiled: ");
  Serial.print(__DATE__);
  Serial.print(" ");
  Serial.println(__TIME__);
  Serial.println("Starting transmission loop...");
}

void loop() {
  static unsigned long lastMessage = 0;
  static int counter = 0;
  
  unsigned long currentTime = millis();
  
  if (currentTime - lastMessage >= 3000) {
    counter++;
    
    Serial.print("SENDER: Transmitting message #");
    Serial.print(counter);
    Serial.print(" at ");
    Serial.print(currentTime / 1000);
    Serial.println(" seconds");
    
    // Flash LED 3 times to indicate sending
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
      digitalWrite(LED_BUILTIN, LOW);
      delay(100);
    }
    
    lastMessage = currentTime;
  }
  
  delay(10);
}