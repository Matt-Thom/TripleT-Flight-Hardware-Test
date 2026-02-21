/**
 * @file test_state_machine.cpp
 * @brief Implementation of test state machine
 */

#include "test_state_machine.h"

StateMachine::StateMachine() : current_state(STATE_BOOT), state_start_time(0) {
    reset();
}

void StateMachine::setState(TestState new_state) {
    current_state = new_state;
    state_start_time = millis();
}

TestState StateMachine::getState() const {
    return current_state;
}

void StateMachine::setComponentStatus(HardwareComponent comp, const TestStatus& status) {
    if (comp < COMP_COUNT) {
        component_status[comp] = status;
    }
}

TestStatus StateMachine::getComponentStatus(HardwareComponent comp) const {
    if (comp < COMP_COUNT) {
        return component_status[comp];
    }
    return {false, false, false, "Invalid component", {0}};
}

int StateMachine::getPassCount() const {
    int count = 0;
    for (int i = 0; i < COMP_COUNT; i++) {
        if (component_status[i].tested && component_status[i].passed) {
            count++;
        }
    }
    return count;
}

int StateMachine::getFailCount() const {
    int count = 0;
    for (int i = 0; i < COMP_COUNT; i++) {
        if (component_status[i].tested && !component_status[i].passed) {
            count++;
        }
    }
    return count;
}

int StateMachine::getDetectedCount() const {
    int count = 0;
    for (int i = 0; i < COMP_COUNT; i++) {
        if (component_status[i].detected) {
            count++;
        }
    }
    return count;
}

void StateMachine::reset() {
    for (int i = 0; i < COMP_COUNT; i++) {
        component_status[i] = {false, false, false, nullptr, {0}};
    }
}

const char* StateMachine::getComponentName(HardwareComponent comp) const {
    switch (comp) {
        case COMP_ICM20948:  return "ICM-20948 IMU";
        case COMP_KX134:     return "KX134 Accelerometer";
        case COMP_MS5611:    return "MS5611 Barometer";
        case COMP_GPS:       return "u-blox GPS";
        case COMP_SD_CARD:   return "SD Card";
        case COMP_NEOPIXEL:  return "NeoPixel LEDs";
        case COMP_BUZZER:    return "Buzzer";
        case COMP_PYRO_1:    return "Pyro Channel 1";
        case COMP_PYRO_2:    return "Pyro Channel 2";
        case COMP_SERVO_1:   return "Servo 1";
        case COMP_SERVO_2:   return "Servo 2";
        case COMP_SERVO_3:   return "Servo 3";
        default:             return "Unknown";
    }
}

