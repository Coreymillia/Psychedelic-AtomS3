# 💾 Source Code

## 🏗️ **PlatformIO Project Structure**

This folder contains the complete PlatformIO project for building the M5AtomS3 Psychedelic Screensavers.

```
Source/
├── src/main.cpp           # Main application with all 26+ screensavers
├── platformio.ini         # Build configuration for ESP32-S3
├── lib/                   # Project-specific libraries (empty)
├── include/               # Header files (empty)  
├── test/                  # Unit tests (empty)
└── .gitignore            # Git ignore patterns
```

## 🚀 **Quick Build & Upload**

### **PlatformIO (Recommended)**
```bash
# Navigate to this Source folder
cd Source/

# Build the project
pio run

# Build and upload to AtomS3
pio run -t upload

# Build, upload and monitor serial output
pio run -t upload -t monitor
```

### **Arduino IDE**
1. **Install Required Libraries:**
   - M5Unified (by M5Stack)
   - M5GFX (by M5Stack)

2. **Board Configuration:**
   - Board: "ESP32S3 Dev Module"
   - Upload Speed: 921600
   - USB Mode: "Hardware CDC and JTAG"  
   - USB CDC On Boot: "Enabled"
   - Flash Mode: "DIO"
   - Flash Size: "8MB (64Mb)"
   - Partition Scheme: "8M Flash (3MB APP/1.5MB SPIFFS)"

3. **Open & Upload:**
   - Open `src/main.cpp` in Arduino IDE
   - Select correct COM port
   - Click Upload

## 📝 **Source Code Overview**

### **main.cpp Structure** (726 lines)
```cpp
// Headers and configuration
#include <M5Unified.h>
#include <M5GFX.h>

// Display and control setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 128

// 26+ screensaver modes enumeration
enum ScreenSaverMode { ... }

// Shake detection using IMU
void setup() {
  M5.begin();
  // Initialize display, IMU, canvas
}

void loop() {
  // Check for shake to switch modes
  // Render current screensaver
  // Update canvas and display
}

// Individual screensaver implementations
void drawDigitalDreams() { ... }
void drawPlasmaWaves() { ... }
void drawJuliaSet() { ... }
// ... 26+ total effects
```

### **Key Components:**
- **Shake Detection**: IMU-based acceleration monitoring
- **Canvas Rendering**: M5Canvas double-buffered graphics  
- **Screensaver Engine**: 26+ unique visual effects
- **Mode Management**: Smooth switching between effects

## 🎨 **Adding New Screensavers**

### **Step 1: Add to Enum**
```cpp
enum ScreenSaverMode {
  // ... existing modes
  YOUR_NEW_MODE,
  MODE_COUNT
};
```

### **Step 2: Implement Function**
```cpp
void drawYourNewMode() {
  // Your screensaver code here
  // Use canvas.drawPixel(), canvas.drawLine(), etc.
  // Access time_counter for animation
  // Use speedMultipliers[speedLevel-1] for speed control
}
```

### **Step 3: Add to Switch Statement**
```cpp
switch (currentMode) {
  // ... existing cases
  case YOUR_NEW_MODE: drawYourNewMode(); break;
}
```

## 🔧 **Build Configuration**

### **platformio.ini Settings**
```ini
[env:ATOMS3]
platform = espressif32@5.3.0
framework = arduino
board = esp32-s3-devkitc-1
lib_deps = 
    m5stack/M5GFX@^0.1.4
    m5stack/M5Unified@^0.1.4
monitor_speed = 115200
upload_speed = 1500000
```

### **Memory Usage**
- **RAM**: 25,064 bytes (7.6% of 327,680 bytes)
- **Flash**: 434,649 bytes (13.0% of 3,342,336 bytes)
- **Performance**: ~20 FPS with optimized rendering

## 🎛️ **Customization Options**

### **Shake Sensitivity**
```cpp
const float shakeThreshold = 2.0; // Increase for less sensitive
const unsigned long shakeDebounceTime = 1000; // Cooldown in ms
```

### **Animation Speed**
```cpp
int speedLevel = 5; // Default 1-10 (currently not user-adjustable)
float speedMultipliers[10] = {0.1f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f, 1.3f, 1.6f, 2.0f, 2.5f};
```

### **Display Settings**
```cpp
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 128
// Canvas automatically matches these dimensions
```

### **Color Definitions**
```cpp
#define BLACK      0x0000
#define WHITE      0xFFFF
#define RED        0xF800
// ... add custom colors
```

## 🐛 **Debugging**

### **Serial Output**
The code includes debug messages:
```cpp
Serial.println("PsyM5AtomS3 - Psychedelic Screensavers Started!");
Serial.println("Shake detected! Mode changed to: X");
```

### **Monitor Commands**
```bash
# View serial output
pio device monitor

# Upload and monitor
pio run -t upload -t monitor
```

## 📊 **Performance Tips**

1. **Frame Rate**: Adjust `delay(50)` in main loop for different FPS
2. **Memory**: Use `canvas.readPixel()` sparingly - it's slow
3. **Calculations**: Pre-calculate constants outside loops
4. **Effects**: Use integer math when possible for speed

## 🔄 **Version History**

- **v1.1.0**: Shake control implementation
- **v1.0.0**: Original button control version  
- **Development**: Adapted from M5StickC Plus2 version

## ⚡ **Quick Development Cycle**

```bash
# Edit source code
nano src/main.cpp

# Build and test
pio run -t upload -t monitor

# Create new binary
pio run
cp .pio/build/ATOMS3/firmware.bin ../Binaries/custom_version.bin
```

## 📄 **License**

MIT License - Feel free to modify and distribute!

---

**Ready to build your own psychedelic masterpiece!** 🌈✨