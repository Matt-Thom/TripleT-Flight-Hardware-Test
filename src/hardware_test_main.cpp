/**
 * @file hardware_test_main.cpp
 * @brief Main entry point for TripleT Flight Hardware Test firmware
 * 
 * Standalone hardware testing firmware for Teensy 4.1
 * Tests all components of the TripleT Flight Platform hardware
 */

#include <Wire.h>
#include "config.h"
#include "test_state_machine.h"
#include "hardware_detection.h"
#include "menu_system.h"
#include "output_handlers/serial_output.h"
#include "output_handlers/feedback_control.h"
#include "sensor_tests/imu_test.h"
#include "sensor_tests/accelerometer_test.h"
#include "sensor_tests/barometer_test.h"
#include "sensor_tests/gps_test.h"
#include "sensor_tests/sd_test.h"
#include "sensor_tests/io_test.h"
#include "test_utils.h"

// Global state machine
StateMachine test_state_machine;
DetectedHardware detected_hw;

// Forward declarations
void runInitialTestPass();
void printTestSummary();

/**
 * @brief Arduino setup function
 * Runs once at startup
 */
void setup() {
    // Initialize hardware
    Serial.begin(SERIAL_BAUD);
    delay(1000);  // Wait for serial to stabilize
    
    // Print startup banner
    SerialOutput::printBanner();
    
    // Initialize feedback (LEDs and buzzer)
    FeedbackControl::initialize();
    FeedbackControl::feedbackBootSequence();
    
    // Change state to scanning
    test_state_machine.setState(STATE_SCANNING);
    
    Serial.println("Initializing hardware...");
    HardwareDetector::initialize();
    
    // Scan for hardware
    detected_hw = HardwareDetector::scanAllHardware();
    
    FeedbackControl::feedbackScanComplete();
    
    // Run initial test pass
    test_state_machine.setState(STATE_TESTING);
    runInitialTestPass();
    
    // Generate report
    test_state_machine.setState(STATE_REPORT);
    printTestSummary();
    
    // Enter menu system
    test_state_machine.setState(STATE_MENU);
    FeedbackControl::feedbackMenuReady();
}

/**
 * @brief Arduino loop function
 * Main program loop
 */
void loop() {
    // Run interactive menu
    MenuSystem::run(test_state_machine);
    
    // If we get here, exit was selected
    test_state_machine.setState(STATE_COMPLETION);
    
    // Stay in completion state - system ready for next power cycle
    while (true) {
        delay(1000);
    }
}

/**
 * @brief Run initial comprehensive test pass
 */
void runInitialTestPass() {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("INITIAL TEST PASS - Detected Components Only");
    SerialOutput::printSeparator();
    Serial.println();

    uint32_t start_time = millis();

    // Test ICM-20948 IMU if detected
    if (detected_hw.icm20948_detected) {
        TwoWire& bus = TestUtils::getWireBus(detected_hw.icm20948_bus);
        TestStatus status = IMUTest::runTest(detected_hw.icm20948_addr, bus);
        test_state_machine.setComponentStatus(COMP_ICM20948, status);
        Serial.println();
    } else {
        Serial.println("[SKIP] ICM-20948 IMU - not detected");
    }

    // Test KX134 Accelerometer if detected
    if (detected_hw.kx134_detected) {
        TwoWire& bus = TestUtils::getWireBus(detected_hw.kx134_bus);
        TestStatus status = AccelerometerTest::runTest(detected_hw.kx134_addr, bus);
        test_state_machine.setComponentStatus(COMP_KX134, status);
        Serial.println();
    } else {
        Serial.println("[SKIP] KX134 Accelerometer - not detected");
    }

    // Test MS5611 Barometer if detected
    if (detected_hw.ms5611_detected) {
        TwoWire& bus = TestUtils::getWireBus(detected_hw.ms5611_bus);
        TestStatus status = BarometerTest::runTest(detected_hw.ms5611_addr, bus);
        test_state_machine.setComponentStatus(COMP_MS5611, status);
        Serial.println();
    } else {
        Serial.println("[SKIP] MS5611 Barometer - not detected");
    }

    // Test GPS if detected
    if (detected_hw.gps_detected) {
        TestStatus status = GPSTest::runTest();
        test_state_machine.setComponentStatus(COMP_GPS, status);
        Serial.println();
    } else {
        Serial.println("[SKIP] u-blox GPS - not detected");
    }

    // Test SD Card if detected
    if (detected_hw.sd_card_detected) {
        TestStatus status = SDCardTest::runTest();
        test_state_machine.setComponentStatus(COMP_SD_CARD, status);
        Serial.println();
    } else {
        Serial.println("[SKIP] SD Card - not detected");
    }

    // Test Pyro Channels
    if (detected_hw.pyro_channels_detected) {
        TestStatus status = IOTest::runPyroTest();
        test_state_machine.setComponentStatus(COMP_PYRO_1, status);
        Serial.println();
    }

    // Test general I/O (LED, Buzzer, Servos)
    if (detected_hw.neopixel_detected || detected_hw.buzzer_detected || detected_hw.servos_detected) {
        TestStatus status = IOTest::runIOTest();
        test_state_machine.setComponentStatus(COMP_SERVO_1, status);
        Serial.println();
    }

    uint32_t elapsed = millis() - start_time;

    Serial.println();
    Serial.print("Test pass completed in ");
    Serial.print(elapsed);
    Serial.println(" ms");
    Serial.println();
}

