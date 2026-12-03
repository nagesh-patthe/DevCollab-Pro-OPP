#ifndef DEVCOLLAB_ASSESSMENT_HPP
#define DEVCOLLAB_ASSESSMENT_HPP

#include "algopro/AlgorithmAnalyzer.hpp"
#include "codesentry/CodeAnalyzer.hpp"
#include "collaboration/ContributionTracker.hpp"
#include "user/User.hpp"

#include <memory>
#include <string>

namespace devcollab::assessment {

struct AssessmentContext {
    std::shared_ptr<user::User> user;
    const codesentry::CodeAnalyzer* codeAnalyzer = nullptr;
    const algopro::AlgorithmAnalyzer* algoAnalyzer = nullptr;
    const collaboration::TaskManager* taskManager = nullptr;
    const codevault::CodeVault* codeVault = nullptr;
};

struct AssessmentDimensionResult {
    std::string criterionName;
    double rawScore = 0.0;        // 0..100
    double weightPct = 0.0;       // e.g. 30.0
    double weightedPoints = 0.0;  // rawScore * weightPct / 100
    std::string explanation;
    bool hasEvidence = false;
};

/**
 * @brief Abstract base class defining polymorphic evaluation contract.
 */
class Assessment {
private:
    double weightPct_;

public:
    explicit Assessment(double weightPct) : weightPct_(weightPct) {}
    virtual ~Assessment() = default;

    double getWeightPct() const { return weightPct_; }
    void setWeightPct(double w) { weightPct_ = w; }

    virtual std::string getCategoryName() const = 0;
    virtual AssessmentDimensionResult evaluate(const AssessmentContext& ctx) const = 0;
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_ASSESSMENT_HPP
