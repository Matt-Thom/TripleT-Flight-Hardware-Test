/**
 * @file accelerometer_test.cpp
 * @brief Implementation of KX134 High-G Accelerometer testing
 */

#include "accelerometer_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include "SparkFun_KX13X.h"

// SparkFun KX13X library
static SparkFun_KX134 accel;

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
    // Check total magnitude is approximately 1G (board may be tilted)
    float magnitude = sqrt(avg_x*avg_x + avg_y*avg_y + avg_z*avg_z);
    bool accel_valid = (magnitude > 0.5f && magnitude < 1.5f);  // Wide tolerance for any orientation
    
    status.passed = accel_valid;
    
    if (!status.passed) {
        Serial.println();
        Serial.print("  ⚠ Acceleration magnitude out of range (");
        Serial.print(magnitude, 3);
        Serial.println("G, expected 0.5-1.5G)");
        Serial.println("  Note: Validation is orientation-independent (uses vector magnitude)");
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
    Wire.begin();
    
    if (!accel.begin(Wire, address)) {
        Serial.println("  KX134 begin() failed");
        return false;
    }
    
    // Set to 16G range for high-G applications
    if (!accel.setRange(SFE_KX134_RANGE16G)) {
        Serial.println("  KX134 setRange() failed");
        return false;
    }
    
    delay(100);  // Wait for sensor to stabilize
    
    return true;
}

bool AccelerometerTest::readAcceleration(float& x, float& y, float& z) {
    if (!accel.dataReady()) {
        return false;
    }
    
    outputData accelData;
    accel.getAccelData(&accelData);
    
    x = accelData.xData;
    y = accelData.yData;
    z = accelData.zData;
    
    return true;
}

