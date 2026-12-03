#ifndef DEVCOLLAB_STATISTICS_MANAGER_HPP
#define DEVCOLLAB_STATISTICS_MANAGER_HPP

#include "algopro/AlgorithmAnalyzer.hpp"
#include "assessment/AssessmentEngine.hpp"
#include "codesentry/CodeAnalyzer.hpp"
#include "codevault/CodeVault.hpp"
#include "collaboration/ContributionTracker.hpp"
#include "collaboration/TaskManager.hpp"
#include "collaboration/TeamManager.hpp"
#include "user/UserManager.hpp"

#include <vector>

namespace devcollab::analytics {

struct PlatformSnapshot {
    size_t totalUsers = 0;
    size_t totalDevelopersStudents = 0;
    size_t totalTeams = 0;
    size_t totalCodeSubmissions = 0;
    size_t totalAlgoBenchmarks = 0;
    double averageCodeQuality = 0.0;
    double averageAlgoEfficiency = 0.0;
    size_t totalActionableRecommendations = 0;
    size_t balancedTeamsCount = 0;
    codevault::StorageStats storageStats;
    std::vector<assessment::DeveloperScore> topDevelopers;
    std::vector<collaboration::TeamProductivityReport> teamReports;
};

class StatisticsManager {
public:
    static PlatformSnapshot computeSnapshot(
        const user::UserManager& userMgr,
        const codesentry::CodeAnalyzer& codeAnalyzer,
        const algopro::AlgorithmAnalyzer& algoAnalyzer,
        const codevault::CodeVault& codeVault,
        const collaboration::TeamManager& teamMgr,
        const collaboration::TaskManager& taskMgr,
        assessment::AssessmentEngine& assessmentEngine);
};

} // namespace devcollab::analytics

#endif // DEVCOLLAB_STATISTICS_MANAGER_HPP
