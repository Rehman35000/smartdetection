// ============================================================
// Meter.h
// ============================================================

#ifndef METER_H
#define METER_H

#include <string>
#include <vector>
#include "Consumer.h"
#include "MeterReading.h"

class Meter {

private:
    int                       meterID;
    Consumer*                 consumer;
    std::vector<MeterReading> readings;

public:

    Meter(int meterID, Consumer* consumer);

    int       getMeterID()  const { return meterID;  }
    Consumer* getConsumer() const { return consumer; }

    void                      addReading(const MeterReading& reading);
    MeterReading              getLatestReading()   const;
    double                    getPreviousReading() const;  // ← ADDED
    int                       getReadingCount()    const;  // ← ADDED
    std::vector<MeterReading> getAllReadings()      const;
    bool                      hasReadings()        const;

    void display()         const;
    void displayReadings() const;

}; // End of class Meter

#endif // METER_H