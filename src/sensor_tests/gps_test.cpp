/**
 * @file gps_test.cpp
 * @brief Implementation of u-blox GPS testing
 */

#include "gps_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"

// TODO: Add SparkFun u-blox library include
// #include "SparkFun_u-blox_GNSS_Arduino_Library.h"
// static SFE_UBLOX_GNSS gps;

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
    if (!readPosition(lat, lon, alt)) {
        SerialOutput::printError("GPS", "Failed to read position");
        status.passed = false;
        status.error_msg = "Position read failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    int sat_count = getSatelliteCount();
    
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
    // TODO: Implement with SparkFun u-blox library
    // 
    // if (!gps.begin(GPS_SERIAL)) {
    //     return false;
    // }
    // 
    // // Configure for navigation
    // gps.setNavigationFrequency(1);  // 1 Hz updates
    // gps.setAutoPVT(true);  // Auto get position/velocity/time
    // 
    // return true;
    //
    
    // Detect GPS presence
    return detect();
}

bool GPSTest::waitForFix(uint32_t timeout_ms) {
    // TODO: Implement with SparkFun library
    // 
    // uint32_t start = millis();
    // while (millis() - start < timeout_ms) {
    //     if (gps.getPVT()) {
    //         if (gps.getFixType() >= 2) {  // 2D or better
    //             return true;
    //         }
    //     }
    //     delay(100);
    // }
    // return false;
    
    // Placeholder - always times out (no actual GPS connected in sim)
    uint32_t start = millis();
    while (millis() - start < timeout_ms) {
        delay(100);
    }
    return false;
}

bool GPSTest::readPosition(float& latitude, float& longitude, float& altitude) {
    // TODO: Implement with SparkFun library
    // 
    // if (!gps.getPVT()) {
    //     return false;
    // }
    // 
    // latitude = gps.getLatitude() / 10000000.0f;
    // longitude = gps.getLongitude() / 10000000.0f;
    // altitude = gps.getAltitude() / 1000.0f;
    // 
    // return true;
    
    // Placeholder
    latitude = 40.7128f;   // New York
    longitude = -74.0060f;
    altitude = 10.0f;
    return true;
}

int GPSTest::getSatelliteCount() {
    // TODO: Implement with SparkFun library
    // return gps.getSIV();  // Get number of satellites in view
    
    // Placeholder
    return 12;
}

