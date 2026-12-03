#include "algopro/ComplexityReport.hpp"
#include "utils/AppException.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/StorageUtils.hpp"

#include <iomanip>
#include <sstream>

namespace devcollab::algopro {

int ComplexityReport::nextReportId_ = 3001;

ComplexityReport::ComplexityReport(int id, const std::string& author, const Algorithm& alg,
                                   const std::string& timestamp, const std::vector<BenchmarkPoint>& points)
    : reportId_(id), authorUsername_(author), algorithmName_(alg.getName()),
      categoryName_(alg.getCategoryName()), bestTime_(alg.getBestTime()),
      averageTime_(alg.getAverageTime()), worstTime_(alg.getWorstTime()),
      spaceComplexity_(alg.getSpaceComplexity()), timestamp_(timestamp),
      points_(points), efficiencyScore_(0.0) {
    syncNextId(id);
}

int ComplexityReport::generateNextId() { return nextReportId_++; }
void ComplexityReport::syncNextId(int observedId) {
    if (observedId >= nextReportId_) nextReportId_ = observedId + 1;
}

void ComplexityReport::setScoring(double score, const std::string& growthSummary, const std::string& rec) {
    efficiencyScore_ = utils::clampValue(score, 0.0, 100.0);
    empiricalGrowthSummary_ = growthSummary;
    recommendation_ = rec;
}

void ComplexityReport::printReport(std::ostream& os) const {
    os << "\n  [AlgoPro Benchmark #" << reportId_ << "] " << algorithmName_
       << " (" << categoryName_ << ") | Author: @" << authorUsername_ << "\n"
       << "  Theoretical Time : Best=" << bestTime_ << " | Avg=" << averageTime_ << " | Worst=" << worstTime_ << "\n"
       << "  Auxiliary Space  : " << spaceComplexity_ << "\n"
       << "  Empirical Scaling: " << empiricalGrowthSummary_ << "\n";

    std::vector<std::vector<std::string>> rows;
    for (const auto& pt : points_) {
        rows.push_back({
            std::to_string(pt.inputSize),
            utils::ConsoleUI::formatDouble(pt.bestCaseUs, 2) + " us",
            utils::ConsoleUI::formatDouble(pt.averageCaseUs, 2) + " us",
            utils::ConsoleUI::formatDouble(pt.worstCaseUs, 2) + " us",
            std::to_string(pt.operationCount)
        });
    }
    utils::ConsoleUI::printTable(
        {"Input N", "Best Case", "Average Case", "Worst Case", "Worst Ops"},
        rows,
        {10, 14, 14, 14, 14}
    );
    os << std::fixed << std::setprecision(1)
       << "  Efficiency Score : " << efficiencyScore_ << " / 100\n"
       << "  Recommendation   : " << recommendation_ << "\n";
}

std::string ComplexityReport::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream pStr;
    for (size_t i = 0; i < points_.size(); ++i) {
        if (i > 0) pStr << ";";
        pStr << points_[i].inputSize << "," << points_[i].bestCaseUs << ","
             << points_[i].averageCaseUs << "," << points_[i].worstCaseUs << "," << points_[i].operationCount;
    }

    std::ostringstream ss;
    ss << reportId_ << "|" << FileSystemHelper::encodeField(authorUsername_) << "|"
       << FileSystemHelper::encodeField(algorithmName_) << "|"
       << FileSystemHelper::encodeField(categoryName_) << "|"
       << FileSystemHelper::encodeField(bestTime_) << "|"
       << FileSystemHelper::encodeField(averageTime_) << "|"
       << FileSystemHelper::encodeField(worstTime_) << "|"
       << FileSystemHelper::encodeField(spaceComplexity_) << "|"
       << FileSystemHelper::encodeField(timestamp_) << "|"
       << efficiencyScore_ << "|"
       << FileSystemHelper::encodeField(empiricalGrowthSummary_) << "|"
       << FileSystemHelper::encodeField(recommendation_) << "|"
       << FileSystemHelper::encodeField(pStr.str());
    return ss.str();
}

ComplexityReport ComplexityReport::deserialize(const std::string& line) {
    auto p = utils::FileSystemHelper::splitEscapedLine(line, '|');
    if (p.size() < 13) {
        throw utils::StorageException("Corrupted ComplexityReport record.");
    }
    ComplexityReport rpt;
    rpt.reportId_ = std::stoi(p[0]);
    syncNextId(rpt.reportId_);
    rpt.authorUsername_ = p[1];
    rpt.algorithmName_ = p[2];
    rpt.categoryName_ = p[3];
    rpt.bestTime_ = p[4];
    rpt.averageTime_ = p[5];
    rpt.worstTime_ = p[6];
    rpt.spaceComplexity_ = p[7];
    rpt.timestamp_ = p[8];
    rpt.efficiencyScore_ = std::stod(p[9]);
    rpt.empiricalGrowthSummary_ = p[10];
    rpt.recommendation_ = p[11];

    if (!p[12].empty()) {
        std::istringstream pss(p[12]);
        std::string item;
        while (std::getline(pss, item, ';')) {
            std::istringstream iss(item);
            std::string tok;
            std::vector<std::string> nums;
            while (std::getline(iss, tok, ',')) nums.push_back(tok);
            if (nums.size() == 5) {
                rpt.points_.push_back({
                    std::stoi(nums[0]), std::stod(nums[1]), std::stod(nums[2]),
                    std::stod(nums[3]), std::stoll(nums[4])
                });
            }
        }
    }
    return rpt;
}

} // namespace devcollab::algopro
