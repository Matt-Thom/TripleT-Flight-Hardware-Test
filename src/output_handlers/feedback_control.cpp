/**
 * @file feedback_control.cpp
 * @brief Implementation of LED and buzzer feedback
 */

#include "feedback_control.h"
#include <Adafruit_NeoPixel.h>

static Adafruit_NeoPixel pixels(NEOPIXEL_COUNT, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

void FeedbackControl::initialize() {
    // Initialize NeoPixel
    pixels.begin();
    pixels.show();
    
    // Initialize buzzer
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

void FeedbackControl::setLED(uint8_t r, uint8_t g, uint8_t b) {
    for (int i = 0; i < pixels.numPixels(); i++) {
        pixels.setPixelColor(i, pixels.Color(r, g, b));
    }
    pixels.show();
}

void FeedbackControl::ledGreen() {
    setLED(0, 255, 0);
}

void FeedbackControl::ledRed() {
    setLED(255, 0, 0);
}

void FeedbackControl::ledBlue() {
    setLED(0, 0, 255);
}

void FeedbackControl::ledYellow() {
    setLED(255, 255, 0);
}

void FeedbackControl::ledOff() {
    setLED(0, 0, 0);
}

void FeedbackControl::ledPulse(uint8_t r, uint8_t g, uint8_t b, uint16_t duration_ms) {
    setLED(r, g, b);
    delay(duration_ms);
    ledOff();
    delay(duration_ms);
}

void FeedbackControl::ledBreathe(uint8_t r, uint8_t g, uint8_t b, uint16_t cycle_ms) {
    uint16_t half_cycle = cycle_ms / 2;
    for (int brightness = 0; brightness <= 255; brightness += 5) {
        setLED((r * brightness) / 255, (g * brightness) / 255, (b * brightness) / 255);
        delay(half_cycle / 51);
    }
    for (int brightness = 255; brightness >= 0; brightness -= 5) {
        setLED((r * brightness) / 255, (g * brightness) / 255, (b * brightness) / 255);
        delay(half_cycle / 51);
    }
}

void FeedbackControl::ledBlink(uint8_t r, uint8_t g, uint8_t b, uint16_t duration_ms) {
    for (int i = 0; i < 3; i++) {
        setLED(r, g, b);
        delay(duration_ms / 3);
        ledOff();
        delay(duration_ms / 3);
    }
}

void FeedbackControl::beepPass() {
    // Single beep - 200ms at 1000 Hz
    tone(BUZZER_PIN, TONE_PASS, DURATION_BEEP);
    delay(DURATION_BEEP + 100);
    noTone(BUZZER_PIN);
}

void FeedbackControl::beepFail() {
    // Double beep - 100ms at 300 Hz each
    tone(BUZZER_PIN, TONE_FAIL, DURATION_BEEP / 2);
    delay(DURATION_BEEP / 2 + 50);
    noTone(BUZZER_PIN);
    delay(100);
    tone(BUZZER_PIN, TONE_FAIL, DURATION_BEEP / 2);
    delay(DURATION_BEEP / 2 + 50);
    noTone(BUZZER_PIN);
}

void FeedbackControl::beepAlert() {
    // Continuous tone - 1 second at alert frequency
    tone(BUZZER_PIN, TONE_ALERT, DURATION_LONG);
    delay(DURATION_LONG + 100);
    noTone(BUZZER_PIN);
}

void FeedbackControl::beepSequence(uint16_t frequency, uint16_t duration_ms) {
    tone(BUZZER_PIN, frequency, duration_ms);
    delay(duration_ms + 50);
    noTone(BUZZER_PIN);
}

void FeedbackControl::feedbackTestStart() {
    ledYellow();
    beepSequence(TONE_ALERT, 200);
    delay(100);
    ledOff();
}

void FeedbackControl::feedbackTestPass() {
    ledGreen();
    beepPass();
    delay(100);
    ledOff();
}

void FeedbackControl::feedbackTestFail() {
    ledRed();
    beepFail();
    delay(100);
    ledOff();
}

void FeedbackControl::feedbackScanComplete() {
    // 3x short beeps + green sweep
    for (int i = 0; i < 3; i++) {
        beepSequence(TONE_PASS, 100);
        delay(100);
    }
    ledGreen();
    delay(500);
    ledOff();
}

void FeedbackControl::feedbackMenuReady() {
    // 2x long beeps + slow blue pulse
    tone(BUZZER_PIN, TONE_PASS, DURATION_LONG);
    delay(DURATION_LONG + 100);
    noTone(BUZZER_PIN);
    delay(100);
    tone(BUZZER_PIN, TONE_PASS, DURATION_LONG);
    delay(DURATION_LONG + 100);
    noTone(BUZZER_PIN);
    
    for (int i = 0; i < 3; i++) {
        ledBreathe(0, 0, 255, 2000);
    }
}

void FeedbackControl::feedbackBootSequence() {
    // Breathing blue at startup
    ledBreathe(0, 0, 255, 2000);
}

