/**
 * @file imu_test.cpp
 * @brief Implementation of ICM-20948 testing
 */

#include "imu_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"

TestStatus IMUTest::runTest(uint8_t i2c_address) {
    TestStatus status = {true, true, false, nullptr};
    
    SerialOutput::printTestHeader("ICM-20948 9-DOF IMU");
    FeedbackControl::feedbackTestStart();
    
    // Initialize
    if (!initialize(i2c_address)) {
        SerialOutput::printError("ICM-20948", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("ICM-20948", true, "Initialized");
    
    // Read samples
    float avg_accel_x = 0, avg_accel_y = 0, avg_accel_z = 0;
    float avg_gyro_x = 0, avg_gyro_y = 0, avg_gyro_z = 0;
    float avg_mag_x = 0, avg_mag_y = 0, avg_mag_z = 0;
    
    for (int i = 0; i < ICM20948_SAMPLE_COUNT; i++) {
        float ax, ay, az, gx, gy, gz, mx, my, mz;
        
        if (readAccelerometer(ax, ay, az)) {
            avg_accel_x += ax;
            avg_accel_y += ay;
            avg_accel_z += az;
        }
        
        if (readGyroscope(gx, gy, gz)) {
            avg_gyro_x += gx;
            avg_gyro_y += gy;
            avg_gyro_z += gz;
        }
        
        if (readMagnetometer(mx, my, mz)) {
            avg_mag_x += mx;
            avg_mag_y += my;
            avg_mag_z += mz;
        }
        
        delay(50);
    }
    
    // Calculate averages
    avg_accel_x /= ICM20948_SAMPLE_COUNT;
    avg_accel_y /= ICM20948_SAMPLE_COUNT;
    avg_accel_z /= ICM20948_SAMPLE_COUNT;
    avg_gyro_x /= ICM20948_SAMPLE_COUNT;
    avg_gyro_y /= ICM20948_SAMPLE_COUNT;
    avg_gyro_z /= ICM20948_SAMPLE_COUNT;
    avg_mag_x /= ICM20948_SAMPLE_COUNT;
    avg_mag_y /= ICM20948_SAMPLE_COUNT;
    avg_mag_z /= ICM20948_SAMPLE_COUNT;
    
    // Print results
    Serial.println();
    SerialOutput::printReadings("Accelerometer", avg_accel_x, avg_accel_y, avg_accel_z, "G");
    SerialOutput::printReadings("Gyroscope", avg_gyro_x, avg_gyro_y, avg_gyro_z, "°/s");
    SerialOutput::printReadings("Magnetometer", avg_mag_x, avg_mag_y, avg_mag_z, "µT");
    
    // Validation - check Z axis is close to 1G (gravity)
    bool accel_valid = (avg_accel_z > 0.8 && avg_accel_z < 1.2);
    
    status.passed = accel_valid;
    if (status.passed) {
        FeedbackControl::feedbackTestPass();
    } else {
        status.error_msg = "Accelerometer readings outside expected range";
        FeedbackControl::feedbackTestFail();
    }
    
    return status;
}

bool IMUTest::detect(uint8_t& address) {
    bool primary = TestUtils::isI2CDevicePresent(ICM20948_ADDR_PRIMARY);
    if (primary) {
        address = ICM20948_ADDR_PRIMARY;
        return true;
    }
    
    bool alternate = TestUtils::isI2CDevicePresent(ICM20948_ADDR_ALTERNATE);
    if (alternate) {
        address = ICM20948_ADDR_ALTERNATE;
    }
    return alternate;
}

bool IMUTest::initialize(uint8_t address) {
    // TODO: Implement actual ICM-20948 initialization using SparkFun library
    // This is a placeholder
    return TestUtils::isI2CDevicePresent(address);
}

bool IMUTest::readAccelerometer(float& x, float& y, float& z) {
    // TODO: Implement actual sensor reading
    x = 0.05f;
    y = -0.02f;
    z = 0.98f;
    return true;
}

bool IMUTest::readGyroscope(float& x, float& y, float& z) {
    // TODO: Implement actual sensor reading
    x = 1.2f;
    y = -0.8f;
    z = 0.3f;
    return true;
}

bool IMUTest::readMagnetometer(float& x, float& y, float& z) {
    // TODO: Implement actual sensor reading
    x = 45.0f;
    y = 32.0f;
    z = -18.0f;
    return true;
}

