/**
 * @file barometer_test.cpp
 * @brief Implementation of MS5611 Barometer testing
 */

#include "barometer_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include "MS5611.h"

// Rob Tillaart MS5611 library - will be reinitialized with detected address
static MS5611* ms5611_ptr = nullptr;

TestStatus BarometerTest::runTest(uint8_t i2c_address) {
    TestStatus status = {true, true, false, nullptr};
    
    SerialOutput::printTestHeader("MS5611 Barometric Pressure");
    FeedbackControl::feedbackTestStart();
    
    // Initialize
    if (!initialize(i2c_address)) {
        SerialOutput::printError("MS5611", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("MS5611", true, "Initialized");
    
    // Read samples and collect statistics
    float avg_pressure = 0, avg_temp = 0;
    float min_pressure = 999999, max_pressure = 0;
    int valid_samples = 0;
    
    for (int i = 0; i < MS5611_SAMPLE_COUNT; i++) {
        float pressure, temp;
        
        if (readPressure(pressure) && readTemperature(temp)) {
            avg_pressure += pressure;
            avg_temp += temp;
            if (pressure < min_pressure) min_pressure = pressure;
            if (pressure > max_pressure) max_pressure = pressure;
            valid_samples++;
        }
        
        delay(100);  // MS5611 needs time between reads
    }
    
    if (valid_samples == 0) {
        SerialOutput::printError("MS5611", "No valid samples collected");
        status.passed = false;
        status.error_msg = "No valid samples";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // Calculate averages
    avg_pressure /= valid_samples;
    avg_temp /= valid_samples;
    float altitude = calculateAltitude(avg_pressure);
    
    // Print results
    Serial.println();
    Serial.print("  Pressure: ");
    Serial.print(avg_pressure);
    Serial.println(" Pa");
    Serial.print("  Pressure: ");
    Serial.print(avg_pressure / 100.0f);
    Serial.println(" mbar");
    SerialOutput::printReading("Temperature", avg_temp, "°C");
    SerialOutput::printReading("Altitude (sea level ref)", altitude, "m");
    Serial.print("  Pressure Range: ");
    Serial.print(min_pressure);
    Serial.print(" - ");
    Serial.print(max_pressure);
    Serial.println(" Pa");
    
    // Validation
    // Sea level pressure is approximately 101325 Pa
    // Allow wide range for different altitudes: 60000 - 110000 Pa (~4000m to sea level)
    bool pressure_valid = (avg_pressure > 60000.0f && avg_pressure < 110000.0f);
    
    // Temperature should be reasonable: -40 to +85°C is sensor range
    bool temp_valid = (avg_temp > -40.0f && avg_temp < 85.0f);
    
    // Pressure should be relatively stable (< 1000 Pa variation for indoor testing)
    float pressure_variation = max_pressure - min_pressure;
    bool stable = (pressure_variation < 1000.0f);
    
    status.passed = pressure_valid && temp_valid && stable;
    
    if (!status.passed) {
        Serial.println();
        if (!pressure_valid) Serial.println("  ⚠ Pressure out of expected range");
        if (!temp_valid) Serial.println("  ⚠ Temperature out of expected range");
        if (!stable) Serial.println("  ⚠ Pressure readings unstable");
        status.error_msg = "Readings outside expected range";
        FeedbackControl::feedbackTestFail();
    } else {
        FeedbackControl::feedbackTestPass();
    }
    
    return status;
}

bool BarometerTest::detect(uint8_t& address) {
    bool primary = TestUtils::isI2CDevicePresent(MS5611_ADDR_PRIMARY);
    if (primary) {
        address = MS5611_ADDR_PRIMARY;
        return true;
    }
    
    bool alternate = TestUtils::isI2CDevicePresent(MS5611_ADDR_ALTERNATE);
    if (alternate) {
        address = MS5611_ADDR_ALTERNATE;
    }
    return alternate;
}

bool BarometerTest::initialize(uint8_t address) {
    // Create MS5611 object with detected address
    if (ms5611_ptr != nullptr) {
        delete ms5611_ptr;
    }
    ms5611_ptr = new MS5611(address);
    
    if (!ms5611_ptr->begin()) {
        Serial.println("  MS5611 begin() failed");
        return false;
    }
    
    // Set oversampling for better accuracy
    ms5611_ptr->setOversampling(OSR_ULTRA_HIGH);
    
    // Do initial read to verify communication
    int result = ms5611_ptr->read();
    if (result != MS5611_READ_OK) {
        Serial.print("  MS5611 initial read failed, result: ");
        Serial.println(result);
        return false;
    }
    
    return true;
}

bool BarometerTest::readPressure(float& pressure_pa) {
    if (ms5611_ptr == nullptr) return false;
    
    int result = ms5611_ptr->read();
    if (result == MS5611_READ_OK) {
        // MS5611 library returns pressure in hPa (mbar), convert to Pa
        pressure_pa = ms5611_ptr->getPressure() * 100.0f;
        return true;
    }
    return false;
}

bool BarometerTest::readTemperature(float& temp_c) {
    if (ms5611_ptr == nullptr) return false;
    
    temp_c = ms5611_ptr->getTemperature();
    return true;
}

float BarometerTest::calculateAltitude(float pressure_pa) {
    // Barometric formula for altitude calculation
    // Using sea level reference pressure of 101325 Pa
    const float SEA_LEVEL_PRESSURE = 101325.0f;
    const float LAPSE_RATE = 0.0065f;  // 6.5K per 1000m
    const float T0 = 288.15f;  // Sea level standard temperature (K)
    const float R = 287.05f;  // Specific gas constant for dry air
    const float G = 9.81f;    // Gravity
    
    // Hypsometric formula
    // h = (T0 / LAPSE_RATE) * (1 - (P / P0)^(R*LAPSE_RATE/G))
    float altitude = (T0 / LAPSE_RATE) * 
                    (1.0f - pow(pressure_pa / SEA_LEVEL_PRESSURE, 
                              (R * LAPSE_RATE) / G));
    
    return altitude;
}

