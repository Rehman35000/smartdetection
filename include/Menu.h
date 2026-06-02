// ============================================================
// Menu.h
// The front-end interface of the entire system
// Shows menus, takes input, calls Admin functions
// ============================================================

#ifndef MENU_H
#define MENU_H

#include "Admin.h"   // Menu controls one Admin object

// ============================================================
// CLASS: Menu
// The ONLY class that main.cpp talks to directly
// Creates Admin, handles login, shows menu in a loop
// ============================================================

class Menu {

private:
    Admin admin;    // One Admin object for the whole session

    // ── PRIVATE DISPLAY FUNCTIONS ────────────────────────────
    void showWelcomeScreen() const;
    void showLoginScreen();
    void showMainMenu()      const;
    void showDivider()       const;   // Prints a line of === for decoration

    // ── INPUT HANDLING ───────────────────────────────────────
    int  getChoice(int min, int max) const;   // Validates user input

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    Menu();

    // ── MAIN ENTRY POINT ────────────────────────────────────
    // This is called from main.cpp
    // Runs the login screen then main menu in a loop
    void run();

}; // End of class Menu

#endif