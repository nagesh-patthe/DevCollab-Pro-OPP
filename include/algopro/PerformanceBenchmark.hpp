#ifndef DEVCOLLAB_PERFORMANCE_BENCHMARK_HPP
#define DEVCOLLAB_PERFORMANCE_BENCHMARK_HPP

#include "algopro/Algorithm.hpp"

#include <string>
#include <vector>

namespace devcollab::algopro {

struct BenchmarkPoint {
    int inputSize;
    double bestCaseUs;
    double averageCaseUs;
    double worstCaseUs;
    long long operationCount;
};

struct CustomHeuristicResult {
    std::string declaredComplexity;
    int maxLoopNesting;
    bool recursionDetected;
    std::string heuristicEstimate;
    std::string disclaimer;
};

class PerformanceBenchmark {
public:
    static std::vector<BenchmarkPoint> runSuite(AlgorithmType type);
    static CustomHeuristicResult inspectCustomSnippet(const std::string& sourceCode,
                                                      const std::string& declaredComplexity);
};

} // namespace devcollab::algopro

#endif // DEVCOLLAB_PERFORMANCE_BENCHMARK_HPP
