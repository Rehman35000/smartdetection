// ============================================================
// MeterReading.h
// Stores ONE monthly meter reading entry
// Like one row in the electricity company's register
// ============================================================

#ifndef METERREADING_H
#define METERREADING_H

#include <string>

// ============================================================
// CLASS: MeterReading
// Holds data for a single month's reading
// ============================================================

class MeterReading {

private:
    int         readingID;        // Unique ID for this reading
    int         meterID;          // Which meter this reading is from
    std::string month;            // "January 2026", "February 2026"
    double      previousReading;  // Last month's meter number e.g. 4500
    double      currentReading;   // This month's meter number e.g. 4620
    double      unitsConsumed;    // Calculated: current - previous = 120

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    // Automatically calculates unitsConsumed inside constructor
    MeterReading(int readingID,
                 int meterID,
                 const std::string& month,
                 double previousReading,
                 double currentReading);

    // ── GETTERS ─────────────────────────────────────────────
    int         getReadingID()       const { return readingID;       }
    int         getMeterID()         const { return meterID;         }
    std::string getMonth()           const { return month;           }
    double      getPreviousReading() const { return previousReading; }
    double      getCurrentReading()  const { return currentReading;  }
    double      getUnitsConsumed()   const { return unitsConsumed;   }

    // ── DISPLAY ─────────────────────────────────────────────
    void display() const;

}; // End of class MeterReading

#endif