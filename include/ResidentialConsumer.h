// ============================================================
// ResidentialConsumer.h
// Represents a house/flat electricity customer
// Inherits from Consumer
// ============================================================

#ifndef RESIDENTIALCONSUMER_H
#define RESIDENTIALCONSUMER_H

#include "Consumer.h"   // Must include parent class

// ============================================================
// CLASS: ResidentialConsumer
// Inherits ALL variables and functions from Consumer
// Adds: numResidents
// Overrides: getType(), getThreshold(), display()
// ============================================================

class ResidentialConsumer : public Consumer {

private:
    int numResidents;    // How many people live here

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    ResidentialConsumer(int id,
                        const std::string& name,
                        const std::string& address,
                        int residents);

    // ── GETTER ──────────────────────────────────────────────
    int getResidents() const { return numResidents; }

    // ── OVERRIDING PURE VIRTUAL FUNCTIONS ───────────────────
    std::string getType()      const override { return "Residential"; }
    double      getThreshold() const override { return 1.5; }
    // 1.5 means: if usage is 50% above average = theft

    // ── OVERRIDE DISPLAY ────────────────────────────────────
    void display() const override;

}; // End of class ResidentialConsumer

#endif
