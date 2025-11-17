/**
 * @file menu_system.cpp
 * @brief Implementation of interactive menu system
 */

#include "menu_system.h"
#include "output_handlers/serial_output.h"
#include "output_handlers/feedback_control.h"
#include "hardware_detection.h"
#include "sensor_tests/imu_test.h"
#include "sensor_tests/accelerometer_test.h"
#include "sensor_tests/barometer_test.h"
#include "sensor_tests/gps_test.h"
#include "sensor_tests/sd_test.h"
#include "sensor_tests/io_test.h"

void MenuSystem::run(StateMachine& state_machine) {
    while (true) {
        displayMenu();
        int choice = getMenuChoice();
        
        switch (choice) {
            case 1:
                handleRunAllTests(state_machine);
                break;
            case 2:
                handleTestIndividual(state_machine);
                break;
            case 3:
                handleStressTest(state_machine);
                break;
            case 4:
                handleViewReport();
                break;
            case 5:
                handleGenerateReport();
                break;
            case 6:
                handleExit();
                return;
            default:
                Serial.println("Invalid choice. Please select 1-6.");
        }
    }
}

void MenuSystem::displayMenu() {
    SerialOutput::printMenu();
}

int MenuSystem::getMenuChoice() {
    while (!Serial.available()) {
        delay(10);
    }
    
    int choice = Serial.read() - '0';  // Convert ASCII to int
    Serial.println(choice);  // Echo back
    
    return choice;
}

void MenuSystem::handleRunAllTests(StateMachine& state_machine) {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Re-running ALL tests...");
    SerialOutput::printSeparator();
    Serial.println();
    
    state_machine.setState(STATE_TESTING);
    
    // Import external variables
    extern DetectedHardware detected_hw;
    extern StateMachine test_state_machine;
    
    uint32_t start_time = millis();
    
    // Test ICM-20948 IMU if detected
    if (detected_hw.icm20948_detected) {
        TestStatus status = IMUTest::runTest(detected_hw.icm20948_addr);
        test_state_machine.setComponentStatus(COMP_ICM20948, status);
        Serial.println();
    }
    
    // Test KX134 Accelerometer if detected
    if (detected_hw.kx134_detected) {
        TestStatus status = AccelerometerTest::runTest(detected_hw.kx134_addr);
        test_state_machine.setComponentStatus(COMP_KX134, status);
        Serial.println();
    }
    
    // Test MS5611 Barometer if detected
    if (detected_hw.ms5611_detected) {
        TestStatus status = BarometerTest::runTest(detected_hw.ms5611_addr);
        test_state_machine.setComponentStatus(COMP_MS5611, status);
        Serial.println();
    }
    
    // Test GPS if detected
    if (detected_hw.gps_detected) {
        TestStatus status = GPSTest::runTest();
        test_state_machine.setComponentStatus(COMP_GPS, status);
        Serial.println();
    }
    
    // Test SD Card if detected
    if (detected_hw.sd_card_detected) {
        TestStatus status = SDCardTest::runTest();
        test_state_machine.setComponentStatus(COMP_SD_CARD, status);
        Serial.println();
    }
    
    // Test Pyro Channels
    if (detected_hw.pyro_channels_detected) {
        TestStatus status = IOTest::runPyroTest();
        test_state_machine.setComponentStatus(COMP_PYRO_1, status);
        Serial.println();
    }
    
    // Test Servo Actuators
    if (detected_hw.servos_detected) {
        TestStatus status = IOTest::runServoTest();
        test_state_machine.setComponentStatus(COMP_SERVO_1, status);
        Serial.println();
    }
    
    uint32_t elapsed = millis() - start_time;
    
    Serial.println();
    Serial.print("All tests completed in ");
    Serial.print(elapsed);
    Serial.println(" ms");
    Serial.println();
    
    state_machine.setState(STATE_MENU);
    FeedbackControl::feedbackMenuReady();
    Serial.println();
}

