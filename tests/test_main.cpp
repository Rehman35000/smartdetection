// ============================================================
// test_main.cpp
// Unit tests for Smart Electricity Theft Detection System
// Run this separately to verify each class works correctly
// ============================================================

#include "../include/ResidentialConsumer.h"
#include "../include/CommercialConsumer.h"
#include "../include/MeterReading.h"
#include "../include/Meter.h"
#include "../include/BillCalculator.h"
#include "../include/TheftDetector.h"
#include "../include/Report.h"
#include "../include/FileHandler.h"

#include <iostream>
#include <cassert>   // For assert() — crashes if test fails

// ── Colour codes for pass/fail messages ─────────────────────
#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"

void printPass(const std::string& testName) {
    std::cout << GREEN << "[PASS] " << RESET << testName << "\n";
}
void printFail(const std::string& testName) {
    std::cout << RED   << "[FAIL] " << RESET << testName << "\n";
}

// ============================================================
// TEST 1 — ResidentialConsumer
// ============================================================
void testResidentialConsumer() {
    std::cout << "\n--- TEST 1: ResidentialConsumer ---\n";

    ResidentialConsumer r(101, "Ali Hassan", "House 5 F-7", 4);

    // Test getters
    assert(r.getID()        == 101);
    assert(r.getName()      == "Ali Hassan");
    assert(r.getAddress()   == "House 5 F-7");
    assert(r.getResidents() == 4);
    assert(r.getType()      == "Residential");
    assert(r.getThreshold() == 1.5);
    printPass("ResidentialConsumer constructor and getters");

    // Test usage history
    r.addUsage(100.0);
    r.addUsage(110.0);
    r.addUsage(90.0);

    assert(r.getLastUsage()    == 90.0);
    assert(r.getAverageUsage() == 100.0);  // (100+110+90)/3
    printPass("addUsage, getLastUsage, getAverageUsage");

    r.display();
}

// ============================================================
// TEST 2 — CommercialConsumer
// ============================================================
void testCommercialConsumer() {
    std::cout << "\n--- TEST 2: CommercialConsumer ---\n";

    CommercialConsumer c(201, "Khan Traders", "Main Market", "Retail");

    assert(c.getID()           == 201);
    assert(c.getType()         == "Commercial");
    assert(c.getThreshold()    == 1.4);
    assert(c.getBusinessType() == "Retail");
    printPass("CommercialConsumer constructor and getters");

    c.display();
}

// ============================================================
// TEST 3 — MeterReading
// ============================================================
void testMeterReading() {
    std::cout << "\n--- TEST 3: MeterReading ---\n";

    // prev=4500, curr=4620 → units=120
    MeterReading mr(1, 1001, "May 2026", 4500.0, 4620.0);

    assert(mr.getReadingID()       == 1);
    assert(mr.getMeterID()         == 1001);
    assert(mr.getMonth()           == "May 2026");
    assert(mr.getPreviousReading() == 4500.0);
    assert(mr.getCurrentReading()  == 4620.0);
    assert(mr.getUnitsConsumed()   == 120.0);
    printPass("MeterReading constructor and auto units calculation");

    mr.display();
}

// ============================================================
// TEST 4 — Meter
// ============================================================
void testMeter() {
    std::cout << "\n--- TEST 4: Meter ---\n";

    ResidentialConsumer* r = new ResidentialConsumer(
                                 102, "Sara Malik", "Flat 3 G-9", 2);
    Meter m(1002, r);

    assert(m.getMeterID()     == 1002);
    assert(m.hasReadings()    == false);  // No readings yet
    printPass("Meter constructor, no readings initially");

    // Add a reading
    MeterReading rd1(1, 1002, "March 2026", 3000.0, 3100.0);
    MeterReading rd2(2, 1002, "April 2026", 3100.0, 3200.0);
    MeterReading rd3(3, 1002, "May 2026",   3200.0, 3500.0);  // High usage!

    m.addReading(rd1);
    m.addReading(rd2);
    m.addReading(rd3);

    assert(m.hasReadings()                          == true);
    assert(m.getAllReadings().size()                 == 3);
    assert(m.getLatestReading().getUnitsConsumed()  == 300.0);
    printPass("addReading, hasReadings, getLatestReading");

    m.displayReadings();

    delete r;
}

// ============================================================
// TEST 5 — BillCalculator
// ============================================================
void testBillCalculator() {
    std::cout << "\n--- TEST 5: BillCalculator ---\n";

    BillCalculator calc(20.0, 35.0, 17.0);

    // Residential: 120 units × Rs.20 = Rs.2400
    double base1 = calc.calculateBill(120.0, "Residential");
    assert(base1 == 2400.0);
    printPass("calculateBill for Residential");

    // Commercial: 200 units × Rs.35 = Rs.7000
    double base2 = calc.calculateBill(200.0, "Commercial");
    assert(base2 == 7000.0);
    printPass("calculateBill for Commercial");

    // Tax: 2400 × 17% = 408
    double tax = calc.calculateTax(2400.0);
    assert(tax == 408.0);
    printPass("calculateTax at 17%");

    // Net: 2400 + 408 = 2808
    double net = calc.calculateNetBill(2400.0);
    assert(net == 2808.0);
    printPass("calculateNetBill");

    // Test full printBill
    ResidentialConsumer r(103, "Test User", "Test Address", 3);
    MeterReading mr(1, 1003, "May 2026", 5000.0, 5120.0);
    calc.printBill(r, mr);
}

