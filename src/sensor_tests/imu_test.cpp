/**
 * @file imu_test.cpp
 * @brief Implementation of ICM-20948 testing
 */

#include "imu_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"

// Global ICM20948 object - will be initialized if sensor is detected
// Note: SparkFun_ICM_20948 library required
// static ICM_20948_I2C imu;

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
    int valid_samples = 0;
    
    for (int i = 0; i < ICM20948_SAMPLE_COUNT; i++) {
        float ax, ay, az, gx, gy, gz, mx, my, mz;
        
        if (readAccelerometer(ax, ay, az)) {
            avg_accel_x += ax;
            avg_accel_y += ay;
            avg_accel_z += az;
            valid_samples++;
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
    
    if (valid_samples == 0) {
        SerialOutput::printError("ICM-20948", "No valid samples collected");
        status.passed = false;
        status.error_msg = "No valid samples";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // Calculate averages
    avg_accel_x /= valid_samples;
    avg_accel_y /= valid_samples;
    avg_accel_z /= valid_samples;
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
    
    // Validation - check Z axis is approximately 1G when level (gravity)
    // Allow ±0.3G tolerance for sensor mounting variations
    float z_tolerance = 0.3f;
    bool accel_valid = (avg_accel_z > (1.0f - z_tolerance) && 
                        avg_accel_z < (1.0f + z_tolerance));
    
    // Check gyroscope is relatively quiet when stationary (< 5°/s drift)
    bool gyro_valid = (fabs(avg_gyro_x) < 5.0f && 
                       fabs(avg_gyro_y) < 5.0f && 
                       fabs(avg_gyro_z) < 5.0f);
    
    // Check magnetometer has reasonable readings (Earth's field is ~25-65µT)
    float mag_magnitude = sqrt(avg_mag_x*avg_mag_x + avg_mag_y*avg_mag_y + avg_mag_z*avg_mag_z);
    bool mag_valid = (mag_magnitude > 20.0f && mag_magnitude < 100.0f);
    
    status.passed = accel_valid && gyro_valid && mag_valid;
    
    if (!status.passed) {
        Serial.println();
        if (!accel_valid) Serial.println("  ⚠ Accelerometer out of range");
        if (!gyro_valid) Serial.println("  ⚠ Gyroscope drift detected");
        if (!mag_valid) Serial.println("  ⚠ Magnetometer reading invalid");
        status.error_msg = "Sensor readings out of expected range";
        FeedbackControl::feedbackTestFail();
    } else {
        FeedbackControl::feedbackTestPass();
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
    // TODO: Implement with SparkFun_ICM_20948 library
    // Example code structure:
    // 
    // #include "SparkFun_ICM_20948_Arduino_Library.h"
    // 
    // static ICM_20948_I2C imu;
    // imu.begin(address);
    // imu.enableAccel(true);
    // imu.enableGyro(true);
    // imu.enableMag(true);
    // return imu.dataReady();
    //
    // For now, return true if device is present on I2C bus
    return TestUtils::isI2CDevicePresent(address);
}

bool IMUTest::readAccelerometer(float& x, float& y, float& z) {
    // TODO: Implement with SparkFun library
    // Example:
    // if (imu.dataReady()) {
    //     imu.getAGMT();
    //     x = imu.accX();
    //     y = imu.accY();
    //     z = imu.accZ();
    //     return true;
    // }
    // return false;
    
    // Placeholder - reads are simulated
    // Remove when real library is integrated
    x = 0.05f;
    y = -0.02f;
    z = 0.98f;
    return true;
}

bool IMUTest::readGyroscope(float& x, float& y, float& z) {
    // TODO: Implement with SparkFun library
    // x = imu.gyrX();
    // y = imu.gyrY();
    // z = imu.gyrZ();
    // return true;
    
    // Placeholder
    x = 1.2f;
    y = -0.8f;
    z = 0.3f;
    return true;
}

bool IMUTest::readMagnetometer(float& x, float& y, float& z) {
    // TODO: Implement with SparkFun library
    // x = imu.magX();
    // y = imu.magY();
    // z = imu.magZ();
    // return true;
    
    // Placeholder
    x = 45.0f;
    y = 32.0f;
    z = -18.0f;
    return true;
}

