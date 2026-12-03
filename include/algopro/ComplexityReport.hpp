#ifndef DEVCOLLAB_COMPLEXITY_REPORT_HPP
#define DEVCOLLAB_COMPLEXITY_REPORT_HPP

#include "algopro/Algorithm.hpp"
#include "algopro/PerformanceBenchmark.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace devcollab::algopro {

class ComplexityReport {
private:
    static int nextReportId_;

    int reportId_;
    std::string authorUsername_;
    std::string algorithmName_;
    std::string categoryName_;
    std::string bestTime_;
    std::string averageTime_;
    std::string worstTime_;
    std::string spaceComplexity_;
    std::string timestamp_;
    std::vector<BenchmarkPoint> points_;
    double efficiencyScore_;
    std::string empiricalGrowthSummary_;
    std::string recommendation_;

public:
    ComplexityReport() = default;
    ComplexityReport(int id, const std::string& author, const Algorithm& alg,
                     const std::string& timestamp, const std::vector<BenchmarkPoint>& points);

    static int generateNextId();
    static void syncNextId(int observedId);

    int getReportId() const { return reportId_; }
    const std::string& getAuthorUsername() const { return authorUsername_; }
    const std::string& getAlgorithmName() const { return algorithmName_; }
    const std::string& getCategoryName() const { return categoryName_; }
    const std::string& getBestTime() const { return bestTime_; }
    const std::string& getAverageTime() const { return averageTime_; }
    const std::string& getWorstTime() const { return worstTime_; }
    const std::string& getSpaceComplexity() const { return spaceComplexity_; }
    const std::string& getTimestamp() const { return timestamp_; }
    const std::vector<BenchmarkPoint>& getPoints() const { return points_; }
    double getEfficiencyScore() const { return efficiencyScore_; }
    const std::string& getEmpiricalGrowthSummary() const { return empiricalGrowthSummary_; }
    const std::string& getRecommendation() const { return recommendation_; }

    void setScoring(double score, const std::string& growthSummary, const std::string& rec);
    void printReport(std::ostream& os = std::cout) const;

    std::string serialize() const;
    static ComplexityReport deserialize(const std::string& line);
};

} // namespace devcollab::algopro

#endif // DEVCOLLAB_COMPLEXITY_REPORT_HPP
