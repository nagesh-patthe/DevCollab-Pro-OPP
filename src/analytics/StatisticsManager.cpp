#include "analytics/StatisticsManager.hpp"

namespace devcollab::analytics {

PlatformSnapshot StatisticsManager::computeSnapshot(
    const user::UserManager& userMgr,
    const codesentry::CodeAnalyzer& codeAnalyzer,
    const algopro::AlgorithmAnalyzer& algoAnalyzer,
    const codevault::CodeVault& codeVault,
    const collaboration::TeamManager& teamMgr,
    const collaboration::TaskManager& taskMgr,
    assessment::AssessmentEngine& assessmentEngine) {

    PlatformSnapshot snap;
    snap.totalUsers = userMgr.getUserCount();
    snap.totalDevelopersStudents = userMgr.getDeveloperOrStudentCount();
    snap.totalTeams = teamMgr.getTeamCount();
    snap.totalCodeSubmissions = codeAnalyzer.getAllReports().size();
    snap.totalAlgoBenchmarks = algoAnalyzer.getAllReports().size();
    snap.averageCodeQuality = codeAnalyzer.getAverageQualityScore();
    snap.averageAlgoEfficiency = algoAnalyzer.getAverageEfficiencyScore();
    snap.storageStats = codeVault.getStorageStats();

    snap.topDevelopers = assessmentEngine.rankAllDevelopers(
        userMgr.getAllUsers(), codeAnalyzer, algoAnalyzer, taskMgr, codeVault);

    for (const auto& ds : snap.topDevelopers) {
        snap.totalActionableRecommendations += ds.getImprovementActions().size();
    }
    for (const auto& rpt : codeAnalyzer.getAllReports()) {
        if (rpt) snap.totalActionableRecommendations += rpt->getRecommendations().size();
    }

    for (const auto& teamPtr : teamMgr.getAllTeams()) {
        if (!teamPtr) continue;
        auto tr = collaboration::ContributionTracker::evaluateTeam(
            *teamPtr, taskMgr, codeAnalyzer, codeVault);
        if (tr.fairnessVerdict.find("Balanced") != std::string::npos) {
            ++snap.balancedTeamsCount;
        }
        snap.teamReports.push_back(tr);
    }

    return snap;
}

} // namespace devcollab::analytics
