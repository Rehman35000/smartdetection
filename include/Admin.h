// ============================================================
// Admin.h
// The system operator — manages all operations
// Bridge between Menu and all other classes
// ============================================================

#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <vector>
#include "Consumer.h"
#include "Meter.h"
#include "BillCalculator.h"
#include "TheftDetector.h"
#include "FileHandler.h"
#include "Report.h"

// ============================================================
// CLASS: Admin
// One Admin object runs the entire system
// Holds all data in memory during runtime
// ============================================================

class Admin {

private:
    // ── LOGIN CREDENTIALS ───────────────────────────────────
    std::string username;     // "admin"
    std::string password;     // "wapda123"
    bool        isLoggedIn;   // true after successful login

    // ── DATA STORAGE ────────────────────────────────────────
    // All consumers and meters stored in memory as vectors
    std::vector<Meter*>   meters;       // All meters (each has a consumer)
    int                   nextID;       // Auto-increments consumer ID

    // ── HELPER OBJECTS ──────────────────────────────────────
    BillCalculator  calculator;   // For bill calculations
    TheftDetector   detector;     // For theft detection
    FileHandler     fileHandler;  // For save/load

    // ── PRIVATE HELPER ──────────────────────────────────────
    Meter* findMeterByConsumerID(int id) const;  // Search helper

public:

    // ── CONSTRUCTOR / DESTRUCTOR ────────────────────────────
    Admin();
    ~Admin();   // Cleans up dynamically allocated consumers/meters

    // ── LOGIN ───────────────────────────────────────────────
    bool login(const std::string& user, const std::string& pass);
    void logout();
    bool getLoginStatus() const { return isLoggedIn; }

    // ── CONSUMER MANAGEMENT ─────────────────────────────────
    void addConsumer();        // Interactive: asks user for input
    void viewAllConsumers() const;
    void searchConsumer()   const;

    // ── METER READING ───────────────────────────────────────
    void enterReading();       // Interactive: asks for meter ID + reading

    // ── DETECTION & BILLING ─────────────────────────────────
    void detectTheft();
    void calculateBill();
    void generateReport();

    // ── FILE OPERATIONS ─────────────────────────────────────
    void saveData();
    void loadData();

}; // End of class Admin

#endif

//.\SmartDetection.exe