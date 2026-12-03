#ifndef DEVCOLLAB_CONTRIBUTION_ASSESSMENT_HPP
#define DEVCOLLAB_CONTRIBUTION_ASSESSMENT_HPP

#include "assessment/Assessment.hpp"

namespace devcollab::assessment {

class ContributionAssessment : public Assessment {
public:
    explicit ContributionAssessment(double weightPct = 15.0) : Assessment(weightPct) {}
    std::string getCategoryName() const override { return "Contribution"; }
    AssessmentDimensionResult evaluate(const AssessmentContext& ctx) const override;
};

class ConsistencyAssessment : public Assessment {
public:
    explicit ConsistencyAssessment(double weightPct = 10.0) : Assessment(weightPct) {}
    std::string getCategoryName() const override { return "Consistency"; }
    AssessmentDimensionResult evaluate(const AssessmentContext& ctx) const override;
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_CONTRIBUTION_ASSESSMENT_HPP
