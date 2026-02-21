/**
 * @file config.h
 * @brief Hardware configuration and pin assignments for TripleT Flight Hardware Test
 * @date 2025-11-16
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ============================================================================
// FIRMWARE VERSION
// ============================================================================
#define FW_VERSION "1.0.0"
#define FW_DATE "2025-11-16"

// ============================================================================
// SERIAL CONFIGURATION
// ============================================================================
#define SERIAL_BAUD 115200
#define SERIAL_TIMEOUT 5000  // milliseconds

// ============================================================================
// I2C CONFIGURATION
// ============================================================================
#define I2C_SPEED 400000  // 400 kHz standard mode

// I2C Bus Count (Teensy 4.1 has Wire, Wire1, Wire2)
#define I2C_BUS_COUNT 3

// I2C Sensor Addresses
#define ICM20948_ADDR_PRIMARY 0x68
#define ICM20948_ADDR_ALTERNATE 0x69

#define KX134_ADDR_PRIMARY 0x1E
#define KX134_ADDR_ALTERNATE 0x1F

#define MS5611_ADDR_PRIMARY 0x76
#define MS5611_ADDR_ALTERNATE 0x77

// u-blox GPS I2C Address (some modules support I2C interface)
#define GPS_I2C_ADDR 0x42

// ============================================================================
// PIN ASSIGNMENTS
// ============================================================================

// NeoPixel LED
#define NEOPIXEL_PIN 2
#define NEOPIXEL_COUNT 2

// Buzzer (PWM)
#define BUZZER_PIN 9

// Pyro Channels (Digital outputs - SAFETY: continuity check only)
#define PYRO_CHANNEL_1 2
#define PYRO_CHANNEL_2 3

// Servo PWM Outputs
#define SERVO_PIN_1 20
#define SERVO_PIN_2 21
#define SERVO_PIN_3 23

// SD Card (SDIO interface - Teensy 4.1 native)
#define SD_CS_PIN BUILTIN_SDCARD

// GPS Configuration (SPI or I2C)
#define GPS_USE_SPI 1           // 0 = I2C, 1 = SPI
#define GPS_SPI_CS_PIN 10       // Chip select pin for SPI
#define GPS_SPI_SPEED 4000000   // SPI clock speed (4MHz)

// ============================================================================
// SENSOR CONFIGURATION
// ============================================================================

// ICM-20948 9-DOF IMU
#define ICM20948_SAMPLE_COUNT 50
#define ICM20948_ACQUISITION_DELAY 100 // ms
#define ICM20948_TIMEOUT 2000  // ms

// KX134 High-G Accelerometer
#define KX134_SAMPLE_COUNT 50
#define KX134_ACQUISITION_DELAY 100 // ms
#define KX134_TIMEOUT 2000  // ms

// MS5611 Barometric Pressure
#define MS5611_SAMPLE_COUNT 5
#define MS5611_TIMEOUT 2000  // ms

// u-blox GPS
#define GPS_SAMPLE_COUNT 3
#define GPS_WARMUP_TIME 3000   // ms - time to acquire first fix
#define GPS_TIMEOUT 5000       // ms per sample
#define GPS_LONG_TEST_TIMEOUT 900000 // 15 minutes

// ============================================================================
// TEST CONFIGURATION
// ============================================================================

#define TEST_TIMEOUT 5000  // Global timeout per test (ms)
#define COMPONENT_TIMEOUT 2000  // Per-component timeout (ms)

// SD Card test
#define SD_TEST_FILENAME "test_YYYYMMDD_HHMMSS.txt"
#define REPORT_FILENAME "TEST_REPORT_YYYYMMDD_HHMMSS.md"

// ============================================================================
// LED FEEDBACK COLORS (RGB)
// ============================================================================

#define LED_COLOR_OFF    {0, 0, 0}
#define LED_COLOR_RED    {255, 0, 0}
#define LED_COLOR_GREEN  {0, 255, 0}
#define LED_COLOR_BLUE   {0, 0, 255}
#define LED_COLOR_YELLOW {255, 255, 0}
#define LED_COLOR_WHITE  {255, 255, 255}

// ============================================================================
// BUZZER TONES
// ============================================================================

#define TONE_PASS 1000      // Hz
#define TONE_FAIL 300       // Hz
#define TONE_ALERT 1500     // Hz
#define DURATION_BEEP 200   // ms
#define DURATION_LONG 500   // ms

// ============================================================================
// SERVO CONFIGURATION
// ============================================================================

#define SERVO_MIN_PWM 1000   // microseconds
#define SERVO_MAX_PWM 2000   // microseconds
#define SERVO_MID_PWM 1500   // microseconds

// ============================================================================
// I2C BUS SCANNING
// ============================================================================

#define I2C_SCAN_START 0x00
#define I2C_SCAN_END 0x7F

// ============================================================================
// REPORT GENERATION
// ============================================================================

#define INCLUDE_DETAILED_READINGS true
#define INCLUDE_RAW_DATA true
#define INCLUDE_RECOMMENDATIONS true

// ============================================================================
// DATA STRUCTURES
// ============================================================================

struct TestResult {
    const char* component_name;
    bool detected;
    bool passed;
    const char* error_message;
    uint32_t test_duration_ms;
};

struct I2CDevice {
    uint8_t address;
    const char* name;
    bool detected;
};

#endif  // CONFIG_H

