// Grove LoRa E5 Receiver for Water Level Monitor with OLED Display
// LoRa E5: TX -> D6 (Pin 6), RX -> D7 (Pin 7)
// OLED: VCC->3.3V, GND->GND, SDA->Pin 4, SCL->Pin 5

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Create display object
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

static char recv_buf[512];
static bool lora_ready = false;
static bool oled_ready = false;
static uint16_t packets_received = 0;

// Display data
static float last_distance = -1;
static int last_rssi = 0;
static int last_snr = 0;
static unsigned long last_packet_time = 0;

static int at_send_check_response(char *p_ack, int timeout_ms, char*p_cmd, ...)
{
    int ch = 0;
    int index = 0;
    int startMillis = 0;
    va_list args;
    memset(recv_buf, 0, sizeof(recv_buf));
    va_start(args, p_cmd);
    Serial1.printf(p_cmd, args);
    Serial.printf(p_cmd, args);
    va_end(args);
    delay(200);
    startMillis = millis();

    if (p_ack == NULL)
    {
        return 0;
    }

    do
    {
        while (Serial1.available() > 0)
        {
            ch = Serial1.read();
            recv_buf[index++] = ch;
            Serial.print((char)ch);
            delay(2);
        }

        if (strstr(recv_buf, p_ack) != NULL)
        {
            return 1;
        }

    } while (millis() - startMillis < timeout_ms);
    return 0;
}

void updateDisplay() {
    if (!oled_ready) return;
    
    display.clearDisplay();
    
    // Title in green section (centered)
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(10, 4);  // Centered in green section
    display.println("Water Tank Level");
    
    // Tank percentage (big number)
    display.setTextSize(2);
    display.setCursor(0, 18);  // Start in blue section
    if (last_distance >= 0) {
        // Calculate percentage: 1.7m (170cm) = 0%, 0.2m (20cm) = 100%
        float tank_height = 170.0 - 20.0; // 150cm usable range
        float water_level = 170.0 - last_distance; // Distance from bottom
        float percentage = (water_level / tank_height) * 100.0;
        percentage = constrain(percentage, 0, 100);
        
        display.print((int)percentage);
        display.println("%");
    } else {
        display.println("ERROR");
    }
    
    // Distance reading (small text underneath)
    display.setTextSize(1);
    display.setCursor(0, 36);
    if (last_distance >= 0) {
        display.print(last_distance, 1);
        display.println(" cm");
    } else {
        display.println("Sensor Error");
    }
    
    // Signal strength
    display.setCursor(0, 46);
    display.print("RSSI: ");
    display.print(last_rssi);
    display.print("dBm SNR:");
    display.println(last_snr);
    
    // Time since last message
    display.setCursor(0, 56);
    if (last_packet_time > 0) {
        unsigned long seconds_ago = (millis() - last_packet_time) / 1000;
        display.print("Last: ");
        if (seconds_ago < 60) {
            display.print(seconds_ago);
            display.println("s ago");
        } else {
            display.print(seconds_ago / 60);
            display.println("m ago");
        }
    } else {
        display.println("Waiting for data...");
    }
    
    // Signal strength bar
    if (last_rssi != 0) {
        int bar_width = map(constrain(last_rssi, -120, -30), -120, -30, 1, 40);
        display.drawRect(85, 56, 42, 8, SSD1306_WHITE);
        display.fillRect(86, 57, bar_width, 6, SSD1306_WHITE);
    }
    
    display.display();
}

static int parse_distance_packet(void)
{
    char ch;
    int index = 0;
    memset(recv_buf, 0, sizeof(recv_buf));
    
    while (Serial1.available() > 0)
    {
        ch = Serial1.read();
        recv_buf[index++] = ch;
        Serial.print((char)ch);
        delay(2);
    }

    if (index)
    {
        char *p_start = NULL;
        char data[16] = {0};
        int rssi = 0;
        int snr = 0;

        // Look for our distance packet: "BEEF" + 4 hex digits
        p_start = strstr(recv_buf, "+TEST: RX \"BEEF");
        if (p_start)
        {
            p_start = strstr(recv_buf, "BEEF");
            if (p_start && (1 == sscanf(p_start, "BEEF%4s", data)))
            {
                data[4] = 0; // Null terminate
                
                // Convert hex string to integer
                long distance_fixed = strtol(data, NULL, 16);
                
                // Handle signed conversion (for negative values like FFFF)
                if (distance_fixed > 32767) {
                    distance_fixed = distance_fixed - 65536;
                }
                
                float distance = distance_fixed / 100.0;
                
                packets_received++;
                last_packet_time = millis();
                last_distance = distance;
                
                Serial.print("\n=== WATER LEVEL DATA ===\n");
                Serial.print("Packet #");
                Serial.println(packets_received);
                Serial.print("Raw hex: ");
                Serial.println(data);
                
                if (distance >= 0) {
                    Serial.print("Distance: ");
                    Serial.print(distance, 2);
                    Serial.println(" cm");
                    
                    if (distance < 21.0) {
                        Serial.println("Status: TANK FULL");
                        // Triple flash for full tank
                        for (int i = 0; i < 3; i++) {
                            digitalWrite(LED_BUILTIN, HIGH);
                            delay(100);
                            digitalWrite(LED_BUILTIN, LOW);
                            delay(100);
                        }
                    } else if (distance < 50.0) {
                        Serial.println("Status: Normal level");
                        // Single flash for normal
                        digitalWrite(LED_BUILTIN, HIGH);
                        delay(200);
                        digitalWrite(LED_BUILTIN, LOW);
                    } else {
                        Serial.println("Status: Low water level");
                        // Double flash for low level
                        for (int i = 0; i < 2; i++) {
                            digitalWrite(LED_BUILTIN, HIGH);
                            delay(150);
                            digitalWrite(LED_BUILTIN, LOW);
                            delay(150);
                        }
                    }
                } else {
                    Serial.println("Distance: ERROR/OUT OF RANGE");
                    // Fast flashing for error
                    for (int i = 0; i < 5; i++) {
                        digitalWrite(LED_BUILTIN, HIGH);
                        delay(50);
                        digitalWrite(LED_BUILTIN, LOW);
                        delay(50);
                    }
                }
                
                // Extract RSSI and SNR
                p_start = strstr(recv_buf, "RSSI:");
                if (p_start && (1 == sscanf(p_start, "RSSI:%d,", &rssi)))
                {
                    last_rssi = rssi;
                    Serial.print("Signal strength (RSSI): ");
                    Serial.println(rssi);
                }
                
                p_start = strstr(recv_buf, "SNR:");
                if (p_start && (1 == sscanf(p_start, "SNR:%d", &snr)))
                {
                    last_snr = snr;
                    Serial.print("Signal quality (SNR): ");
                    Serial.println(snr);
                }
                
                Serial.println("========================\n");
                
                // Update OLED display
                updateDisplay();
                return 1;
            }
        }
    }
    return 0;
}

