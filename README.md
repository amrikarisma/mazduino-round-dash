# Mazduino DASH CANBus
Mazduino DASH CANBus is an ESP32-based project that enables communication using the CAN (Controller Area Network) protocol. This project is designed to read and display data from a vehicle's ECU using a CANBUS module with a 1.28inch round LCD display.

### Key Features:
- Communication with ECU using the CAN protocol.
- Real-time data display on 1.28" Round LCD GC9A01 240x240
- Configurable dashboard panels via web interface
- RPM circular graph visualization
- Support for multiple ECU parameters (RPM, MAP, TPS, etc.)
- Easy integration with other hardware.

## Hardware Requirements

### 1.28inch Round LCD Module GC9A01 240x240
This project uses a 1.28inch round LCD display with GC9A01 driver chip. The display provides 240x240 pixel resolution perfect for automotive dashboard applications.

**Display Specifications:**
- **Size**: 1.28 inch diagonal
- **Resolution**: 240 × 240 pixels
- **Driver**: GC9A01A
- **Interface**: SPI
- **Colors**: 65K RGB
- **Viewing Angle**: Full angle

### Pin Mapping (ESP32 to GC9A01 LCD)
The LCD module may have pin labels like SDA/SCL, but this display uses **SPI interface**, not I2C. Here's the correct pin mapping:

| LCD Pin Label | LCD Function | ESP32 Pin | Description |
|---------------|--------------|-----------|-------------|
| **VCC** | Power | 3.3V | Power supply (3.3V) | RED
| **GND** | Ground | GND | Ground connection | BLK
| **SCL** | SPI Clock | GPIO 18 | SPI Clock (SCLK) - *Not I2C SCL* | BLU
| **SDA** | SPI Data | GPIO 23 | SPI MOSI (Data) - *Not I2C SDA* | WHT
| **RES** | Reset | GPIO 4 | Display Reset | ORE
| **DC** | Data/Command | GPIO 2 | Data/Command selection | YEL
| **CS** | Chip Select | GPIO 15 | SPI Chip Select | GRN
| **BLK** | Backlight | GPIO 21 | Backlight control (optional) |

**⚠️ Important Notes:**
- Although labeled as **SDA/SCL** on the LCD, this display uses **SPI communication**, not I2C
- **SDA** = SPI MOSI (Master Out Slave In)
- **SCL** = SPI SCLK (Serial Clock)
- Make sure to connect 3.3V power, not 5V
- CS pin can be tied to GND if you're only using one SPI device

### CAN Module
- **MCP2515 CAN Module** or compatible
- Connected via SPI interface

### Photo
Showcasing the hardware used.

![Image Description](assets/mazduino-display-esp32-canbus-1.jpeg)
### Video
Demonstrating the device in real-world applications.

<video width="640" height="360" controls>
  <source src="assets/canbus-display.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>

## How to Buy a PCB?
- [Buy on Tokopedia](https://tk.tokopedia.com/ZSkFr6LX6/)
- [Visit Mazduino](https://www.mazduino.com)

## Software Setup

### PlatformIO Configuration
This project uses PlatformIO for building and uploading. The `platformio.ini` file is already configured for ESP32.

### TFT_eSPI Library Configuration
The project uses TFT_eSPI library with custom configuration for GC9A01. Make sure the library is configured correctly in your PlatformIO environment.

### Web Interface
The device creates a WiFi access point for configuration:
- **SSID**: ESP32-Access-Point
- **Password**: 123456789
- **IP**: 192.168.4.1

Access the web interface to configure dashboard panels and view real-time data.

### Dashboard Features
- **RPM Circular Graph**: Large central RPM display with customizable color zones
- **Configurable Panels**: Up to 8 data panels showing various ECU parameters
- **Vertical Indicators**: 3 configurable indicators in vertical layout
- **Splash Screen**: Custom mazduino logo on startup
- **Real-time Updates**: Live data from CAN bus

## References:
- [Haltech CAN ECU Broadcast Protocol](https://support.haltech.com/portal/en/kb/articles/haltech-can-ecu-broadcast-protocol)
- **[Image2CPP Tool](https://github.com/amrikarisma/image2cpp)** - Online tool for converting images to C/C++ arrays for embedded displays
