/**
 * @file menu_system.h
 * @brief Interactive menu system for hardware testing
 */

#ifndef MENU_SYSTEM_H
#define MENU_SYSTEM_H

#include "config.h"
#include "test_state_machine.h"

class MenuSystem {
public:
    /**
     * @brief Run the main interactive menu
     */
    static void run(StateMachine& state_machine);
    
private:
    MenuSystem();  // Utility class
    
    static void displayMenu();
    static int getMenuChoice();
    static void handleRunAllTests(StateMachine& state_machine);
    static void handleTestIndividual(StateMachine& state_machine);
    static void handleLongFormTest(StateMachine& state_machine);
    static void handleStressTest(StateMachine& state_machine);
    static void handleViewReport();
    static void handleGenerateReport();
    static void handleExit();
};

#endif  // MENU_SYSTEM_H

