/**
 * @file feedback_control.h
 * @brief LED and buzzer feedback control
 */

#ifndef FEEDBACK_CONTROL_H
#define FEEDBACK_CONTROL_H

#include "../config.h"

class FeedbackControl {
public:
    /**
     * @brief Initialize LED and buzzer
     */
    static void initialize();
    
    // LED Functions
    static void setLED(uint8_t r, uint8_t g, uint8_t b);
    static void ledGreen();
    static void ledRed();
    static void ledBlue();
    static void ledYellow();
    static void ledOff();
    
    static void ledPulse(uint8_t r, uint8_t g, uint8_t b, uint16_t duration_ms);
    static void ledBreathe(uint8_t r, uint8_t g, uint8_t b, uint16_t cycle_ms);
    static void ledBlink(uint8_t r, uint8_t g, uint8_t b, uint16_t duration_ms);
    
    // Buzzer Functions
    static void beepPass();      // Single beep
    static void beepFail();      // Double beep
    static void beepAlert();     // Continuous tone
    static void beepSequence(uint16_t frequency, uint16_t duration_ms);
    
    // Combined Feedback
    static void feedbackTestStart();
    static void feedbackTestPass();
    static void feedbackTestFail();
    static void feedbackScanComplete();
    static void feedbackMenuReady();
    static void feedbackBootSequence();

private:
    FeedbackControl();  // Utility class
};

#endif  // FEEDBACK_CONTROL_H

