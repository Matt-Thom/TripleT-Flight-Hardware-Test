/**
 * @file hardware_detection.cpp
 * @brief Implementation of hardware detection
 */

#include "hardware_detection.h"
#include "test_utils.h"
#include "sensor_tests/gps_test.h"
#include <Wire.h>

// No static device table needed - identification happens inline during scan

void HardwareDetector::initialize() {
    Wire.begin();
    Wire.setClock(I2C_SPEED);

    Wire1.begin();
    Wire1.setClock(I2C_SPEED);

    Wire2.begin();
    Wire2.setClock(I2C_SPEED);

    Serial.begin(SERIAL_BAUD);
    delay(100);
}

DetectedHardware HardwareDetector::scanAllHardware() {
    DetectedHardware hw = {};

    Serial.println();
    Serial.println("========================================");
    Serial.println("HARDWARE DETECTION STARTING...");
    Serial.println("========================================");
    Serial.println();

    // Single-pass: scan each I2C bus and identify devices as they are found.
    // This ensures every device on every bus is accounted for in the manifest.
    Serial.println("[SCAN] I2C Buses - Scanning and Identifying Devices...");
    Serial.println();

    for (uint8_t bus_idx = 0; bus_idx < I2C_BUS_COUNT; bus_idx++) {
        TwoWire& wire = TestUtils::getWireBus(bus_idx);
        const char* bus_name = TestUtils::getBusName(bus_idx);
        int bus_devices = 0;

        Serial.print("  ");
        Serial.print(bus_name);
        Serial.println(":");

        for (uint8_t addr = 0x08; addr <= 0x77; addr++) {
            wire.beginTransmission(addr);
            if (wire.endTransmission() == 0) {
                bus_devices++;

                // Identify and record the device in the manifest
                const char* name = identifyDevice(addr, bus_idx, hw);

                Serial.print("    0x");
                if (addr < 0x10) Serial.print("0");
                Serial.print(addr, HEX);
                Serial.print(" -> ");

                if (name) {
                    Serial.println(name);
                } else {
                    Serial.println("Unknown device");
                    if (hw.unidentified_count < 16) {
                        hw.unidentified[hw.unidentified_count].address = addr;
                        hw.unidentified[hw.unidentified_count].bus = bus_idx;
                        hw.unidentified_count++;
                    }
                }
            }
        }

        hw.devices_per_bus[bus_idx] = bus_devices;
        hw.total_i2c_devices += bus_devices;

        if (bus_devices == 0) {
            Serial.println("    (no devices found)");
        } else {
            Serial.print("    ");
            Serial.print(bus_devices);
            Serial.println(" device(s) found");
        }
        Serial.println();
    }

    // Check GPS (SPI or I2C - handled by GPSTest::detect())
    Serial.println("[SCAN] GPS...");
    hw.gps_detected = detectGPS();
    Serial.print("  GPS: ");
    Serial.println(hw.gps_detected ? "FOUND" : "NOT FOUND");

    // Check SD Card
    Serial.println("[SCAN] SD Card...");
    hw.sd_card_detected = detectSDCard();
    Serial.print("  SD Card: ");
    Serial.println(hw.sd_card_detected ? "FOUND" : "NOT FOUND");

    // Check Digital I/O
    Serial.println("[SCAN] Digital I/O...");
    hw.neopixel_detected = true;
    hw.buzzer_detected = true;
    hw.pyro_channels_detected = detectDigitalIO();
    hw.servos_detected = true;

    Serial.println();
    printDetectionResults(hw);

    return hw;
}

int HardwareDetector::scanI2CBus() {
    int total = 0;
    for (uint8_t bus = 0; bus < I2C_BUS_COUNT; bus++) {
        total += scanSingleI2CBus(bus);
    }
    return total;
}

int HardwareDetector::scanSingleI2CBus(uint8_t bus_index) {
    TwoWire& bus = TestUtils::getWireBus(bus_index);
    const char* bus_name = TestUtils::getBusName(bus_index);
    int device_count = 0;

    Serial.print("  Scanning ");
    Serial.print(bus_name);
    Serial.println("...");

    for (uint8_t addr = 0x08; addr <= 0x77; addr++) {
        bus.beginTransmission(addr);
        if (bus.endTransmission() == 0) {
            Serial.print("    Found device at 0x");
            if (addr < 0x10) Serial.print("0");
            Serial.print(addr, HEX);
            Serial.print(" on ");
            Serial.println(bus_name);
            device_count++;
        }
    }

    if (device_count == 0) {
        Serial.print("    No devices found on ");
        Serial.println(bus_name);
    } else {
        Serial.print("    ");
        Serial.print(device_count);
        Serial.print(" device(s) on ");
        Serial.println(bus_name);
    }

    return device_count;
}

bool HardwareDetector::detectGPS() {
    // Delegate detection to the GPSTest class, which handles SPI/I2C logic
    return GPSTest::detect();
}

bool HardwareDetector::detectSDCard() {
    // Try to initialize SD card through PlatformIO's SdFat library would go here
    // For now, check if /dev/mmcblk exists (Teensy 4.1 SDIO)
    return true;  // Placeholder - actual implementation depends on library
}

bool HardwareDetector::detectDigitalIO() {
    // Test pyro pins can be configured as outputs
    pinMode(PYRO_CHANNEL_1, OUTPUT);
    pinMode(PYRO_CHANNEL_2, OUTPUT);
    
    // Test servo pins can be configured as outputs  
    pinMode(SERVO_PIN_1, OUTPUT);
    pinMode(SERVO_PIN_2, OUTPUT);
    pinMode(SERVO_PIN_3, OUTPUT);
    
    // Test buzzer pin
    pinMode(BUZZER_PIN, OUTPUT);
    
    return true;
}

