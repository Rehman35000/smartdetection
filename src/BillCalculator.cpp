// ============================================================
// BillCalculator.cpp
// Calculates electricity bills using government rates
// ============================================================

#include "../include/BillCalculator.h"
#include <iostream>
#include <iomanip>

// ── CONSTRUCTOR ─────────────────────────────────────────────
// Default rates are set here (can be overridden)
BillCalculator::BillCalculator(double resRate,
                                double comRate,
                                double taxPercent)
    : residentialRatePerUnit(resRate),
      commercialRatePerUnit(comRate),
      taxPercentage(taxPercent) {
}

// ── calculateBill (VERSION 1) ────────────────────────────────
// Simple version: takes units + type string directly
double BillCalculator::calculateBill(double units,
                                      const std::string& type) const {
    double rate = (type == "Residential")
                  ? residentialRatePerUnit
                  : commercialRatePerUnit;

    return units * rate;   // Base amount (before tax)
}

// ── calculateBill (VERSION 2) ────────────────────────────────
// Overloaded version: takes Consumer object + MeterReading
// This is METHOD OVERLOADING (Compile-time Polymorphism)
double BillCalculator::calculateBill(const Consumer& consumer,
                                      const MeterReading& reading) const {
    return calculateBill(reading.getUnitsConsumed(),
                         consumer.getType());
}

// ── calculateTax ─────────────────────────────────────────────
double BillCalculator::calculateTax(double baseAmount) const {
    return (baseAmount * taxPercentage) / 100.0;
}

// ── calculateNetBill ─────────────────────────────────────────
double BillCalculator::calculateNetBill(double baseAmount) const {
    return baseAmount + calculateTax(baseAmount);
}

// ── printBill ────────────────────────────────────────────────
// Prints a complete formatted bill to screen
void BillCalculator::printBill(const Consumer& consumer,
                                 const MeterReading& reading) const {
    double base = calculateBill(consumer, reading);
    double tax  = calculateTax(base);
    double net  = base + tax;

    double rate = (consumer.getType() == "Residential")
                  ? residentialRatePerUnit
                  : commercialRatePerUnit;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n========================================\n";
    std::cout << "        ELECTRICITY BILL                \n";
    std::cout << "========================================\n";
    std::cout << "Consumer    : " << consumer.getName()               << "\n";
    std::cout << "ID          : " << consumer.getID()                 << "\n";
    std::cout << "Type        : " << consumer.getType()               << "\n";
    std::cout << "Month       : " << reading.getMonth()               << "\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Units Used  : " << reading.getUnitsConsumed()       << " kWh\n";
    std::cout << "Rate/Unit   : Rs. " << rate                         << "\n";
    std::cout << "Base Amount : Rs. " << base                         << "\n";
    std::cout << "Tax (" << taxPercentage << "%)  : Rs. " << tax      << "\n";
    std::cout << "----------------------------------------\n";
    std::cout << "TOTAL DUE   : Rs. " << net                          << "\n";
    std::cout << "========================================\n";
}