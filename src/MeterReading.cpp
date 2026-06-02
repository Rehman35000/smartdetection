// ============================================================
// MeterReading.cpp
// Stores one single monthly meter reading entry
// ============================================================

#include "../include/MeterReading.h"
#include <iostream>
#include <iomanip>   // For std::fixed and std::setprecision

// ── CONSTRUCTOR ─────────────────────────────────────────────
// unitsConsumed is calculated automatically here
// So the caller never has to calculate it manually
MeterReading::MeterReading(int rID,
                            int mID,
                            const std::string& m,
                            double prev,
                            double curr)
    : readingID(rID),
      meterID(mID),
      month(m),
      previousReading(prev),
      currentReading(curr) {

    // KEY CALCULATION — units used this month
    unitsConsumed = currentReading - previousReading;
}

// ── display ──────────────────────────────────────────────────
void MeterReading::display() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Month          : " << month              << "\n";
    std::cout << "  Previous (kWh) : " << previousReading    << "\n";
    std::cout << "  Current  (kWh) : " << currentReading     << "\n";
    std::cout << "  Units Consumed : " << unitsConsumed      << " kWh\n";
}