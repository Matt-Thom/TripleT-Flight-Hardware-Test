/**
 * @file sd_test.cpp
 * @brief Implementation of SD Card testing using SdFat library.
 */

#include "sd_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include <SdFat.h>

// SdFat object for the built-in SDIO port on Teensy 4.1
static SdFs sd;
#define SD_CONFIG SdioConfig(FIFO_SDIO)
#define TEST_FILENAME "hw_test.txt"

TestStatus SDCardTest::runTest() {
    TestStatus status = {true, true, false, nullptr, {0}};
    
    SerialOutput::printTestHeader("SD Card (SDIO)");
    FeedbackControl::feedbackTestStart();
    
    if (!initialize()) {
        status.passed = false;
        // The error message is set inside initialize()
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("SD Card", true, "Initialized");
    
    if (!testFileWrite()) {
        SerialOutput::printError("SD Card", "Write test failed");
        status.passed = false;
        status.error_msg = "Write failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("SD Card", true, "Write successful");
    
    if (!testFileRead()) {
        SerialOutput::printError("SD Card", "Read test failed");
        status.passed = false;
        status.error_msg = "Read failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("SD Card", true, "Read successful");
    
    if (!testFileDelete()) {
        SerialOutput::printError("SD Card", "File cleanup failed");
        // This is not a critical failure, but should be noted.
    } else {
        SerialOutput::printResult("SD Card", true, "Cleanup successful");
    }
    
    Serial.println("\n  SD Card Operations Summary:");
    Serial.println("  ✓ Filesystem initialized");
    Serial.println("  ✓ Write test passed");
    Serial.println("  ✓ Read test passed");
    
    status.passed = true;
    FeedbackControl::feedbackTestPass();
    
    return status;
}

bool SDCardTest::initialize() {
    Serial.print("  Initializing SD card...");
    if (!sd.begin(SD_CONFIG)) {
        Serial.println(" fail");
        uint8_t errorCode = sd.sdErrorCode();
        if (errorCode == 0x17) {
            SerialOutput::printError("SD Card", "Activation failed (Error 0x17).");
            Serial.println("    This is a hardware issue. Check:");
            Serial.println("    - SD card is inserted correctly.");
            Serial.println("    - SD card is not damaged.");
            Serial.println("    - Wiring to the SD slot is secure.");
        } else {
            SerialOutput::printError("SD Card", "sd.begin() failed.");
            sd.initErrorPrint(&Serial);
        }
        return false;
    }
    Serial.println(" done.");

    // Check if a card is actually present
    if (sd.card()->type() == 0) {
        SerialOutput::printError("SD Card", "No SD card detected.");
        return false;
    }

    Serial.print("  Card type: ");
    Serial.println(sd.card()->type());
    
    return true;
}

bool SDCardTest::testFileWrite() {
    FsFile file;
    const char* test_string = "TripleT Hardware Test OK";

    if (!file.open(TEST_FILENAME, O_WRONLY | O_CREAT | O_TRUNC)) {
        SerialOutput::printError("SD Card", "Failed to open file for writing.");
        return false;
    }
    
    file.println(test_string);
    file.close();

    return true;
}

bool SDCardTest::testFileRead() {
    FsFile file;
    char buffer[100] = {0};

    if (!file.open(TEST_FILENAME, O_RDONLY)) {
        SerialOutput::printError("SD Card", "Failed to open file for reading.");
        return false;
    }

    int bytes_read = file.read(buffer, sizeof(buffer) - 1);
    file.close();

    if (bytes_read <= 0) {
        SerialOutput::printError("SD Card", "Failed to read from file.");
        return false;
    }

    // Trim newline characters for comparison
    for (int i = strlen(buffer) - 1; i >= 0; i--) {
        if (buffer[i] == '\r' || buffer[i] == '\n') {
            buffer[i] = '\0';
        } else {
            break;
        }
    }

    const char* expected_string = "TripleT Hardware Test OK";
    if (strcmp(buffer, expected_string) != 0) {
        SerialOutput::printError("SD Card", "Read data does not match written data.");
        Serial.print("  Expected: '");
        Serial.print(expected_string);
        Serial.println("'");
        Serial.print("  Got: '");
        Serial.print(buffer);
        Serial.println("'");
        return false;
    }

    return true;
}

bool SDCardTest::testFileDelete() {
    if (!sd.remove(TEST_FILENAME)) {
        SerialOutput::printError("SD Card", "Failed to remove test file.");
        return false;
    }
    return true;
}