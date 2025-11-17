# TripleT Flight Hardware Test

**Project Status:** Core Architecture Complete - Initial Development Phase

**Test Suite Firmware Version:** 1.0.0

This is a **standalone hardware testing and validation firmware** for the TripleT Flight Platform. It runs on a Teensy 4.1 microcontroller and provides comprehensive testing of all hardware components without requiring the main flight firmware.

## Quick Start

```bash
git clone https://github.com/YOUR_USERNAME/TripleT-Flight-Hardware-Test.git
cd TripleT-Flight-Hardware-Test

# Install dependencies using PlatformIO
pio install

# Build the firmware
pio run -e teensy41

# Upload to Teensy 4.1
pio run -e teensy41 --target upload

# Monitor serial output
pio device monitor -b 115200
```

## Project Overview

### Purpose

This firmware provides a complete hardware validation system for the TripleT Flight Computer platform. It:

- ✅ Automatically detects all connected hardware
- ✅ Runs comprehensive tests on each component
- ✅ Provides real-time feedback via LEDs and buzzer
- ✅ Generates detailed markdown reports
- ✅ Offers interactive menu for selective testing
- ✅ Completes full test pass in ~15-25 seconds

### Hardware Components Tested

| Component | Interface | Status | Notes |
|-----------|-----------|--------|-------|
| ICM-20948 | I2C (0x68/0x69) | ✓ Supported | 9-DOF IMU (Accel, Gyro, Magnetometer) |
| KX134 | I2C (0x1E/0x1F) | ✓ Supported | High-G Accelerometer |
| MS5611 | I2C (0x76/0x77) | ✓ Supported | Barometric Pressure & Altitude |
| u-blox GPS | Serial1 (UBX) | ✓ Supported | GNSS/GPS receiver |
| SD Card | SDIO | ✓ Supported | Data logging & report storage |
| NeoPixel LEDs | Digital (Pin 2) | ✓ Supported | WS2812B addressable LEDs |
| Buzzer | PWM (Pin 9) | ✓ Supported | Audio feedback |
| Pyro Channels | Digital (Pins 2, 3) | ✓ Supported | Continuity check (NO firing) |
| Servo Outputs | PWM (Pins 20, 21, 23) | ✓ Supported | PWM signal generation |

## Firmware Architecture

### Four-Phase Operation

#### Phase 1: Hardware Detection & Initialization
- I2C bus scan (0x00-0x7F address range)
- Sensor address mapping and verification
- Serial port enumeration
- Digital I/O pin verification
- Real-time detection feedback via LEDs/Buzzer

**Output:** Detection summary printed to serial console

#### Phase 2: Automatic Test Suite
- Single comprehensive pass through all detected hardware
- Collects 5-10 samples per sensor for averaging
- **Reports raw sensor data without validation**
- **Tests pass if sensors communicate successfully**
- Real-time data display + visual/audio feedback
- Error handling with safe fallback

**Output:** Real-time serial feedback + visual/audio feedback  
**Note:** Firmware reports what sensors read - user interprets values based on test conditions

#### Phase 3: Report Generation
- ✅ **IMPLEMENTED:** Creates timestamped markdown format reports
- ✅ **IMPLEMENTED:** Includes live sensor readings from all components
- ✅ **IMPLEMENTED:** Full test results with PASS/FAIL status
- ✅ **IMPLEMENTED:** Real-time sensor data sampling (no re-testing needed)
- ✅ **IMPLEMENTED:** Orientation-independent validation documentation
- 🔲 **TODO:** SD card write support (currently outputs to serial)

**Current Output:** Full markdown report to serial console  
**Future Output:** `TEST_REPORT_HHhMMmSSs.md` on SD card

#### Phase 4: Interactive Menu System
- ✅ **IMPLEMENTED:** Re-run full test suite
- ✅ **IMPLEMENTED:** Test individual components selectively  
- ✅ **IMPLEMENTED:** View report summary (Menu Option 4)
- ✅ **IMPLEMENTED:** Generate comprehensive markdown report (Menu Option 5)
- 🔲 **TODO:** Continuous stress testing mode
- ✅ **IMPLEMENTED:** Safe exit with feedback

## Project Structure

