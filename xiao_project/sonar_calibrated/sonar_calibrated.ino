// JSN-SR04T Calibrated Distance Measurement
const int trigPin = 9;
const int echoPin = 10;

// Calibration settings - adjust these values
const float SOUND_SPEED = 0.0343;  // cm/μs at ~20°C
const float SENSOR_OFFSET = -2.5;  // cm (negative if readings are too long)

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println("=== JSN-SR04T Calibrated Distance Sensor ===");
  Serial.print("Sound speed: ");
  Serial.print(SOUND_SPEED, 4);
  Serial.println(" cm/μs");
  Serial.print("Sensor offset: ");
  Serial.print(SENSOR_OFFSET, 1);
  Serial.println(" cm");
  Serial.println("Reading distance at 5 Hz");
  Serial.println("========================================");
}

float readDistance() {
  // Clear trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
  
  // Send trigger pulse
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(50);
  digitalWrite(trigPin, LOW);
  
  // Wait for echo to go HIGH
  unsigned long timeout = micros() + 30000;
  while (digitalRead(echoPin) == LOW && micros() < timeout) {
    // Wait
  }
  
  if (micros() >= timeout) {
    return -1; // Timeout
  }
  
  // Measure pulse duration
  unsigned long pulseStart = micros();
  timeout = micros() + 30000;
  while (digitalRead(echoPin) == HIGH && micros() < timeout) {
    // Wait
  }
  
  if (micros() >= timeout) {
    return -2; // Timeout
  }
  
  unsigned long duration = micros() - pulseStart;
  
  // Calculate distance with calibration
  float rawDistance = (duration * SOUND_SPEED) / 2.0;
  float calibratedDistance = rawDistance + SENSOR_OFFSET;
  
  return calibratedDistance;
}

void loop() {
  static unsigned long lastReading = 0;
  static int readingCount = 0;
  
  unsigned long currentTime = millis();
  
  if (currentTime - lastReading >= 200) { // 5 Hz
    readingCount++;
    
    float distance = readDistance();
    
    Serial.print("[");
    Serial.print(currentTime / 1000.0, 3);
    Serial.print("s] #");
    Serial.print(readingCount);
    Serial.print(": ");
    
    if (distance > 0 && distance < 400) {
      Serial.print(distance, 2);
      Serial.println(" cm");
      
      // Single flash for valid reading
      digitalWrite(LED_BUILTIN, HIGH);
      delay(20);
      digitalWrite(LED_BUILTIN, LOW);
    } else {
      Serial.println("Out of range");
      
      // Double flash for error
      for (int i = 0; i < 2; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(50);
        digitalWrite(LED_BUILTIN, LOW);
        delay(50);
      }
    }
    
    lastReading = currentTime;
  }
  
  delay(10);
}