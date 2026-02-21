/**
 * @file barometer_test.cpp
 * @brief Implementation of MS5611 Barometer testing
 */

#include "barometer_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include "MS5611.h"

// Define static variables for last readings
float BarometerTest::last_pressure_pa = 0;
float BarometerTest::last_temp_c = 0;

// Rob Tillaart MS5611 library - will be reinitialized with detected address
static MS5611* ms5611_ptr = nullptr;

TestStatus BarometerTest::runTest(uint8_t i2c_address, TwoWire& bus) {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("MS5611 Barometric Pressure");
    FeedbackControl::feedbackTestStart();

    // Initialize
    if (!initialize(i2c_address, bus)) {
        const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
        snprintf(status.detail, sizeof(status.detail),
                 "MS5611 init failed at 0x%02X on %s: check wiring/power",
                 i2c_address, bus_name);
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
        if (ms5611_ptr->read() == MS5611_READ_OK) {
            float pressure = ms5611_ptr->getPressure() * 100.0f; // Convert hPa to Pa
            float temp = ms5611_ptr->getTemperature();

            avg_pressure += pressure;
            avg_temp += temp;
            if (pressure < min_pressure) min_pressure = pressure;
            if (pressure > max_pressure) max_pressure = pressure;
            valid_samples++;
        }
        
        delay(100);  // MS5611 needs time between reads
    }
    
    if (valid_samples == 0) {
        snprintf(status.detail, sizeof(status.detail),
                 "MS5611 collected 0/%d samples: read() failed",
                 MS5611_SAMPLE_COUNT);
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

    // Store for reporting
    last_pressure_pa = avg_pressure;
    last_temp_c = avg_temp;
    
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
    
    // Calculate variation for informational display only
    float pressure_variation = max_pressure - min_pressure;
    
    // Display calculated values (no validation - just report data)
    Serial.println();
    Serial.print("  ℹ Pressure Variation: ");
    Serial.print(pressure_variation / 100.0f, 2);
    Serial.println(" mbar");
    Serial.println("  Note: All readings displayed without validation");
    
    // Always pass - sensor is working if we got data
    status.passed = true;
    FeedbackControl::feedbackTestPass();
    
    return status;
}

TestStatus BarometerTest::runLongTest(uint8_t i2c_address, TwoWire& bus) {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("MS5611 (Long-Form Data Stream)");

    if (!initialize(i2c_address, bus)) {
        const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
        snprintf(status.detail, sizeof(status.detail),
                 "MS5611 init failed at 0x%02X on %s: check wiring/power",
                 i2c_address, bus_name);
        SerialOutput::printError("MS5611", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        return status;
    }
    
    Serial.println("  Streaming sensor data indefinitely...");
    Serial.println("  You can stop the test at any time by sending a character over serial.");
    
    while (!Serial.available()) {
        if (ms5611_ptr->read() == MS5611_READ_OK) {
            float pressure = ms5611_ptr->getPressure() * 100.0f; // Convert hPa to Pa
            float temp = ms5611_ptr->getTemperature();
            Serial.print("Pressure(Pa):");
            Serial.print(pressure, 2);
            Serial.print(" | Temp(C):");
            Serial.println(temp, 2);
        }
        delay(500);
    }

    while(Serial.read() != -1); // Clear serial buffer
    Serial.println("\n  Test stopped by user.");
    Serial.println("\n  Long-form Barometer test complete.");
    status.passed = true;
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

bool BarometerTest::initialize(uint8_t address, TwoWire& bus) {
    // Create MS5611 object with detected address and bus
    if (ms5611_ptr != nullptr) {
        delete ms5611_ptr;
    }
    ms5611_ptr = new MS5611(address, &bus);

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

