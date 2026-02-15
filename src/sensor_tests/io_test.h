/**
 * @file io_test.h
 * @brief Digital I/O testing (Pyro, Servo, LED, Buzzer)
 */

#ifndef IO_TEST_H
#define IO_TEST_H

#include "../config.h"
#include "../test_state_machine.h"

class IOTest {
public:
    /**
     * @brief Run pyro channel continuity test
     */
    static TestStatus runPyroTest();
    
    /**
     * @brief Run tests for all simple I/O (LED, Buzzer, Servos)
     */
    static TestStatus runIOTest();

private:
    IOTest();  // Utility class
    
    static bool testPyroChannel(int pin, const char* name);
    
    // Helper functions for the I/O test
    static void testNeopixels();
    static void testBuzzer();
    static void testServos();
};

#endif  // IO_TEST_H