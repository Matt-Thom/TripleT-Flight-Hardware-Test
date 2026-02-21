/**
 * @file imu_test.cpp
 * @brief Implementation of ICM-20948 testing
 */

#include "imu_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include "ICM_20948.h"

// Define static variables for last readings
float IMUTest::last_accel_x = 0, IMUTest::last_accel_y = 0, IMUTest::last_accel_z = 0;
float IMUTest::last_gyro_x = 0, IMUTest::last_gyro_y = 0, IMUTest::last_gyro_z = 0;
float IMUTest::last_mag_x = 0, IMUTest::last_mag_y = 0, IMUTest::last_mag_z = 0;

// SparkFun ICM-20948 library
static ICM_20948_I2C imu;

TestStatus IMUTest::runTest(uint8_t i2c_address, TwoWire& bus) {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("ICM-20948 9-DOF IMU");
    FeedbackControl::feedbackTestStart();

    // Initialize
    if (!initialize(i2c_address, bus)) {
        const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
        snprintf(status.detail, sizeof(status.detail),
                 "ICM-20948 init failed at 0x%02X on %s: check wiring/power",
                 i2c_address, bus_name);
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
    
    Serial.println("  Collecting samples...");
    uint32_t start_time = millis();
    while (valid_samples < ICM20948_SAMPLE_COUNT && millis() - start_time < ICM20948_TIMEOUT) {
        if (imu.dataReady()) {
            imu.getAGMT(); // Reads all sensor data at once

            avg_accel_x += imu.accX();
            avg_accel_y += imu.accY();
            avg_accel_z += imu.accZ();

            avg_gyro_x += imu.gyrX();
            avg_gyro_y += imu.gyrY();
            avg_gyro_z += imu.gyrZ();

            avg_mag_x += imu.magX();
            avg_mag_y += imu.magY();
            avg_mag_z += imu.magZ();
            
            valid_samples++;
        }
        delay(ICM20948_ACQUISITION_DELAY);
    }
    
    if (valid_samples == 0) {
        snprintf(status.detail, sizeof(status.detail),
                 "ICM-20948 collected 0/%d samples in %dms timeout",
                 ICM20948_SAMPLE_COUNT, ICM20948_TIMEOUT);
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
    avg_gyro_x /= valid_samples;
    avg_gyro_y /= valid_samples;
    avg_gyro_z /= valid_samples;
    avg_mag_x /= valid_samples;
    avg_mag_y /= valid_samples;
    avg_mag_z /= valid_samples;
    
    // Store the averaged values in the static variables for reporting
    last_accel_x = avg_accel_x;
    last_accel_y = avg_accel_y;
    last_accel_z = avg_accel_z;
    last_gyro_x = avg_gyro_x;
    last_gyro_y = avg_gyro_y;
    last_gyro_z = avg_gyro_z;
    last_mag_x = avg_mag_x;
    last_mag_y = avg_mag_y;
    last_mag_z = avg_mag_z;

    // Print results
    Serial.println();
    SerialOutput::printReadings("Accelerometer", avg_accel_x, avg_accel_y, avg_accel_z, "G");
    SerialOutput::printReadings("Gyroscope", avg_gyro_x, avg_gyro_y, avg_gyro_z, "°/s");
    SerialOutput::printReadings("Magnetometer", avg_mag_x, avg_mag_y, avg_mag_z, "µT");
    
    // Calculate magnitudes for informational display only
    float accel_magnitude = sqrt(avg_accel_x*avg_accel_x + avg_accel_y*avg_accel_y + avg_accel_z*avg_accel_z);
    float mag_magnitude = sqrt(avg_mag_x*avg_mag_x + avg_mag_y*avg_mag_y + avg_mag_z*avg_mag_z);
    
    // Display calculated values (no validation - just report data)
    Serial.println();
    Serial.print("  ℹ Acceleration Magnitude: ");
    Serial.print(accel_magnitude, 3);
    Serial.println(" G");
    Serial.print("  ℹ Magnetometer Magnitude: ");
    Serial.print(mag_magnitude, 2);
    Serial.println(" µT");
    Serial.println("  Note: All readings displayed without validation");
    
    // Always pass - sensor is working if we got data
    status.passed = true;
    FeedbackControl::feedbackTestPass();
    
    return status;
}

TestStatus IMUTest::runLongTest(uint8_t i2c_address, TwoWire& bus) {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("ICM-20948 (Long-Form Data Stream)");

    if (!initialize(i2c_address, bus)) {
        const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
        snprintf(status.detail, sizeof(status.detail),
                 "ICM-20948 init failed at 0x%02X on %s: check wiring/power",
                 i2c_address, bus_name);
        SerialOutput::printError("ICM-20948", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        return status;
    }
    
    Serial.println("  Streaming sensor data indefinitely...");
    Serial.println("  You can stop the test at any time by sending a character over serial.");
    
    while (!Serial.available()) {
        if (imu.dataReady()) {
            imu.getAGMT();
            Serial.print("A(G):");
            Serial.print(imu.accX(), 2); Serial.print(",");
            Serial.print(imu.accY(), 2); Serial.print(",");
            Serial.print(imu.accZ(), 2);
            Serial.print(" | G(°/s):");
            Serial.print(imu.gyrX(), 2); Serial.print(",");
            Serial.print(imu.gyrY(), 2); Serial.print(",");
            Serial.print(imu.gyrZ(), 2);
            Serial.print(" | M(µT):");
            Serial.print(imu.magX(), 2); Serial.print(",");
            Serial.print(imu.magY(), 2); Serial.print(",");
            Serial.println(imu.magZ(), 2);
        }
        delay(250);
    }

    while(Serial.read() != -1); // Clear serial buffer
    Serial.println("\n  Test stopped by user.");
    Serial.println("\n  Long-form IMU test complete.");
    status.passed = true;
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

bool IMUTest::initialize(uint8_t address, TwoWire& bus) {
    const int MAX_RETRIES = 3;
    ICM_20948_Status_e init_status;

    for (int attempt = 1; attempt <= MAX_RETRIES; attempt++) {
        Serial.print("  Attempting to initialize ICM-20948 (attempt ");
        Serial.print(attempt);
        Serial.print("/");
        Serial.print(MAX_RETRIES);
        Serial.println(")...");

        init_status = imu.begin(bus, address);

        if (init_status == ICM_20948_Stat_Ok) {
            Serial.println("  ICM-20948 initialized successfully.");
            return true;
        }

        Serial.print("  [WARN] ICM-20948 begin() returned: ");
        Serial.println(imu.statusString(init_status));

        if (attempt < MAX_RETRIES) {
            Serial.println("  Retrying after delay...");
            delay(250);
        }
    }

    Serial.println("  [ERROR] ICM-20948 initialization failed after all retries.");
    Serial.println("    Check wiring, power, and pull-up resistors.");
    return false;
}



