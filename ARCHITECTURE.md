# TripleT Hardware Test Firmware - Architecture Documentation

## Overview

The TripleT Hardware Test Firmware is a comprehensive, modular embedded system for testing all components of the TripleT Flight Platform on a Teensy 4.1 microcontroller. The firmware operates independently from the main flight system but reuses the same sensor libraries for consistency.

## Design Philosophy

### Key Principles

1. **Modularity**: Each component test is completely independent and can be run selectively
2. **Reusability**: Common testing patterns extracted to utilities for code reuse
3. **Graceful Degradation**: Missing hardware doesn't break the system; tests are skipped
4. **Safety-First**: No dangerous operations (pyro testing is continuity-only)
5. **User-Friendly**: Real-time feedback via LEDs, buzzer, and formatted serial output
6. **Standalone**: No dependencies on main flight firmware

## Architecture Layers

```
┌─────────────────────────────────────────────────────────┐
│ INTERACTIVE MENU SYSTEM (menu_system.cpp)               │
│ - Re-run all tests                                       │
│ - Selective component testing                           │
│ - Stress test mode                                       │
│ - Report management                                      │
└────────────────┬────────────────────────────────────────┘
                 │
┌─────────────────┴────────────────────────────────────────┐
│ TEST ORCHESTRATOR (hardware_test_main.cpp)              │
│ - Phase 1: Hardware detection                           │
│ - Phase 2: Automatic test suite                         │
│ - Phase 3: Report generation                            │
│ - Phase 4: Menu activation                              │
└────────────────┬────────────────────────────────────────┘
                 │
┌─────────────────┴──────────────────────────────────────────────────────┐
│                    TEST EXECUTION LAYER                               │
├──────────────────────┬──────────────────────┬──────────────────────────┤
│ SENSOR TESTS         │ I/O TESTS           │ UTILITIES                 │
│ - imu_test.cpp       │ - io_test.cpp       │ - test_utils.cpp          │
│ - accel_test.cpp     │ (NeoPixel, Buzzer)  │ - I2C scanning            │
│ - baro_test.cpp      │ (Pyro safe tests)   │ - Common patterns         │
│ - gps_test.cpp       │ (Servo testing)     │ - Data processing         │
│ - sd_test.cpp        │                     │                           │
└──────────────────────┴──────────────────────┴──────────────────────────┘
                 │
┌─────────────────┴────────────────────────────────────────┐
│ OUTPUT HANDLERS & STATE MANAGEMENT                      │
├──────────────────────┬──────────────────────────────────┤
│ serial_output.cpp    │ test_state_machine.cpp           │
│ - Timestamp format   │ - State transitions              │
│ - Result formatting  │ - Component status tracking      │
│ - Menu display       │ - Pass/fail counting             │
│                      │                                   │
│ feedback_control.cpp │ hardware_detection.cpp           │
│ - LED sequences      │ - I2C bus enumeration            │
│ - Buzzer patterns    │ - Sensor identification          │
│ - User feedback      │ - Address mapping                │
└──────────────────────┴──────────────────────────────────┘
                 │
┌─────────────────┴────────────────────────────────────────┐
│ HARDWARE ABSTRACTION LAYER                              │
│ - Wire (I2C)                                             │
│ - Serial (UART)                                          │
│ - GPIO (Digital I/O)                                     │
│ - PWM (Servo/Buzzer)                                     │
│ - SdFat (SD card)                                        │
│ - NeoPixel (LED strip)                                   │
└─────────────────────────────────────────────────────────┘
```

## Core Components

### 1. Configuration Layer (config.h)

**Purpose**: Centralized configuration for all hardware mappings and settings

**Contents**:
- Pin assignments for all peripherals
- I2C sensor addresses (primary and alternate)
- Timing parameters and timeouts
- Color and tone definitions
- Data structures for test results

**Example**:
```cpp
#define NEOPIXEL_PIN 2
#define BUZZER_PIN 9
#define ICM20948_ADDR_PRIMARY 0x68
#define TEST_TIMEOUT 5000
```

### 2. State Machine (test_state_machine.h/cpp)

**Purpose**: Centralized state and result tracking

**States**:
- `STATE_BOOT` - Initialization
- `STATE_SCANNING` - Hardware detection
- `STATE_TESTING` - Test execution
- `STATE_REPORT` - Report generation
- `STATE_MENU` - Interactive menu
- `STATE_COMPLETION` - Tests complete
- `STATE_ERROR` - Error condition

**Features**:
- Per-component status tracking (detected, tested, passed, errors)
- Pass/fail counting
- State transition logging

