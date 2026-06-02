// ============================================================
// Admin.cpp
// System operator — manages all operations
// ============================================================

#include "../include/Admin.h"
#include "../include/ResidentialConsumer.h"
#include "../include/CommercialConsumer.h"
#include <iostream>
#include <limits>

// ── CONSTRUCTOR ─────────────────────────────────────────────
Admin::Admin()
    : username("group1"), password("wapda123"),
      isLoggedIn(false), nextID(101)
{
}

// ── DESTRUCTOR ────────────────────────────── ─────────────────
// Free all dynamically allocated memory
Admin::~Admin()
{
    for (auto &meter : meters)
    {
        delete meter->getConsumer(); // Delete consumer first
        delete meter;                // Then delete meter
    }
    meters.clear();
}

// ── login ────────────────────────────────────────────────────
bool Admin::login(const std::string &user, const std::string &pass)
{
    if (user == username && pass == password)
    {
        isLoggedIn = true;
        return true;
    }
    return false;
}

// ── logout ───────────────────────────────────────────────────
void Admin::logout()
{
    isLoggedIn = false;
    std::cout << "Logged out successfully.\n";
}

// ── findMeterByConsumerID ────────────────────────────────────
// Private helper to search meters list
Meter *Admin::findMeterByConsumerID(int id) const
{
    for (const auto &meter : meters)
    {
        if (meter->getConsumer()->getID() == id)
            return meter;
    }
    return nullptr; // Not found
}

// ── addConsumer ──────────────────────────────────────────────
void Admin::addConsumer()
{
    std::cout << "\n====== ADD NEW CONSUMER ======\n";
    std::cout << "Type (1=Residential, 2=Commercial): ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(); // Clear newline from buffer

    std::string name, address;
    std::cout << "Full Name   : ";
    std::getline(std::cin, name);
    std::cout << "Address     : ";
    std::getline(std::cin, address);

    Consumer *c = nullptr;
    int meterID = nextID + 900; // e.g. consumer 101 → meter 1001

    if (choice == 1)
    {
        int residents;
        std::cout << "Num Residents: ";
        std::cin >> residents;
        c = new ResidentialConsumer(nextID, name, address, residents);
    }
    else
    {
        std::string bizType;
        // No extra cin.ignore() here — newline already cleared above
        std::cout << "Business Type (Retail/Restaurant/Manufacturing): ";
        std::getline(std::cin, bizType);
        c = new CommercialConsumer(nextID, name, address, bizType);
    }

    Meter *m = new Meter(meterID, c);
    meters.push_back(m);

    std::cout << "\nConsumer added successfully!\n";
    std::cout << "Consumer ID : " << nextID << "\n";
    std::cout << "Meter ID    : " << meterID << "\n";

    nextID++; // Prepare ID for next consumer
}

// ── viewAllConsumers ─────────────────────────────────────────
void Admin::viewAllConsumers() const
{
    if (meters.empty())
    {
        std::cout << "\nNo consumers registered yet.\n";
        return;
    }

    std::cout << "\n====== ALL CONSUMERS (" << meters.size() << ") ======\n";
    for (const auto &meter : meters)
    {
        meter->getConsumer()->display();
    }
}

// ── searchConsumer ───────────────────────────────────────────
void Admin::searchConsumer() const
{
    std::cout << "\nEnter Consumer ID to search: ";
    int id;
    std::cin >> id;

    Meter *m = findMeterByConsumerID(id);
    if (m)
    {
        std::cout << "\nConsumer Found:\n";
        m->displayReadings();
    }
    else
    {
        std::cout << "Consumer ID " << id << " not found.\n";
    }
}

// ── enterReading ─────────────────────────────────────────────
void Admin::enterReading()
{
    if (meters.empty())
    {
        std::cout << "\nNo consumers to enter reading for.\n";
        return;
    }

    std::cout << "\n====== ENTER METER READING ======\n";
    std::cout << "Consumer ID : ";
    int id;
    std::cin >> id;

    Meter *m = findMeterByConsumerID(id);
    if (!m)
    {
        std::cout << "Consumer not found.\n";
        return;
    }

    std::string month;
    double prev, curr;

    std::cin.ignore();
    std::cout << "Month (e.g. May 2026) : ";
    std::getline(std::cin, month);

    std::cout << "Previous Reading (kWh): ";
    std::cin >> prev;
    std::cout << "Current  Reading (kWh): ";
    std::cin >> curr;

    if (curr < prev)
    {
        std::cout << "ERROR: Current reading cannot be less than previous.\n";
        return;
    }

    int rID = (int)m->getAllReadings().size() + 1; // Auto ID
    MeterReading reading(rID, m->getMeterID(), month, prev, curr);
    m->addReading(reading);

    std::cout << "\nReading entered successfully!\n";
    std::cout << "Units consumed: " << reading.getUnitsConsumed() << " kWh\n";
}

// ── detectTheft ──────────────────────────────────────────────
void Admin::detectTheft()
{
    std::cout << "\n====== THEFT DETECTION ======\n";
    if (meters.empty())
    {
        std::cout << "No consumers registered.\n";
        return;
    }

    detector.runDetectionAll(meters);
    detector.printAlerts();
}

// ── calculateBill ────────────────────────────────────────────
void Admin::calculateBill()
{
    std::cout << "\nEnter Consumer ID for bill: ";
    int id;
    std::cin >> id;

    Meter *m = findMeterByConsumerID(id);
    if (!m)
    {
        std::cout << "Consumer not found.\n";
        return;
    }
    if (!m->hasReadings())
    {
        std::cout << "No readings available for this consumer.\n";
        return;
    }

    MeterReading latest = m->getLatestReading();
    calculator.printBill(*m->getConsumer(), latest);
}

// ── generateReport ───────────────────────────────────────────
void Admin::generateReport()
{
    std::cout << "\nEnter report month (e.g. May 2026): ";
    std::cin.ignore();
    std::string month;
    std::getline(std::cin, month);

    Report report(month);
    report.generateReport(meters, calculator, detector);
    report.printReport();
    report.saveReport("output/monthly_report.txt");
}

// ── saveData ─────────────────────────────────────────────────
void Admin::saveData()
{
    std::cout << "\nSaving all data...\n";
    fileHandler.saveConsumers(meters);
    fileHandler.saveReadings(meters);
    fileHandler.saveAlerts(detector.getAlerts());
    std::cout << "All data saved successfully.\n";
}

// ── loadData ─────────────────────────────────────────────────
void Admin::loadData()
{
    std::cout << "\nLoading data from files...\n";
    fileHandler.loadConsumers(meters);
    fileHandler.loadReadings(meters);

    auto savedAlerts = fileHandler.loadAlerts();
    for (const auto &a : savedAlerts)
    {
        detector.addAlert(a);
    }

    // Set nextID to avoid ID conflicts
    if (!meters.empty())
    {
        nextID = meters.back()->getConsumer()->getID() + 1;
    }

    std::cout << "Data loaded successfully.\n";
}