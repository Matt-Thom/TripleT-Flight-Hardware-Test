/**
 * @file barometer_test.h
 * @brief MS5611 Barometric Pressure Sensor testing
 */

#ifndef BAROMETER_TEST_H
#define BAROMETER_TEST_H

#include "../config.h"
#include "../test_state_machine.h"

class BarometerTest {
public:
    /**
     * @brief Run complete MS5611 test
     */
    static TestStatus runTest(uint8_t i2c_address);
    
    /**
     * @brief Detect MS5611 on I2C bus
     */
    static bool detect(uint8_t& address);

private:
    BarometerTest();  // Utility class
    
    static bool initialize(uint8_t address);
    static bool readPressure(float& pressure_pa);
    static bool readTemperature(float& temp_c);
    static float calculateAltitude(float pressure_pa);
};

#endif  // BAROMETER_TEST_H

