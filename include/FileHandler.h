// ============================================================
// FileHandler.h
// Saves and loads all data to/from text files
// Makes data permanent across program sessions
// ============================================================

#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>
#include "Consumer.h"
#include "ResidentialConsumer.h"
#include "CommercialConsumer.h"
#include "Meter.h"

// ============================================================
// CLASS: FileHandler
// All file read/write operations go through this class
// ============================================================

class FileHandler {

private:
    // File paths — all in one place, easy to change
    std::string consumersFile;   // "data/consumers.txt"
    std::string readingsFile;    // "data/readings.txt"
    std::string alertsFile;      // "data/alerts.txt"
    std::string reportFile;      // "output/monthly_report.txt"

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    FileHandler();

    // ── SAVE FUNCTIONS ───────────────────────────────────────
    void saveConsumers(const std::vector<Meter*>& meters) const;
    void saveReadings (const std::vector<Meter*>& meters) const;
    void saveAlerts   (const std::vector<std::string>& alerts) const;
    void saveReport   (const std::string& content) const;

    // ── LOAD FUNCTIONS ───────────────────────────────────────
    void loadConsumers(std::vector<Meter*>& meters) const;
    void loadReadings (std::vector<Meter*>& meters) const;
    std::vector<std::string> loadAlerts() const;

    // ── UTILITY ─────────────────────────────────────────────
    bool fileExists(const std::string& path) const;
    void clearFile (const std::string& path) const;

}; // End of class FileHandler

#endif