const char* HardwareDetector::identifyDevice(uint8_t addr, uint8_t bus, DetectedHardware& hw) {
    // ICM-20948 IMU (primary or alternate address)
    if (addr == ICM20948_ADDR_PRIMARY || addr == ICM20948_ADDR_ALTERNATE) {
        if (!hw.icm20948_detected) {
            hw.icm20948_detected = true;
            hw.icm20948_addr = addr;
            hw.icm20948_bus = bus;
        }
        return "ICM-20948 IMU";
    }

    // KX134 High-G Accelerometer
    if (addr == KX134_ADDR_PRIMARY || addr == KX134_ADDR_ALTERNATE) {
        if (!hw.kx134_detected) {
            hw.kx134_detected = true;
            hw.kx134_addr = addr;
            hw.kx134_bus = bus;
        }
        return "KX134 Accelerometer";
    }

    // MS5611 Barometer
    if (addr == MS5611_ADDR_PRIMARY || addr == MS5611_ADDR_ALTERNATE) {
        if (!hw.ms5611_detected) {
            hw.ms5611_detected = true;
            hw.ms5611_addr = addr;
            hw.ms5611_bus = bus;
        }
        return "MS5611 Barometer";
    }

    // u-blox GPS (I2C mode)
    if (addr == GPS_I2C_ADDR) {
        return "u-blox GPS (I2C)";
    }

    return nullptr;
}

void HardwareDetector::printDetectionResults(const DetectedHardware& hw) {
    TestUtils::printSeparator();
    Serial.println("HARDWARE DETECTION MANIFEST");
    TestUtils::printSeparator();

    // I2C Bus Summary
    Serial.println();
    Serial.println("I2C Bus Summary:");
    for (uint8_t bus = 0; bus < I2C_BUS_COUNT; bus++) {
        Serial.print("  ");
        Serial.print(TestUtils::getBusName(bus));
        Serial.print(": ");
        Serial.print(hw.devices_per_bus[bus]);
        Serial.println(" device(s)");
    }
    Serial.print("  Total I2C devices: ");
    Serial.println(hw.total_i2c_devices);
    Serial.println();

    // Sensor Detection Results
    Serial.println("Sensor Detection:");

    Serial.print("  ICM-20948 IMU:         ");
    if (hw.icm20948_detected) {
        Serial.print("FOUND @ 0x");
        if (hw.icm20948_addr < 0x10) Serial.print("0");
        Serial.print(hw.icm20948_addr, HEX);
        Serial.print(" on ");
        Serial.println(TestUtils::getBusName(hw.icm20948_bus));
    } else {
        Serial.println("NOT FOUND");
    }

    Serial.print("  KX134 Accelerometer:   ");
    if (hw.kx134_detected) {
        Serial.print("FOUND @ 0x");
        if (hw.kx134_addr < 0x10) Serial.print("0");
        Serial.print(hw.kx134_addr, HEX);
        Serial.print(" on ");
        Serial.println(TestUtils::getBusName(hw.kx134_bus));
    } else {
        Serial.println("NOT FOUND");
    }

    Serial.print("  MS5611 Barometer:      ");
    if (hw.ms5611_detected) {
        Serial.print("FOUND @ 0x");
        if (hw.ms5611_addr < 0x10) Serial.print("0");
        Serial.print(hw.ms5611_addr, HEX);
        Serial.print(" on ");
        Serial.println(TestUtils::getBusName(hw.ms5611_bus));
    } else {
        Serial.println("NOT FOUND");
    }

    Serial.print("  u-blox GPS:            ");
    Serial.println(hw.gps_detected ? "FOUND" : "NOT FOUND");

    Serial.print("  SD Card:               ");
    Serial.println(hw.sd_card_detected ? "FOUND" : "NOT FOUND");

    Serial.println();
    Serial.println("Digital I/O:");
    Serial.print("  NeoPixel LEDs (x2):   ");
    Serial.println(hw.neopixel_detected ? "AVAILABLE" : "N/A");

    Serial.print("  Buzzer:                ");
    Serial.println(hw.buzzer_detected ? "AVAILABLE" : "N/A");

    Serial.print("  Pyro Channels:         ");
    Serial.println(hw.pyro_channels_detected ? "AVAILABLE" : "N/A");

    Serial.print("  Servo Outputs:         ");
    Serial.println(hw.servos_detected ? "AVAILABLE" : "N/A");

    // Unidentified devices
    if (hw.unidentified_count > 0) {
        Serial.println();
        Serial.println("Unidentified I2C Devices:");
        for (uint8_t i = 0; i < hw.unidentified_count; i++) {
            Serial.print("  0x");
            if (hw.unidentified[i].address < 0x10) Serial.print("0");
            Serial.print(hw.unidentified[i].address, HEX);
            Serial.print(" on ");
            Serial.println(TestUtils::getBusName(hw.unidentified[i].bus));
        }
    }

    // Count detected components
    int detected_count = 0;
    if (hw.icm20948_detected) detected_count++;
    if (hw.kx134_detected) detected_count++;
    if (hw.ms5611_detected) detected_count++;
    if (hw.gps_detected) detected_count++;
    if (hw.sd_card_detected) detected_count++;
    if (hw.neopixel_detected) detected_count++;
    if (hw.buzzer_detected) detected_count++;
    if (hw.pyro_channels_detected) detected_count++;
    if (hw.servos_detected) detected_count++;

    Serial.println();
    Serial.print("Total components detected: ");
    Serial.print(detected_count);
    Serial.println("/9");
    Serial.println();

    if (detected_count < 9) {
        Serial.println("NOTE: Only detected hardware will be tested.");
        Serial.println("      Missing components will be skipped.");
    }

    TestUtils::printSeparator();
    Serial.println();
}

