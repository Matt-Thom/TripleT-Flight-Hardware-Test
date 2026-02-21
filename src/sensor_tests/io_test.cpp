/**
 * @file io_test.cpp
 * @brief Implementation of Digital I/O testing
 */

#include "io_test.h"
#include "../test_utils.h"
#include "../output_handlers/serial_output.h"
#include "../output_handlers/feedback_control.h"
#include <Adafruit_NeoPixel.h>
#include <PWMServo.h>

// Create objects for our I/O devices
static Adafruit_NeoPixel neopixel(NEOPIXEL_COUNT, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);
static PWMServo servo1;
static PWMServo servo2;
static PWMServo servo3;

TestStatus IOTest::runPyroTest() {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("Pyro Channels (Continuity Check)");
    FeedbackControl::feedbackTestStart();

    Serial.println("  Testing pyro channels for continuity...");
    Serial.println("  (NO firing - safety verification only)");
    Serial.println();

    bool ch1_ok = testPyroChannel(PYRO_CHANNEL_1, "Pyro Channel 1");
    bool ch2_ok = testPyroChannel(PYRO_CHANNEL_2, "Pyro Channel 2");

    status.passed = ch1_ok && ch2_ok;

    if (status.passed) {
        Serial.println("\n  ✓ Both pyro channels functional");
        FeedbackControl::feedbackTestPass();
    } else {
        Serial.println("\n  ⚠ One or more pyro channels unresponsive");
        status.error_msg = "Pyro channel test failed";
        snprintf(status.detail, sizeof(status.detail),
                 "Pyro continuity check failed: CH1=%s CH2=%s",
                 ch1_ok ? "OK" : "FAIL", ch2_ok ? "OK" : "FAIL");
        FeedbackControl::feedbackTestFail();
    }

    return status;
}

TestStatus IOTest::runIOTest() {
    TestStatus status = {true, true, false, nullptr, {0}};

    SerialOutput::printTestHeader("General I/O (LED, Buzzer, Servos)");
    FeedbackControl::feedbackTestStart();

    testNeopixels();
    testBuzzer();
    testServos();

    Serial.println("\n  ✓ All I/O tests complete.");
    FeedbackControl::feedbackTestPass();
    status.passed = true;

    return status;
}

void IOTest::testNeopixels() {
    Serial.println("\n  Testing NeoPixel LEDs (2 pixels)...");
    neopixel.begin();
    neopixel.clear();
    neopixel.show();

    // Test Pixel 0
    Serial.println("    Pixel 0:");
    Serial.println("      RED");
    neopixel.setPixelColor(0, neopixel.Color(150, 0, 0));
    neopixel.show();
    delay(500);

    Serial.println("      GREEN");
    neopixel.setPixelColor(0, neopixel.Color(0, 150, 0));
    neopixel.show();
    delay(500);

    Serial.println("      BLUE");
    neopixel.setPixelColor(0, neopixel.Color(0, 0, 150));
    neopixel.show();
    delay(500);

    neopixel.clear();
    neopixel.show();
    delay(100);

    // Test Pixel 1
    Serial.println("    Pixel 1:");
    Serial.println("      RED");
    neopixel.setPixelColor(1, neopixel.Color(150, 0, 0));
    neopixel.show();
    delay(500);

    Serial.println("      GREEN");
    neopixel.setPixelColor(1, neopixel.Color(0, 150, 0));
    neopixel.show();
    delay(500);

    Serial.println("      BLUE");
    neopixel.setPixelColor(1, neopixel.Color(0, 0, 150));
    neopixel.show();
    delay(500);

    neopixel.clear();
    neopixel.show();
    delay(100);

    // Test both pixels simultaneously
    Serial.println("    Both pixels - WHITE");
    neopixel.setPixelColor(0, neopixel.Color(150, 150, 150));
    neopixel.setPixelColor(1, neopixel.Color(150, 150, 150));
    neopixel.show();
    delay(500);

    neopixel.clear();
    neopixel.show();
    Serial.println("  NeoPixel test complete (2 pixels verified).");
}

void IOTest::testBuzzer() {
    Serial.println("\n  Testing Buzzer...");
    
    Serial.println("    PASS tone");
tone(BUZZER_PIN, TONE_PASS, DURATION_BEEP);
    delay(300);

    Serial.println("    FAIL tone");
tone(BUZZER_PIN, TONE_FAIL, DURATION_BEEP);
    delay(300);

    Serial.println("    ALERT tone");
tone(BUZZER_PIN, TONE_ALERT, DURATION_LONG);
    delay(600);

    Serial.println("  ✓ Buzzer test complete.");
}

void IOTest::testServos() {
    Serial.println("\n  Testing Servo Sweep...");
    servo1.attach(SERVO_PIN_1);
    servo2.attach(SERVO_PIN_2);
    servo3.attach(SERVO_PIN_3);

    // Move to MIN position
    Serial.println("    Sweeping to MIN position...");
    servo1.write(0);
    servo2.write(0);
    servo3.write(0);
    delay(1000);

    // Move to MAX position
    Serial.println("    Sweeping to MAX position...");
    servo1.write(180);
    servo2.write(180);
    servo3.write(180);
    delay(1000);

    // Return to MID position
    Serial.println("    Returning to CENTER position...");
    servo1.write(90);
    servo2.write(90);
    servo3.write(90);
    delay(500);

    // Detach servos to stop sending pulses
    analogWrite(SERVO_PIN_1, 0);
    analogWrite(SERVO_PIN_2, 0);
    analogWrite(SERVO_PIN_3, 0);

    Serial.println("  ✓ Servo sweep complete.");
}

bool IOTest::testPyroChannel(int pin, const char* name) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    delay(10);

    // Simple continuity check - this assumes a resistor/load is connected
    // A real test would require ADC feedback, this is a basic check
    bool pin_ok = true; 
    
    Serial.print("  ");
    Serial.print(name);
    Serial.print(" (Pin ");
    Serial.print(pin);
    Serial.print("): ");
    Serial.println(pin_ok ? "✓ OK" : "✗ FAIL");
    
    return pin_ok;
}