#include "assessment/ContributionAssessment.hpp"
#include "utils/ConsoleUI.hpp"

namespace devcollab::assessment {

AssessmentDimensionResult ContributionAssessment::evaluate(const AssessmentContext& ctx) const {
    AssessmentDimensionResult res;
    res.criterionName = getCategoryName();
    res.weightPct = getWeightPct();

    if (!ctx.user || !ctx.taskManager || !ctx.codeAnalyzer || !ctx.codeVault) {
        res.explanation = "Collaboration/CodeVault context unavailable.";
        return res;
    }

    auto mc = collaboration::ContributionTracker::computeUserMetrics(
        ctx.user->getUsername(), "Developer", *ctx.taskManager, *ctx.codeAnalyzer, *ctx.codeVault);

    bool anyWork = (mc.tasksAssigned > 0 || mc.codeSubmissions > 0 || mc.vaultVersionsCommitted > 0);
    res.hasEvidence = anyWork;
    res.rawScore = anyWork ? mc.contributionScore : 0.0;
    res.weightedPoints = (res.rawScore * res.weightPct) / 100.0;
    res.explanation = "Completed " + std::to_string(mc.tasksCompleted) + "/" +
                      std::to_string(mc.tasksAssigned) + " task(s), " +
                      std::to_string(mc.vaultVersionsCommitted) + " CodeVault commit(s), " +
                      std::to_string(mc.peerReviewsParticipated) + " peer review(s).";
    return res;
}

AssessmentDimensionResult ConsistencyAssessment::evaluate(const AssessmentContext& ctx) const {
    AssessmentDimensionResult res;
    res.criterionName = getCategoryName();
    res.weightPct = getWeightPct();

    if (!ctx.user || !ctx.taskManager || !ctx.codeAnalyzer || !ctx.codeVault) {
        res.explanation = "Consistency context unavailable.";
        return res;
    }

    auto mc = collaboration::ContributionTracker::computeUserMetrics(
        ctx.user->getUsername(), "Developer", *ctx.taskManager, *ctx.codeAnalyzer, *ctx.codeVault);

    bool anyWork = (mc.tasksAssigned > 0 || mc.codeSubmissions > 0 || mc.vaultVersionsCommitted > 0);
    res.hasEvidence = anyWork;
    res.rawScore = anyWork ? mc.consistencyScore : 0.0;
    res.weightedPoints = (res.rawScore * res.weightPct) / 100.0;
    res.explanation = "Measured across active session days, task follow-through, and review continuity (" +
                      utils::ConsoleUI::formatDouble(res.rawScore, 1) + "/100).";
    return res;
}

} // namespace devcollab::assessment
