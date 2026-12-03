#include "analytics/ReportGenerator.hpp"
#include "utils/FileSystemHelper.hpp"

#include <iomanip>
#include <sstream>

namespace devcollab::analytics {

namespace {
std::string extFor(ExportFormat fmt) {
    return fmt == ExportFormat::CSV ? ".csv" : ".txt";
}
} // namespace

std::string ReportGenerator::exportDeveloperReport(const assessment::DeveloperScore& score,
                                                   ExportFormat fmt,
                                                   const std::string& exportDir) {
    utils::FileSystemHelper::ensureDirectory(exportDir);
    std::string path = exportDir + "/developer_" +
                       utils::FileSystemHelper::sanitizeFilename(score.getUsername()) + extFor(fmt);

    std::ostringstream ss;
    if (fmt == ExportFormat::CSV) {
        ss << "Username,FullName,Criterion,RawScore,WeightPct,WeightedPoints,HasEvidence,Explanation\n";
        for (const auto& d : score.getDimensions()) {
            ss << score.getUsername() << ",\"" << score.getFullName() << "\",\""
               << d.criterionName << "\"," << std::fixed << std::setprecision(2)
               << d.rawScore << "," << d.weightPct << "," << d.weightedPoints << ","
               << (d.hasEvidence ? "YES" : "NO") << ",\"" << d.explanation << "\"\n";
        }
        ss << score.getUsername() << ",\"" << score.getFullName() << "\",TOTAL,100.00,100.00,"
           << score.getTotalWeightedScore() << ",YES,\"" << score.getPerformanceBand() << "\"\n";
    } else {
        score.printScorecard(ss);
    }

    utils::FileSystemHelper::writeFile(path, ss.str(), true);
    return path;
}

std::string ReportGenerator::exportTeamReport(const collaboration::TeamProductivityReport& teamReport,
                                              ExportFormat fmt,
                                              const std::string& exportDir) {
    utils::FileSystemHelper::ensureDirectory(exportDir);
    std::string path = exportDir + "/team_" +
                       utils::FileSystemHelper::sanitizeFilename(teamReport.teamName) + extFor(fmt);

    std::ostringstream ss;
    if (fmt == ExportFormat::CSV) {
        ss << "TeamName,Member,Role,TasksDone,TasksAssigned,Artifacts,PeerReviews,AvgQuality,ContributionScore,SharePct\n";
        for (const auto& m : teamReport.memberBreakdown) {
            ss << "\"" << teamReport.teamName << "\"," << m.username << ",\"" << m.roleInTeam << "\","
               << m.tasksCompleted << "," << m.tasksAssigned << ","
               << (m.codeSubmissions + m.vaultVersionsCommitted) << "," << m.peerReviewsParticipated << ","
               << std::fixed << std::setprecision(2) << m.averageCodeQuality << ","
               << m.contributionScore << "," << m.sharePercentage << "\n";
        }
    } else {
        ss << "============================================================\n"
           << "TEAM COLLABORATION & CONTRIBUTION REPORT: " << teamReport.teamName << "\n"
           << "============================================================\n"
           << "Completion Rate : " << teamReport.completedTasks << "/" << teamReport.totalTasks
           << " (" << std::fixed << std::setprecision(1) << teamReport.completionRatePct << "%)\n"
           << "Avg Code Quality: " << teamReport.averageTeamQuality << "/100\n"
           << "Fairness Verdict: " << teamReport.fairnessVerdict << "\n\n";
        for (const auto& m : teamReport.memberBreakdown) {
            ss << " - @" << m.username << " (" << m.roleInTeam << "): "
               << "Score=" << std::setprecision(1) << m.contributionScore
               << " | Share=" << m.sharePercentage << "% | Tasks="
               << m.tasksCompleted << "/" << m.tasksAssigned << "\n";
        }
    }

    utils::FileSystemHelper::writeFile(path, ss.str(), true);
    return path;
}

std::string ReportGenerator::exportCodeQualitySummary(const codesentry::CodeAnalyzer& codeAnalyzer,
                                                      ExportFormat fmt,
                                                      const std::string& exportDir) {
    utils::FileSystemHelper::ensureDirectory(exportDir);
    std::string path = exportDir + "/code_quality_summary" + extFor(fmt);
    std::ostringstream ss;

    if (fmt == ExportFormat::CSV) {
        ss << "ReportID,Author,Filename,CodeLines,Comments,Functions,Classes,Branching,Duplications,TotalScore,Grade\n";
        for (const auto& r : codeAnalyzer.getAllReports()) {
            if (!r) continue;
            const auto& m = r->getMetrics();
            ss << r->getReportId() << "," << r->getAuthorUsername() << ",\"" << r->getFilename() << "\","
               << m.codeLines << "," << m.commentLines << "," << m.functionCount << ","
               << m.classCount << "," << m.cyclomaticComplexity << "," << m.duplicatedBlocks << ","
               << std::fixed << std::setprecision(2) << r->getTotalQualityScore()
               << ",\"" << r->getGrade() << "\"\n";
        }
    } else {
        ss << "DEVCOLLAB PRO 2.0 - CODE QUALITY SUMMARY REPORT\n"
           << "Total Submissions: " << codeAnalyzer.getAllReports().size()
           << " | Average Quality: " << std::fixed << std::setprecision(2)
           << codeAnalyzer.getAverageQualityScore() << "/100\n\n";
        for (const auto& r : codeAnalyzer.getAllReports()) {
            if (r) r->printDetailedReport(ss);
        }
    }

    utils::FileSystemHelper::writeFile(path, ss.str(), true);
    return path;
}

std::string ReportGenerator::exportAlgorithmSummary(const algopro::AlgorithmAnalyzer& algoAnalyzer,
                                                    ExportFormat fmt,
                                                    const std::string& exportDir) {
    utils::FileSystemHelper::ensureDirectory(exportDir);
    std::string path = exportDir + "/algorithm_performance_summary" + extFor(fmt);
    std::ostringstream ss;

    if (fmt == ExportFormat::CSV) {
        ss << "ReportID,Author,Algorithm,Category,BestTime,AverageTime,WorstTime,Space,EfficiencyScore,ScalingSummary\n";
        for (const auto& r : algoAnalyzer.getAllReports()) {
            if (!r) continue;
            ss << r->getReportId() << "," << r->getAuthorUsername() << ",\"" << r->getAlgorithmName() << "\",\""
               << r->getCategoryName() << "\",\"" << r->getBestTime() << "\",\"" << r->getAverageTime() << "\",\""
               << r->getWorstTime() << "\",\"" << r->getSpaceComplexity() << "\","
               << std::fixed << std::setprecision(2) << r->getEfficiencyScore() << ",\""
               << r->getEmpiricalGrowthSummary() << "\"\n";
        }
    } else {
        ss << "DEVCOLLAB PRO 2.0 - ALGORITHM BENCHMARK REPORT\n"
           << "Total Benchmarks: " << algoAnalyzer.getAllReports().size()
           << " | Average Efficiency: " << std::fixed << std::setprecision(2)
           << algoAnalyzer.getAverageEfficiencyScore() << "/100\n\n";
        for (const auto& r : algoAnalyzer.getAllReports()) {
            if (!r) continue;
            ss << " - #" << r->getReportId() << " @" << r->getAuthorUsername()
               << " | " << r->getAlgorithmName() << " => " << r->getEfficiencyScore()
               << "/100 | " << r->getEmpiricalGrowthSummary() << "\n";
        }
    }

    utils::FileSystemHelper::writeFile(path, ss.str(), true);
    return path;
}

std::string ReportGenerator::exportStorageAndSDGReport(const PlatformSnapshot& snap,
                                                       ExportFormat fmt,
                                                       const std::string& exportDir) {
    utils::FileSystemHelper::ensureDirectory(exportDir);
    std::string path = exportDir + "/sdg_and_storage_report" + extFor(fmt);
    std::ostringstream ss;

    if (fmt == ExportFormat::CSV) {
        ss << "Metric,Value\n";
        ss << "TotalUsers," << snap.totalUsers << "\n";
        ss << "TotalTeams," << snap.totalTeams << "\n";
        ss << "CodeSubmissions," << snap.totalCodeSubmissions << "\n";
        ss << "AlgoBenchmarks," << snap.totalAlgoBenchmarks << "\n";
        ss << "AverageCodeQuality," << std::fixed << std::setprecision(2) << snap.averageCodeQuality << "\n";
        ss << "AverageAlgoEfficiency," << snap.averageAlgoEfficiency << "\n";
        ss << "CodeVaultVersions," << snap.storageStats.totalVersions << "\n";
        ss << "FullVersionBytes," << snap.storageStats.fullVersionBytes << "\n";
        ss << "ActualDeltaStoredBytes," << snap.storageStats.actualStoredBytes << "\n";
        ss << "BytesSaved," << snap.storageStats.bytesSaved << "\n";
        ss << "CompressionRatioPct," << snap.storageStats.compressionRatioPct << "\n";
        ss << "SDG4_ActionableRecommendations," << snap.totalActionableRecommendations << "\n";
        ss << "SDG8_BalancedTeams," << snap.balancedTeamsCount << "\n";
    } else {
        ss << "====================================================================\n"
           << "DEVCOLLAB PRO 2.0 - STORAGE OPTIMIZATION & SDG IMPACT REPORT\n"
           << "====================================================================\n"
           << "Generated At: " << utils::FileSystemHelper::getCurrentTimestamp() << "\n\n"
           << "[SDG 4: Quality Education]\n"
           << "  Actionable Feedback Items Generated : " << snap.totalActionableRecommendations << "\n"
           << "  Learners Assessed with Roadmaps     : " << snap.topDevelopers.size() << "\n\n"
           << "[SDG 8: Decent Work & Economic Growth]\n"
           << "  Objective Skill Assessments Run     : " << snap.topDevelopers.size() << "\n"
           << "  Balanced Teams (Fairness Verified)  : " << snap.balancedTeamsCount << "/" << snap.totalTeams << "\n\n"
           << "[SDG 9: Industry, Innovation & Infrastructure]\n"
           << "  Automated Quality & Algo Audits     : " << (snap.totalCodeSubmissions + snap.totalAlgoBenchmarks) << "\n"
           << "  Delta-Compressed VCS Versions       : " << snap.storageStats.totalVersions << "\n\n"
           << "[SDG 12: Responsible Consumption & Production - Green IT]\n"
           << "  Full Snapshot Baseline Equivalent   : " << snap.storageStats.fullVersionBytes << " bytes\n"
           << "  Actual Delta-Compressed Storage     : " << snap.storageStats.actualStoredBytes << " bytes\n"
           << "  Verified Disk Space Saved           : " << snap.storageStats.bytesSaved << " bytes\n"
           << std::fixed << std::setprecision(2)
           << "  Measured Compression Reduction      : " << snap.storageStats.compressionRatioPct << "%\n";
    }

    utils::FileSystemHelper::writeFile(path, ss.str(), true);
    return path;
}

} // namespace devcollab::analytics
