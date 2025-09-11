// SSD1306 OLED Display Test
// Wiring: VCC->3.3V, GND->GND, SDA->Pin 4, SCL->Pin 5

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1  // Reset pin not used

// Create display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000); // Wait up to 3 seconds for serial

  Serial.println("=== SSD1306 OLED Test ===");
  Serial.println("Wiring:");
  Serial.println("  VCC -> 3.3V");
  Serial.println("  GND -> GND");
  Serial.println("  SDA -> Pin 4");
  Serial.println("  SCL -> Pin 5");
  Serial.println("========================");

  // Initialize display
  Serial.print("Initializing OLED...");
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(" FAILED!");
    Serial.println("Check wiring and I2C address (try 0x3D if 0x3C fails)");
    while (1); // Stop here if display fails
  }
  Serial.println(" SUCCESS!");

  // Clear display
  display.clearDisplay();
  
  // Test 1: Large text
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("HELLO");
  display.println("WORLD!");
  
  // Test 2: Small text
  display.setTextSize(1);
  display.setCursor(0, 35);
  display.println("XIAO + SSD1306");
  display.setCursor(0, 45);
  display.println("I2C Working!");
  
  // Test 3: Graphics
  display.drawRect(0, 55, 128, 9, SSD1306_WHITE);
  display.fillRect(2, 57, 50, 5, SSD1306_WHITE);
  
  // Update display
  Serial.println("Updating display...");
  display.display();
  
  Serial.println("If you see text and graphics on OLED, test successful!");
  Serial.println("Display will update every 2 seconds with new messages...");
}

void loop() {
  static int counter = 0;
  
  delay(2000);
  counter++;
  
  // Clear and show new message
  display.clearDisplay();
  
  // Water level simulation
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Water Level Monitor");
  
  display.setTextSize(2);
  display.setCursor(20, 15);
  float fakeDistance = 25.5 + (counter % 10);
  display.print(fakeDistance, 1);
  display.println(" cm");
  
  display.setTextSize(1);
  display.setCursor(0, 35);
  if (fakeDistance < 21) {
    display.println("Status: TANK FULL");
  } else if (fakeDistance < 50) {
    display.println("Status: Normal");
  } else {
    display.println("Status: Low Level");
  }
  
  display.setCursor(0, 45);
  display.print("Reading #");
  display.println(counter);
  
  // Signal strength bar
  display.setCursor(0, 55);
  display.println("Signal:");
  display.drawRect(40, 55, 50, 8, SSD1306_WHITE);
  display.fillRect(41, 56, 30, 6, SSD1306_WHITE);
  
  display.display();
  
  Serial.print("Display update #");
  Serial.print(counter);
  Serial.print(" - Distance: ");
  Serial.print(fakeDistance, 1);
  Serial.println(" cm");
}