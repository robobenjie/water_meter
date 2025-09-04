// Grove LoRa E5 Receiver for Water Level Monitor
// LoRa E5: TX -> D6 (Pin 6), RX -> D7 (Pin 7)

#include <Arduino.h>

static char recv_buf[512];
static bool lora_ready = false;
static uint16_t packets_received = 0;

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
                    Serial.print("Signal strength (RSSI): ");
                    Serial.println(rssi);
                }
                
                p_start = strstr(recv_buf, "SNR:");
                if (p_start && (1 == sscanf(p_start, "SNR:%d", &snr)))
                {
                    Serial.print("Signal quality (SNR): ");
                    Serial.println(snr);
                }
                
                Serial.println("========================\n");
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
    
    Serial.println("=== Water Level Monitor RECEIVER ===");
    Serial.println("LoRa E5: TX->D6, RX->D7");
    Serial.println("Listening for distance packets...");
    Serial.println("LED patterns:");
    Serial.println("  1 flash  = Normal water level");
    Serial.println("  2 flashes = Low water level");
    Serial.println("  3 flashes = TANK FULL (<21cm)");
    Serial.println("  5 fast   = Error/out of range");
    Serial.println("=====================================");
    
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
    } else {
        lora_ready = false;
        Serial.println("ERROR: No LoRa E5 module found!");
    }
    
    // Startup LED sequence
    for (int i = 0; i < 5; i++) {
        digitalWrite(LED_BUILTIN, HIGH);
        delay(100);
        digitalWrite(LED_BUILTIN, LOW);
        delay(100);
    }
}

void loop()
{
    if (lora_ready) {
        // Listen for packets with 5 second timeout
        if (!listen_for_packets(5000)) {
            Serial.print(".");  // Show we're still listening
        }
    } else {
        Serial.println("LoRa module not ready!");
        delay(5000);
    }
    
    delay(100);
}