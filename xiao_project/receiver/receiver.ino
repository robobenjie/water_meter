void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("=== XIAO SAMD21 Receiver ===");
  Serial.println("Board initialized as RECEIVER");
  Serial.print("Compiled: ");
  Serial.print(__DATE__);
  Serial.print(" ");
  Serial.println(__TIME__);
  Serial.println("Waiting for messages...");
}

void loop() {
  static unsigned long lastHeartbeat = 0;
  static int heartbeatCounter = 0;
  
  unsigned long currentTime = millis();
  
  // Heartbeat every 5 seconds
  if (currentTime - lastHeartbeat >= 5000) {
    heartbeatCounter++;
    
    Serial.print("RECEIVER: Heartbeat #");
    Serial.print(heartbeatCounter);
    Serial.print(" - Listening at ");
    Serial.print(currentTime / 1000);
    Serial.println(" seconds");
    
    // Single LED flash for heartbeat
    digitalWrite(LED_BUILTIN, HIGH);
    delay(50);
    digitalWrite(LED_BUILTIN, LOW);
    
    lastHeartbeat = currentTime;
  }
  
  // Future: Add LoRa message reception code here
  // For now, just show we're alive and ready
  
  delay(10);
}