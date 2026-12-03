#include "assessment/SkillAssessment.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/StorageUtils.hpp"

namespace devcollab::assessment {

AssessmentDimensionResult SkillAssessment::evaluate(const AssessmentContext& ctx) const {
    AssessmentDimensionResult res;
    res.criterionName = getCategoryName();
    res.weightPct = getWeightPct();

    if (!ctx.user) {
        res.explanation = "User profile missing.";
        return res;
    }

    const auto& skills = ctx.user->getSkills();
    if (skills.empty()) {
        res.rawScore = 0.0;
        res.weightedPoints = 0.0;
        res.hasEvidence = false;
        res.explanation = "No technical skills declared in user profile yet.";
        return res;
    }

    double avgLevel = ctx.user->getAverageSkillLevel(); // 1..10
    double breadthBonus = utils::clampValue(static_cast<double>(skills.size()) * 5.0, 0.0, 20.0);
    double depthPoints = (avgLevel / 10.0) * 80.0;
    res.rawScore = utils::clampValue(depthPoints + breadthBonus, 0.0, 100.0);
    res.weightedPoints = (res.rawScore * res.weightPct) / 100.0;
    res.hasEvidence = true;
    res.explanation = std::to_string(skills.size()) + " recorded skill(s), avg proficiency " +
                      utils::ConsoleUI::formatDouble(avgLevel, 1) + "/10.";
    return res;
}

} // namespace devcollab::assessment
