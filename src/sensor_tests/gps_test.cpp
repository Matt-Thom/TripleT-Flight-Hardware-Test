/**
 * @file gps_test.cpp
 * @brief Implementation of u-blox GPS testing
 */

#include "gps_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include <Wire.h>

// SparkFun u-blox library
#include "SparkFun_u-blox_GNSS_Arduino_Library.h"
static SFE_UBLOX_GNSS gps;

TestStatus GPSTest::runTest() {
    TestStatus status = {true, true, false, nullptr};
    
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

bool GPSTest::detect() {
    // Send UBX protocol ping to GPS
    uint8_t ubx_ping[] = {0xB5, 0x62, 0x06, 0x00, 0x00, 0x00, 0x06, 0x18};
    
    GPS_SERIAL.write(ubx_ping, sizeof(ubx_ping));
    
    // Wait for response with timeout
    uint32_t start = millis();
    while (millis() - start < 500) {
        if (GPS_SERIAL.available()) {
            GPS_SERIAL.read();  // Clear buffer
            return true;
        }
    }
    
    return false;
}

bool GPSTest::initialize() {
    // Check if GPS is on I2C (address 0x42)
    if (TestUtils::isI2CDevicePresent(GPS_I2C_ADDR)) {
        // Initialize GPS on I2C
        if (!gps.begin(Wire, GPS_I2C_ADDR)) {
            Serial.println("  Failed to initialize GPS on I2C");
            return false;
        }
        Serial.println("  GPS initialized on I2C (0x42)");
    } else {
        // Try UART initialization
        if (!gps.begin(GPS_SERIAL)) {
            Serial.println("  Failed to initialize GPS on UART");
            return false;
        }
        Serial.println("  GPS initialized on UART (Serial1)");
    }
    
    // Configure for navigation
    gps.setNavigationFrequency(1);  // 1 Hz updates
    gps.setAutoPVT(true);  // Auto get position/velocity/time
    
    return true;
}

bool GPSTest::waitForFix(uint32_t timeout_ms) {
    uint32_t start = millis();
    int check_count = 0;
    
    while (millis() - start < timeout_ms) {
        if (gps.getPVT()) {
            uint8_t fix_type = gps.getFixType();
            check_count++;
            
            if (fix_type >= 2) {  // 2D or better (2=2D, 3=3D, 4=GNSS+DR)
                Serial.print("  GPS fix acquired (type ");
                Serial.print(fix_type);
                Serial.print(") after ");
                Serial.print((millis() - start) / 1000);
                Serial.println(" seconds");
                return true;
            }
            
            // Show progress every 5 seconds
            if (check_count % 50 == 0) {
                Serial.print("  Still waiting for fix... (");
                Serial.print((millis() - start) / 1000);
                Serial.print("s elapsed, fix type: ");
                Serial.print(fix_type);
                Serial.println(")");
            }
        }
        delay(100);
    }
    
    Serial.print("  GPS fix timeout after ");
    Serial.print(timeout_ms / 1000);
    Serial.println(" seconds");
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