/**
 * @brief Print final test summary
 */
void printTestSummary() {
    int pass_count = test_state_machine.getPassCount();
    int fail_count = test_state_machine.getFailCount();
    int total_tested = pass_count + fail_count;

    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("TEST RESULTS SUMMARY");
    SerialOutput::printSeparator();
    Serial.println();

    Serial.print("Components Detected: ");
    Serial.println(test_state_machine.getDetectedCount());

    Serial.print("Components Tested:  ");
    Serial.println(total_tested);

    Serial.print("Tests Passed:       ");
    Serial.print(pass_count);
    Serial.println(" ✓");

    Serial.print("Tests Failed:       ");
    Serial.print(fail_count);
    Serial.println(" ✗");

    Serial.println();

    if (fail_count == 0 && pass_count > 0) {
        Serial.println("Overall Status:     ALL PASS");
        FeedbackControl::feedbackTestPass();
    } else if (fail_count > 0 && pass_count > 0) {
        Serial.println("Overall Status:     PARTIAL PASS");
        FeedbackControl::feedbackTestFail();
    } else {
        Serial.println("Overall Status:     NO TESTS PASSED");
        FeedbackControl::feedbackTestFail();
    }

    // Detailed failure report
    if (fail_count > 0) {
        Serial.println();
        SerialOutput::printSeparator();
        Serial.println("FAILURE DETAILS");
        SerialOutput::printSeparator();
        Serial.println();

        for (int i = 0; i < COMP_COUNT; i++) {
            TestStatus status = test_state_machine.getComponentStatus((HardwareComponent)i);
            if (status.tested && !status.passed) {
                Serial.print("  FAIL: ");
                Serial.println(test_state_machine.getComponentName((HardwareComponent)i));

                if (status.error_msg) {
                    Serial.print("    Reason: ");
                    Serial.println(status.error_msg);
                }

                if (status.detail[0] != '\0') {
                    Serial.print("    Detail: ");
                    Serial.println(status.detail);
                }

                Serial.println();
            }
        }
    }

    // Not-detected report
    Serial.println();
    Serial.println("Hardware not detected (skipped):");
    bool any_skipped = false;
    if (!detected_hw.icm20948_detected) { Serial.println("  - ICM-20948 IMU"); any_skipped = true; }
    if (!detected_hw.kx134_detected) { Serial.println("  - KX134 Accelerometer"); any_skipped = true; }
    if (!detected_hw.ms5611_detected) { Serial.println("  - MS5611 Barometer"); any_skipped = true; }
    if (!detected_hw.gps_detected) { Serial.println("  - u-blox GPS"); any_skipped = true; }
    if (!detected_hw.sd_card_detected) { Serial.println("  - SD Card"); any_skipped = true; }
    if (!any_skipped) { Serial.println("  (none - all hardware detected)"); }

    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Ready for interactive menu...");
    Serial.println();
}

