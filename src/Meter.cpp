// ============================================================
// Meter.cpp
// ============================================================

#include "../include/Meter.h"
#include <iostream>
#include <stdexcept>

Meter::Meter(int id, Consumer* c)
    : meterID(id), consumer(c) {}

void Meter::addReading(const MeterReading& reading) {
    readings.push_back(reading);
    consumer->addUsage(reading.getUnitsConsumed());
}

MeterReading Meter::getLatestReading() const {
    if (readings.empty()) {
        throw std::runtime_error("No readings available for meter "
                                  + std::to_string(meterID));
    }
    return readings.back();
}

double Meter::getPreviousReading() const {
    if (readings.size() < 2) return 0.0;
    return readings[readings.size() - 2].getUnitsConsumed();
}

int Meter::getReadingCount() const {
    return readings.size();
}

std::vector<MeterReading> Meter::getAllReadings() const {
    return readings;
}

bool Meter::hasReadings() const {
    return !readings.empty();
}

void Meter::display() const {
    std::cout << "============================================\n";
    std::cout << "Meter ID    : " << meterID             << "\n";
    std::cout << "Owner       : " << consumer->getName() << "\n";
    std::cout << "Type        : " << consumer->getType() << "\n";
    std::cout << "Total Reads : " << readings.size()     << "\n";
}

void Meter::displayReadings() const {
    display();
    if (readings.empty()) {
        std::cout << "  No readings recorded yet.\n";
        return;
    }
    std::cout << "--- Reading History ---\n";
    for (const auto& r : readings) {
        r.display();
        std::cout << "  ...................\n";
    }
}