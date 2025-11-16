/**
 * @file io_test.h
 * @brief Digital I/O testing (Pyro, Servo, etc.)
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
     * @brief Run servo PWM test
     */
    static TestStatus runServoTest();

private:
    IOTest();  // Utility class
    
    static bool testPyroChannel(int pin, const char* name);
    static bool testServoPWM(int pin, const char* name);
};

#endif  // IO_TEST_H

