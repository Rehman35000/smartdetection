// ============================================================
// Consumer.h
// Abstract base class for all electricity consumers
// Parent of ResidentialConsumer and CommercialConsumer
// ============================================================

#ifndef CONSUMER_H
#define CONSUMER_H

#include <string>
#include <vector>

// ============================================================
// CLASS: Consumer  (Abstract Base Class)
// Cannot be instantiated directly — must use a subclass
// Defines the common interface for all consumer types
// ============================================================

class Consumer {

protected:
    int         consumerID;    // Unique ID e.g. 101, 102
    std::string name;          // Full name of the consumer
    std::string address;       // Physical address
    std::vector<double> usageHistory;  // Monthly usage records (kWh)

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    Consumer(int id, const std::string& name, const std::string& address);

    // ── VIRTUAL DESTRUCTOR ──────────────────────────────────
    // Required for safe deletion through base pointer
    virtual ~Consumer() {}

    // ── GETTERS ─────────────────────────────────────────────
    int         getID()      const { return consumerID; }
    std::string getName()    const { return name;       }
    std::string getAddress() const { return address;    }

    // ── USAGE TRACKING ──────────────────────────────────────
    void   addUsage(double units);
    double getAverageUsage() const;
    const std::vector<double>& getUsageHistory() const { return usageHistory; }

    // ── PURE VIRTUAL FUNCTIONS ──────────────────────────────
    // Every subclass MUST implement these
    virtual std::string getType()      const = 0;  // "Residential" or "Commercial"
    virtual double      getThreshold() const = 0;  // Theft detection multiplier
    virtual void        display()      const;       // Can be overridden

}; // End of class Consumer

#endif
