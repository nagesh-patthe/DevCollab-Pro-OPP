#include "algopro/AlgorithmScorer.hpp"
#include "utils/ConsoleUI.hpp"

namespace devcollab::algopro {

void AlgorithmScorer::scoreReport(const Algorithm& alg, ComplexityReport& report) {
    const auto& pts = report.getPoints();
    double growthRatio = 1.0;
    if (pts.size() >= 2 && pts.front().operationCount > 0) {
        growthRatio = static_cast<double>(pts.back().operationCount) /
                      static_cast<double>(pts.front().operationCount);
    }

    double baseScore = 70.0;
    std::string rec;
    switch (alg.getType()) {
        case AlgorithmType::BINARY_SEARCH:
            baseScore = 96.0;
            rec = "Optimal O(log n) search strategy for sorted datasets.";
            break;
        case AlgorithmType::LINEAR_SEARCH:
            baseScore = 74.0;
            rec = "Prefer Binary Search O(log n) if the collection can be maintained in sorted order.";
            break;
        case AlgorithmType::MERGE_SORT:
            baseScore = 94.0;
            rec = "Strong guaranteed O(n log n) worst-case sorting; consider Quick Sort if O(n) extra space is tight.";
            break;
        case AlgorithmType::QUICK_SORT:
            baseScore = 88.0;
            rec = "Fast average O(n log n); use randomized or median-of-three pivot to avoid O(n^2) worst case on sorted input.";
            break;
        case AlgorithmType::INSERTION_SORT:
            baseScore = 72.0;
            rec = "Great for nearly-sorted or small inputs; migrate to Merge Sort/Quick Sort for large n.";
            break;
        case AlgorithmType::BUBBLE_SORT:
        case AlgorithmType::SELECTION_SORT:
            baseScore = 64.0;
            rec = "Quadratic O(n^2) scaling observed; refactor to O(n log n) Merge Sort or std::sort.";
            break;
        case AlgorithmType::BFS:
        case AlgorithmType::DFS:
            baseScore = 92.0;
            rec = "Linear O(V + E) graph traversal; ensure adjacency-list storage to keep space optimal.";
            break;
    }

    std::string summary = "Worst-case op count grew " +
                          utils::ConsoleUI::formatDouble(growthRatio, 1) + "x from N=" +
                          std::to_string(pts.empty() ? 0 : pts.front().inputSize) + " to N=" +
                          std::to_string(pts.empty() ? 0 : pts.back().inputSize) + ".";
    report.setScoring(baseScore, summary, rec);
}

} // namespace devcollab::algopro
