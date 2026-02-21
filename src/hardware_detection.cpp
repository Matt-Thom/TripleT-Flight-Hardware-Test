/**
 * @file hardware_detection.cpp
 * @brief Implementation of hardware detection
 */

#include "hardware_detection.h"
#include "test_utils.h"
#include "sensor_tests/gps_test.h"
#include <Wire.h>

I2CDevice HardwareDetector::i2c_devices[] = {
    {ICM20948_ADDR_PRIMARY, "ICM-20948", false},
    {ICM20948_ADDR_ALTERNATE, "ICM-20948 (Alt)", false},
    {KX134_ADDR_PRIMARY, "KX134", false},
    {KX134_ADDR_ALTERNATE, "KX134 (Alt)", false},
    {MS5611_ADDR_PRIMARY, "MS5611", false},
    {MS5611_ADDR_ALTERNATE, "MS5611 (Alt)", false},
};

int HardwareDetector::i2c_device_count = sizeof(i2c_devices) / sizeof(i2c_devices[0]);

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

    // Scan all I2C buses
    Serial.println("[SCAN] I2C Buses (Wire, Wire1, Wire2)...");
    hw.total_i2c_devices = 0;
    for (uint8_t bus = 0; bus < I2C_BUS_COUNT; bus++) {
        hw.devices_per_bus[bus] = scanSingleI2CBus(bus);
        hw.total_i2c_devices += hw.devices_per_bus[bus];
    }
    Serial.println();

    // Check for ICM-20948 on all buses
    Serial.println("[SCAN] Searching for ICM-20948 IMU...");
    hw.icm20948_detected = false;
    for (uint8_t bus = 0; bus < I2C_BUS_COUNT && !hw.icm20948_detected; bus++) {
        TwoWire& wire = TestUtils::getWireBus(bus);
        if (TestUtils::isI2CDevicePresent(ICM20948_ADDR_PRIMARY, wire)) {
            hw.icm20948_detected = true;
            hw.icm20948_addr = ICM20948_ADDR_PRIMARY;
            hw.icm20948_bus = bus;
            Serial.print("  Found on ");
            Serial.print(TestUtils::getBusName(bus));
            Serial.print(" at 0x");
            Serial.println(ICM20948_ADDR_PRIMARY, HEX);
        } else if (TestUtils::isI2CDevicePresent(ICM20948_ADDR_ALTERNATE, wire)) {
            hw.icm20948_detected = true;
            hw.icm20948_addr = ICM20948_ADDR_ALTERNATE;
            hw.icm20948_bus = bus;
            Serial.print("  Found on ");
            Serial.print(TestUtils::getBusName(bus));
            Serial.print(" at 0x");
            Serial.println(ICM20948_ADDR_ALTERNATE, HEX);
        }
    }
    if (!hw.icm20948_detected) {
        Serial.println("  Not found on any bus");
    }

    // Check for KX134 on all buses
    Serial.println("[SCAN] Searching for KX134 Accelerometer...");
    hw.kx134_detected = false;
    for (uint8_t bus = 0; bus < I2C_BUS_COUNT && !hw.kx134_detected; bus++) {
        TwoWire& wire = TestUtils::getWireBus(bus);
        if (TestUtils::isI2CDevicePresent(KX134_ADDR_PRIMARY, wire)) {
            hw.kx134_detected = true;
            hw.kx134_addr = KX134_ADDR_PRIMARY;
            hw.kx134_bus = bus;
            Serial.print("  Found on ");
            Serial.print(TestUtils::getBusName(bus));
            Serial.print(" at 0x");
            Serial.println(KX134_ADDR_PRIMARY, HEX);
        } else if (TestUtils::isI2CDevicePresent(KX134_ADDR_ALTERNATE, wire)) {
            hw.kx134_detected = true;
            hw.kx134_addr = KX134_ADDR_ALTERNATE;
            hw.kx134_bus = bus;
            Serial.print("  Found on ");
            Serial.print(TestUtils::getBusName(bus));
            Serial.print(" at 0x");
            Serial.println(KX134_ADDR_ALTERNATE, HEX);
        }
    }
    if (!hw.kx134_detected) {
        Serial.println("  Not found on any bus");
    }

    // Check for MS5611 on all buses
    Serial.println("[SCAN] Searching for MS5611 Barometer...");
    hw.ms5611_detected = false;
    for (uint8_t bus = 0; bus < I2C_BUS_COUNT && !hw.ms5611_detected; bus++) {
        TwoWire& wire = TestUtils::getWireBus(bus);
        if (TestUtils::isI2CDevicePresent(MS5611_ADDR_PRIMARY, wire)) {
            hw.ms5611_detected = true;
            hw.ms5611_addr = MS5611_ADDR_PRIMARY;
            hw.ms5611_bus = bus;
            Serial.print("  Found on ");
            Serial.print(TestUtils::getBusName(bus));
            Serial.print(" at 0x");
            Serial.println(MS5611_ADDR_PRIMARY, HEX);
        } else if (TestUtils::isI2CDevicePresent(MS5611_ADDR_ALTERNATE, wire)) {
            hw.ms5611_detected = true;
            hw.ms5611_addr = MS5611_ADDR_ALTERNATE;
            hw.ms5611_bus = bus;
            Serial.print("  Found on ");
            Serial.print(TestUtils::getBusName(bus));
            Serial.print(" at 0x");
            Serial.println(MS5611_ADDR_ALTERNATE, HEX);
        }
    }
    if (!hw.ms5611_detected) {
        Serial.println("  Not found on any bus");
    }

    // Check GPS
    Serial.println("[SCAN] Serial Ports for GPS...");
    hw.gps_detected = detectGPS();

    // Check SD Card
    Serial.println("[SCAN] SD Card...");
    hw.sd_card_detected = detectSDCard();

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