// ============================================================
// TEST 6 — TheftDetector (CORE TEST)
// ============================================================
void testTheftDetector() {
    std::cout << "\n--- TEST 6: TheftDetector ---\n";

    TheftDetector detector;

    // ── TEST A: Normal consumer — no theft ─────────────────
    ResidentialConsumer* normal = new ResidentialConsumer(
                                      104, "Normal User", "Address A", 2);
    Meter mNormal(1004, normal);

    // Add 3 months of normal readings ~100 units each
    mNormal.addReading(MeterReading(1, 1004, "Feb 2026", 1000, 1100)); // 100
    mNormal.addReading(MeterReading(2, 1004, "Mar 2026", 1100, 1200)); // 100
    mNormal.addReading(MeterReading(3, 1004, "Apr 2026", 1200, 1305)); // 105

    bool normalResult = detector.detectTheft(*normal, mNormal);
    // avg = (100+100+105)/3 = 101.67, last=105, ratio=1.03 < 1.5 → no theft
    assert(normalResult == false);
    printPass("Normal consumer — no theft detected");

    // ── TEST B: Suspicious consumer — theft detected ────────
    ResidentialConsumer* thief = new ResidentialConsumer(
                                     105, "Suspect User", "Address B", 2);
    Meter mThief(1005, thief);

    // 3 normal months, then SPIKE
    mThief.addReading(MeterReading(4, 1005, "Feb 2026", 2000, 2100)); // 100
    mThief.addReading(MeterReading(5, 1005, "Mar 2026", 2100, 2200)); // 100
    mThief.addReading(MeterReading(6, 1005, "Apr 2026", 2200, 2460)); // 260 ← SPIKE

    bool theftResult = detector.detectTheft(*thief, mThief);
    // avg = (100+100+260)/3 = 153.3, last=260, ratio=1.70 > 1.5 → THEFT
    assert(theftResult == true);
    printPass("Suspicious consumer — theft correctly detected");

    detector.printAlerts();

    delete normal;
    delete thief;
}

// ============================================================
// TEST 7 — FileHandler
// ============================================================
void testFileHandler() {
    std::cout << "\n--- TEST 7: FileHandler ---\n";

    FileHandler fh;

    // Test fileExists on a known file
    bool exists = fh.fileExists("data/consumers.txt");
    // Will be true if file was created in Step 2
    std::cout << "consumers.txt exists: " << (exists ? "YES" : "NO") << "\n";
    printPass("fileExists check ran without crash");

    // Test save and load cycle
    std::vector<Meter*> testMeters;

    ResidentialConsumer* c1 = new ResidentialConsumer(
                                   201, "File Test User", "Test City", 3);
    Meter* m1 = new Meter(2001, c1);
    m1->addReading(MeterReading(1, 2001, "May 2026", 5000, 5150));
    testMeters.push_back(m1);

    // Save
    fh.saveConsumers(testMeters);
    fh.saveReadings(testMeters);
    printPass("saveConsumers and saveReadings ran successfully");

    // Load into new vector
    std::vector<Meter*> loadedMeters;
    fh.loadConsumers(loadedMeters);
    fh.loadReadings(loadedMeters);

    assert(!loadedMeters.empty());
    printPass("loadConsumers returned data");

    // Clean up
    for (auto& m : testMeters) {
        delete m->getConsumer();
        delete m;
    }
    for (auto& m : loadedMeters) {
        delete m->getConsumer();
        delete m;
    }
}

// ============================================================
// TEST 8 — Report Generation
// ============================================================
void testReport() {
    std::cout << "\n--- TEST 8: Report Generation ---\n";

    // Setup test data
    ResidentialConsumer* c = new ResidentialConsumer(
                                 301, "Report Test", "City X", 4);
    Meter* m = new Meter(3001, c);
    m->addReading(MeterReading(1, 3001, "April 2026", 6000, 6100)); // 100
    m->addReading(MeterReading(2, 3001, "May 2026",   6100, 6250)); // 150

    std::vector<Meter*> meters;
    meters.push_back(m);

    BillCalculator calc;
    TheftDetector  detector;
    detector.runDetectionAll(meters);

    Report report("May 2026");
    report.generateReport(meters, calc, detector);
    report.printReport();
    report.saveReport("output/monthly_report.txt");
    printPass("Report generated and saved");

    delete c;
    delete m;
}

// ============================================================
// MAIN — Run all tests
// ============================================================
int main() {
    std::cout << "============================================\n";
    std::cout << "   RUNNING ALL UNIT TESTS\n";
    std::cout << "   SETDS — BSIT II B | Spring 2026\n";
    std::cout << "============================================\n";

    testResidentialConsumer();
    testCommercialConsumer();
    testMeterReading();
    testMeter();
    testBillCalculator();
    testTheftDetector();
    testFileHandler();
    testReport();

    std::cout << "\n============================================\n";
    std::cout << "   ALL TESTS COMPLETED\n";
    std::cout << "============================================\n";

    return 0;
}