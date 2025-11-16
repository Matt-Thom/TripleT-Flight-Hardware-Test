/**
 * @file serial_output.h
 * @brief Serial console output formatting and management
 */

#ifndef SERIAL_OUTPUT_H
#define SERIAL_OUTPUT_H

#include "../config.h"

class SerialOutput {
public:
    /**
     * @brief Print startup banner
     */
    static void printBanner();
    
    /**
     * @brief Print test header
     */
    static void printTestHeader(const char* test_name);
    
    /**
     * @brief Print formatted result with timestamp
     */
    static void printResult(const char* component, bool passed, const char* details = nullptr);
    
    /**
     * @brief Print sensor reading
     */
    static void printReading(const char* label, float value, const char* unit = "");
    
    /**
     * @brief Print sensor readings (multiple values)
     */
    static void printReadings(const char* sensor_name, 
                             float x, float y, float z,
                             const char* unit = "");
    
    /**
     * @brief Print error message
     */
    static void printError(const char* component, const char* error);
    
    /**
     * @brief Print summary
     */
    static void printSummary(int total, int passed, int failed);
    
    /**
     * @brief Print separator
     */
    static void printSeparator();
    
    /**
     * @brief Print menu
     */
    static void printMenu();

private:
    SerialOutput();  // Utility class
};

#endif  // SERIAL_OUTPUT_H

