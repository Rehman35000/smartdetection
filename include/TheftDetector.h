// ============================================================
// TheftDetector.h
// Detects suspicious electricity usage (theft)
// Compares current reading vs average of past readings
// ============================================================

#ifndef THEFTDETECTOR_H
#define THEFTDETECTOR_H

#include <string>
#include <vector>
#include "Consumer.h"
#include "Meter.h"

// ============================================================
// CLASS: TheftDetector
// Core detection logic of the entire system
// ============================================================

class TheftDetector {

private:
    std::vector<std::string> alerts;  // List of all theft alert messages

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    TheftDetector();

    // ── DETECTION FUNCTIONS ──────────────────────────────────

    // Check ONE consumer's latest reading against their history
    // Returns true if theft is suspected
    bool detectTheft(const Consumer& consumer,
                     const Meter& meter);

    // Check ALL meters at once
    // Fills the alerts list
    void runDetectionAll(const std::vector<Meter*>& meters);

    // ── ALERT FUNCTIONS ──────────────────────────────────────
    const std::vector<std::string>& getAlerts()  const { return alerts; }   // Fixed: const ref, no copy
    size_t                          alertCount() const { return alerts.size(); }  // Fixed: size_t, no sign mismatch
    void                            printAlerts() const;
    void                            clearAlerts();
    void                            addAlert(const std::string& message);

}; // End of class TheftDetector

#endif  // THEFTDETECTOR_H