// ============================================================
// Menu.cpp
// Console interface — the face of the entire system
// ============================================================

#include "../include/Menu.h"
#include <iostream>
#include <limits>
#include <string>

// ── CONSTRUCTOR ─────────────────────────────────────────────
Menu::Menu() {
    // Admin object is created automatically here
}

// ── showDivider ──────────────────────────────────────────────
void Menu::showDivider() const {
    std::cout << "============================================\n";
}

// ── showWelcomeScreen ────────────────────────────────────────
void Menu::showWelcomeScreen() const {
    showDivider();
    std::cout << "  SMART ELECTRICITY THEFT DETECTION SYSTEM\n";
    std::cout << "  WAPDA Management Console v1.0\n";
    std::cout << "  BSIT II B | OOP Project | Spring 2026\n";
    showDivider();
}

// ── showLoginScreen ──────────────────────────────────────────
void Menu::showLoginScreen() {
    showWelcomeScreen();

    std::string user, pass;
    int attempts = 0;

    while (!admin.getLoginStatus() && attempts < 3) {
        std::cout << "\nUsername : ";
        std::cin >> user;
        std::cout << "Password : ";
        std::cin >> pass;

        if (admin.login(user, pass)) {
            std::cout << "\nLogin successful! Welcome, Admin.\n";
        } else {
            attempts++;
            std::cout << "Invalid credentials. "
                      << (3 - attempts) << " attempts left.\n";
        }
    }

    if (!admin.getLoginStatus()) {
        std::cout << "\nToo many failed attempts. Exiting.\n";
        exit(0);   // Hard stop after 3 failures
    }
}

// ── showMainMenu ─────────────────────────────────────────────
void Menu::showMainMenu() const {
    std::cout << "\n";
    showDivider();
    std::cout << "           MAIN MENU\n";
    showDivider();
    std::cout << "  1. Add New Consumer\n";
    std::cout << "  2. Enter Meter Reading\n";
    std::cout << "  3. Detect Theft\n";
    std::cout << "  4. Calculate Bill\n";
    std::cout << "  5. View Monthly Report\n";
    std::cout << "  6. View All Consumers\n";
    std::cout << "  7. Save Data\n";
    std::cout << "  8. Load Data\n";
    std::cout << "  9. Exit\n";
    showDivider();
    std::cout << "  Enter your choice (1-9): ";
}

// ── getChoice ────────────────────────────────────────────────
// Validates that input is a number within allowed range
int Menu::getChoice(int minVal, int maxVal) const {
    int choice;
    while (!(std::cin >> choice) || choice < minVal || choice > maxVal) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid. Enter " << minVal
                  << " to " << maxVal << ": ";
    }
    return choice;
}

// ── run ──────────────────────────────────────────────────────
// MAIN LOOP — keeps showing menu until user exits
void Menu::run() {
    showLoginScreen();   // Login first

    bool running = true;
    while (running) {
        showMainMenu();
        int choice = getChoice(1, 9);

        // Call the right Admin function based on choice
        switch (choice) {
            case 1: admin.addConsumer();    break;
            case 2: admin.enterReading();   break;
            case 3: admin.detectTheft();    break;
            case 4: admin.calculateBill();  break;
            case 5: admin.generateReport(); break;
            case 6: admin.viewAllConsumers();break;
            case 7: admin.saveData();       break;
            case 8: admin.loadData();       break;
            case 9:
                std::cout << "\nExiting system. Goodbye!\n";
                running = false;
                break;
        }

        if (running) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }
    }
}