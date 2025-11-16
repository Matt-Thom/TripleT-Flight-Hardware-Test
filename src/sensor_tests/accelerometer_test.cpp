/**
 * @file accelerometer_test.cpp
 * @brief Implementation of KX134 High-G Accelerometer testing
 */

#include "accelerometer_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"

// TODO: Add SparkFun KX13X library include when available
// #include "SparkFun_KX13X_Arduino_Library.h"
// static QwiicAccelerometer accel;

TestStatus AccelerometerTest::runTest(uint8_t i2c_address) {
    TestStatus status = {true, true, false, nullptr};
    
    SerialOutput::printTestHeader("KX134 High-G Accelerometer");
    FeedbackControl::feedbackTestStart();
    
    // Initialize
    if (!initialize(i2c_address)) {
        SerialOutput::printError("KX134", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("KX134", true, "Initialized");
    
    // Read samples
    float avg_x = 0, avg_y = 0, avg_z = 0;
    int valid_samples = 0;
    
    for (int i = 0; i < KX134_SAMPLE_COUNT; i++) {
        float x, y, z;
        
        if (readAcceleration(x, y, z)) {
            avg_x += x;
            avg_y += y;
            avg_z += z;
            valid_samples++;
        }
        
        delay(50);
    }
    
    if (valid_samples == 0) {
        SerialOutput::printError("KX134", "No valid samples collected");
        status.passed = false;
        status.error_msg = "No valid samples";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // Calculate averages
    avg_x /= valid_samples;
    avg_y /= valid_samples;
    avg_z /= valid_samples;
    
    // Print results
    Serial.println();
    SerialOutput::printReadings("Acceleration", avg_x, avg_y, avg_z, "G");
    
    // Validation
    // KX134 is high-G accelerometer - expect ±16G range
    // Check Z axis is approximately 1G when level
    float z_tolerance = 0.3f;
    bool accel_valid = (avg_z > (1.0f - z_tolerance) && 
                        avg_z < (1.0f + z_tolerance));
    
    status.passed = accel_valid;
    
    if (!status.passed) {
        Serial.println();
        Serial.println("  ⚠ Accelerometer readings out of expected range");
        status.error_msg = "Readings outside expected range";
        FeedbackControl::feedbackTestFail();
    } else {
        FeedbackControl::feedbackTestPass();
    }
    
    return status;
}

bool AccelerometerTest::detect(uint8_t& address) {
    bool primary = TestUtils::isI2CDevicePresent(KX134_ADDR_PRIMARY);
    if (primary) {
        address = KX134_ADDR_PRIMARY;
        return true;
    }
    
    bool alternate = TestUtils::isI2CDevicePresent(KX134_ADDR_ALTERNATE);
    if (alternate) {
        address = KX134_ADDR_ALTERNATE;
    }
    return alternate;
}

bool AccelerometerTest::initialize(uint8_t address) {
    // TODO: Implement with SparkFun KX13X library
    // 
    // accel.begin(address);
    // accel.setRange(RANGE_16_G);  // Set to 16G range
    // return true;
    //
    return TestUtils::isI2CDevicePresent(address);
}

bool AccelerometerTest::readAcceleration(float& x, float& y, float& z) {
    // TODO: Implement with SparkFun library
    // if (accel.dataReady()) {
    //     x = accel.getX();
    //     y = accel.getY();
    //     z = accel.getZ();
    //     return true;
    // }
    // return false;
    
    // Placeholder
    x = 0.02f;
    y = -0.01f;
    z = 1.00f;
    return true;
}

