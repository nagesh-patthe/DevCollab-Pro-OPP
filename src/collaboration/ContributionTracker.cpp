#include "collaboration/ContributionTracker.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/StorageUtils.hpp"

#include <algorithm>
#include <set>

namespace devcollab::collaboration {

MemberContribution ContributionTracker::computeUserMetrics(
    const std::string& username,
    const std::string& roleInTeam,
    const TaskManager& taskMgr,
    const codesentry::CodeAnalyzer& codeAnalyzer,
    const codevault::CodeVault& codeVault) {

    MemberContribution mc;
    mc.username = username;
    mc.roleInTeam = roleInTeam;

    auto tasks = taskMgr.getTasksByUser(username);
    mc.tasksAssigned = static_cast<int>(tasks.size());
    int totalAssignedComplexity = 0;

    for (const auto& t : tasks) {
        totalAssignedComplexity += t->getComplexity();
        mc.peerReviewsParticipated += t->getReviewCount();
        if (t->getStatus() == TaskStatus::COMPLETED) {
            ++mc.tasksCompleted;
            mc.weightedComplexityCompleted += t->getComplexity();
        } else {
            ++mc.pendingTasks;
        }
    }

    auto codeReports = codeAnalyzer.getReportsByUser(username);
    mc.codeSubmissions = static_cast<int>(codeReports.size());
    mc.averageCodeQuality = utils::computeAverage(codeReports,
        [](const std::shared_ptr<codesentry::CodeQualityReport>& r) {
            return r ? r->getTotalQualityScore() : 0.0;
        });

    std::set<std::string> activeDays;
    for (const auto& r : codeReports) {
        if (r && r->getTimestamp().size() >= 10) activeDays.insert(r->getTimestamp().substr(0, 10));
    }
    for (const auto& v : codeVault.getManager().getAllVersions()) {
        if (v.getAuthor() == username) {
            ++mc.vaultVersionsCommitted;
            if (v.getTimestamp().size() >= 10) activeDays.insert(v.getTimestamp().substr(0, 10));
        }
    }

    // Holistic contribution formula (NOT raw LOC):
    // 1. Weighted task completion (35 pts)
    double taskPoints = 0.0;
    if (totalAssignedComplexity > 0) {
        taskPoints = (static_cast<double>(mc.weightedComplexityCompleted) /
                      static_cast<double>(totalAssignedComplexity)) * 35.0;
    } else if (mc.vaultVersionsCommitted > 0 || mc.codeSubmissions > 0) {
        taskPoints = 20.0;
    }

    // 2. Active code submissions & version history (20 pts)
    int totalArtifactCount = mc.codeSubmissions + mc.vaultVersionsCommitted;
    double submissionPoints = utils::clampValue(static_cast<double>(totalArtifactCount) * 4.0, 0.0, 20.0);

    // 3. Quality of submitted code (25 pts)
    double qualityPoints = (mc.averageCodeQuality / 100.0) * 25.0;

    // 4. Peer reviews & multi-session consistency (20 pts)
    double reviewPts = utils::clampValue(static_cast<double>(mc.peerReviewsParticipated) * 4.0, 0.0, 12.0);
    double consistencyPts = utils::clampValue(static_cast<double>(activeDays.size()) * 4.0, 0.0, 8.0);

    mc.consistencyScore = utils::clampValue(
        (taskPoints / 35.0) * 50.0 + (reviewPts / 12.0) * 25.0 + (consistencyPts / 8.0) * 25.0,
        0.0, 100.0);

    mc.contributionScore = utils::clampValue(
        taskPoints + submissionPoints + qualityPoints + reviewPts + consistencyPts,
        0.0, 100.0);

    return mc;
}

TeamProductivityReport ContributionTracker::evaluateTeam(
    const Team& team,
    const TaskManager& taskMgr,
    const codesentry::CodeAnalyzer& codeAnalyzer,
    const codevault::CodeVault& codeVault) {

    TeamProductivityReport rpt;
    rpt.teamId = team.getTeamId();
    rpt.teamName = team.getTeamName();

    auto teamTasks = taskMgr.getTasksByTeam(team.getTeamId());
    rpt.totalTasks = static_cast<int>(teamTasks.size());
    for (const auto& t : teamTasks) {
        if (t->getStatus() == TaskStatus::COMPLETED) ++rpt.completedTasks;
        else ++rpt.pendingTasks;
    }
    rpt.completionRatePct = utils::calculatePercentage(rpt.completedTasks, rpt.totalTasks);

    double totalContrib = 0.0;
    double qualitySum = 0.0;
    int qualityCnt = 0;

    for (const auto& m : team.getMembers()) {
        auto mc = computeUserMetrics(m.getUsername(), m.getRoleInTeam(), taskMgr, codeAnalyzer, codeVault);
        totalContrib += mc.contributionScore;
        if (mc.codeSubmissions > 0) {
            qualitySum += mc.averageCodeQuality;
            ++qualityCnt;
        }
        rpt.memberBreakdown.push_back(mc);
    }

    rpt.averageTeamQuality = qualityCnt > 0 ? (qualitySum / qualityCnt) : 0.0;

    double minShare = 100.0, maxShare = 0.0;
    for (auto& mc : rpt.memberBreakdown) {
        mc.sharePercentage = totalContrib > 0.0 ? (mc.contributionScore / totalContrib) * 100.0 : 0.0;
        minShare = std::min(minShare, mc.sharePercentage);
        maxShare = std::max(maxShare, mc.sharePercentage);
    }

    if (rpt.memberBreakdown.size() <= 1) {
        rpt.fairnessVerdict = "Solo / Single-Member Team";
    } else if (totalContrib == 0.0) {
        rpt.fairnessVerdict = "Insufficient Activity Recorded";
    } else if (maxShare - minShare <= 18.0 && minShare >= 12.0) {
        rpt.fairnessVerdict = "Balanced Collaboration (SDG 8 Fair)";
    } else {
        rpt.fairnessVerdict = "Uneven Workload Distribution Detected";
    }

    return rpt;
}

void ContributionTracker::printTeamReport(const TeamProductivityReport& report, std::ostream& os) {
    os << "\n  [Team Collaboration Report] " << report.teamName << " (Team #" << report.teamId << ")\n"
       << "  Tasks: " << report.completedTasks << "/" << report.totalTasks << " completed ("
       << utils::ConsoleUI::formatDouble(report.completionRatePct, 1) << "%) | Pending: " << report.pendingTasks << "\n"
       << "  Avg Quality: " << utils::ConsoleUI::formatDouble(report.averageTeamQuality, 1)
       << "/100 | Fairness Verdict: " << report.fairnessVerdict << "\n";

    std::vector<std::vector<std::string>> rows;
    for (const auto& m : report.memberBreakdown) {
        rows.push_back({
            "@" + m.username,
            m.roleInTeam,
            std::to_string(m.tasksCompleted) + "/" + std::to_string(m.tasksAssigned) +
                " (w=" + std::to_string(m.weightedComplexityCompleted) + ")",
            std::to_string(m.codeSubmissions + m.vaultVersionsCommitted) +
                " / " + std::to_string(m.peerReviewsParticipated),
            utils::ConsoleUI::formatDouble(m.contributionScore, 1),
            utils::ConsoleUI::formatDouble(m.sharePercentage, 1) + "%"
        });
    }
    utils::ConsoleUI::printTable(
        {"Member", "Role", "Tasks (Done)", "Artifacts/Rev", "Score", "Share"},
        rows,
        {14, 15, 16, 13, 8, 8}
    );
}

} // namespace devcollab::collaboration
