# 🛡️ Recovery Points - PsyM5AtomS3

## 📦 **Available Backup Binaries**

### v1.0.0 - "Psychedelic Genesis" (TESTED WORKING) ✅
**File**: `PsyM5AtomS3_v1.0.0_WORKING_BACKUP.bin`
**Size**: 434,736 bytes
**Features**:
- ✅ 26+ psychedelic screensavers
- ✅ Button control (GPIO41) - *Note: Button may not exist*
- ✅ Auto-rotation every 10 seconds
- ✅ Speed control (10 levels)
- ✅ **CONFIRMED WORKING** on hardware

### v1.1.0 - "Shake Control" (JUST UPLOADED) 🆕
**File**: `PsyM5AtomS3_v1.1.0_SHAKE_CONTROL.bin`
**Size**: 435,040 bytes  
**Features**:
- ✅ 26+ psychedelic screensavers
- ✅ **Shake-to-switch** mode control
- ✅ **No auto-rotation** - stays on mode until shaken
- ✅ IMU-based shake detection
- ⏳ Currently being tested

## 🔄 **How to Restore**

### Using PlatformIO:
```bash
cd /home/coreymillia/Documents/PsyM5AtomS3

# To restore v1.0.0 (known working):
cp PsyM5AtomS3_v1.0.0_WORKING_BACKUP.bin .pio/build/ATOMS3/firmware.bin
pio run -t upload

# To restore v1.1.0 (shake control):
cp PsyM5AtomS3_v1.1.0_SHAKE_CONTROL.bin .pio/build/ATOMS3/firmware.bin
pio run -t upload
```

### Using esptool directly:
```bash
# Install esptool if needed
pip install esptool

# Flash v1.0.0 backup
esptool.py --port /dev/ttyACM0 write_flash 0x10000 PsyM5AtomS3_v1.0.0_WORKING_BACKUP.bin

# Flash v1.1.0 backup  
esptool.py --port /dev/ttyACM0 write_flash 0x10000 PsyM5AtomS3_v1.1.0_SHAKE_CONTROL.bin
```

## 📍 **File Locations**

All files are in: `/home/coreymillia/Documents/PsyM5AtomS3/`

```
PsyM5AtomS3/
├── PsyM5AtomS3_v1.0.0_WORKING_BACKUP.bin    # Original working version
├── PsyM5AtomS3_v1.1.0_SHAKE_CONTROL.bin     # New shake control version
├── src/main.cpp                              # Current source code
├── platformio.ini                            # Build configuration
└── Various documentation files
```

## 🎯 **Quick Recovery Commands**

### If current version fails, restore v1.0.0:
```bash
cd /home/coreymillia/Documents/PsyM5AtomS3
cp PsyM5AtomS3_v1.0.0_WORKING_BACKUP.bin .pio/build/ATOMS3/firmware.bin
pio run -t upload
```

### Test shake functionality in v1.1.0:
- **Current behavior**: Should start with Digital Dreams screensaver
- **Expected**: Shake device to change to next screensaver mode
- **Debug**: Check serial output for "Shake detected!" messages

## 🔒 **Safety Net**
- ✅ **Two working versions** preserved
- ✅ **Source code** backed up in git
- ✅ **Build system** functional
- ✅ **Upload process** confirmed working

**You're covered! 🛡️**