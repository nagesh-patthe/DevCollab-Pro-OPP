#ifndef DEVCOLLAB_DEVELOPER_SCORE_HPP
#define DEVCOLLAB_DEVELOPER_SCORE_HPP

#include "assessment/Assessment.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace devcollab::assessment {

/**
 * @brief Encapsulates multi-dimensional assessment output and demonstrates operator overloading
 * (<, ==, +, <<) for ranking, equality checks, team score aggregation, and formatted display.
 */
class DeveloperScore {
private:
    static int nextScoreId_;

    int scoreId_;
    std::string username_;
    std::string fullName_;
    std::string timestamp_;
    std::vector<AssessmentDimensionResult> dimensions_;
    double totalWeightedScore_;
    std::string performanceBand_;
    std::vector<std::string> improvementActions_;

public:
    DeveloperScore();
    DeveloperScore(int id, const std::string& username, const std::string& fullName,
                   const std::string& timestamp);

    static int generateNextId();
    static void syncNextId(int observedId);

    int getScoreId() const { return scoreId_; }
    const std::string& getUsername() const { return username_; }
    const std::string& getFullName() const { return fullName_; }
    const std::string& getTimestamp() const { return timestamp_; }
    const std::vector<AssessmentDimensionResult>& getDimensions() const { return dimensions_; }
    double getTotalWeightedScore() const { return totalWeightedScore_; }
    const std::string& getPerformanceBand() const { return performanceBand_; }
    const std::vector<std::string>& getImprovementActions() const { return improvementActions_; }

    void addDimension(const AssessmentDimensionResult& dim);
    void setImprovementActions(const std::vector<std::string>& actions);
    void recalculateTotal();

    void printScorecard(std::ostream& os = std::cout) const;

    // Operator Overloading
    bool operator<(const DeveloperScore& other) const;
    bool operator==(const DeveloperScore& other) const;
    DeveloperScore operator+(const DeveloperScore& other) const;
    friend std::ostream& operator<<(std::ostream& os, const DeveloperScore& ds);

    std::string serialize() const;
    static DeveloperScore deserialize(const std::string& line);
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_DEVELOPER_SCORE_HPP
