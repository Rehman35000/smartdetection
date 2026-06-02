// ============================================================
// main.cpp
// Entry point of Smart Electricity Theft Detection System
// BSIT II B | OOP Project | Spring 2026
// ============================================================

#include "include/Menu.h"   // Only include Menu — it controls everything

int main() {

    // Create ONE Menu object
    // Menu creates Admin, Admin creates all other objects
    Menu menu;

    // Start the application
    // This runs until user selects Exit
    menu.run();

    return 0;   // Program ended successfully
}