/**
 * @file test_utils.cpp
 * @brief Implementation of common testing utilities
 */

#include "test_utils.h"
#include <Wire.h>

int TestUtils::scanI2CBus(uint8_t* addresses, int max_count) {
    int count = 0;
    
    for (uint8_t addr = I2C_SCAN_START; addr <= I2C_SCAN_END && count < max_count; addr++) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            addresses[count++] = addr;
        }
    }
    
    return count;
}

bool TestUtils::isI2CDevicePresent(uint8_t address) {
    Wire.beginTransmission(address);
    return Wire.endTransmission() == 0;
}

bool TestUtils::isI2CDevicePresent(uint8_t address, TwoWire& bus) {
    bus.beginTransmission(address);
    return bus.endTransmission() == 0;
}

int TestUtils::scanI2CBus(uint8_t* addresses, int max_count, TwoWire& bus) {
    int count = 0;
    for (uint8_t addr = I2C_SCAN_START; addr <= I2C_SCAN_END && count < max_count; addr++) {
        bus.beginTransmission(addr);
        if (bus.endTransmission() == 0) {
            addresses[count++] = addr;
        }
    }
    return count;
}

TwoWire& TestUtils::getWireBus(uint8_t bus_index) {
    switch (bus_index) {
        case 1: return Wire1;
        case 2: return Wire2;
        default: return Wire;
    }
}

const char* TestUtils::getBusName(uint8_t bus_index) {
    switch (bus_index) {
        case 1: return "Wire1";
        case 2: return "Wire2";
        default: return "Wire";
    }
}

void TestUtils::printTestResult(const char* component, bool passed, const char* details) {
    String status = passed ? "✓ PASS" : "✗ FAIL";
    Serial.print("[");
    Serial.print(getTimestamp());
    Serial.print("] ");
    Serial.print(status);
    Serial.print(" - ");
    Serial.print(component);
    
    if (details) {
        Serial.print(" (");
        Serial.print(details);
        Serial.print(")");
    }
    
    Serial.println();
}

String TestUtils::getTimestamp() {
    static unsigned long start_time = 0;
    if (start_time == 0) {
        start_time = millis();
    }
    
    unsigned long elapsed = millis() - start_time;
    unsigned long hours = elapsed / 3600000;
    unsigned long minutes = (elapsed % 3600000) / 60000;
    unsigned long seconds = (elapsed % 60000) / 1000;
    
    char buffer[12];
    sprintf(buffer, "%02lu:%02lu:%02lu", hours, minutes, seconds);
    return String(buffer);
}

String TestUtils::getDateString() {
    char buffer[9];
    // TODO: Implement with RTC when available
    sprintf(buffer, "20251116");
    return String(buffer);
}

void TestUtils::printSeparator(int length) {
    for (int i = 0; i < length; i++) {
        Serial.print("=");
    }
    Serial.println();
}

bool TestUtils::waitWithTimeout(uint32_t duration_ms) {
    uint32_t start = millis();
    while (millis() - start < duration_ms) {
        if (Serial.available()) {
            return true;
        }
    }
    return false;
}

float TestUtils::calculateAverage(float* values, int count) {
    float sum = 0;
    for (int i = 0; i < count; i++) {
        sum += values[i];
    }
    return sum / count;
}

float TestUtils::mapValue(float value, float in_min, float in_max, float out_min, float out_max) {
    return (value - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

