#include "assessment/AssessmentEngine.hpp"
#include "assessment/AlgorithmAssessment.hpp"
#include "assessment/CodeAssessment.hpp"
#include "assessment/ContributionAssessment.hpp"
#include "assessment/RecommendationEngine.hpp"
#include "assessment/SkillAssessment.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <sstream>

namespace devcollab::assessment {

bool AssessmentWeights::isValid() const {
    double total = codeQuality + algorithmEfficiency + technicalSkills + contribution + consistency;
    return codeQuality >= 0 && algorithmEfficiency >= 0 && technicalSkills >= 0 &&
           contribution >= 0 && consistency >= 0 && std::abs(total - 100.0) <= 0.01;
}

AssessmentEngine::AssessmentEngine(const std::string& scoresPath, const std::string& configPath)
    : configPath_(configPath), repo_(scoresPath) {
    loadWeights();
    rebuildEvaluators();
    load();
}

void AssessmentEngine::rebuildEvaluators() {
    evaluators_.clear();
    evaluators_.push_back(std::make_unique<CodeAssessment>(weights_.codeQuality));
    evaluators_.push_back(std::make_unique<AlgorithmAssessment>(weights_.algorithmEfficiency));
    evaluators_.push_back(std::make_unique<SkillAssessment>(weights_.technicalSkills));
    evaluators_.push_back(std::make_unique<ContributionAssessment>(weights_.contribution));
    evaluators_.push_back(std::make_unique<ConsistencyAssessment>(weights_.consistency));
}

void AssessmentEngine::loadWeights() {
    if (!utils::FileSystemHelper::fileExists(configPath_)) return;
    try {
        std::string raw = utils::FileSystemHelper::readFile(configPath_);
        std::istringstream ss(raw);
        std::string line;
        AssessmentWeights loaded = weights_;
        while (std::getline(ss, line)) {
            size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string k = line.substr(0, eq);
            double v = std::stod(line.substr(eq + 1));
            if (k == "codeQuality") loaded.codeQuality = v;
            else if (k == "algorithmEfficiency") loaded.algorithmEfficiency = v;
            else if (k == "technicalSkills") loaded.technicalSkills = v;
            else if (k == "contribution") loaded.contribution = v;
            else if (k == "consistency") loaded.consistency = v;
        }
        if (loaded.isValid()) weights_ = loaded;
    } catch (...) {
        // Preserve safe defaults if config is malformed
    }
}

void AssessmentEngine::saveWeights() const {
    std::ostringstream ss;
    ss << "codeQuality=" << weights_.codeQuality << "\n"
       << "algorithmEfficiency=" << weights_.algorithmEfficiency << "\n"
       << "technicalSkills=" << weights_.technicalSkills << "\n"
       << "contribution=" << weights_.contribution << "\n"
       << "consistency=" << weights_.consistency << "\n";
    utils::FileSystemHelper::writeFile(configPath_, ss.str(), true);
}

void AssessmentEngine::setWeights(const AssessmentWeights& newWeights) {
    if (!newWeights.isValid()) {
        throw utils::ValidationException("Assessment weights must be non-negative and sum to exactly 100%.");
    }
    weights_ = newWeights;
    saveWeights();
    rebuildEvaluators();
}

void AssessmentEngine::resetDefaultWeights() {
    setWeights(AssessmentWeights{});
}

void AssessmentEngine::load() {
    repo_.loadFromFile([](const std::string& line) {
        return std::make_shared<DeveloperScore>(DeveloperScore::deserialize(line));
    });
}

void AssessmentEngine::save() const {
    repo_.saveToFile([](const DeveloperScore& ds) { return ds.serialize(); });
}

DeveloperScore AssessmentEngine::evaluateDeveloper(const AssessmentContext& ctx) {
    if (!ctx.user) {
        throw utils::ValidationException("Cannot assess null user.");
    }
    DeveloperScore score(
        DeveloperScore::generateNextId(),
        ctx.user->getUsername(),
        ctx.user->getFullName(),
        utils::FileSystemHelper::getCurrentTimestamp()
    );

    // Runtime polymorphic dispatch across Assessment subclasses
    for (const auto& evaluator : evaluators_) {
        score.addDimension(evaluator->evaluate(ctx));
    }

    score.setImprovementActions(RecommendationEngine::generateRecommendations(score));

    // Upsert latest scorecard per developer while keeping history or replacing cleanly
    repo_.removeWhere([&](const DeveloperScore& existing) {
        return existing.getUsername() == score.getUsername();
    });
    repo_.add(std::make_shared<DeveloperScore>(score));
    save();
    return score;
}

std::vector<DeveloperScore> AssessmentEngine::rankAllDevelopers(
    const std::vector<std::shared_ptr<user::User>>& users,
    const codesentry::CodeAnalyzer& codeAnalyzer,
    const algopro::AlgorithmAnalyzer& algoAnalyzer,
    const collaboration::TaskManager& taskMgr,
    const codevault::CodeVault& codeVault) {

    std::vector<DeveloperScore> scores;
    for (const auto& u : users) {
        if (!u || u->getRoleName() == "ADMIN") continue;
        AssessmentContext ctx{u, &codeAnalyzer, &algoAnalyzer, &taskMgr, &codeVault};
        scores.push_back(evaluateDeveloper(ctx));
    }
    // Uses overloaded DeveloperScore::operator<
    std::sort(scores.rbegin(), scores.rend());
    return scores;
}

std::vector<DeveloperScore> AssessmentEngine::getLatestRanking() const {
    std::vector<DeveloperScore> ranked;
    for (const auto& ptr : repo_.getAll()) {
        if (ptr) ranked.push_back(*ptr);
    }
    std::sort(ranked.rbegin(), ranked.rend());
    return ranked;
}

} // namespace devcollab::assessment
