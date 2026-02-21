/**
 * @file accelerometer_test.cpp
 * @brief Implementation of KX134 High-G Accelerometer testing
 */

#include "accelerometer_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include "SparkFun_KX13X.h"

// Define static variables for last readings
float AccelerometerTest::last_x = 0, AccelerometerTest::last_y = 0, AccelerometerTest::last_z = 0;

// SparkFun KX13X library
static SparkFun_KX134 accel;

TestStatus AccelerometerTest::runTest(uint8_t i2c_address, TwoWire& bus) {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("KX134 High-G Accelerometer");
    FeedbackControl::feedbackTestStart();

    // Initialize
    if (!initialize(i2c_address, bus)) {
        const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
        snprintf(status.detail, sizeof(status.detail),
                 "KX134 init failed at 0x%02X on %s: check wiring/power",
                 i2c_address, bus_name);
        SerialOutput::printError("KX134", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    SerialOutput::printResult("KX134", true, "Initialized and configured");

    // Wait for data to be ready
    Serial.println("  Waiting for first data ready flag...");
    uint32_t wait_start = millis();
    while (!accel.dataReady()) {
        if (millis() - wait_start > 2000) { // 2 second timeout
            const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
            snprintf(status.detail, sizeof(status.detail),
                     "KX134 timed out waiting for dataReady at 0x%02X on %s (2000ms)",
                     i2c_address, bus_name);
            SerialOutput::printError("KX134", "Timed out waiting for dataReady() flag.");
            Serial.println("    The sensor is not producing new data. Check hardware.");
            status.passed = false;
            status.error_msg = "Timeout on dataReady";
            FeedbackControl::feedbackTestFail();
            return status;
        }
        delay(10);
    }
    Serial.println("  Data is ready. Collecting samples...");
    
    // Read samples
    float avg_x = 0, avg_y = 0, avg_z = 0;
    int valid_samples = 0;
    
    for (int i = 0; i < KX134_SAMPLE_COUNT; i++) {
        if (accel.dataReady()) {
            outputData accelData;
            if (accel.getAccelData(&accelData)) {
                avg_x += accelData.xData;
                avg_y += accelData.yData;
                avg_z += accelData.zData;
                valid_samples++;
            }
        }
        delay(KX134_ACQUISITION_DELAY);
    }
    
    if (valid_samples == 0) {
        snprintf(status.detail, sizeof(status.detail),
                 "KX134 collected 0/%d samples: no data from sensor",
                 KX134_SAMPLE_COUNT);
        SerialOutput::printError("KX134", "No valid samples collected");
        status.passed = false;
        status.error_msg = "No valid samples";
        FeedbackControl::feedbackTestFail();
        return status;
    }
    
    // Calculate averages
    avg_x /= valid_samples;
    avg_y /= valid_samples;
    avg_z /= valid_samples;

    // Store for reporting
    last_x = avg_x;
    last_y = avg_y;
    last_z = avg_z;
    
    // Print results
    Serial.println();
    SerialOutput::printReadings("Acceleration", avg_x, avg_y, avg_z, "G");
    
    float magnitude = sqrt(avg_x*avg_x + avg_y*avg_y + avg_z*avg_z);
    Serial.println();
    Serial.print("  ℹ Acceleration Magnitude: ");
    Serial.print(magnitude, 3);
    Serial.println(" G");
    
    status.passed = true;
    FeedbackControl::feedbackTestPass();
    
    return status;
}

TestStatus AccelerometerTest::runLongTest(uint8_t i2c_address, TwoWire& bus) {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("KX134 (Long-Form Data Stream)");

    if (!initialize(i2c_address, bus)) {
        const char* bus_name = (&bus == &Wire) ? "Wire" : (&bus == &Wire1) ? "Wire1" : "Wire2";
        snprintf(status.detail, sizeof(status.detail),
                 "KX134 init failed at 0x%02X on %s: check wiring/power",
                 i2c_address, bus_name);
        SerialOutput::printError("KX134", "Initialization failed");
        status.passed = false;
        status.error_msg = "Initialization failed";
        return status;
    }
    
    Serial.println("  Streaming sensor data indefinitely...");
    Serial.println("  You can stop the test at any time by sending a character over serial.");
    
    while (!Serial.available()) {
        if (accel.dataReady()) {
            outputData accelData;
            if (accel.getAccelData(&accelData)) {
                Serial.print("A(G): X=");
                Serial.print(accelData.xData, 3);
                Serial.print(" Y=");
                Serial.print(accelData.yData, 3);
                Serial.print(" Z=");
                Serial.println(accelData.zData, 3);
            }
        }
        delay(100); // ODR is 100Hz, so delay 100ms for 10Hz stream
    }

    while(Serial.read() != -1); // Clear serial buffer
    Serial.println("\n  Test stopped by user.");
    Serial.println("\n  Long-form Accelerometer test complete.");
    status.passed = true;
    return status;
}

bool AccelerometerTest::detect(uint8_t& address) {
    bool primary = TestUtils::isI2CDevicePresent(KX134_ADDR_PRIMARY);
    if (primary) {
        address = KX134_ADDR_PRIMARY;
        return true;
    }
    
    bool alternate = TestUtils::isI2CDevicePresent(KX134_ADDR_ALTERNATE);
    if (alternate) {
        address = KX134_ADDR_ALTERNATE;
    }
    return alternate;
}

bool AccelerometerTest::initialize(uint8_t address, TwoWire& bus) {
    Serial.println("  Initializing KX134...");

    // begin() must be called first to establish I2C communication
    if (!accel.begin(bus, address)) {
        Serial.println("  [ERROR] KX134 begin() failed. Check wiring and WHO_AM_I value.");
        return false;
    }
    Serial.println("  KX134 begin() successful.");

    // Now that communication is established, disable accel before reconfiguring
    accel.enableAccel(false);
    delay(20);

    // Perform a software reset to ensure clean slate
    if (accel.softwareReset()) {
        Serial.println("  Software reset complete.");
    } else {
        Serial.println("  [WARNING] Software reset failed.");
    }
    delay(100); // Give it time to recover from reset

    // Disable before configuration
    accel.enableAccel(false);

    if (!accel.setRange(SFE_KX134_RANGE16G)) {
        Serial.println("  [ERROR] KX134 setRange() failed");
        return false;
    }

    // Set Output Data Rate to 100Hz (0x08)
    if (!accel.setOutputDataRate(0x08)) {
        Serial.println("  [ERROR] KX134 setOutputDataRate() failed");
        return false;
    }

    if (!accel.enableDataEngine()) {
        Serial.println("  [ERROR] KX134 enableDataEngine() failed");
        return false;
    }

    // Finally, enable the accelerometer
    if (!accel.enableAccel(true)) {
        Serial.println("  [ERROR] KX134 enableAccel() failed");
        return false;
    }
    
    Serial.println("  KX134 configured successfully.");
    return true;
}
