#ifndef DEVCOLLAB_SKILL_ASSESSMENT_HPP
#define DEVCOLLAB_SKILL_ASSESSMENT_HPP

#include "assessment/Assessment.hpp"

namespace devcollab::assessment {

class SkillAssessment : public Assessment {
public:
    explicit SkillAssessment(double weightPct = 20.0) : Assessment(weightPct) {}
    std::string getCategoryName() const override { return "Technical Skills"; }
    AssessmentDimensionResult evaluate(const AssessmentContext& ctx) const override;
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_SKILL_ASSESSMENT_HPP
