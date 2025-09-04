// JSN-SR04T Waterproof Sonar Distance Sensor - DEBUG VERSION
// Trig -> D9 (Pin 9)  
// Echo -> D10 (Pin 10)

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
  
  Serial.println("=== XIAO SAMD21 Sonar DEBUG ===");
  Serial.println("JSN-SR04T Troubleshooting");
  Serial.println("Trig: D9, Echo: D10");
  Serial.println();
  
  // Test pin states
  Serial.println("Pin Test:");
  Serial.print("Trig pin (D9) can be set HIGH: ");
  digitalWrite(trigPin, HIGH);
  delay(10);
  Serial.println(digitalRead(trigPin) ? "YES" : "NO");
  
  Serial.print("Trig pin (D9) can be set LOW: ");
  digitalWrite(trigPin, LOW);
  delay(10);
  Serial.println(digitalRead(trigPin) ? "NO (stuck HIGH)" : "YES");
  
  Serial.print("Echo pin (D10) initial state: ");
  Serial.println(digitalRead(echoPin) ? "HIGH" : "LOW");
  
  Serial.println();
  Serial.println("Starting readings with extended diagnostics...");
  Serial.println("=========================================");
}

float readDistanceDebug() {
  // Clear the trigger pin and wait longer
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  
  // Check echo pin is LOW before triggering
  bool echoInitialState = digitalRead(echoPin);
  Serial.print("Echo before trigger: ");
  Serial.print(echoInitialState ? "HIGH" : "LOW");
  
  // Send a 10us pulse to trigger
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(15); // Slightly longer pulse
  digitalWrite(trigPin, LOW);
  
  // Wait a moment and check if echo goes HIGH
  delayMicroseconds(50);
  bool echoAfterTrigger = digitalRead(echoPin);
  Serial.print(", after trigger: ");
  Serial.print(echoAfterTrigger ? "HIGH" : "LOW");
  
  // Read the echo pin with longer timeout (50ms)
  long duration = pulseIn(echoPin, HIGH, 50000);
  
  Serial.print(", pulse duration: ");
  Serial.print(duration);
  Serial.print(" μs");
  
  if (duration == 0) {
    Serial.println(" → TIMEOUT");
    return -1;
  }
  
  // Calculate distance
  float distance = (duration * 0.0343) / 2.0;
  Serial.print(" → ");
  Serial.print(distance, 2);
  Serial.println(" cm");
  
  return distance;
}

void loop() {
  static unsigned long lastReading = 0;
  static int readingCount = 0;
  
  unsigned long currentTime = millis();
  
  // Read every 1 second for debugging (easier to follow)
  if (currentTime - lastReading >= 1000) {
    readingCount++;
    
    Serial.print("[");
    Serial.print(currentTime / 1000.0, 1);
    Serial.print("s] #");
    Serial.print(readingCount);
    Serial.print(": ");
    
    float distance = readDistanceDebug();
    
    if (distance > 0 && distance < 400) {
      // Valid reading - single flash
      digitalWrite(LED_BUILTIN, HIGH);
      delay(100);
      digitalWrite(LED_BUILTIN, LOW);
    } else {
      // Error - triple flash
      for (int i = 0; i < 3; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(50);
        digitalWrite(LED_BUILTIN, LOW);
        delay(50);
      }
    }
    
    lastReading = currentTime;
  }
}