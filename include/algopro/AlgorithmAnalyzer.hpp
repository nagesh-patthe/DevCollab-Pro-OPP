#ifndef DEVCOLLAB_ALGORITHM_ANALYZER_HPP
#define DEVCOLLAB_ALGORITHM_ANALYZER_HPP

#include "algopro/Algorithm.hpp"
#include "algopro/ComplexityReport.hpp"
#include "utils/Repository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace devcollab::algopro {

class AlgorithmAnalyzer {
private:
    utils::Repository<ComplexityReport> repo_;

public:
    explicit AlgorithmAnalyzer(const std::string& storagePath = "data/algo_reports.dat");

    void load();
    void save() const;

    // Function overloading: benchmark catalog algorithm vs analyze custom submission
    ComplexityReport evaluateAlgorithm(AlgorithmType type, const std::string& authorUsername);
    CustomHeuristicResult evaluateCustomCode(const std::string& sourceCode,
                                               const std::string& declaredComplexity);

    std::vector<std::shared_ptr<ComplexityReport>> getReportsByUser(const std::string& username) const;
    const std::vector<std::shared_ptr<ComplexityReport>>& getAllReports() const;
    double getAverageEfficiencyScore() const;
};

} // namespace devcollab::algopro

#endif // DEVCOLLAB_ALGORITHM_ANALYZER_HPP
