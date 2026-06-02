// ============================================================
// BillCalculator.h
// Calculates electricity bills for consumers
// Different rates for residential and commercial
// ============================================================

#ifndef BILLCALCULATOR_H
#define BILLCALCULATOR_H

#include <string>
#include "MeterReading.h"
#include "Consumer.h"

// ============================================================
// CLASS: BillCalculator
// No inheritance — standalone utility class
// Takes units consumed + consumer type → returns bill amount
// ============================================================

class BillCalculator {

private:
    double residentialRatePerUnit;  // Rs. per kWh for houses
    double commercialRatePerUnit;   // Rs. per kWh for businesses
    double taxPercentage;           // GST percentage e.g. 17.0

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    // Sets default rates — can be changed later
    BillCalculator(double resRate   = 20.0,
                   double comRate   = 35.0,
                   double taxPercent = 17.0);

    // ── RATE SETTERS ──────────────────────────────────   ───────
    void setResidentialRate(double rate) { residentialRatePerUnit = rate; }
    void setCommercialRate(double rate)  { commercialRatePerUnit  = rate; }
    void setTaxPercentage(double tax)    { taxPercentage          = tax;  }

    // ── RATE GETTERS ─────────────────────────────────────────
    double getResidentialRate() const { return residentialRatePerUnit; }
    double getCommercialRate()  const { return commercialRatePerUnit;  }
    double getTaxPercentage()   const { return taxPercentage;          }

    // ── CALCULATION FUNCTIONS ────────────────────────────────
    // METHOD OVERLOADING — same name, different parameters
    // This is COMPILE-TIME POLYMORPHISM

    double calculateBill(double units, const std::string& consumerType) const;
    // Overloaded version — takes full Consumer and MeterReading
    double calculateBill(const Consumer& consumer,
                         const MeterReading& reading) const;

    double calculateTax(double baseAmount)    const;
    double calculateNetBill(double baseAmount) const;

    // ── DISPLAY ─────────────────────────────────────────────
    void printBill(const Consumer& consumer,
                   const MeterReading& reading) const;

}; // End of class BillCalculator

#endif