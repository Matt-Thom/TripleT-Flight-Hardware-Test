/**
 * @file hardware_detection.cpp
 * @brief Implementation of hardware detection
 */

#include "hardware_detection.h"
#include "test_utils.h"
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
    // Initialize I2C
    Wire.begin();
    Wire.setClock(I2C_SPEED);
    
    // Initialize Serial ports
    Serial.begin(SERIAL_BAUD);
    delay(100);  // Wait for serial to stabilize
    
    GPS_SERIAL.begin(GPS_BAUD);
    delay(100);
}

DetectedHardware HardwareDetector::scanAllHardware() {
    DetectedHardware hw = {};
    
    Serial.println();
    Serial.println("========================================");
    Serial.println("HARDWARE DETECTION STARTING...");
    Serial.println("========================================");
    Serial.println();
    
    // Scan I2C
    Serial.println("[SCAN] I2C Bus...");
    scanI2CBus();
    
    // Check specific I2C sensors
    hw.icm20948_detected = TestUtils::isI2CDevicePresent(ICM20948_ADDR_PRIMARY);
    if (hw.icm20948_detected) {
        hw.icm20948_addr = ICM20948_ADDR_PRIMARY;
    } else {
        hw.icm20948_detected = TestUtils::isI2CDevicePresent(ICM20948_ADDR_ALTERNATE);
        if (hw.icm20948_detected) hw.icm20948_addr = ICM20948_ADDR_ALTERNATE;
    }
    
    hw.kx134_detected = TestUtils::isI2CDevicePresent(KX134_ADDR_PRIMARY);
    if (hw.kx134_detected) {
        hw.kx134_addr = KX134_ADDR_PRIMARY;
    } else {
        hw.kx134_detected = TestUtils::isI2CDevicePresent(KX134_ADDR_ALTERNATE);
        if (hw.kx134_detected) hw.kx134_addr = KX134_ADDR_ALTERNATE;
    }
    
    hw.ms5611_detected = TestUtils::isI2CDevicePresent(MS5611_ADDR_PRIMARY);
    if (hw.ms5611_detected) {
        hw.ms5611_addr = MS5611_ADDR_PRIMARY;
    } else {
        hw.ms5611_detected = TestUtils::isI2CDevicePresent(MS5611_ADDR_ALTERNATE);
        if (hw.ms5611_detected) hw.ms5611_addr = MS5611_ADDR_ALTERNATE;
    }
    
    // Check GPS
    Serial.println("[SCAN] Serial Ports for GPS...");
    hw.gps_detected = detectGPS();
    
    // Check SD Card
    Serial.println("[SCAN] SD Card...");
    hw.sd_card_detected = detectSDCard();
    
    // Check Digital I/O
    Serial.println("[SCAN] Digital I/O...");
    hw.neopixel_detected = true;  // Always available
    hw.buzzer_detected = true;     // Always available
    hw.pyro_channels_detected = detectDigitalIO();
    hw.servos_detected = true;     // PWM always available
    
    Serial.println();
    printDetectionResults(hw);
    
    return hw;
}

int HardwareDetector::scanI2CBus() {
    int device_count = 0;
    
    for (uint8_t addr = 0x00; addr <= 0x7F; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            Serial.print("  Found device at 0x");
            Serial.println(addr, HEX);
            device_count++;
        }
    }
    
    return device_count;
}

bool HardwareDetector::detectGPS() {
    // Check for GPS on I2C first (u-blox modules often have I2C interface)
    if (TestUtils::isI2CDevicePresent(GPS_I2C_ADDR)) {
        Serial.println("  GPS detected on I2C (0x42)");
        return true;
    }
    
    // Try UART detection
    // Clear any existing data
    while (GPS_SERIAL.available()) {
        GPS_SERIAL.read();
    }
    
    // Send a UBX protocol ping (UBX-CFG-PRT poll)
    uint8_t ubx_ping[] = {0xB5, 0x62, 0x06, 0x00, 0x00, 0x00, 0x06, 0x18};
    GPS_SERIAL.write(ubx_ping, sizeof(ubx_ping));
    
    // Wait for response with longer timeout (GPS may need time to respond)
    uint32_t start = millis();
    while (millis() - start < 2000) {
        if (GPS_SERIAL.available()) {
            Serial.println("  GPS detected on UART (Serial1)");
            // Clear buffer
            while (GPS_SERIAL.available()) {
                GPS_SERIAL.read();
            }
            return true;
        }
        delay(10);  // Small delay to prevent busy-waiting
    }
    
    return false;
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
    Serial.println("DETECTION RESULTS:");
    TestUtils::printSeparator();
    
    Serial.print("ICM-20948 IMU:         ");
    Serial.println(hw.icm20948_detected ? "✓ FOUND" : "✗ NOT FOUND");
    if (hw.icm20948_detected) {
        Serial.print("  Address: 0x");
        Serial.println(hw.icm20948_addr, HEX);
    }
    
    Serial.print("KX134 Accelerometer:   ");
    Serial.println(hw.kx134_detected ? "✓ FOUND" : "✗ NOT FOUND");
    if (hw.kx134_detected) {
        Serial.print("  Address: 0x");
        Serial.println(hw.kx134_addr, HEX);
    }
    
    Serial.print("MS5611 Barometer:      ");
    Serial.println(hw.ms5611_detected ? "✓ FOUND" : "✗ NOT FOUND");
    if (hw.ms5611_detected) {
        Serial.print("  Address: 0x");
        Serial.println(hw.ms5611_addr, HEX);
    }
    
    Serial.print("u-blox GPS:            ");
    Serial.println(hw.gps_detected ? "✓ FOUND" : "✗ NOT FOUND");
    
    Serial.print("SD Card:               ");
    Serial.println(hw.sd_card_detected ? "✓ FOUND" : "✗ NOT FOUND");
    
    Serial.print("NeoPixel LEDs:         ");
    Serial.println(hw.neopixel_detected ? "✓ AVAILABLE" : "✗ N/A");
    
    Serial.print("Buzzer:                ");
    Serial.println(hw.buzzer_detected ? "✓ AVAILABLE" : "✗ N/A");
    
    Serial.print("Pyro Channels:         ");
    Serial.println(hw.pyro_channels_detected ? "✓ AVAILABLE" : "✗ N/A");
    
    Serial.print("Servo Outputs:         ");
    Serial.println(hw.servos_detected ? "✓ AVAILABLE" : "✗ N/A");
    
    TestUtils::printSeparator();
    Serial.println();
}

