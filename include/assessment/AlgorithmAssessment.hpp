#ifndef DEVCOLLAB_ALGORITHM_ASSESSMENT_HPP
#define DEVCOLLAB_ALGORITHM_ASSESSMENT_HPP

#include "assessment/Assessment.hpp"

namespace devcollab::assessment {

class AlgorithmAssessment : public Assessment {
public:
    explicit AlgorithmAssessment(double weightPct = 25.0) : Assessment(weightPct) {}
    std::string getCategoryName() const override { return "Algorithm Efficiency"; }
    AssessmentDimensionResult evaluate(const AssessmentContext& ctx) const override;
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_ALGORITHM_ASSESSMENT_HPP
