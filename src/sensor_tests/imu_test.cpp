/**
 * @file imu_test.cpp
 * @brief Implementation of ICM-20948 testing
 */

#include "imu_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include "ICM_20948.h"

// SparkFun ICM-20948 library
static ICM_20948_I2C imu;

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
    
    // Validation - check total acceleration magnitude is close to 1G (gravity)
    // Board may be tilted, so check magnitude instead of just Z-axis
    float accel_magnitude = sqrt(avg_accel_x*avg_accel_x + avg_accel_y*avg_accel_y + avg_accel_z*avg_accel_z);
    bool accel_valid = (accel_magnitude > 0.5f && accel_magnitude < 1.5f);  // Very wide tolerance
    
    // Check gyroscope is relatively quiet when stationary (< 10°/s drift - wider tolerance)
    bool gyro_valid = (fabs(avg_gyro_x) < 10.0f && 
                       fabs(avg_gyro_y) < 10.0f && 
                       fabs(avg_gyro_z) < 10.0f);
    
    // Check magnetometer has reasonable readings (Earth's field is ~25-65µT, allow wider range)
    float mag_magnitude = sqrt(avg_mag_x*avg_mag_x + avg_mag_y*avg_mag_y + avg_mag_z*avg_mag_z);
    bool mag_valid = (mag_magnitude > 15.0f && mag_magnitude < 150.0f);
    
    status.passed = accel_valid && gyro_valid && mag_valid;
    
    if (!status.passed) {
        Serial.println();
        if (!accel_valid) {
            Serial.print("  ⚠ Accelerometer magnitude out of range (");
            Serial.print(accel_magnitude, 3);
            Serial.println("G, expected 0.5-1.5G)");
        }
        if (!gyro_valid) {
            Serial.println("  ⚠ Gyroscope drift excessive (>10°/s)");
        }
        if (!mag_valid) {
            Serial.print("  ⚠ Magnetometer magnitude out of range (");
            Serial.print(mag_magnitude, 2);
            Serial.println("µT, expected 15-150µT)");
        }
        Serial.println("  Note: Validation is orientation-independent (uses vector magnitude)");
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
    Wire.begin();
    
    bool initialized = (imu.begin(Wire, address) == ICM_20948_Stat_Ok);
    if (!initialized) {
        Serial.println("  ICM-20948 begin() failed");
        return false;
    }
    
    // Wait for sensor to stabilize
    delay(100);
    
    // Check if data is ready
    if (!imu.dataReady()) {
        Serial.println("  ICM-20948 data not ready");
        return false;
    }
    
    return true;
}

bool IMUTest::readAccelerometer(float& x, float& y, float& z) {
    if (!imu.dataReady()) {
        return false;
    }
    
    // getAGMT() returns struct, check status separately
    imu.getAGMT();
    
    // Convert from raw to G (ICM-20948 returns data in raw units)
    // For 2G scale: 16384 LSB/g
    x = imu.accX() / 16384.0f;
    y = imu.accY() / 16384.0f;
    z = imu.accZ() / 16384.0f;
    
    return true;
}

bool IMUTest::readGyroscope(float& x, float& y, float& z) {
    // Data already fetched by readAccelerometer() call to getAGMT()
    x = imu.gyrX();
    y = imu.gyrY();
    z = imu.gyrZ();
    return true;
}

bool IMUTest::readMagnetometer(float& x, float& y, float& z) {
    // Data already fetched by readAccelerometer() call to getAGMT()
    x = imu.magX();
    y = imu.magY();
    z = imu.magZ();
    return true;
}

