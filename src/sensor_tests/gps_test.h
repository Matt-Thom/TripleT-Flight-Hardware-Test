/**
 * @file gps_test.h
 * @brief u-blox GNSS/GPS receiver testing
 */

#ifndef GPS_TEST_H
#define GPS_TEST_H

#include "../config.h"
#include "../test_state_machine.h"

class GPSTest {
public:
    /**
     * @brief Run complete GPS test
     */
    static TestStatus runTest();

    /**
     * @brief Run a long-duration test to wait for a GPS fix.
     */
    static TestStatus runLongTest();
    
    /**
     * @brief Detect GPS on serial port
     */
    static bool detect();

private:
    GPSTest();  // Utility class
    
    static bool initialize();
    static bool waitForFix(uint32_t timeout_ms);
    static bool readPosition(float& latitude, float& longitude, float& altitude);
    static int getSatelliteCount();
};

#endif  // GPS_TEST_H

