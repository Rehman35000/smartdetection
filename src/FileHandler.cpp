// ============================================================
// FileHandler.cpp
// Save and load all system data to/from text files
// ============================================================

#include "../include/FileHandler.h"
#include <iostream>
#include <fstream>
#include <sstream>

// ── CONSTRUCTOR ─────────────────────────────────────────────
FileHandler::FileHandler()
    : consumersFile("data/consumers.txt"),
      readingsFile ("data/readings.txt"),
      alertsFile   ("data/alerts.txt"),
      reportFile   ("output/monthly_report.txt") {
}

// ── fileExists ───────────────────────────────────────────────
bool FileHandler::fileExists(const std::string& path) const {
    std::ifstream f(path);
    return f.good();   // Returns true if file opened successfully
}

// ── clearFile ────────────────────────────────────────────────
void FileHandler::clearFile(const std::string& path) const {
    std::ofstream f(path, std::ios::trunc);  // trunc = overwrite
    f.close();
}

// ── saveConsumers ────────────────────────────────────────────
// Format: ID,Name,Address,Type,ExtraField
void FileHandler::saveConsumers(const std::vector<Meter*>& meters) const {
    std::ofstream file(consumersFile);
    if (!file.is_open()) {
        std::cout << "ERROR: Cannot open " << consumersFile << "\n";
        return;
    }

    for (const auto& meter : meters) {
        Consumer* c = meter->getConsumer();
        file << c->getID()      << ","
             << c->getName()    << ","
             << c->getAddress() << ","
             << c->getType()    << ","
             << meter->getMeterID() << "\n";
    }

    file.close();
    std::cout << "Consumers saved successfully.\n";
}

// ── saveReadings ─────────────────────────────────────────────
// Format: ReadingID,MeterID,Month,Prev,Curr
void FileHandler::saveReadings(const std::vector<Meter*>& meters) const {
    std::ofstream file(readingsFile);
    if (!file.is_open()) {
        std::cout << "ERROR: Cannot open " << readingsFile << "\n";
        return;
    }

    for (const auto& meter : meters) {
        for (const auto& r : meter->getAllReadings()) {
            file << r.getReadingID()       << ","
                 << r.getMeterID()         << ","
                 << r.getMonth()           << ","
                 << r.getPreviousReading() << ","
                 << r.getCurrentReading()  << "\n";
        }
    }

    file.close();
    std::cout << "Readings saved successfully.\n";
}

// ── saveAlerts ───────────────────────────────────────────────
void FileHandler::saveAlerts(const std::vector<std::string>& alerts) const {
    std::ofstream file(alertsFile);
    if (!file.is_open()) return;

    for (const auto& alert : alerts) {
        file << alert << "\n";
    }
    file.close();
    std::cout << "Alerts saved successfully.\n";
}

// ── saveReport ───────────────────────────────────────────────
void FileHandler::saveReport(const std::string& content) const {
    std::ofstream file(reportFile);
    if (!file.is_open()) return;
    file << content;
    file.close();
    std::cout << "Report saved to output folder.\n";
}

// ── loadConsumers ────────────────────────────────────────────
// Reads consumers.txt and rebuilds Meter+Consumer objects
void FileHandler::loadConsumers(std::vector<Meter*>& meters) const {
    if (!fileExists(consumersFile)) {
        std::cout << "No consumer data file found.\n";
        return;
    }

    std::ifstream file(consumersFile);
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> fields;

        while (std::getline(ss, token, ',')) {
            fields.push_back(token);
        }

        // fields: [0]=ID [1]=Name [2]=Address [3]=Type [4]=MeterID
        if (fields.size() < 5) continue;

        int    id      = std::stoi(fields[0]);
        int    meterID = std::stoi(fields[4]);
        std::string nm   = fields[1];
        std::string addr = fields[2];
        std::string type = fields[3];

        Consumer* c = nullptr;
        if (type == "Residential") {
            c = new ResidentialConsumer(id, nm, addr, 1);
        } else {
            c = new CommercialConsumer(id, nm, addr, "General");
        }

        meters.push_back(new Meter(meterID, c));
    }

    file.close();
    std::cout << "Consumers loaded: " << meters.size() << "\n";
}

// ── loadReadings ─────────────────────────────────────────────
void FileHandler::loadReadings(std::vector<Meter*>& meters) const {
    if (!fileExists(readingsFile)) return;

    std::ifstream file(readingsFile);
    std::string line;
    // readingCounter removed — rID comes from the file data directly

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> fields;

        while (std::getline(ss, token, ',')) {
            fields.push_back(token);
        }

        // fields: [0]=ReadingID [1]=MeterID [2]=Month [3]=Prev [4]=Curr
        if (fields.size() < 5) continue;

        int    rID    = std::stoi(fields[0]);
        int    mID    = std::stoi(fields[1]);
        std::string month = fields[2];
        double prev   = std::stod(fields[3]);
        double curr   = std::stod(fields[4]);

        // Find matching meter and add reading to it
        for (auto& meter : meters) {
            if (meter->getMeterID() == mID) {
                meter->addReading(MeterReading(rID, mID, month, prev, curr));
                break;
            }
        }
    }

    file.close();
    std::cout << "Readings loaded from file.\n";
}

// ── loadAlerts ───────────────────────────────────────────────
std::vector<std::string> FileHandler::loadAlerts() const {
    std::vector<std::string> alerts;
    if (!fileExists(alertsFile)) return alerts;

    std::ifstream file(alertsFile);
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty()) alerts.push_back(line);
    }

    file.close();
    return alerts;
}