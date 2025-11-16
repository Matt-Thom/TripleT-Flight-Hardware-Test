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
    return {false, false, false, "Invalid component"};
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
        component_status[i] = {false, false, false, nullptr};
    }
}