static int listen_for_packets(uint32_t timeout_ms)
{
    at_send_check_response("+TEST: RXLRPKT", 1000, "AT+TEST=RXLRPKT\r\n");
    int startMillis = millis();
    
    do
    {
        if (parse_distance_packet())
        {
            return 1;
        }
    } while (millis() - startMillis < timeout_ms);
    
    return 0;
}

void setup()
{
    Serial.begin(115200);
    Serial1.begin(9600);
    pinMode(LED_BUILTIN, OUTPUT);
    
    Serial.println("=== Water Level Monitor RECEIVER with OLED ===");
    Serial.println("LoRa E5: TX->D6, RX->D7");
    Serial.println("OLED: SDA->D4, SCL->D5");
    Serial.println("LED patterns:");
    Serial.println("  1 flash  = Normal water level");
    Serial.println("  2 flashes = Low water level");
    Serial.println("  3 flashes = TANK FULL (<21cm)");
    Serial.println("  5 fast   = Error/out of range");
    Serial.println("============================================");
    
    // Initialize OLED
    Serial.print("Initializing OLED...");
    if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        oled_ready = true;
        Serial.println(" SUCCESS!");
        
        // Show startup screen
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 0);
        display.println("Water Level Monitor");
        display.setCursor(0, 20);
        display.println("Initializing LoRa...");
        display.display();
    } else {
        Serial.println(" FAILED!");
        Serial.println("Check OLED wiring");
        oled_ready = false;
    }
    
    // Initialize LoRa E5 module
    Serial.println("Initializing LoRa E5 receiver...");
    
    if (at_send_check_response("+AT: OK", 1000, "AT\r\n")) {
        lora_ready = true;
        Serial.println("LoRa E5 detected!");
        
        // Configure for P2P receive mode
        at_send_check_response("+MODE: TEST", 1000, "AT+MODE=TEST\r\n");
        // Must match transmitter settings: 866MHz, SF12, 125kHz BW, etc.
        at_send_check_response("+TEST: RFCFG", 1000, "AT+TEST=RFCFG,866,SF12,125,12,15,14,ON,OFF,OFF\r\n");
        delay(500);
        
        Serial.println("LoRa E5 configured for P2P reception");
        Serial.println("Waiting for water level data...\n");
        
        if (oled_ready) {
            display.clearDisplay();
            display.setTextSize(1);
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(0, 0);
            display.println("Water Level Monitor");
            display.setCursor(0, 20);
            display.println("LoRa: Ready");
            display.setCursor(0, 30);
            display.println("Listening for data...");
            display.display();
        }
    } else {
        lora_ready = false;
        Serial.println("ERROR: No LoRa E5 module found!");
        
        if (oled_ready) {
            display.clearDisplay();
            display.setTextSize(1);
            display.setTextColor(SSD1306_WHITE);
            display.setCursor(0, 0);
            display.println("Water Level Monitor");
            display.setCursor(0, 20);
            display.println("ERROR:");
            display.setCursor(0, 30);
            display.println("LoRa not found!");
            display.display();
        }
    }
    
    // Startup LED sequence
    for (int i = 0; i < 5; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(100);
        digitalWrite(LED_BUILTIN, LOW);
        delay(100);
    }
    
    // Initial display update
    updateDisplay();
}

void loop()
{
    if (lora_ready) {
        // Listen for packets with 2 second timeout
        if (!listen_for_packets(2000)) {
            Serial.print(".");  // Show we're still listening
        }
        
        // Update display every 5 seconds to refresh time
        static unsigned long lastDisplayUpdate = 0;
        if (millis() - lastDisplayUpdate > 5000) {
            updateDisplay();
            lastDisplayUpdate = millis();
        }
    } else {
        Serial.println("LoRa module not ready!");
        delay(5000);
    }
    
    delay(100);
}