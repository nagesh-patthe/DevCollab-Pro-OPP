#ifndef DEVCOLLAB_ASSESSMENT_ENGINE_HPP
#define DEVCOLLAB_ASSESSMENT_ENGINE_HPP

#include "assessment/Assessment.hpp"
#include "assessment/DeveloperScore.hpp"
#include "utils/Repository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace devcollab::assessment {

struct AssessmentWeights {
    double codeQuality = 30.0;
    double algorithmEfficiency = 25.0;
    double technicalSkills = 20.0;
    double contribution = 15.0;
    double consistency = 10.0;

    bool isValid() const;
};

class AssessmentEngine {
private:
    AssessmentWeights weights_;
    std::string configPath_;
    utils::Repository<DeveloperScore> repo_;
    std::vector<std::unique_ptr<Assessment>> evaluators_; // Polymorphic criteria list

    void rebuildEvaluators();
    void loadWeights();
    void saveWeights() const;

public:
    explicit AssessmentEngine(const std::string& scoresPath = "data/assessments.dat",
                              const std::string& configPath = "data/settings.cfg");

    void load();
    void save() const;

    const AssessmentWeights& getWeights() const { return weights_; }
    void setWeights(const AssessmentWeights& newWeights);
    void resetDefaultWeights();

    DeveloperScore evaluateDeveloper(const AssessmentContext& ctx);
    std::vector<DeveloperScore> rankAllDevelopers(
        const std::vector<std::shared_ptr<user::User>>& users,
        const codesentry::CodeAnalyzer& codeAnalyzer,
        const algopro::AlgorithmAnalyzer& algoAnalyzer,
        const collaboration::TaskManager& taskMgr,
        const codevault::CodeVault& codeVault);

    const std::vector<std::shared_ptr<DeveloperScore>>& getSavedAssessments() const { return repo_.getAll(); }
    std::vector<DeveloperScore> getLatestRanking() const;
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_ASSESSMENT_ENGINE_HPP
