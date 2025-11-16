/**
 * @file accelerometer_test.h
 * @brief KX134 High-G Accelerometer testing
 */

#ifndef ACCELEROMETER_TEST_H
#define ACCELEROMETER_TEST_H

#include "../config.h"
#include "../test_state_machine.h"

class AccelerometerTest {
public:
    /**
     * @brief Run complete KX134 test
     */
    static TestStatus runTest(uint8_t i2c_address);
    
    /**
     * @brief Detect KX134 on I2C bus
     */
    static bool detect(uint8_t& address);

private:
    AccelerometerTest();  // Utility class
    
    static bool initialize(uint8_t address);
    static bool readAcceleration(float& x, float& y, float& z);
};

#endif  // ACCELEROMETER_TEST_H