```
TripleT-Flight-Hardware-Test/
├── src/
│   ├── hardware_test_main.cpp        # Main entry point & orchestrator
│   ├── config.h                      # Pin assignments, addresses, config
│   ├── test_state_machine.h/cpp      # Test state management
│   ├── test_utils.h/cpp              # Common utilities & helpers
│   ├── hardware_detection.h/cpp      # I2C scan & hardware enumeration
│   ├── menu_system.h/cpp             # Interactive menu interface
│   │
│   ├── sensor_tests/
│   │   ├── imu_test.h/cpp            # ICM-20948 9-DOF tests
│   │   ├── accelerometer_test.h/cpp  # KX134 tests (placeholder)
│   │   ├── barometer_test.h/cpp      # MS5611 tests (placeholder)
│   │   ├── gps_test.h/cpp            # u-blox GPS tests (placeholder)
│   │   ├── sd_test.h/cpp             # SD card tests (placeholder)
│   │   └── io_test.h/cpp             # NeoPixel, Buzzer, Pyro, Servo (placeholder)
│   │
│   └── output_handlers/
│       ├── serial_output.h/cpp       # Serial console formatting
│       ├── markdown_report.h/cpp     # Report generation (placeholder)
│       └── feedback_control.h/cpp    # LED & Buzzer control
│
├── platformio.ini                    # Build configuration
├── README.md                         # This file
├── LICENSE                           # MIT License
└── .gitignore                        # Git ignore rules
```

## Configuration

### Pin Assignments (config.h)

```cpp
// LEDs & Indicators
#define NEOPIXEL_PIN 2        // WS2812B LED strip
#define BUZZER_PIN 9          // Audio feedback

// Pyro Channels (safety: continuity only, NO firing)
#define PYRO_CHANNEL_1 2
#define PYRO_CHANNEL_2 3

// Servo Outputs (PWM)
#define SERVO_PIN_1 20
#define SERVO_PIN_2 21
#define SERVO_PIN_3 23

// Data Storage
#define SD_CS_PIN BUILTIN_SDCARD  // Teensy 4.1 native SD

// GPS Serial
#define GPS_SERIAL Serial1
#define GPS_BAUD 38400
```

### I2C Sensor Addresses

| Sensor | Primary | Alternate |
|--------|---------|-----------|
| ICM-20948 | 0x68 | 0x69 |
| KX134 | 0x1E | 0x1F |
| MS5611 | 0x76 | 0x77 |

All configurable in `config.h`

## Serial Output Format

All tests provide real-time feedback via serial console at 115200 baud:

```
[12:34:56] ✓ PASS - ICM-20948 9-DOF IMU (Initialized)
  Accelerometer: X=0.05G Y=-0.02G Z=0.98G
  Gyroscope: X=1.2°/s Y=-0.8°/s Z=0.3°/s
  Magnetometer: X=45µT Y=32µT Z=-18µT

[12:34:57] ✗ FAIL - u-blox GPS (No response timeout)
```

## LED Feedback Codes

| Color | Meaning |
|-------|---------|
| 🔵 Blue (Breathing) | Boot sequence / Idle |
| 🟡 Yellow (Rapid) | Scanning hardware |
| 🟢 Green (Pulse) | Test PASS |
| 🔴 Red (Blink) | Test FAIL |

## Buzzer Feedback Codes

| Pattern | Meaning |
|---------|---------|
| 1x short beep (200ms) | Test PASS |
| 2x short beeps (100ms) | Test FAIL |
| 3x short beeps | Scan complete |
| 2x long beeps (500ms) | Menu ready |

## Libraries Used

This project reuses the same sensor libraries as the main TripleT Flight Firmware:

```
- SparkFun ICM-20948 Arduino Library
- SparkFun u-blox GNSS Arduino Library
- Rob Tillaart MS5611
- SparkFun KX13X Arduino Library
- Adafruit NeoPixel
- SdFat
- Teensy PWMServo
```

All configured in `platformio.ini`

## Reporting Features

### View Report (Menu Option 4)
Quick summary of system status:
- System uptime
- Total components detected
- Pass/fail counts
- Individual component status list

### Generate Report (Menu Option 5)
Comprehensive markdown report with live sensor data:

#### ICM-20948 IMU
- 3-axis accelerometer (G)
- 3-axis gyroscope (°/s)
- 3-axis magnetometer (µT)
- Calculated acceleration magnitude (orientation-independent)

#### KX134 High-G Accelerometer
- 3-axis acceleration data (±16G range)
- Magnitude calculation
- Current orientation-independent validation

#### MS5611 Barometer
- Pressure reading (Pa and mbar)
- Temperature (°C)
- Calculated altitude (meters, sea level reference)

#### GPS Module
- Position data notes
- Satellite count and fix status
- Cold start time warnings

#### SD Card & I/O Systems
- SD card operation test results
- NeoPixel LED status
- Buzzer functionality
- Pyro channel continuity
- Servo signal generation

**Important Notes Documented:**
- **No value validation** - raw sensor data reported as-is
- Works in any orientation or test condition
- User interprets readings based on their specific setup
- GPS cold start considerations (up to 30 minutes)
- Standard atmosphere altitude calculations (informational)

## Development Roadmap

