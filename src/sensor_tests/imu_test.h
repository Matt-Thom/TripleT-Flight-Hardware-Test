/**
 * @file imu_test.h
 * @brief ICM-20948 9-DOF IMU testing
 */

#ifndef IMU_TEST_H
#define IMU_TEST_H

#include <Wire.h>
#include "../config.h"
#include "../test_state_machine.h"

class IMUTest {
public:
    /**
     * @brief Run complete ICM-20948 test
     */
    static TestStatus runTest(uint8_t i2c_address, TwoWire& bus = Wire);

    /**
     * @brief Detect ICM-20948 on I2C bus
     */
    static bool detect(uint8_t& address);

    /**
     * @brief Run a long-duration test to stream sensor data.
     */
    static TestStatus runLongTest(uint8_t i2c_address, TwoWire& bus = Wire);

    // Public variables to hold the last known good readings for reporting
    static float last_accel_x, last_accel_y, last_accel_z;
    static float last_gyro_x, last_gyro_y, last_gyro_z;
    static float last_mag_x, last_mag_y, last_mag_z;

private:
    IMUTest();  // Utility class

    static bool initialize(uint8_t address, TwoWire& bus);
};

#endif  // IMU_TEST_H