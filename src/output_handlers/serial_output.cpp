/**
 * @file serial_output.cpp
 * @brief Implementation of serial output formatting
 */

#include "serial_output.h"
#include "../test_utils.h"

void SerialOutput::printBanner() {
    Serial.println();
    Serial.println("╔════════════════════════════════════════════════════╗");
    Serial.println("║  TRIPLET FLIGHT HARDWARE TEST FIRMWARE             ║");
    
    // Calculate padding for version line (box is 52 chars wide, 2 for borders = 50 inside)
    String version_line = "║  Version: ";
    version_line += FW_VERSION;
    int padding_needed = 52 - version_line.length() - 1;  // -1 for closing ║
    for (int i = 0; i < padding_needed; i++) {
        version_line += " ";
    }
    version_line += "║";
    Serial.println(version_line);
    
    Serial.println("╚════════════════════════════════════════════════════╝");
    Serial.println();
}

void SerialOutput::printTestHeader(const char* test_name) {
    Serial.println();
    printSeparator();
    Serial.print("TESTING: ");
    Serial.println(test_name);
    printSeparator();
}

void SerialOutput::printResult(const char* component, bool passed, const char* details) {
    String status = passed ? "✓ PASS" : "✗ FAIL";
    Serial.print("[");
    Serial.print(TestUtils::getTimestamp());
    Serial.print("] ");
    Serial.print(status);
    Serial.print(" - ");
    Serial.print(component);
    
    if (details) {
        Serial.print(" (");
        Serial.print(details);
        Serial.print(")");
    }
    
    Serial.println();
}

void SerialOutput::printReading(const char* label, float value, const char* unit) {
    Serial.print("  ");
    Serial.print(label);
    Serial.print(": ");
    Serial.print(value, 2);
    if (unit && unit[0] != '\0') {
        Serial.print(" ");
        Serial.print(unit);
    }
    Serial.println();
}

void SerialOutput::printReadings(const char* sensor_name, 
                                float x, float y, float z,
                                const char* unit) {
    Serial.print("  ");
    Serial.print(sensor_name);
    Serial.print(": X=");
    Serial.print(x, 2);
    Serial.print(" Y=");
    Serial.print(y, 2);
    Serial.print(" Z=");
    Serial.print(z, 2);
    if (unit && unit[0] != '\0') {
        Serial.print(" ");
        Serial.print(unit);
    }
    Serial.println();
}

void SerialOutput::printError(const char* component, const char* error) {
    Serial.print("[");
    Serial.print(TestUtils::getTimestamp());
    Serial.print("] ERROR - ");
    Serial.print(component);
    Serial.print(": ");
    Serial.println(error);
}

void SerialOutput::printSummary(int total, int passed, int failed) {
    Serial.println();
    printSeparator();
    Serial.println("TEST SUMMARY");
    printSeparator();
    Serial.print("Total Tests: ");
    Serial.println(total);
    Serial.print("Passed:      ");
    Serial.print(passed);
    Serial.print(" ✓");
    Serial.println();
    Serial.print("Failed:      ");
    Serial.print(failed);
    Serial.print(" ✗");
    Serial.println();
    Serial.println();
}

void SerialOutput::printSeparator() {
    for (int i = 0; i < 50; i++) {
        Serial.print("=");
    }
    Serial.println();
}

void SerialOutput::printMenu() {
    Serial.println();
    Serial.println("╔════════════════════════════════════════════════════╗");
    Serial.println("║       HARDWARE TEST - INTERACTIVE MENU             ║");
    Serial.println("╚════════════════════════════════════════════════════╝");
    Serial.println();
    Serial.println("  1. Re-run ALL tests");
    Serial.println("  2. Test Individual Component");
    Serial.println("  3. Stress Test (continuous)");
    Serial.println("  4. View Last Report");
    Serial.println("  5. Generate New Report");
    Serial.println("  6. Exit to Completion");
    Serial.println();
    Serial.print("Choice [1-6]: ");
}

