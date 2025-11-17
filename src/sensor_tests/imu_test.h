/**
 * @file imu_test.h
 * @brief ICM-20948 9-DOF IMU testing
 */

#ifndef IMU_TEST_H
#define IMU_TEST_H

#include "../config.h"
#include "../test_state_machine.h"

class IMUTest {
public:
    /**
     * @brief Run complete ICM-20948 test
     */
    static TestStatus runTest(uint8_t i2c_address);
    
    /**
     * @brief Detect ICM-20948 on I2C bus
     */
    static bool detect(uint8_t& address);
    
    /**
     * @brief Read sensor data (public for reporting)
     */
    static bool readAccelerometer(float& x, float& y, float& z);
    static bool readGyroscope(float& x, float& y, float& z);
    static bool readMagnetometer(float& x, float& y, float& z);

private:
    IMUTest();  // Utility class
    
    static bool initialize(uint8_t address);
};

#endif  // IMU_TEST_H

