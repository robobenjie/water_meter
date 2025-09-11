// E-ink Display Hello World Test
// 2.13" FeatherWing SSD1680 chipset (250x122 pixels)
// Wiring: SCK->8, MISO->9, MOSI->10, D/C->2, RST->1, ECS->3, SRCS->4

#include "Adafruit_EPD.h"

#define EPD_CS     5  // E-ink Chip Select (back to verified pin)
#define EPD_DC     4  // Data/Command (back to verified pin)
#define EPD_RESET  1  // Try with reset pin on Pin 1
#define EPD_BUSY   -1 // BUSY pin not connected (use -1)
#define SRAM_CS    -1 // Disable SRAM for now

// 2.13" SSD1680 confirmed from board marking
Adafruit_SSD1680 display(250, 122, EPD_DC, EPD_RESET, EPD_CS, SRAM_CS, EPD_BUSY);

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 5000); // Wait up to 5 seconds for serial

  Serial.println("=== E-ink Display Hello World Test ===");
  Serial.println("2.13\" FeatherWing SSD1680 (250x122)");
  Serial.println("Wiring check:");
  Serial.println("  SCK  -> Pin 8");
  Serial.println("  MISO -> Pin 9"); 
  Serial.println("  MOSI -> Pin 10");
  Serial.println("  D/C  -> Pin 2");
  Serial.println("  RST  -> Pin 1");
  Serial.println("  ECS  -> Pin 3");
  Serial.println("  SRCS -> Pin 4");
  Serial.println("=====================================");

  Serial.print("Initializing E-ink display...");
  
  // Time the initialization
  unsigned long startTime = millis();
  display.begin();
  unsigned long endTime = millis();
  
  Serial.print(" Done! (took ");
  Serial.print(endTime - startTime);
  Serial.println(" ms)");

  Serial.println("Clearing display...");
  display.clearBuffer();
  
  // Set text properties
  display.setTextWrap(true);
  display.setTextColor(EPD_BLACK);
  display.setTextSize(2);
  
  // Test 1: Hello World
  Serial.println("Drawing Hello World...");
  display.setCursor(10, 10);
  display.println("Hello World!");
  
  // Test 2: Display dimensions
  display.setTextSize(1);
  display.setCursor(10, 40);
  display.print("Display: ");
  display.print(display.width());
  display.print(" x ");
  display.println(display.height());
  
  // Test 3: Wiring test
  display.setCursor(10, 60);
  display.println("If you see this text,");
  display.setCursor(10, 70);
  display.println("SPI wiring is correct!");
  
  // Test 4: Draw some graphics
  display.drawRect(10, 90, 100, 20, EPD_BLACK);
  display.fillRect(15, 95, 10, 10, EPD_BLACK);
  display.drawCircle(200, 100, 15, EPD_BLACK);
  
  // Test 5: Status info
  display.setTextSize(1);
  display.setCursor(120, 95);
  display.println("XIAO + E-ink");
  display.setCursor(120, 105);
  display.println("Test Success!");
  
  Serial.println("Updating display... (this takes ~4 seconds)");
  
  // Update the display (this will take a few seconds)
  display.display();
  
  Serial.println("Display update complete!");
  Serial.println("Check your E-ink screen for the hello world message.");
  Serial.println("If text appears, wiring is correct!");
  Serial.println("If blank or garbled, check SPI connections (SCK/MOSI may be swapped)");
  
  // Flash LED to indicate completion
  pinMode(LED_BUILTIN, OUTPUT);
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(200);
    digitalWrite(LED_BUILTIN, LOW);
    delay(200);
  }
}

void loop() {
  // Test complete - just blink LED slowly
  digitalWrite(LED_BUILTIN, HIGH);
  delay(1000);
  digitalWrite(LED_BUILTIN, LOW);
  delay(1000);
}