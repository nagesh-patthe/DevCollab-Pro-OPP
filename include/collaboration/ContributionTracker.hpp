#ifndef DEVCOLLAB_CONTRIBUTION_TRACKER_HPP
#define DEVCOLLAB_CONTRIBUTION_TRACKER_HPP

#include "codesentry/CodeAnalyzer.hpp"
#include "codevault/CodeVault.hpp"
#include "collaboration/TaskManager.hpp"
#include "collaboration/TeamManager.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace devcollab::collaboration {

struct MemberContribution {
    std::string username;
    std::string roleInTeam;
    int tasksAssigned = 0;
    int tasksCompleted = 0;
    int pendingTasks = 0;
    int weightedComplexityCompleted = 0;
    int codeSubmissions = 0;
    int vaultVersionsCommitted = 0;
    int peerReviewsParticipated = 0;
    double averageCodeQuality = 0.0;
    double contributionScore = 0.0;   // Holistic 0..100 score (NOT LOC-only!)
    double sharePercentage = 0.0;
    double consistencyScore = 0.0;
};

struct TeamProductivityReport {
    int teamId;
    std::string teamName;
    int totalTasks = 0;
    int completedTasks = 0;
    int pendingTasks = 0;
    double completionRatePct = 0.0;
    double averageTeamQuality = 0.0;
    std::string fairnessVerdict;
    std::vector<MemberContribution> memberBreakdown;
};

class ContributionTracker {
public:
    static MemberContribution computeUserMetrics(
        const std::string& username,
        const std::string& roleInTeam,
        const TaskManager& taskMgr,
        const codesentry::CodeAnalyzer& codeAnalyzer,
        const codevault::CodeVault& codeVault);

    static TeamProductivityReport evaluateTeam(
        const Team& team,
        const TaskManager& taskMgr,
        const codesentry::CodeAnalyzer& codeAnalyzer,
        const codevault::CodeVault& codeVault);

    static void printTeamReport(const TeamProductivityReport& report, std::ostream& os = std::cout);
};

} // namespace devcollab::collaboration

#endif // DEVCOLLAB_CONTRIBUTION_TRACKER_HPP
