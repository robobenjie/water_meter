// JSN-SR04T Waterproof Sonar Distance Sensor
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
  
  Serial.println("=== XIAO SAMD21 Sonar Distance Sensor ===");
  Serial.println("JSN-SR04T Waterproof Sonar");
  Serial.println("Trig: D9, Echo: D10");
  Serial.println("Reading distance at 5 Hz (200ms intervals)");
  Serial.print("Compiled: ");
  Serial.print(__DATE__);
  Serial.print(" ");
  Serial.println(__TIME__);
  Serial.println("Distance readings (cm):");
  Serial.println("========================");
  
  // Initial LED flash to show startup
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(100);
    digitalWrite(LED_BUILTIN, LOW);
    delay(100);
  }
}

float readDistance() {
  // Clear the trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Send a 10us pulse to trigger
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Read the echo pin, returns the sound wave travel time in microseconds
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout
  
  // Calculate distance in cm
  // Sound travels at ~343 m/s or 0.0343 cm/microsecond
  // Distance = (duration / 2) * 0.0343
  float distance = (duration * 0.0343) / 2.0;
  
  return distance;
}

void loop() {
  static unsigned long lastReading = 0;
  static int readingCount = 0;
  
  unsigned long currentTime = millis();
  
  // Read at 5 Hz (every 200ms)
  if (currentTime - lastReading >= 200) {
    readingCount++;
    
    float distance = readDistance();
    
    // Print timestamp and reading
    Serial.print("[");
    Serial.print(currentTime / 1000.0, 3);
    Serial.print("s] Reading #");
    Serial.print(readingCount);
    Serial.print(": ");
    
    if (distance > 0 && distance < 400) {
      Serial.print(distance, 2);
      Serial.println(" cm");
      
      // LED flash for valid reading
      digitalWrite(LED_BUILTIN, HIGH);
      delay(20);
      digitalWrite(LED_BUILTIN, LOW);
    } else {
      Serial.println("Out of range or no echo");
      
      // Double flash for error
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
  
  delay(10); // Small delay to prevent overwhelming the loop
}