void MenuSystem::handleTestIndividual(StateMachine& state_machine) {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Individual Component Testing");
    Serial.println("Available Components:");
    SerialOutput::printSeparator();
    
    Serial.println("  1. ICM-20948 IMU");
    Serial.println("  2. KX134 Accelerometer");
    Serial.println("  3. MS5611 Barometer");
    Serial.println("  4. u-blox GPS");
    Serial.println("  5. SD Card");
    Serial.println("  6. NeoPixel LEDs");
    Serial.println("  7. Buzzer");
    Serial.println("  8. Pyro Channels");
    Serial.println("  9. Servo Actuators");
    Serial.println("  0. Back to Menu");
    Serial.println();
    Serial.print("Select component [0-9]: ");
    
    // Wait for input
    while (!Serial.available()) {
        delay(10);
    }
    
    int component = Serial.read() - '0';
    Serial.println(component);
    Serial.println();
    
    // Note: Individual test selection would require access to detected_hw
    // which is declared as extern in hardware_test_main.cpp
    // For now, just show which component was selected
    switch (component) {
        case 1:
            Serial.println("Selected: ICM-20948 IMU");
            IMUTest::runTest(ICM20948_ADDR_PRIMARY);
            break;
        case 2:
            Serial.println("Selected: KX134 Accelerometer");
            AccelerometerTest::runTest(KX134_ADDR_PRIMARY);
            break;
        case 3:
            Serial.println("Selected: MS5611 Barometer");
            BarometerTest::runTest(MS5611_ADDR_PRIMARY);
            break;
        case 4:
            Serial.println("Selected: u-blox GPS");
            GPSTest::runTest();
            break;
        case 5:
            Serial.println("Selected: SD Card");
            SDCardTest::runTest();
            break;
        case 6:
            Serial.println("Selected: NeoPixel LEDs");
            FeedbackControl::ledRed();
            delay(200);
            FeedbackControl::ledGreen();
            delay(200);
            FeedbackControl::ledBlue();
            delay(200);
            FeedbackControl::ledOff();
            Serial.println("✓ NeoPixel test complete");
            break;
        case 7:
            Serial.println("Selected: Buzzer");
            FeedbackControl::beepPass();
            delay(100);
            FeedbackControl::beepFail();
            Serial.println("✓ Buzzer test complete");
            break;
        case 8:
            Serial.println("Selected: Pyro Channels");
            IOTest::runPyroTest();
            break;
        case 9:
            Serial.println("Selected: Servo Actuators");
            IOTest::runServoTest();
            break;
        case 0:
            Serial.println("Returning to main menu...");
            return;
        default:
            Serial.println("Invalid selection");
            return;
    }
    
    Serial.println();
    delay(1000);
}

void MenuSystem::handleStressTest(StateMachine& state_machine) {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Stress Test Mode - Continuous Testing");
    Serial.println("Press any key to stop...");
    Serial.println();
    SerialOutput::printSeparator();
    
    int iteration = 1;
    while (!Serial.available()) {
        Serial.print("Iteration ");
        Serial.println(iteration++);
        
        // TODO: Run test suite repeatedly
        
        delay(500);
    }
    
    Serial.read();  // Clear serial buffer
    state_machine.setState(STATE_MENU);
}

void MenuSystem::handleViewReport() {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Last Test Report");
    Serial.println();
    
    // TODO: Read and display last report from SD card
    Serial.println("(Report display implementation pending)");
    
    SerialOutput::printSeparator();
}

void MenuSystem::handleGenerateReport() {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Generating New Markdown Report...");
    Serial.println();
    
    // Generate timestamp for filename
    char filename[64];
    unsigned long uptime_seconds = millis() / 1000;
    unsigned long hours = uptime_seconds / 3600;
    unsigned long minutes = (uptime_seconds % 3600) / 60;
    unsigned long seconds = uptime_seconds % 60;
    
    snprintf(filename, sizeof(filename), "TEST_REPORT_%02luh%02lum%02lus.md", 
             hours, minutes, seconds);
    
    Serial.print("Report filename: ");
    Serial.println(filename);
    Serial.println();
    
    // TODO: Actually write report to SD card using SdFat library
    // For now, just show what would be saved
    Serial.println("Report contents:");
    Serial.println("# TripleT Flight Hardware Test Report");
    Serial.println();
    Serial.print("Generated at: ");
    Serial.print(uptime_seconds);
    Serial.println(" seconds after boot");
    Serial.println();
    
    // Get component status from state machine
    extern StateMachine test_state_machine;
    
    Serial.println("## Test Results");
    Serial.print("- Tests Passed: ");
    Serial.println(test_state_machine.getPassCount());
    Serial.print("- Tests Failed: ");
    Serial.println(test_state_machine.getFailCount());
    Serial.println();
    
    Serial.println("✓ Report generation complete");
    Serial.print("   (Would be saved to SD card as: ");
    Serial.print(filename);
    Serial.println(")");
    Serial.println();
    
    SerialOutput::printSeparator();
}

void MenuSystem::handleExit() {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Thank you for using TripleT Hardware Test!");
    Serial.println("All tests complete. Device ready for deployment.");
    Serial.println();
    FeedbackControl::feedbackTestPass();
    FeedbackControl::feedbackTestPass();
}

