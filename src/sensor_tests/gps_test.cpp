/**
 * @file gps_test.cpp
 * @brief Implementation of u-blox GPS testing
 */

#include "gps_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include <Wire.h>
#include <SPI.h>

// SparkFun u-blox library
#include "SparkFun_u-blox_GNSS_Arduino_Library.h"
static SFE_UBLOX_GNSS gps;

TestStatus GPSTest::runTest() {
    TestStatus status = {true, true, false, nullptr, {0}};
    
    SerialOutput::printTestHeader("u-blox GPS/GNSS Receiver");
    FeedbackControl::feedbackTestStart();
    
    // Initialize
    if (!initialize()) {
        SerialOutput::printError("GPS", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("GPS", true, "Initialized");
    
    // Wait for GPS fix (with timeout)
    Serial.println("  Waiting for GPS fix (up to 30 seconds)...");
    FeedbackControl::ledYellow();  // Yellow while waiting for fix
    
    bool got_fix = waitForFix(GPS_WARMUP_TIME);
    
    if (!got_fix) {
        SerialOutput::printError("GPS", "No fix acquired (cold start)");
        // Cold start GPS may not get fix immediately - not a hard failure
        // Just report as warning
        status.passed = false;  // Still mark as failed test
        status.error_msg = "No GPS fix acquired";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // Read GPS data
    float lat, lon, alt;
    int sat_count = getSatelliteCount();
    
    Serial.print("  Satellites in view: ");
    Serial.println(sat_count);
    
    if (!readPosition(lat, lon, alt)) {
        SerialOutput::printError("GPS", "Failed to read position");
        Serial.print("  (Satellites: ");
        Serial.print(sat_count);
        Serial.println(")");
        status.passed = false;
        status.error_msg = "Position read failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // Print results
    Serial.println();
    Serial.print("  Latitude:  ");
    Serial.println(lat, 6);
    Serial.print("  Longitude: ");
    Serial.println(lon, 6);
    Serial.print("  Altitude:  ");
    Serial.print(alt, 2);
    Serial.println(" m");
    Serial.print("  Satellites: ");
    Serial.println(sat_count);
    
    // Validation
    // Check if we have a reasonable position
    // Earth coordinates: Lat ±90°, Lon ±180°
    bool position_valid = (lat > -90.0f && lat < 90.0f &&
                          lon > -180.0f && lon < 180.0f);
    
    // Check altitude is reasonable (most flights below 20km / 20000m)
    bool altitude_valid = (alt > -500.0f && alt < 20000.0f);
    
    // Check minimum satellite count for reliable position
    bool sats_valid = (sat_count >= 4);  // Need at least 4 for 3D fix
    
    status.passed = position_valid && altitude_valid && sats_valid;
    
    if (!status.passed) {
        Serial.println();
        if (!position_valid) Serial.println("  ⚠ Invalid coordinates");
        if (!altitude_valid) Serial.println("  ⚠ Altitude out of range");
        if (!sats_valid) Serial.println("  ⚠ Insufficient satellites");
        status.error_msg = "GPS data invalid";
        FeedbackControl::feedbackTestFail();
    } else {
        FeedbackControl::feedbackTestPass();
    }
    
    return status;
}

TestStatus GPSTest::runLongTest() {
    TestStatus status = {true, true, false, nullptr, {0}};
    
    SerialOutput::printTestHeader("u-blox GPS (Long-Form Fix Test)");
    FeedbackControl::feedbackTestStart();
    
    if (!initialize()) {
        SerialOutput::printError("GPS", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    Serial.println("  GPS Initialized. Attempting to get a satellite fix.");
    Serial.println("  This test will run indefinitely until a key is pressed.");
    Serial.println("  You can stop the test at any time by sending a character over serial.");
    FeedbackControl::ledYellow();
    
    // This function now runs indefinitely until a fix is found or user cancels.
    bool got_fix = waitForFix(0xFFFFFFFF); // Pass a huge timeout to run "forever"
    
    if (!got_fix) {
        SerialOutput::printError("GPS", "Failed to acquire a fix within the time limit.");
        status.passed = false;
        status.error_msg = "Long test timeout";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // If we get here, a fix was acquired. The rest is the same as the normal test.
    float lat, lon, alt;
    int sat_count = getSatelliteCount();
    
    if (!readPosition(lat, lon, alt)) {
        SerialOutput::printError("GPS", "Failed to read position after getting a fix.");
        status.passed = false;
        status.error_msg = "Position read failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    Serial.println("\n  --- FINAL POSITION ---");
    Serial.print("  Latitude:  "); Serial.println(lat, 6);
    Serial.print("  Longitude: "); Serial.println(lon, 6);
    Serial.print("  Altitude:  "); Serial.print(alt, 2); Serial.println(" m");
    Serial.print("  Satellites: "); Serial.println(sat_count);
    
    status.passed = true;
    FeedbackControl::feedbackTestPass();
    return status;
}

bool GPSTest::detect() {
#if GPS_USE_SPI == 1
    // For SPI, detection is implicit. If it's configured, we assume it's there.
    // The real check happens during initialization.
    return true;
#else
    // For I2C, we can actively probe the bus to see if the device acknowledges.
    return TestUtils::isI2CDevicePresent(GPS_I2C_ADDR);
#endif
}

bool GPSTest::initialize() {
    bool success = false;

#if GPS_USE_SPI == 1
    // Initialize GPS on SPI
    Serial.println("  Initializing GPS on SPI...");
    SPI.begin();
    success = gps.begin(SPI, GPS_SPI_CS_PIN, GPS_SPI_SPEED);
    if (!success) {
        Serial.println("  [ERROR] Failed to initialize GPS on SPI.");
        Serial.println("    Check hardware connections (MISO, MOSI, SCK, CS) and power.");
    } else {
        Serial.println("  GPS initialized on SPI");
    }
#else
    // Initialize GPS on I2C
    Serial.println("  Initializing GPS on I2C...");
    success = gps.begin(Wire, GPS_I2C_ADDR);
    if (!success) {
        Serial.println("  [ERROR] Failed to initialize GPS on I2C.");
        Serial.println("    Check I2C wiring (SDA, SCL) and power.");
    } else {
        Serial.println("  GPS initialized on I2C (0x42)");
    }
#endif

    if (success) {
        // Configure for navigation
        gps.setNavigationFrequency(1);  // 1 Hz updates
        gps.setAutoPVT(true);          // Auto get position/velocity/time
    }
    
    return success;
}

bool GPSTest::waitForFix(uint32_t timeout_ms) {
    uint32_t start = millis();
    uint32_t last_update = 0;
    
    while (true) { // Loop indefinitely until break
        if (Serial.available()) {
            while(Serial.read() != -1); // Clear serial buffer
            Serial.println("\n  Test stopped by user.");
            return false;
        }

        // Check for timeout, unless timeout is max uint32_t
        if (timeout_ms != 0xFFFFFFFF && millis() - start > timeout_ms) {
            break; 
        }

        if (gps.getPVT()) {
            uint8_t fix_type = gps.getFixType();
            
            if (fix_type >= 2) {  // 2D or better
                Serial.println();
                Serial.print("  ✓ GPS fix acquired! (Type: ");
                Serial.print(fix_type);
                Serial.print(") after ");
                Serial.print((millis() - start) / 1000);
                Serial.println(" seconds.");
                return true;
            }
        }

        // Show progress every 10 seconds
        if (millis() - last_update > 10000) {
            last_update = millis();
            Serial.print("  Still waiting for fix... (");
            Serial.print((millis() - start) / 1000);
            Serial.print("s / ");
            Serial.print(timeout_ms / 1000);
            Serial.print("s, Fix Type: ");
            Serial.print(gps.getFixType());
            Serial.print(", Satellites: ");
            Serial.print(gps.getSIV());
            Serial.println(")");
        }
        delay(100);
    }
    
    Serial.println();
    Serial.print("  ✗ GPS fix timeout after ");
    Serial.print(timeout_ms / 1000);
    Serial.println(" seconds.");
    return false;
}

bool GPSTest::readPosition(float& latitude, float& longitude, float& altitude) {
    // Try many times to get fresh PVT data (GPS may take a while to get fresh data)
    // User reported needing up to 30 minutes for first fix - be very patient!
    for (int attempt = 0; attempt < 50; attempt++) {  // 50 attempts x 200ms = 10 seconds
        if (gps.getPVT()) {
            // Get position data (values are in degrees * 10^7 for lat/lon, mm for altitude)
            latitude = gps.getLatitude() / 10000000.0f;
            longitude = gps.getLongitude() / 10000000.0f;
            altitude = gps.getAltitude() / 1000.0f;  // Convert mm to meters
            
            // Verify we got valid data (not all zeros)
            if (latitude != 0.0f || longitude != 0.0f) {
                Serial.print("  Position acquired after ");
                Serial.print(attempt + 1);
                Serial.println(" attempts");
                return true;
            }
        }
        delay(200);  // Wait longer for GPS to populate data
    }
    
    Serial.println("  Debug: getPVT() failed or returned zero coordinates after 50 attempts");
    return false;
}

int GPSTest::getSatelliteCount() {
    return gps.getSIV();  // Get number of satellites in view
}

