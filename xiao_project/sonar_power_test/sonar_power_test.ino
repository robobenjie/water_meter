// JSN-SR04T Power and Connection Test
const int trigPin = 9;
const int echoPin = 10;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("=== JSN-SR04T Power & Connection Test ===");
  Serial.println();
  
  // Test 1: Pin functionality
  Serial.println("TEST 1: Pin Control Test");
  testPinControl();
  
  Serial.println();
  Serial.println("TEST 2: Extended Trigger Test");
  Serial.println("Sending longer trigger pulses...");
  
  // Test 2: Try different trigger durations
  for (int i = 0; i < 5; i++) {
    Serial.print("Attempt ");
    Serial.print(i+1);
    Serial.print(": ");
    testExtendedTrigger();
    delay(500);
  }
  
  Serial.println();
  Serial.println("TEST 3: Continuous Echo Monitoring");
  Serial.println("Watching echo pin for any activity...");
  Serial.println("(This will run for 10 seconds)");
}

void testPinControl() {
  Serial.println("Testing trigger pin control:");
  
  for (int i = 0; i < 3; i++) {
    digitalWrite(trigPin, HIGH);
    Serial.print("  Trig HIGH - Echo: ");
    Serial.println(digitalRead(echoPin) ? "HIGH" : "LOW");
    delay(100);
    
    digitalWrite(trigPin, LOW);
    Serial.print("  Trig LOW  - Echo: ");
    Serial.println(digitalRead(echoPin) ? "HIGH" : "LOW");
    delay(100);
  }
}

void testExtendedTrigger() {
  // Clear trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(10);
  
  // Very long trigger pulse (100us instead of 10us)
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(100);
  digitalWrite(trigPin, LOW);
  
  // Wait and check if echo goes high
  for (int i = 0; i < 1000; i++) {
    if (digitalRead(echoPin)) {
      Serial.print("Echo went HIGH after ");
      Serial.print(i * 10);
      Serial.println(" μs");
      
      // Now measure the pulse
      long duration = pulseIn(echoPin, HIGH, 30000);
      Serial.print("Pulse duration: ");
      Serial.print(duration);
      Serial.println(" μs");
      return;
    }
    delayMicroseconds(10);
  }
  
  Serial.println("No echo response");
}

void loop() {
  static unsigned long startTime = millis();
  static bool echoLastState = false;
  static int changeCount = 0;
  
  // Monitor echo pin for 10 seconds
  if (millis() - startTime < 10000) {
    bool echoCurrentState = digitalRead(echoPin);
    
    if (echoCurrentState != echoLastState) {
      changeCount++;
      Serial.print("Echo changed to ");
      Serial.print(echoCurrentState ? "HIGH" : "LOW");
      Serial.print(" at ");
      Serial.print(millis() - startTime);
      Serial.println("ms");
      echoLastState = echoCurrentState;
    }
    
    // Send a trigger every second
    if ((millis() - startTime) % 1000 < 10) {
      digitalWrite(trigPin, HIGH);
      delayMicroseconds(50);
      digitalWrite(trigPin, LOW);
      
      // Flash LED
      digitalWrite(LED_BUILTIN, HIGH);
      delay(50);
      digitalWrite(LED_BUILTIN, LOW);
    }
  } else if (millis() - startTime < 11000) {
    // Print summary once
    Serial.println();
    Serial.print("SUMMARY: Detected ");
    Serial.print(changeCount);
    Serial.println(" echo pin state changes in 10 seconds");
    
    if (changeCount == 0) {
      Serial.println("DIAGNOSIS: Sensor likely not powered or defective");
      Serial.println("- Check VCC connection (try both 3.3V and 5V)");
      Serial.println("- Check GND connection");
      Serial.println("- Try a different sensor");
    } else {
      Serial.println("DIAGNOSIS: Sensor responding but timing issues");
      Serial.println("- Try different trigger timing");
      Serial.println("- Check sensor distance (2cm-4m range)");
    }
    
    startTime = millis(); // Reset for next cycle
    changeCount = 0;
  }
}