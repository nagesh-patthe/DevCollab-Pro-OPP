#ifndef DEVCOLLAB_REPORT_GENERATOR_HPP
#define DEVCOLLAB_REPORT_GENERATOR_HPP

#include "analytics/StatisticsManager.hpp"
#include "assessment/DeveloperScore.hpp"
#include "collaboration/ContributionTracker.hpp"

#include <string>

namespace devcollab::analytics {

enum class ExportFormat {
    TXT,
    CSV
};

class ReportGenerator {
public:
    static std::string exportDeveloperReport(const assessment::DeveloperScore& score,
                                             ExportFormat fmt,
                                             const std::string& exportDir = "data/exports");

    static std::string exportTeamReport(const collaboration::TeamProductivityReport& teamReport,
                                        ExportFormat fmt,
                                        const std::string& exportDir = "data/exports");

    static std::string exportCodeQualitySummary(const codesentry::CodeAnalyzer& codeAnalyzer,
                                                ExportFormat fmt,
                                                const std::string& exportDir = "data/exports");

    static std::string exportAlgorithmSummary(const algopro::AlgorithmAnalyzer& algoAnalyzer,
                                              ExportFormat fmt,
                                              const std::string& exportDir = "data/exports");

    static std::string exportStorageAndSDGReport(const PlatformSnapshot& snap,
                                                 ExportFormat fmt,
                                                 const std::string& exportDir = "data/exports");
};

} // namespace devcollab::analytics

#endif // DEVCOLLAB_REPORT_GENERATOR_HPP
