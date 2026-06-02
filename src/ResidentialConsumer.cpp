// ============================================================
// ResidentialConsumer.cpp
// House/flat customer — inherits from Consumer
// ============================================================

#include "../include/ResidentialConsumer.h"
#include <iostream>

// ── CONSTRUCTOR ─────────────────────────────────────────────
// Calls parent constructor first using : Consumer(...)
// Then sets its own variable numResidents
ResidentialConsumer::ResidentialConsumer(int id,
                                         const std::string& name,
                                         const std::string& address,
                                         int residents)
    : Consumer(id, name, address),   // Parent constructor called first
      numResidents(residents) {      // Then our own variable
    // Nothing else needed here
}

// ── display ──────────────────────────────────────────────────
// Overrides Consumer::display() to add resident count
void ResidentialConsumer::display() const {
    Consumer::display();  // Call parent display first
    // Then add our extra info
    std::cout << "Residents   : " << numResidents << " people\n";
    std::cout << "Threshold   : 150% of average usage\n";
    std::cout << "--------------------------------------------\n";
}