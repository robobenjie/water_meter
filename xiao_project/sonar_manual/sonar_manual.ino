// JSN-SR04T Manual Pulse Measurement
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
  
  Serial.println("=== JSN-SR04T Manual Pulse Measurement ===");
  Serial.println("Reading distance at 5 Hz with manual timing");
  Serial.println("==========================================");
}

float readDistanceManual() {
  // Clear trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  
  // Send trigger pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(50); // Longer pulse for JSN-SR04T
  digitalWrite(trigPin, LOW);
  
  // Wait for echo to go HIGH
  unsigned long timeout = micros() + 30000; // 30ms timeout
  while (digitalRead(echoPin) == LOW && micros() < timeout) {
    // Wait for echo start
  }
  
  if (micros() >= timeout) {
    Serial.println("Timeout waiting for echo HIGH");
    return -1;
  }
  
  // Measure pulse duration manually
  unsigned long pulseStart = micros();
  
  // Wait for echo to go LOW
  timeout = micros() + 30000; // 30ms timeout for pulse
  while (digitalRead(echoPin) == HIGH && micros() < timeout) {
    // Wait for echo end
  }
  
  if (micros() >= timeout) {
    Serial.println("Timeout waiting for echo LOW");
    return -2;
  }
  
  unsigned long pulseEnd = micros();
  unsigned long duration = pulseEnd - pulseStart;
  
  // Calculate distance
  float distance = (duration * 0.0343) / 2.0;
  
  Serial.print("Pulse duration: ");
  Serial.print(duration);
  Serial.print(" μs, Distance: ");
  Serial.print(distance, 2);
  Serial.println(" cm");
  
  return distance;
}

void loop() {
  static unsigned long lastReading = 0;
  static int readingCount = 0;
  
  unsigned long currentTime = millis();
  
  // Read at 5 Hz (every 200ms)
  if (currentTime - lastReading >= 200) {
    readingCount++;
    
    Serial.print("[");
    Serial.print(currentTime / 1000.0, 3);
    Serial.print("s] Reading #");
    Serial.print(readingCount);
    Serial.print(": ");
    
    float distance = readDistanceManual();
    
    if (distance > 0 && distance < 400) {
      // Valid reading - single flash
      digitalWrite(LED_BUILTIN, HIGH);
      delay(20);
      digitalWrite(LED_BUILTIN, LOW);
    } else {
      // Error - double flash
      digitalWrite(LED_BUILTIN, HIGH);
      delay(50);
      digitalWrite(LED_BUILTIN, LOW);
      delay(50);
      digitalWrite(LED_BUILTIN, HIGH);
      delay(50);
      digitalWrite(LED_BUILTIN, LOW);
    }
    
    lastReading = currentTime;
  }
  
  delay(10);
}