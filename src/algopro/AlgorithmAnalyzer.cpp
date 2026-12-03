#include "algopro/AlgorithmAnalyzer.hpp"
#include "algopro/AlgorithmScorer.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/StorageUtils.hpp"

namespace devcollab::algopro {

AlgorithmAnalyzer::AlgorithmAnalyzer(const std::string& storagePath) : repo_(storagePath) {
    load();
}

void AlgorithmAnalyzer::load() {
    repo_.loadFromFile([](const std::string& line) {
        return std::make_shared<ComplexityReport>(ComplexityReport::deserialize(line));
    });
}

void AlgorithmAnalyzer::save() const {
    repo_.saveToFile([](const ComplexityReport& r) {
        return r.serialize();
    });
}

ComplexityReport AlgorithmAnalyzer::evaluateAlgorithm(AlgorithmType type, const std::string& authorUsername) {
    Algorithm alg = Algorithm::fromType(type);
    auto points = PerformanceBenchmark::runSuite(type);

    ComplexityReport report(
        ComplexityReport::generateNextId(),
        authorUsername,
        alg,
        utils::FileSystemHelper::getCurrentTimestamp(),
        points
    );
    AlgorithmScorer::scoreReport(alg, report);
    repo_.add(std::make_shared<ComplexityReport>(report));
    save();
    return report;
}

CustomHeuristicResult AlgorithmAnalyzer::evaluateCustomCode(const std::string& sourceCode,
                                                            const std::string& declaredComplexity) {
    return PerformanceBenchmark::inspectCustomSnippet(sourceCode, declaredComplexity);
}

std::vector<std::shared_ptr<ComplexityReport>> AlgorithmAnalyzer::getReportsByUser(const std::string& username) const {
    return repo_.findAll([&](const ComplexityReport& r) { return r.getAuthorUsername() == username; });
}

const std::vector<std::shared_ptr<ComplexityReport>>& AlgorithmAnalyzer::getAllReports() const {
    return repo_.getAll();
}

double AlgorithmAnalyzer::getAverageEfficiencyScore() const {
    return utils::computeAverage(repo_.getAll(), [](const std::shared_ptr<ComplexityReport>& r) {
        return r ? r->getEfficiencyScore() : 0.0;
    });
}

} // namespace devcollab::algopro
