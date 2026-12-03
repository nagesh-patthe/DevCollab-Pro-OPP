#ifndef DEVCOLLAB_CODE_ASSESSMENT_HPP
#define DEVCOLLAB_CODE_ASSESSMENT_HPP

#include "assessment/Assessment.hpp"

namespace devcollab::assessment {

class CodeAssessment : public Assessment {
public:
    explicit CodeAssessment(double weightPct = 30.0) : Assessment(weightPct) {}
    std::string getCategoryName() const override { return "Code Quality"; }
    AssessmentDimensionResult evaluate(const AssessmentContext& ctx) const override;
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_CODE_ASSESSMENT_HPP
