void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("=== XIAO SAMD21 Hello World ===");
  Serial.println("Board initialized successfully!");
  Serial.print("Compiled: ");
  Serial.print(__DATE__);
  Serial.print(" ");
  Serial.println(__TIME__);
  Serial.println("Starting main loop...");
}

void loop() {
  static unsigned long lastMessage = 0;
  static int counter = 0;
  
  unsigned long currentTime = millis();
  
  if (currentTime - lastMessage >= 2000) {
    counter++;
    
    Serial.print("Hello World #");
    Serial.print(counter);
    Serial.print(" - Uptime: ");
    Serial.print(currentTime / 1000);
    Serial.println(" seconds");
    
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);
    digitalWrite(LED_BUILTIN, LOW);
    
    lastMessage = currentTime;
  }
  
  delay(10);
}