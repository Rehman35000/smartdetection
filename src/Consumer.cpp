// ============================================================
// Consumer.cpp
// Abstract base class implementation
// ============================================================

#include "../include/Consumer.h"
#include <iostream>
#include <numeric>   // For std::accumulate

// ── CONSTRUCTOR ─────────────────────────────────────────────
Consumer::Consumer(int id,
                   const std::string& n,
                   const std::string& addr)
    : consumerID(id), name(n), address(addr) {
}

// ── addUsage ─────────────────────────────────────────────────
// Records one month's usage into history
void Consumer::addUsage(double units) {
    usageHistory.push_back(units);
}

// ── getAverageUsage ──────────────────────────────────────────
// Returns average monthly usage across all recorded months
double Consumer::getAverageUsage() const {
    if (usageHistory.empty()) return 0.0;
    double total = std::accumulate(usageHistory.begin(),
                                   usageHistory.end(), 0.0);
    return total / static_cast<double>(usageHistory.size());
}

// ── display ──────────────────────────────────────────────────
// Base display — subclasses call this then add their own fields
void Consumer::display() const {
    std::cout << "--------------------------------------------\n";
    std::cout << "Consumer ID : " << consumerID << "\n";
    std::cout << "Name        : " << name       << "\n";
    std::cout << "Address     : " << address    << "\n";
    std::cout << "Type        : " << getType()  << "\n";
    std::cout << "Avg Usage   : " << getAverageUsage() << " kWh\n";
}
