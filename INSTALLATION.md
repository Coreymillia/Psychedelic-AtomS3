# Installation Guide - PsyM5AtomS3

## Prerequisites

### Hardware Requirements
- M5AtomS3 device with 128x128 color LCD display
- USB-C cable for programming and power
- Computer with USB port

### Software Requirements
- PlatformIO IDE (recommended) or Arduino IDE
- USB drivers for ESP32-S3 (usually auto-installed)

## Installation Methods

### Method 1: PlatformIO (Recommended)

1. **Install PlatformIO**
   - Download and install [PlatformIO IDE](https://platformio.org/platformio-ide) or 
   - Install PlatformIO Core: `pip install platformio`

2. **Clone or Download Project**
   ```bash
   git clone <repository-url>
   cd PsyM5AtomS3
   ```

3. **Build and Upload**
   ```bash
   pio run -t upload
   ```

### Method 2: Arduino IDE

1. **Install Arduino IDE**
   - Download from [arduino.cc](https://www.arduino.cc/en/software)

2. **Install ESP32 Board Package**
   - Go to File > Preferences
   - Add this URL to Additional Boards Manager URLs:
     `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Go to Tools > Board > Boards Manager
   - Search for "ESP32" and install "esp32 by Espressif"

3. **Install Required Libraries**
   - Go to Tools > Manage Libraries
   - Install these libraries:
     - M5GFX by M5Stack
     - M5Unified by M5Stack

4. **Configure Board Settings**
   - Board: "ESP32S3 Dev Module"
   - Upload Speed: 921600
   - USB Mode: "Hardware CDC and JTAG"
   - USB CDC On Boot: "Enabled"
   - USB Firmware MSC On Boot: "Disabled"
   - USB DFU On Boot: "Disabled"
   - Upload Mode: "UART0 / Hardware CDC"
   - CPU Frequency: "240MHz (WiFi)"
   - Flash Mode: "DIO"
   - Flash Size: "8MB (64Mb)"
   - Partition Scheme: "8M Flash (3MB APP/1.5MB SPIFFS)"
   - Core Debug Level: "None"
   - PSRAM: "Disabled"

5. **Upload Code**
   - Open `src/main.cpp` in Arduino IDE
   - Select correct COM port under Tools > Port
   - Click Upload button

## Post-Installation

### Controls
- **Single Button Press**: Change screensaver mode manually
- **Long Press (1 sec)**: Adjust animation speed (1-10 levels)
- **Auto Mode**: Screensaver changes automatically every 10 seconds

### Troubleshooting

**Upload Issues:**
- Make sure the AtomS3 is in download mode (press and hold button while connecting USB)
- Check COM port selection
- Try different USB cable
- Verify driver installation

**Display Issues:**
- Check display connections
- Verify 128x128 display compatibility
- Try adjusting brightness in code if needed

**Performance Issues:**
- Lower frame rate by increasing delay in main loop
- Reduce number of particles/elements in effects
- Adjust speed level to lower setting

### Customization

You can customize the screensavers by:
- Modifying colors in the color definitions section
- Adjusting animation parameters in individual screensaver functions
- Changing auto-switching interval (`modeChangeInterval`)
- Adding new screensaver modes

## Support

For issues, improvements, or contributions, please check the project documentation or create an issue in the repository.