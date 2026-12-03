#include "assessment/RecommendationEngine.hpp"

namespace devcollab::assessment {

std::vector<std::string> RecommendationEngine::generateRecommendations(const DeveloperScore& score) {
    std::vector<std::string> recs;
    for (const auto& d : score.getDimensions()) {
        if (!d.hasEvidence) {
            if (d.criterionName == "Code Quality") {
                recs.push_back("Submit a C++ module in CodeSentry (Menu 2) to establish baseline code quality telemetry.");
            } else if (d.criterionName == "Algorithm Efficiency") {
                recs.push_back("Run an algorithm benchmark in AlgoPro (Menu 3) to record time/space efficiency.");
            } else if (d.criterionName == "Technical Skills") {
                recs.push_back("Update technical skills and proficiency levels in User Management (Menu 1).");
            } else {
                recs.push_back("Complete assigned team tasks, reviews, or CodeVault commits (Menu 4/5) to verify " + d.criterionName + ".");
            }
            continue;
        }

        if (d.rawScore < 75.0) {
            if (d.criterionName == "Code Quality") {
                recs.push_back("Improve modularity, reduce nested branches/duplication, and document functions above 10% comments.");
            } else if (d.criterionName == "Algorithm Efficiency") {
                recs.push_back("Practice O(n log n) sorting (Merge/Quick Sort) and O(log n) Binary Search over quadratic loops.");
            } else if (d.criterionName == "Technical Skills") {
                recs.push_back("Expand core C++, DSA, and OOP skill proficiencies through verified project deliverables.");
            } else if (d.criterionName == "Contribution") {
                recs.push_back("Increase completion of medium/high-complexity team tasks and participate in peer reviews.");
            } else if (d.criterionName == "Consistency") {
                recs.push_back("Maintain steady incremental CodeVault commits and timely task completion across milestones.");
            }
        }
    }

    if (recs.empty()) {
        recs.push_back("Strong balanced engineering profile across all weighted assessment dimensions.");
    }
    return recs;
}

} // namespace devcollab::assessment
