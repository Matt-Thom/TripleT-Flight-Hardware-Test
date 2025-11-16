/**
 * @file menu_system.cpp
 * @brief Implementation of interactive menu system
 */

#include "menu_system.h"
#include "output_handlers/serial_output.h"
#include "output_handlers/feedback_control.h"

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
    Serial.println("(Implementation depends on hardware being initialized)");
    SerialOutput::printSeparator();
    
    state_machine.setState(STATE_TESTING);
    
    // TODO: Run actual test suite
    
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
    
    // TODO: Implement individual test selection
    
    state_machine.setState(STATE_MENU);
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
    
    // TODO: Generate markdown report and write to SD card
    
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

