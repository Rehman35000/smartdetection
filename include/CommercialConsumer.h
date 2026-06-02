// ============================================================
// CommercialConsumer.h
// Represents a shop or factory electricity customer
// Inherits from Consumer
// ============================================================

#ifndef COMMERCIALCONSUMER_H
#define COMMERCIALCONSUMER_H

#include "Consumer.h"   // Must include parent class

// ============================================================
// CLASS: CommercialConsumer
// Inherits ALL variables and functions from Consumer
// Adds: businessType
// Overrides: getType(), getThreshold(), display()
// ============================================================

class CommercialConsumer : public Consumer {

private:
    std::string businessType;  // "Retail", "Manufacturing", "Restaurant"

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    CommercialConsumer(int id,
                       const std::string& name,
                       const std::string& address,
                       const std::string& businessType);

    // ── GETTER ──────────────────────────────────────────────
    std::string getBusinessType() const { return businessType; }

    // ── OVERRIDING PURE VIRTUAL FUNCTIONS ───────────────────
    std::string getType()      const override { return "Commercial"; }
    double      getThreshold() const override { return 1.4; }
    // 1.4 means: if usage is 40% above average = theft
    // Commercial threshold is lower because usage is already high

    // ── OVERRIDE DISPLAY ────────────────────────────────────
    void display() const override;

}; // End of class CommercialConsumer

#endif