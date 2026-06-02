// ============================================================
// Report.h
// Generates monthly electricity reports
// Combines consumer, billing, and theft data
// ============================================================

#ifndef REPORT_H
#define REPORT_H

#include <string>
#include <vector>
#include "Consumer.h"
#include "Meter.h"
#include "BillCalculator.h"
#include "TheftDetector.h"

// ============================================================
// CLASS: Report
// Builds a complete monthly summary
// Saves it to output/monthly_report.txt
// ============================================================

class Report {

private:
    std::string reportMonth;    // "May 2026"
    std::string reportContent;  // Full report text built up gradually

public:

    // ── CONSTRUCTOR ─────────────────────────────────────────
    Report(const std::string& month);

    // ── BUILDING FUNCTIONS ───────────────────────────────────
    // Each function adds one section to reportContent

    void generateReport(const std::vector<Meter*>& meters,
                        BillCalculator& calculator,
                        TheftDetector& detector);

    void addHeader();
    void addConsumerSection(const std::vector<Meter*>& meters);
    void addBillingSection(const std::vector<Meter*>& meters,
                           BillCalculator& calculator);
    void addTheftSection(TheftDetector& detector);
    void addFooter();

    // ── OUTPUT FUNCTIONS ─────────────────────────────────────
    void printReport()                        const;  // Show on screen
    void saveReport(const std::string& path)  const;  // Save to file
    std::string getContent()                  const { return reportContent; }

}; // End of class Report

#endif