### ✅ Completed (v1.0.0)
- [x] Project structure and configuration
- [x] Hardware detection module (I2C scanning, GPS detection)
- [x] State machine framework
- [x] Serial output formatting with banners
- [x] LED and buzzer feedback system
- [x] **Full menu system implementation**
- [x] **ICM-20948 IMU test with real sensor data**
- [x] **KX134 accelerometer test with real sensor data**
- [x] **MS5611 barometer test with real sensor data**
- [x] **GPS test with u-blox library integration**
- [x] **SD card test framework**
- [x] **I/O testing (NeoPixels, Buzzer, Pyro, Servos)**
- [x] **Comprehensive markdown report generation**
- [x] **No value validation - raw data reporting only**
- [x] **View report summary feature**
- [x] **Individual component testing**
- [x] Main entry point and orchestration

### 🔄 In Progress
- [ ] SD card file write support (report currently to serial)
- [ ] Stress test mode implementation
- [ ] GPS position data caching and display in reports

### ⏳ Planned
- [ ] RTC integration for absolute timestamping
- [ ] Test result SD card storage and retrieval
- [ ] Report history browsing
- [ ] Advanced diagnostics and logging
- [ ] Firmware update mechanism

## Testing Guidelines

### Initial Setup

1. Connect Teensy 4.1 to computer via USB
2. Ensure all sensors are properly connected
3. Load and upload firmware via PlatformIO
4. Open serial monitor at 115200 baud

### Expected Output

```
╔════════════════════════════════════════════════════╗
║  TRIPLET FLIGHT HARDWARE TEST FIRMWARE             ║
║  Version: 1.0.0                            ║
╚════════════════════════════════════════════════════╝

Initializing hardware...

========================================
HARDWARE DETECTION STARTING...
========================================

[SCAN] I2C Bus...
Found device at 0x68
Found device at 0x1E
[SCAN] Serial Ports for GPS...
[SCAN] SD Card...
[SCAN] Digital I/O...

========================================
DETECTION RESULTS:
========================================

ICM-20948 IMU:         ✓ FOUND
  Address: 0x68
KX134 Accelerometer:   ✓ FOUND
  Address: 0x1E
MS5611 Barometer:      ✗ NOT FOUND
u-blox GPS:            ✗ NOT FOUND
SD Card:               ✓ FOUND
...
```

### Troubleshooting

| Issue | Cause | Solution |
|-------|-------|----------|
| Sensor not detected | Wrong I2C address | Check jumpers on sensor board |
| Serial data corruption | Baud rate mismatch | Verify 115200 baud in monitor |
| GPS not responding | Serial port conflict | Check Serial1 connections |
| LED not lighting | Pin assignment wrong | Verify NEOPIXEL_PIN in config.h |

## Safety Notes

### ⚠️ Pyro Channel Safety

Pyro channels are tested for **continuity ONLY** - no actual firing occurs. This is a critical safety feature to prevent accidental deployment. Testing consists of:

- Verifying pins can be configured as outputs
- Reading safe continuity check signals
- NO PWM signals or arming sequences

### Servo Testing

Servo tests verify:
- PWM signal generation
- Pulse width within safe range (1000-2000µs)
- Smooth transitions
- NO actual servo movements in this test phase

## Performance Metrics

- **I2C Bus Scan:** ~2-3 seconds
- **Per-Sensor Test:** ~1-2 seconds
- **Full Test Pass:** ~15-25 seconds (varies with hardware detected)
- **Memory Usage:** ~15KB RAM
- **Flash Usage:** ~100KB (varies with libraries)

## Reporting

Test results are saved to SD card as markdown files for easy sharing and documentation:

**Filename format:** `TEST_REPORT_YYYYMMDD_HHMMSS.md`

**Report structure:**
```markdown
# Hardware Test Report
**Date:** 2025-11-16 14:32:15
**Firmware Version:** v1.0

## Hardware Detection
| Component | Address | Status |
|-----------|---------|--------|
| ICM-20948 | 0x68 | ✓ Detected |

## Detailed Results
### ICM-20948 9-DOF IMU
**Status:** ✓ PASS
**Readings:**
- Accel: X=0.05G, Y=-0.02G, Z=0.98G
...
```

## Contributing

Contributions welcome! Please:

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

See individual source files for TODO comments on pending implementations.

## License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

You are free to:
- ✅ Use for commercial purposes
- ✅ Modify the code
- ✅ Distribute the code
- ✅ Private use

The only requirement is to include a copy of the license and copyright notice.

## Support

For issues, questions, or feature requests:

1. Check the [Troubleshooting](#troubleshooting) section
2. Review existing issues on GitHub
3. Open a new issue with detailed description

## Related Projects

- **TripleT Flight Firmware:** [madmonkey71/TripleT-Flight-Firmware](https://github.com/madmonkey71/TripleT-Flight-Firmware)

---

**Last Updated:** 2025-11-16
**Maintainer:** Matt Monckton
