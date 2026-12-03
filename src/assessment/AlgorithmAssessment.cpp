#include "assessment/AlgorithmAssessment.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/StorageUtils.hpp"

namespace devcollab::assessment {

AssessmentDimensionResult AlgorithmAssessment::evaluate(const AssessmentContext& ctx) const {
    AssessmentDimensionResult res;
    res.criterionName = getCategoryName();
    res.weightPct = getWeightPct();

    if (!ctx.user || !ctx.algoAnalyzer) {
        res.explanation = "AlgorithmAnalyzer context unavailable.";
        return res;
    }

    auto reports = ctx.algoAnalyzer->getReportsByUser(ctx.user->getUsername());
    if (reports.empty()) {
        res.rawScore = 0.0;
        res.weightedPoints = 0.0;
        res.hasEvidence = false;
        res.explanation = "No AlgoPro algorithm benchmark runs recorded yet for @" + ctx.user->getUsername() + ".";
        return res;
    }

    double avg = utils::computeAverage(reports, [](const std::shared_ptr<algopro::ComplexityReport>& r) {
        return r ? r->getEfficiencyScore() : 0.0;
    });
    res.rawScore = utils::clampValue(avg, 0.0, 100.0);
    res.weightedPoints = (res.rawScore * res.weightPct) / 100.0;
    res.hasEvidence = true;
    res.explanation = "Averaged " + utils::ConsoleUI::formatDouble(avg, 1) + "/100 over " +
                      std::to_string(reports.size()) + " timed algorithm benchmark(s).";
    return res;
}

} // namespace devcollab::assessment