### 3. Hardware Detection (hardware_detection.h/cpp)

**Purpose**: Automatic discovery of connected hardware

**Scanning Methods**:

| Hardware | Method | Timeout |
|----------|--------|---------|
| I2C Sensors | Address scanning (0x00-0x7F) | Per address |
| GPS | UBX protocol ping | 500ms |
| SD Card | Filesystem check | 1000ms |
| Digital I/O | Pin configuration | Immediate |

**Output**: `DetectedHardware` struct with all connected devices

### 4. Sensor Test Modules

**Architecture**: Each sensor has identical structure:

```
sensor_test.h                    sensor_test.cpp
├── runTest()                    ├── runTest() - main orchestrator
├── detect()                     ├── initialize() - sensor setup
└── Private methods              ├── readData() - get readings
                                 ├── validate() - range check
                                 └── Private helpers
```

**Example - ICM-20948**:

```cpp
class IMUTest {
public:
    static TestStatus runTest(uint8_t i2c_address);
    static bool detect(uint8_t& address);
private:
    static bool initialize(uint8_t address);
    static bool readAccelerometer(float& x, float& y, float& z);
    static bool readGyroscope(float& x, float& y, float& z);
    static bool readMagnetometer(float& x, float& y, float& z);
};
```

**Test Flow**:
1. Detection phase (device present?)
2. Initialization phase (can configure?)
3. Reading phase (collect samples)
4. Validation phase (in expected range?)
5. Reporting phase (format results)

### 5. Output Handlers

#### Serial Output (serial_output.h/cpp)

Formatted console output with timestamps:
- Banner and headers
- Test results with pass/fail indicators
- Sensor readings with units
- Error messages
- Summary statistics
- Menu display

#### Feedback Control (feedback_control.h/cpp)

User feedback via physical outputs:

**LEDs** (NeoPixel):
- Off, Red, Green, Blue, Yellow
- Pulse, Breathing, Blink sequences
- Coordinated with test status

**Buzzer** (PWM tone):
- Pass beep (200ms @ 1000Hz)
- Fail double-beep (100ms @ 300Hz each)
- Alert tone (continuous)
- Sequence patterns

**Feedback Patterns**:
- Boot: Breathing blue
- Scan: Rapid yellow pulses
- Pass: Green pulse + beep
- Fail: Red blink + double beep
- Complete: Green sweep + triple beep

### 6. Test Utilities (test_utils.h/cpp)

**Common Functions**:
- I2C bus scanning and device detection
- Timestamp formatting
- Console output formatting
- Statistics calculation (average, min, max)
- Value mapping and scaling
- Timeout handling

### 7. Menu System (menu_system.h/cpp)

**Options**:
1. Re-run all tests
2. Test individual component
3. Stress test (continuous)
4. View last report
5. Generate new report
6. Exit

**Features**:
- Input validation
- Navigation between options
- Result display
- Report management

### 8. Main Orchestrator (hardware_test_main.cpp)

**Setup Phase**:
1. Initialize Serial at 115200 baud
2. Print startup banner
3. Initialize LED/buzzer feedback
4. Initialize hardware (I2C, Serial, GPIO)
5. Scan for connected hardware
6. Display detection results

**Test Phase**:
1. Call each sensor test sequentially
2. Track pass/fail status
3. Provide real-time feedback
4. Generate results summary

**Menu Phase**:
1. Display interactive menu
2. Handle user selections
3. Execute requested tests/reports
4. Loop until exit selected

## Data Flow

### Startup Sequence

```
setup() 
  ├── Serial.begin(115200)
  ├── FeedbackControl::initialize()
  ├── HardwareDetector::initialize()
  ├── DetectedHardware hw = HardwareDetector::scanAllHardware()
  │   ├── scanI2CBus()
  │   ├── detectGPS()
  │   ├── detectSDCard()
  │   └── detectDigitalIO()
  ├── runInitialTestPass()
  │   ├── For each detected component:
  │   │   ├── [Sensor]Test::runTest()
  │   │   └── state_machine.setComponentStatus()
  │   └── printTestSummary()
  ├── MenuSystem::run(state_machine)
  └── loop()
```

### Test Execution Flow

```
[Sensor]Test::runTest(address)
  ├── FeedbackControl::feedbackTestStart()
  ├── initialize(address)
  │   └── TestUtils::isI2CDevicePresent()
  ├── For each sample (5-10 times):
  │   ├── readAccelerometer/Gyro/Mag()
  │   └── delay(50ms)
  ├── Calculate averages
  ├── Validate readings
  ├── SerialOutput::print results
  ├── FeedbackControl::feedbackTestPass/Fail()
  └── Return TestStatus
```

