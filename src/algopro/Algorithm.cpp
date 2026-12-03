#include "algopro/Algorithm.hpp"
#include "utils/AppException.hpp"

namespace devcollab::algopro {

Algorithm::Algorithm(AlgorithmType type, const std::string& name, AlgorithmCategory cat,
                     const std::string& bestTime, const std::string& avgTime,
                     const std::string& worstTime, const std::string& spaceComp,
                     const std::string& desc)
    : type_(type), name_(name), category_(cat), bestTime_(bestTime),
      averageTime_(avgTime), worstTime_(worstTime),
      spaceComplexity_(spaceComp), description_(desc) {}

std::string Algorithm::getCategoryName() const {
    switch (category_) {
        case AlgorithmCategory::SEARCHING: return "Searching";
        case AlgorithmCategory::SORTING:   return "Sorting";
        case AlgorithmCategory::GRAPH:     return "Graph Traversal";
    }
    return "Other";
}

std::vector<Algorithm> Algorithm::getCatalog() {
    return {
        {AlgorithmType::LINEAR_SEARCH, "Linear Search", AlgorithmCategory::SEARCHING,
         "O(1)", "O(n)", "O(n)", "O(1)", "Sequential scan checking elements one by one."},
        {AlgorithmType::BINARY_SEARCH, "Binary Search", AlgorithmCategory::SEARCHING,
         "O(1)", "O(log n)", "O(log n)", "O(1)", "Divide-and-conquer interval halving on sorted arrays."},
        {AlgorithmType::BUBBLE_SORT, "Bubble Sort", AlgorithmCategory::SORTING,
         "O(n)", "O(n^2)", "O(n^2)", "O(1)", "Adjacent swap passes with early-exit flag."},
        {AlgorithmType::SELECTION_SORT, "Selection Sort", AlgorithmCategory::SORTING,
         "O(n^2)", "O(n^2)", "O(n^2)", "O(1)", "Minimum-element selection across unsorted suffix."},
        {AlgorithmType::INSERTION_SORT, "Insertion Sort", AlgorithmCategory::SORTING,
         "O(n)", "O(n^2)", "O(n^2)", "O(1)", "Incremental element insertion into sorted prefix."},
        {AlgorithmType::MERGE_SORT, "Merge Sort", AlgorithmCategory::SORTING,
         "O(n log n)", "O(n log n)", "O(n log n)", "O(n)", "Stable divide-and-conquer recursive merge sorting."},
        {AlgorithmType::QUICK_SORT, "Quick Sort", AlgorithmCategory::SORTING,
         "O(n log n)", "O(n log n)", "O(n^2)", "O(log n)", "In-place partition sorting using median/middle pivot."},
        {AlgorithmType::BFS, "Breadth-First Search (BFS)", AlgorithmCategory::GRAPH,
         "O(V + E)", "O(V + E)", "O(V + E)", "O(V)", "Queue-driven level-order shortest-hop graph traversal."},
        {AlgorithmType::DFS, "Depth-First Search (DFS)", AlgorithmCategory::GRAPH,
         "O(V + E)", "O(V + E)", "O(V + E)", "O(V)", "Iterative stack-based deep graph exploration."}
    };
}

Algorithm Algorithm::fromType(AlgorithmType type) {
    for (const auto& alg : getCatalog()) {
        if (alg.getType() == type) return alg;
    }
    throw utils::ValidationException("Unsupported algorithm selection.");
}

AlgorithmType Algorithm::parseType(int choiceIndex) {
    auto cat = getCatalog();
    if (choiceIndex < 1 || choiceIndex > static_cast<int>(cat.size())) {
        throw utils::ValidationException("Algorithm choice must be between 1 and " + std::to_string(cat.size()));
    }
    return cat[static_cast<size_t>(choiceIndex - 1)].getType();
}

} // namespace devcollab::algopro
