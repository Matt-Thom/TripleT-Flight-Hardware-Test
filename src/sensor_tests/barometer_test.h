/**
 * @file barometer_test.h
 * @brief MS5611 Barometric Pressure Sensor testing
 */

#ifndef BAROMETER_TEST_H
#define BAROMETER_TEST_H

#include <Wire.h>
#include "../config.h"
#include "../test_state_machine.h"

class BarometerTest {
public:
    /**
     * @brief Run complete MS5611 test
     */
    static TestStatus runTest(uint8_t i2c_address, TwoWire& bus = Wire);

    /**
     * @brief Detect MS5611 on I2C bus
     */
    static bool detect(uint8_t& address);

    /**
     * @brief Run a long-duration test to stream sensor data.
     */
    static TestStatus runLongTest(uint8_t i2c_address, TwoWire& bus = Wire);

    /**
     * @brief Calculates altitude from pressure
     */
    static float calculateAltitude(float pressure_pa);

    // Public variables to hold the last known good readings for reporting
    static float last_pressure_pa;
    static float last_temp_c;

private:
    BarometerTest();  // Utility class

    static bool initialize(uint8_t address, TwoWire& bus);
};

#endif  // BAROMETER_TEST_H