## Key Design Patterns

### 1. Singleton Pattern (Utility Classes)

All utility classes are non-instantiable with static methods:

```cpp
class TestUtils {
private:
    TestUtils();  // Private - prevent instantiation
public:
    static int scanI2CBus(uint8_t* addresses, int max_count);
    static bool isI2CDevicePresent(uint8_t address);
    // ... more static methods
};
```

### 2. State-Based Architecture

Tests advance through defined states with transitions:

```cpp
test_state_machine.setState(STATE_SCANNING);
// Perform scan
test_state_machine.setState(STATE_TESTING);
// Run tests
test_state_machine.setState(STATE_MENU);
```

### 3. Modular Test Structure

Each sensor test follows same pattern:
- Detect
- Initialize
- Read (multiple samples)
- Validate
- Report

### 4. Graceful Degradation

If hardware not detected, skip its tests:

```cpp
if (detected_hw.icm20948_detected) {
    TestStatus status = IMUTest::runTest(detected_hw.icm20948_addr);
    // ... process result
}
// Continue with next component regardless
```

### 5. Feedback Coordination

Tests provide feedback at three levels:

```
Serial Console      LED              Buzzer
Pass message    +   Green pulse  +   Beep
Fail message    +   Red blink    +   Double beep
```

## Timing Analysis

| Phase | Duration | Components |
|-------|----------|------------|
| Boot | ~500ms | Serial init, LED setup |
| I2C Scan | ~2-3s | 128 addresses tested |
| Per-Sensor Test | 1-2s | 5-10 samples @ 50ms |
| GPS Test | 3-5s | Warmup + acquisition |
| Full Pass (8 sensors) | 15-25s | Varies with detected hw |

**Optimization**: Parallel testing not implemented - serial approach used for clarity and simplicity. Can be optimized with state machines per component.

## Memory Usage

| Component | RAM | Flash |
|-----------|-----|-------|
| State Machine | ~2KB | ~1KB |
| Buffers (sensor data) | ~1KB | - |
| Strings/Constants | ~5KB | ~30KB |
| Libraries | ~10KB | ~70KB |
| **Total Estimate** | **~15KB** | **~100KB** |

Teensy 4.1 has 1MB RAM and 2MB Flash, so well within limits.

## Extension Points

### Adding a New Sensor

1. Create `src/sensor_tests/newsensor_test.h/cpp`
2. Implement `detect()` and `runTest()` functions
3. Add to `COMP_` enum in test_state_machine.h
4. Call in `hardware_test_main.cpp`

### Adding Output Formats

1. Create `src/output_handlers/format_name.h/cpp`
2. Implement output generation
3. Call from appropriate handler

### Adding Interactive Features

1. Extend menu options in `menu_system.cpp`
2. Add corresponding handler functions
3. Update menu display

## Testing Strategy

### Unit Testing
- Each sensor module tested independently
- Mock I2C responses for testing without hardware
- Timeout behavior verification

### Integration Testing
- Full hardware detection flow
- Menu navigation
- State transitions

### System Testing
- Full firmware build
- Load on actual Teensy 4.1
- All sensors connected
- Real-time feedback verification

## Future Enhancements

1. **RTC Integration**: Real timestamps instead of elapsed time
2. **EEPROM Storage**: Persistent test history
3. **Graphical Display**: LCD/OLED panel support
4. **Wireless Reporting**: Bluetooth/WiFi data upload
5. **Advanced Diagnostics**: Signal quality metrics
6. **Firmware Updates**: OTA capability
7. **Self-Diagnostics**: Internal health checks
8. **Calibration Data**: Sensor calibration storage

## Performance Optimization Opportunities

1. **Parallel Testing**: Use interrupt-driven state machines
2. **DMA**: Direct memory access for I2C/SPI
3. **Caching**: Store detection results
4. **Selective Testing**: Skip unavailable components faster
5. **Batch Reading**: Collect multiple sensor samples simultaneously

## Safety Considerations

### Pyro Channel Testing

✅ SAFE: Continuity verification only
❌ UNSAFE: PWM signals, arming sequences, firing commands

### Servo Testing

✅ SAFE: PWM generation verification
❌ UNSAFE: Actual servo movement without mechanical limits

### Power Management

- All I2C devices pull <100mA each
- Buzzer PWM current monitored
- NeoPixel current limited (max brightness capped)

---

**Document Version**: 1.0
**Last Updated**: 2025-11-16
**Firmware Version**: 1.0.0

