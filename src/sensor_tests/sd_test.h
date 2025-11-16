/**
 * @file sd_test.h
 * @brief SD Card filesystem testing
 */

#ifndef SD_TEST_H
#define SD_TEST_H

#include "../config.h"
#include "../test_state_machine.h"

class SDCardTest {
public:
    /**
     * @brief Run complete SD card test
     */
    static TestStatus runTest();

private:
    SDCardTest();  // Utility class
    
    static bool initialize();
    static bool testFileWrite();
    static bool testFileRead();
    static bool testFileDelete();
};

#endif  // SD_TEST_H

