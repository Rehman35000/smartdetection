// ============================================================
// CommercialConsumer.cpp
// Shop/factory customer — inherits from Consumer
// ============================================================

#include "../include/CommercialConsumer.h"
#include <iostream>

// ── CONSTRUCTOR ─────────────────────────────────────────────
CommercialConsumer::CommercialConsumer(int id,
                                       const std::string& name,
                                       const std::string& address,
                                       const std::string& bizType)
    : Consumer(id, name, address),   // Parent constructor first
      businessType(bizType) {        // Our own variable
}

// ── display ──────────────────────────────────────────────────
void CommercialConsumer::display() const {
    Consumer::display();  // Call parent display
    std::cout << "Business    : " << businessType << "\n";
    std::cout << "Threshold   : 140% of average usage\n";
    std::cout << "--------------------------------------------\n";
}