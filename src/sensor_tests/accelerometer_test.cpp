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
    
    // Calculate magnitude for informational display only
    float magnitude = sqrt(avg_x*avg_x + avg_y*avg_y + avg_z*avg_z);
    
    // Display calculated value (no validation - just report data)
    Serial.println();
    Serial.print("  ℹ Acceleration Magnitude: ");
    Serial.print(magnitude, 3);
    Serial.println(" G");
    Serial.println("  Note: All readings displayed without validation");
    
    // Always pass - sensor is working if we got data
    status.passed = true;
    FeedbackControl::feedbackTestPass();
    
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

