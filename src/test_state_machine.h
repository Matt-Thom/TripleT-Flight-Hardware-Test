/**
 * @file test_state_machine.h
 * @brief State machine for managing test execution flow
 */

#ifndef TEST_STATE_MACHINE_H
#define TEST_STATE_MACHINE_H

#include "config.h"

enum TestState {
    STATE_BOOT,           // Initial startup
    STATE_SCANNING,       // Detecting hardware
    STATE_TESTING,        // Running tests
    STATE_REPORT,         // Generating report
    STATE_MENU,           // Interactive menu
    STATE_COMPLETION,     // Done
    STATE_ERROR           // Error state
};

enum HardwareComponent {
    COMP_ICM20948,
    COMP_KX134,
    COMP_MS5611,
    COMP_GPS,
    COMP_SD_CARD,
    COMP_NEOPIXEL,
    COMP_BUZZER,
    COMP_PYRO_1,
    COMP_PYRO_2,
    COMP_SERVO_1,
    COMP_SERVO_2,
    COMP_SERVO_3,
    COMP_COUNT
};

struct TestStatus {
    bool detected;
    bool tested;
    bool passed;
    const char* error_msg;
    char detail[128];     // Detailed failure description (runtime formatted)
};

class StateMachine {
public:
    StateMachine();
    
    void setState(TestState new_state);
    TestState getState() const;
    
    void setComponentStatus(HardwareComponent comp, const TestStatus& status);
    TestStatus getComponentStatus(HardwareComponent comp) const;
    
    int getPassCount() const;
    int getFailCount() const;
    int getDetectedCount() const;

    const char* getComponentName(HardwareComponent comp) const;

    void reset();
    
private:
    TestState current_state;
    TestStatus component_status[COMP_COUNT];
    uint32_t state_start_time;
};

#endif  // TEST_STATE_MACHINE_H

