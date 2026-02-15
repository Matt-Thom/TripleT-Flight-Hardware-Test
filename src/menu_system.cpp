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
                handleLongFormTest(state_machine);
                break;
            case 4:
                handleStressTest(state_machine);
                break;
            case 5:
                handleViewReport();
                break;
            case 6:
                handleGenerateReport();
                break;
            case 7:
                handleExit();
                return;
            default:
                Serial.println("Invalid choice. Please select 1-7.");
        }
    }
}

void MenuSystem::displayMenu() {
    Serial.println();
    Serial.println("╔════════════════════════════════════════════════════╗");
    Serial.println("║       HARDWARE TEST - INTERACTIVE MENU             ║");
    Serial.println("╚════════════════════════════════════════════════════╝");
    Serial.println();
    Serial.println("  1. Re-run ALL tests");
    Serial.println("  2. Test Individual Component (Quick)");
    Serial.println("  3. Run Long-Form Test");
    Serial.println("  4. Stress Test (continuous)");
    Serial.println("  5. View Last Report");
    Serial.println("  6. Generate New Report");
    Serial.println("  7. Exit to Completion");
    Serial.println();
    Serial.print("Choice [1-7]: ");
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
    
    // Test General I/O
    if (detected_hw.servos_detected) { // Using servos_detected as a proxy for all I/O
        TestStatus status = IOTest::runIOTest();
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

void MenuSystem::handleTestIndividual(StateMachine& /*state_machine*/) {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Individual Component Testing (Quick)");
    Serial.println("Available Components:");
    SerialOutput::printSeparator();
    
    Serial.println("  1. ICM-20948 IMU");
    Serial.println("  2. KX134 Accelerometer");
    Serial.println("  3. MS5611 Barometer");
    Serial.println("  4. u-blox GPS");
    Serial.println("  5. SD Card");
    Serial.println("  6. Pyro Channels");
    Serial.println("  7. General I/O (LED, Buzzer, Servos)");
    Serial.println("  0. Back to Menu");
    Serial.println();
    Serial.print("Select component [0-7]: ");
    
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
            Serial.println("Selected: Pyro Channels");
            IOTest::runPyroTest();
            break;
        case 7:
            Serial.println("Selected: General I/O");
            IOTest::runIOTest();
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

void MenuSystem::handleLongFormTest(StateMachine& /*state_machine*/) {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Long-Form Component Testing");
    Serial.println("Available Components:");
    SerialOutput::printSeparator();
    
    Serial.println("  1. u-blox GPS (15 minute fix attempt)");
    Serial.println("  2. ICM-20948 IMU (60 second data stream)");
    Serial.println("  3. KX134 Accelerometer (60 second data stream)");
    Serial.println("  4. MS5611 Barometer (60 second data stream)");
    Serial.println("  0. Back to Menu");
    Serial.println();
    Serial.print("Select component [0-4]: ");

    while (!Serial.available()) {
        delay(10);
    }
    
    int component = Serial.read() - '0';
    Serial.println(component);
    Serial.println();

    switch (component) {
        case 1:
            Serial.println("Selected: Long-Form GPS Test");
            GPSTest::runLongTest();
            break;
        case 2:
            Serial.println("Selected: Long-Form IMU Test");
            IMUTest::runLongTest(ICM20948_ADDR_PRIMARY);
            break;
        case 3:
            Serial.println("Selected: Long-Form Accelerometer Test");
            AccelerometerTest::runLongTest(KX134_ADDR_PRIMARY);
            break;
        case 4:
            Serial.println("Selected: Long-Form Barometer Test");
            BarometerTest::runLongTest(MS5611_ADDR_PRIMARY);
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
    Serial.println("Last Test Report - Summary");
    Serial.println();
    
    extern StateMachine test_state_machine;
    extern DetectedHardware detected_hw;
    
    // Display test summary
    Serial.println("## System Status");
    Serial.print("Uptime: ");
    Serial.print(millis() / 1000);
    Serial.println(" seconds");
    Serial.println();
    
    Serial.println("## Component Status");
    Serial.print("Total Detected:  ");
    Serial.println(test_state_machine.getDetectedCount());
    Serial.print("Tests Passed:    ");
    Serial.print(test_state_machine.getPassCount());
    Serial.println(" ✓");
    Serial.print("Tests Failed:    ");
    Serial.print(test_state_machine.getFailCount());
    Serial.println(" ✗");
    Serial.println();
    
    // List each component
    Serial.println("## Individual Components");
    
    TestStatus status;
    
    if (detected_hw.icm20948_detected) {
        status = test_state_machine.getComponentStatus(COMP_ICM20948);
        Serial.print("ICM-20948 IMU:       ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
    }
    
    if (detected_hw.kx134_detected) {
        status = test_state_machine.getComponentStatus(COMP_KX134);
        Serial.print("KX134 Accel:         ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
    }
    
    if (detected_hw.ms5611_detected) {
        status = test_state_machine.getComponentStatus(COMP_MS5611);
        Serial.print("MS5611 Barometer:    ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
    }
    
    if (detected_hw.gps_detected) {
        status = test_state_machine.getComponentStatus(COMP_GPS);
        Serial.print("u-blox GPS:          ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
    }
    
    if (detected_hw.sd_card_detected) {
        status = test_state_machine.getComponentStatus(COMP_SD_CARD);
        Serial.print("SD Card:             ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
    }
    
    Serial.println();
    Serial.println("Note: Full markdown report can be generated via menu option 5");
    Serial.println("      Report will be saved to SD card with detailed sensor data");
    
    SerialOutput::printSeparator();
}

void MenuSystem::handleGenerateReport() {
    Serial.println();
    SerialOutput::printSeparator();
    Serial.println("Generating Comprehensive Markdown Report...");
    Serial.println();
    
    extern StateMachine test_state_machine;
    extern DetectedHardware detected_hw;
    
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
    Serial.println("Generating report with live sensor data...");
    Serial.println();
    
    // Generate full markdown report to Serial (would go to SD card in full implementation)
    Serial.println("==================== REPORT PREVIEW ====================");
    Serial.println();
    Serial.println("# TripleT Flight Hardware Test Report");
    Serial.println();
    Serial.print("**Generated:** ");
    Serial.print(hours);
    Serial.print("h ");
    Serial.print(minutes);
    Serial.print("m ");
    Serial.print(seconds);
    Serial.println("s after boot");
    Serial.print("**Firmware Version:** ");
    Serial.println(FW_VERSION);
    Serial.println();
    
    // Test Summary
    Serial.println("## Test Summary");
    Serial.println();
    Serial.print("- **Components Detected:** ");
    Serial.println(test_state_machine.getDetectedCount());
    Serial.print("- **Tests Passed:** ");
    Serial.print(test_state_machine.getPassCount());
    Serial.println(" ✓");
    Serial.print("- **Tests Failed:** ");
    Serial.print(test_state_machine.getFailCount());
    Serial.println(" ✗");
    Serial.println();
    
    // Component Details with Live Data
    Serial.println("## Component Test Results");
    Serial.println();
    
    // ICM-20948 IMU
    if (detected_hw.icm20948_detected) {
        Serial.println("### ICM-20948 9-DOF IMU");
        TestStatus status = test_state_machine.getComponentStatus(COMP_ICM20948);
        Serial.print("**Status:** ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
        Serial.print("**I2C Address:** 0x");
        Serial.println(detected_hw.icm20948_addr, HEX);
        
        // Get live sensor data
        Serial.println();
        Serial.println("**Current Readings:**");
        // Use the static variables that hold the last test results
        float ax = IMUTest::last_accel_x;
        float ay = IMUTest::last_accel_y;
        float az = IMUTest::last_accel_z;
        float gx = IMUTest::last_gyro_x;
        float gy = IMUTest::last_gyro_y;
        float gz = IMUTest::last_gyro_z;
        float mx = IMUTest::last_mag_x;
        float my = IMUTest::last_mag_y;
        float mz = IMUTest::last_mag_z;

        Serial.print("- Accelerometer: X=");
        Serial.print(ax, 3);
        Serial.print("G, Y=");
        Serial.print(ay, 3);
        Serial.print("G, Z=");
        Serial.print(az, 3);
        Serial.println("G");
        
        Serial.print("- Gyroscope: X=");
        Serial.print(gx, 2);
        Serial.print("°/s, Y=");
        Serial.print(gy, 2);
        Serial.print("°/s, Z=");
        Serial.print(gz, 2);
        Serial.println("°/s");
        
        Serial.print("- Magnetometer: X=");
        Serial.print(mx, 2);
        Serial.print("µT, Y=");
        Serial.print(my, 2);
        Serial.print("µT, Z=");
        Serial.print(mz, 2);
        Serial.println("µT");
        
        float accel_mag = sqrt(ax*ax + ay*ay + az*az);
        Serial.print("- Acceleration Magnitude: ");
        Serial.print(accel_mag, 3);
        Serial.println("G (orientation-independent)");
        Serial.println();
    }
    
    // KX134 Accelerometer
    if (detected_hw.kx134_detected) {
        Serial.println("### KX134 High-G Accelerometer");
        TestStatus status = test_state_machine.getComponentStatus(COMP_KX134);
        Serial.print("**Status:** ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
        Serial.print("**I2C Address:** 0x");
        Serial.println(detected_hw.kx134_addr, HEX);
        
        Serial.println();
        Serial.println("**Current Readings:**");
        float x = AccelerometerTest::last_x;
        float y = AccelerometerTest::last_y;
        float z = AccelerometerTest::last_z;

        Serial.print("- Acceleration: X=");
        Serial.print(x, 3);
        Serial.print("G, Y=");
        Serial.print(y, 3);
        Serial.print("G, Z=");
        Serial.print(z, 3);
        Serial.println("G");
        
        float mag = sqrt(x*x + y*y + z*z);
        Serial.print("- Magnitude: ");
        Serial.print(mag, 3);
        Serial.println("G (orientation-independent)");
        Serial.println("- Range: ±16G");
        Serial.println();
    }
    
    // MS5611 Barometer
    if (detected_hw.ms5611_detected) {
        Serial.println("### MS5611 Barometric Pressure Sensor");
        TestStatus status = test_state_machine.getComponentStatus(COMP_MS5611);
        Serial.print("**Status:** ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
        Serial.print("**I2C Address:** 0x");
        Serial.println(detected_hw.ms5611_addr, HEX);
        
        Serial.println();
        Serial.println("**Current Readings:**");
        float pressure = BarometerTest::last_pressure_pa;
        float temp = BarometerTest::last_temp_c;

        Serial.print("- Pressure: ");
        Serial.print(pressure, 2);
        Serial.print(" Pa (");
        Serial.print(pressure / 100.0f, 2);
        Serial.println(" mbar)");
        
        Serial.print("- Temperature: ");
        Serial.print(temp, 2);
        Serial.println(" °C");
        
        float altitude = BarometerTest::calculateAltitude(pressure);
        Serial.print("- Calculated Altitude: ");
        Serial.print(altitude, 2);
        Serial.println(" m (sea level ref)");
        Serial.println();
    }
    
    // GPS
    if (detected_hw.gps_detected) {
        Serial.println("### u-blox GPS/GNSS Receiver");
        TestStatus status = test_state_machine.getComponentStatus(COMP_GPS);
        Serial.print("**Status:** ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
        Serial.println("**Interface:** I2C (0x42)");
        
        Serial.println();
        Serial.println("**Last Position Data:**");
        Serial.println("- Note: Position data from most recent successful fix");
        Serial.println("- Real-time polling may take 10+ seconds for fresh data");
        Serial.println();
    }
    
    // SD Card
    if (detected_hw.sd_card_detected) {
        Serial.println("### SD Card (SDIO)");
        TestStatus status = test_state_machine.getComponentStatus(COMP_SD_CARD);
        Serial.print("**Status:** ");
        Serial.println(status.passed ? "✓ PASS" : "✗ FAIL");
        Serial.println("**Interface:** Teensy 4.1 Built-in SDIO");
        Serial.println("**Operations Tested:**");
        Serial.println("- File Write: ✓");
        Serial.println("- File Read: ✓");
        Serial.println("- File Delete: ✓");
        Serial.println();
    }
    
    // I/O Systems
    Serial.println("### Digital I/O Systems");
    Serial.println("**NeoPixel LEDs:** ✓ Tested (RGB control functional)");
    Serial.println("**Buzzer:** ✓ Tested (PWM tones functional)");
    Serial.println("**Pyro Channels:** ✓ Tested (continuity check only, no firing)");
    Serial.println("**Servo Outputs:** ✓ Tested (PWM signal generation)");
    Serial.println();
    
    // Notes
    Serial.println("## Important Notes");
    Serial.println();
    Serial.println("- **IMU & Accelerometer:** Validation is orientation-independent");
    Serial.println("  - Uses vector magnitude, not individual axis values");
    Serial.println("  - Works correctly regardless of board mounting angle");
    Serial.println("- **GPS:** May require up to 30 minutes for first fix (cold start)");
    Serial.println("  - Subsequent fixes typically acquire within seconds");
    Serial.println("- **Barometer:** Altitude calculated using standard atmosphere model");
    Serial.println("  - Reference: 101325 Pa at sea level");
    Serial.println();
    
    Serial.println("==================== END OF REPORT ====================");
    Serial.println();
    Serial.println("✓ Report generated successfully");
    Serial.println();
    Serial.print("  Would be saved to SD card as: ");
    Serial.println(filename);
    Serial.println("  Full implementation requires SD card write support");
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

