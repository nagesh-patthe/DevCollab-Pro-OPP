#include "assessment/DeveloperScore.hpp"
#include "utils/AppException.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/StorageUtils.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace devcollab::assessment {

int DeveloperScore::nextScoreId_ = 6001;

DeveloperScore::DeveloperScore() : scoreId_(0), totalWeightedScore_(0.0), performanceBand_("Unrated") {}

DeveloperScore::DeveloperScore(int id, const std::string& username, const std::string& fullName,
                               const std::string& timestamp)
    : scoreId_(id), username_(username), fullName_(fullName),
      timestamp_(timestamp), totalWeightedScore_(0.0), performanceBand_("Pending") {
    syncNextId(id);
}

int DeveloperScore::generateNextId() { return nextScoreId_++; }
void DeveloperScore::syncNextId(int observedId) {
    if (observedId >= nextScoreId_) nextScoreId_ = observedId + 1;
}

void DeveloperScore::addDimension(const AssessmentDimensionResult& dim) {
    dimensions_.push_back(dim);
    recalculateTotal();
}

void DeveloperScore::setImprovementActions(const std::vector<std::string>& actions) {
    improvementActions_ = actions;
}

void DeveloperScore::recalculateTotal() {
    double sum = 0.0;
    for (const auto& d : dimensions_) sum += d.weightedPoints;
    totalWeightedScore_ = utils::clampValue(sum, 0.0, 100.0);

    if (totalWeightedScore_ >= 88.0) performanceBand_ = "Outstanding Engineer";
    else if (totalWeightedScore_ >= 75.0) performanceBand_ = "Proficient Developer";
    else if (totalWeightedScore_ >= 60.0) performanceBand_ = "Developing Contributor";
    else performanceBand_ = "Needs Mentored Practice";
}

void DeveloperScore::printScorecard(std::ostream& os) const {
    os << "\n  [Intelligent Assessment Scorecard #" << scoreId_ << "] " << fullName_
       << " (@" << username_ << ") | " << timestamp_ << "\n";

    std::vector<std::vector<std::string>> rows;
    for (const auto& d : dimensions_) {
        rows.push_back({
            d.criterionName,
            utils::ConsoleUI::formatDouble(d.rawScore, 1) + "/100",
            utils::ConsoleUI::formatDouble(d.weightPct, 0) + "%",
            utils::ConsoleUI::formatDouble(d.weightedPoints, 2),
            d.hasEvidence ? "Verified" : "No Data"
        });
    }
    utils::ConsoleUI::printTable(
        {"Criterion", "Raw Score", "Weight", "Weighted", "Evidence"},
        rows,
        {22, 11, 8, 10, 10},
        os
    );

    os << "  TOTAL WEIGHTED SCORE : " << std::fixed << std::setprecision(2) << totalWeightedScore_
       << " / 100.00  [" << performanceBand_ << "]\n"
       << "  Score Explanations:\n";
    for (const auto& d : dimensions_) {
        os << "    - " << d.criterionName << ": " << d.explanation << "\n";
    }
    if (!improvementActions_.empty()) {
        os << "  Personalized Improvement Plan (SDG 4):\n";
        for (const auto& rec : improvementActions_) {
            os << "    * " << rec << "\n";
        }
    }
}

bool DeveloperScore::operator<(const DeveloperScore& other) const {
    if (std::abs(totalWeightedScore_ - other.totalWeightedScore_) > 1e-6) {
        return totalWeightedScore_ < other.totalWeightedScore_;
    }
    return username_ > other.username_;
}

bool DeveloperScore::operator==(const DeveloperScore& other) const {
    return username_ == other.username_ &&
           std::abs(totalWeightedScore_ - other.totalWeightedScore_) <= 1e-6;
}

DeveloperScore DeveloperScore::operator+(const DeveloperScore& other) const {
    DeveloperScore combined(0, username_ + "+" + other.username_,
                            "Combined Pair", timestamp_);
    size_t count = std::min(dimensions_.size(), other.dimensions_.size());
    for (size_t i = 0; i < count; ++i) {
        AssessmentDimensionResult avg;
        avg.criterionName = dimensions_[i].criterionName;
        avg.rawScore = (dimensions_[i].rawScore + other.dimensions_[i].rawScore) / 2.0;
        avg.weightPct = dimensions_[i].weightPct;
        avg.weightedPoints = (avg.rawScore * avg.weightPct) / 100.0;
        avg.hasEvidence = dimensions_[i].hasEvidence || other.dimensions_[i].hasEvidence;
        avg.explanation = "Mean of @" + username_ + " and @" + other.username_;
        combined.addDimension(avg);
    }
    return combined;
}

std::ostream& operator<<(std::ostream& os, const DeveloperScore& ds) {
    os << "@" << ds.username_ << " (" << ds.fullName_ << ") => "
       << std::fixed << std::setprecision(2) << ds.totalWeightedScore_
       << "/100 [" << ds.performanceBand_ << "]";
    return os;
}

std::string DeveloperScore::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream dStr;
    for (size_t i = 0; i < dimensions_.size(); ++i) {
        if (i > 0) dStr << ";;";
        const auto& d = dimensions_[i];
        dStr << d.criterionName << "~" << d.rawScore << "~" << d.weightPct << "~"
             << d.weightedPoints << "~" << (d.hasEvidence ? "1" : "0") << "~"
             << d.explanation;
    }
    std::ostringstream aStr;
    for (size_t i = 0; i < improvementActions_.size(); ++i) {
        if (i > 0) aStr << ";;";
        aStr << improvementActions_[i];
    }

    std::ostringstream ss;
    ss << scoreId_ << "|" << FileSystemHelper::encodeField(username_) << "|"
       << FileSystemHelper::encodeField(fullName_) << "|"
       << FileSystemHelper::encodeField(timestamp_) << "|"
       << FileSystemHelper::encodeField(dStr.str()) << "|"
       << FileSystemHelper::encodeField(aStr.str());
    return ss.str();
}

DeveloperScore DeveloperScore::deserialize(const std::string& line) {
    auto p = utils::FileSystemHelper::splitEscapedLine(line, '|');
    if (p.size() < 5) {
        throw utils::StorageException("Corrupted DeveloperScore record.");
    }
    DeveloperScore ds(std::stoi(p[0]), p[1], p[2], p[3]);

    if (!p[4].empty()) {
        std::string raw = p[4];
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t next = raw.find(";;", pos);
            std::string tok = (next == std::string::npos) ? raw.substr(pos) : raw.substr(pos, next - pos);
            auto sub = utils::FileSystemHelper::splitEscapedLine(tok, '~');
            if (sub.size() >= 6) {
                AssessmentDimensionResult d;
                d.criterionName = sub[0];
                d.rawScore = std::stod(sub[1]);
                d.weightPct = std::stod(sub[2]);
                d.weightedPoints = std::stod(sub[3]);
                d.hasEvidence = (sub[4] == "1");
                d.explanation = sub[5];
                ds.addDimension(d);
            }
            if (next == std::string::npos) break;
            pos = next + 2;
        }
    }
    if (p.size() > 5 && !p[5].empty()) {
        std::vector<std::string> recs;
        std::string raw = p[5];
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t next = raw.find(";;", pos);
            std::string tok = (next == std::string::npos) ? raw.substr(pos) : raw.substr(pos, next - pos);
            recs.push_back(tok);
            if (next == std::string::npos) break;
            pos = next + 2;
        }
        ds.setImprovementActions(recs);
    }
    return ds;
}

} // namespace devcollab::assessment
