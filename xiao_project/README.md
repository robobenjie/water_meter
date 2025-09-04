# XIAO SAMD21 Arduino Project

This project provides a complete workflow for developing with Seeed Studio XIAO SAMD21 microcontrollers using Arduino CLI on macOS. It includes Hello World examples and preparation for future LoRa communication between two boards.

## Hardware Requirements

- 2x Seeed Studio XIAO SAMD21 microcontrollers
- 2x USB-C cables for programming and serial communication
- MacBook with macOS

## Software Setup

### 1. Install Arduino CLI

```bash
brew install arduino-cli
```

### 2. Initialize and Configure Arduino CLI

```bash
# Initialize configuration
arduino-cli config init

# Add Seeed Studio boards URL
arduino-cli config add board_manager.additional_urls https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json

# Update package index
arduino-cli core update-index

# Install SAMD21 board support
arduino-cli core install Seeeduino:samd
```

## Project Structure

```
xiao_project/
├── README.md                    # This file
├── hello_world/
│   └── hello_world.ino         # Basic Hello World sketch
├── sender/
│   └── sender.ino              # Sender board sketch (for LoRa prep)
└── receiver/
    └── receiver.ino            # Receiver board sketch (for LoRa prep)
```

## Available Sketches

### 1. Hello World (`hello_world/hello_world.ino`)
- Basic "Hello World" program
- Prints messages every 2 seconds
- Blinks built-in LED with each message
- Shows uptime counter

### 2. Sender (`sender/sender.ino`)
- Designed for the transmitting board
- Sends messages every 3 seconds
- Flashes LED 3 times per transmission
- Ready for LoRa module integration

### 3. Receiver (`receiver/receiver.ino`)
- Designed for the receiving board  
- Heartbeat every 5 seconds
- Single LED flash for heartbeat
- Ready for LoRa module integration

## Usage Workflow

### 1. Compile a Sketch

```bash
# Compile Hello World
arduino-cli compile --fqbn Seeeduino:samd:seeed_XIAO_m0 hello_world

# Compile Sender
arduino-cli compile --fqbn Seeeduino:samd:seeed_XIAO_m0 sender

# Compile Receiver  
arduino-cli compile --fqbn Seeeduino:samd:seeed_XIAO_m0 receiver
```

### 2. Find Connected Boards

```bash
# List all connected boards
arduino-cli board list

# Should show something like:
# Port                            Protocol Type        Board Name FQBN Core
# /dev/cu.usbmodem101             serial   Serial Port Seeeduino XIAO Seeeduino:samd:seeed_XIAO_m0
```

### 3. Upload to Board

```bash
# Upload Hello World to first board
arduino-cli upload -p /dev/cu.usbmodem101 --fqbn Seeeduino:samd:seeed_XIAO_m0 hello_world

# Upload Sender to first board
arduino-cli upload -p /dev/cu.usbmodem101 --fqbn Seeeduino:samd:seeed_XIAO_m0 sender

# Upload Receiver to second board (replace port as needed)
arduino-cli upload -p /dev/cu.usbmodem102 --fqbn Seeeduino:samd:seeed_XIAO_m0 receiver
```

### 4. Monitor Serial Output

```bash
# Monitor serial output from first board
arduino-cli monitor -p /dev/cu.usbmodem101 -c baudrate=115200

# Monitor in separate terminal for second board
arduino-cli monitor -p /dev/cu.usbmodem102 -c baudrate=115200
```

## Expected Output

### Hello World Sketch
```
=== XIAO SAMD21 Hello World ===
Board initialized successfully!
Compiled: Jan  1 2024 12:00:00
Starting main loop...
Hello World #1 - Uptime: 2 seconds
Hello World #2 - Uptime: 4 seconds
Hello World #3 - Uptime: 6 seconds
...
```

### Sender Sketch
```
=== XIAO SAMD21 Sender ===
Board initialized as SENDER
Compiled: Jan  1 2024 12:00:00
Starting transmission loop...
SENDER: Transmitting message #1 at 3 seconds
SENDER: Transmitting message #2 at 6 seconds
SENDER: Transmitting message #3 at 9 seconds
...
```

### Receiver Sketch
```
=== XIAO SAMD21 Receiver ===
Board initialized as RECEIVER
Compiled: Jan  1 2024 12:00:00
Waiting for messages...
RECEIVER: Heartbeat #1 - Listening at 5 seconds
RECEIVER: Heartbeat #2 - Listening at 10 seconds
RECEIVER: Heartbeat #3 - Listening at 15 seconds
...
```

## LED Behavior

- **Hello World**: Single quick flash every 2 seconds
- **Sender**: Triple flash every 3 seconds (indicates transmission)
- **Receiver**: Single short flash every 5 seconds (heartbeat)

## Troubleshooting

### Board Not Detected
1. Ensure USB-C cable is connected properly
2. Try a different USB-C cable (some are power-only)
3. Check if board appears in system: `ls /dev/cu.*`
4. Try pressing reset button twice quickly to enter bootloader mode

### Compilation Errors
1. Verify board support is installed: `arduino-cli core list`
2. Update packages: `arduino-cli core update-index`
3. Check sketch syntax in Arduino IDE if needed

### Upload Failures
1. Ensure correct port is specified
2. Try entering bootloader mode (double-tap reset)
3. Close serial monitor before uploading
4. Check that FQBN is correct: `Seeeduino:samd:seeed_XIAO_m0`

## Next Steps - LoRa Integration

This project is prepared for adding LoRa radio modules:

1. **Hardware**: Connect LoRa modules (e.g., RFM95W) to SPI pins
2. **Libraries**: Install LoRa library: `arduino-cli lib install "LoRa"`  
3. **Code**: Modify sender.ino and receiver.ino to use LoRa instead of serial output
4. **Testing**: Use the established serial monitoring to debug LoRa communication

## Board Specifications

**Seeed Studio XIAO SAMD21:**
- Microcontroller: SAMD21G18A (ARM Cortex-M0+ 32bit 48MHz)
- Flash Memory: 256KB
- SRAM: 32KB
- GPIO: 11 pins
- Interfaces: UART, I2C, SPI
- Power: 5V/3.3V compatible
- Size: 20×17.5×3.5mm

## Useful Commands Reference

```bash
# List available boards
arduino-cli board listall | grep -i xiao

# List installed cores  
arduino-cli core list

# List installed libraries
arduino-cli lib list

# Search for libraries
arduino-cli lib search lora

# Install library
arduino-cli lib install "library-name"

# Get board details
arduino-cli board details Seeeduino:samd:seeed_XIAO_m0
```