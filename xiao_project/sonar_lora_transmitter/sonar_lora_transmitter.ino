// JSN-SR04T + Grove LoRa E5 Water Level Monitor (Low Power)
// Sonar: Trig -> D9 (Pin 9), Echo -> D10 (Pin 10)
// LoRa E5: TX -> D6 (Pin 6), RX -> D7 (Pin 7)

#include <Arduino.h>
#include "ArduinoLowPower.h"

// Measurement interval (1 minute for water tank monitoring)
const unsigned long MEASUREMENT_INTERVAL = 60000; // 1 minute (60 seconds)

// Power saving options
const bool ENABLE_LEDS = false; // Set to true for debugging, false for max battery life

const int trigPin = 9;
const int echoPin = 10;
const float SOUND_SPEED = 0.0343;
const float SENSOR_OFFSET = -2.5;

static char recv_buf[512];
static bool lora_ready = false;
static uint16_t packet_count = 0;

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

float readDistance() {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);
    
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(50);
    digitalWrite(trigPin, LOW);
    
    unsigned long timeout = micros() + 30000;
    while (digitalRead(echoPin) == LOW && micros() < timeout) {}
    
    if (micros() >= timeout) {
        return -1;
    }
    
    unsigned long pulseStart = micros();
    timeout = micros() + 30000;
    while (digitalRead(echoPin) == HIGH && micros() < timeout) {}
    
    if (micros() >= timeout) {
        return -2;
    }
    
    unsigned long duration = micros() - pulseStart;
    float rawDistance = (duration * SOUND_SPEED) / 2.0;
    float calibratedDistance = rawDistance + SENSOR_OFFSET;
    
    return calibratedDistance;
}

int sendDistanceViaLora(float distance) {
    char data[16];
    char cmd[128];
    
    // Format distance as fixed-point integer (cm * 100 for 2 decimal places)
    int distance_fixed = (int)(distance * 100);
    
    // Send pure hex: packet header + distance as 4-digit hex
    sprintf(data, "BEEF%04X", (uint16_t)(distance_fixed & 0xFFFF));
    sprintf(cmd, "AT+TEST=TXLRPKT,\"%s\"\r\n", data);
    
    Serial.print("Sending distance: ");
    Serial.print(distance, 2);
    Serial.print(" cm (hex: ");
    Serial.print(data);
    Serial.println(")");
    
    int ret = at_send_check_response("TX DONE", 2000, cmd);
    if (ret == 1) {
        packet_count++;
        Serial.println("LoRa transmission successful!");
        return 1;
    } else {
        Serial.println("LoRa transmission failed!");
        return 0;
    }
}

void setup() {
    Serial.begin(115200);
    Serial1.begin(9600);
    
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    
    Serial.println("=== Water Level Monitor with LoRa E5 ===");
    Serial.println("JSN-SR04T: Trig->D9, Echo->D10");
    Serial.println("LoRa E5: TX->D6, RX->D7");
    Serial.println("Transmitting distance readings at 5 Hz");
    Serial.println("======================================");
    
    // Initialize LoRa E5 module
    Serial.println("Initializing LoRa E5...");
    
    if (at_send_check_response("+AT: OK", 1000, "AT\r\n")) {
        lora_ready = true;
        Serial.println("LoRa E5 detected!");
        
        // Configure for P2P mode
        at_send_check_response("+MODE: TEST", 1000, "AT+MODE=TEST\r\n");
        // Configure RF settings: 866MHz, SF12, 125kHz BW, 12 coding rate, 15 preamble, 14 power
        at_send_check_response("+TEST: RFCFG", 1000, "AT+TEST=RFCFG,866,SF12,125,12,15,14,ON,OFF,OFF\r\n");
        delay(500);
        
        Serial.println("LoRa E5 configured for P2P transmission");
    } else {
        lora_ready = false;
        Serial.println("ERROR: No LoRa E5 module found!");
    }
    
    // Startup LED sequence (only if enabled)
    if (ENABLE_LEDS) {
        for (int i = 0; i < 5; i++) {
            digitalWrite(LED_BUILTIN, HIGH);
            delay(100);
            digitalWrite(LED_BUILTIN, LOW);
            delay(100);
        }
    }
    
    Serial.println("Starting distance measurements...");
}

void loop() {
    static int readingCount = 0;
    
    readingCount++;
    
    Serial.print("[Wake #");
    Serial.print(readingCount);
    Serial.print("] ");
    
    // Take sonar measurement
    float distance = readDistance();
    
    if (distance > 0 && distance < 400) {
        Serial.print(distance, 2);
        Serial.println(" cm");
        
        // Transmit via LoRa if module is ready
        if (lora_ready) {
            sendDistanceViaLora(distance);
        }
        
        // Single flash for valid reading (only if enabled)
        if (ENABLE_LEDS) {
            digitalWrite(LED_BUILTIN, HIGH);
            delay(20);
            digitalWrite(LED_BUILTIN, LOW);
        }
    } else {
        Serial.println("Out of range");
        
        // Send error code via LoRa
        if (lora_ready) {
            sendDistanceViaLora(-1.0); // Send -1 for error
        }
        
        // Double flash for error (only if enabled)
        if (ENABLE_LEDS) {
            for (int i = 0; i < 2; i++) {
                digitalWrite(LED_BUILTIN, HIGH);
                delay(50);
                digitalWrite(LED_BUILTIN, LOW);
                delay(50);
            }
        }
    }
    
    Serial.print("Going to sleep for ");
    Serial.print(MEASUREMENT_INTERVAL / 1000);
    Serial.println(" seconds...");
    Serial.flush(); // Make sure all serial data is sent before sleep
    
    // Enter low power sleep for the measurement interval
    LowPower.sleep(MEASUREMENT_INTERVAL);
    
    Serial.println("Wake up!");
}