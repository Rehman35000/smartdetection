// ============================================================
// TheftDetector.cpp
// Detects suspicious electricity usage (theft)
// Compares current reading vs average of past readings
// ============================================================

#include "../include/TheftDetector.h"
#include <iostream>
#include <string>

// ── CONSTRUCTOR ─────────────────────────────────────────────
TheftDetector::TheftDetector() {
    // alerts vector is default-initialized (empty)
}

// ── detectTheft ──────────────────────────────────────────────
// Returns true if theft is suspected for this consumer
bool TheftDetector::detectTheft(const Consumer& consumer,
                                  const Meter& meter) {

    // Need at least 2 readings to compare
    if (meter.getReadingCount() < 2) return false;

    double currentUnits  = meter.getLatestReading().getUnitsConsumed();
    double previousUnits = meter.getPreviousReading();
    double difference    = currentUnits - previousUnits;

    double avgUsage = consumer.getAverageUsage();
    if (avgUsage <= 0) return false;

    double threshold = consumer.getThreshold(); // 1.5 or 1.4
    double ratio     = difference / avgUsage;

    if (ratio > threshold) {
        std::string alert =
            "THEFT ALERT | Consumer: " + consumer.getName() +
            " (ID: " + std::to_string(consumer.getID()) + ")" +
            " | Type: " + consumer.getType() +
            " | This Month: " + std::to_string((int)currentUnits)  + " kWh" +
            " | Prev Month: " + std::to_string((int)previousUnits) + " kWh" +
            " | Difference: " + std::to_string((int)difference)    + " kWh" +
            " | " + std::to_string((int)((ratio - 1) * 100)) + "% above average";

        alerts.push_back(alert);
        return true;
    }

    return false;
}

// ── runDetectionAll ──────────────────────────────────────────
// Runs detection on every meter and fills alerts list
void TheftDetector::runDetectionAll(const std::vector<Meter*>& meters) {
    clearAlerts();   // Start fresh each run
    int flagged = 0;

    for (const auto& meter : meters) {
        if (detectTheft(*meter->getConsumer(), *meter)) {
            flagged++;
        }
    }

    std::cout << "Detection complete. "
              << flagged << " suspect(s) found out of "
              << meters.size() << " consumers.\n";
}

// ── printAlerts ──────────────────────────────────────────────
void TheftDetector::printAlerts() const {
    if (alerts.empty()) {
        std::cout << "No theft alerts.\n";
        return;
    }

    std::cout << "\n====== THEFT ALERTS (" << alerts.size() << ") ======\n";
    for (size_t i = 0; i < alerts.size(); i++) {
        std::cout << i + 1 << ". " << alerts[i] << "\n";
    }
}

// ── clearAlerts ──────────────────────────────────────────────
void TheftDetector::clearAlerts() {
    alerts.clear();
}

// ── addAlert ─────────────────────────────────────────────────
// Used when loading saved alerts from file
void TheftDetector::addAlert(const std::string& message) {
    alerts.push_back(message);
}
