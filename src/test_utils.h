/**
 * @file test_utils.h
 * @brief Common utilities for hardware testing
 */

#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include <Arduino.h>
#include "config.h"

class TestUtils {
public:
    /**
     * @brief Scan I2C bus for devices
     * @param addresses Array to store found addresses
     * @param max_count Maximum number of devices to find
     * @return Number of devices found
     */
    static int scanI2CBus(uint8_t* addresses, int max_count);
    
    /**
     * @brief Check if address is on I2C bus
     * @param address I2C address to check
     * @return true if device responds
     */
    static bool isI2CDevicePresent(uint8_t address);
    
    /**
     * @brief Print formatted test result to serial
     * @param component Component name
     * @param passed Test passed/failed
     * @param details Additional details
     */
    static void printTestResult(const char* component, bool passed, const char* details = nullptr);
    
    /**
     * @brief Format timestamp as HH:MM:SS
     * @return Formatted timestamp string
     */
    static String getTimestamp();
    
    /**
     * @brief Get current date as YYYYMMDD
     * @return Date string
     */
    static String getDateString();
    
    /**
     * @brief Print separator line
     * @param length Line length
     */
    static void printSeparator(int length = 50);
    
    /**
     * @brief Wait with timeout, checking for serial input
     * @param duration_ms Duration to wait
     * @return true if serial data received
     */
    static bool waitWithTimeout(uint32_t duration_ms);
    
    /**
     * @brief Calculate average of array values
     */
    static float calculateAverage(float* values, int count);
    
    /**
     * @brief Map value from one range to another
     */
    static float mapValue(float value, float in_min, float in_max, float out_min, float out_max);

private:
    TestUtils();  // Utility class - no instantiation
};

#endif  // TEST_UTILS_H

