#ifndef DEVCOLLAB_ALGORITHM_HPP
#define DEVCOLLAB_ALGORITHM_HPP

#include <string>
#include <vector>

namespace devcollab::algopro {

enum class AlgorithmType {
    LINEAR_SEARCH,
    BINARY_SEARCH,
    BUBBLE_SORT,
    SELECTION_SORT,
    INSERTION_SORT,
    MERGE_SORT,
    QUICK_SORT,
    BFS,
    DFS
};

enum class AlgorithmCategory {
    SEARCHING,
    SORTING,
    GRAPH
};

class Algorithm {
private:
    AlgorithmType type_;
    std::string name_;
    AlgorithmCategory category_;
    std::string bestTime_;
    std::string averageTime_;
    std::string worstTime_;
    std::string spaceComplexity_;
    std::string description_;

public:
    Algorithm(AlgorithmType type, const std::string& name, AlgorithmCategory cat,
              const std::string& bestTime, const std::string& avgTime,
              const std::string& worstTime, const std::string& spaceComp,
              const std::string& desc);

    AlgorithmType getType() const { return type_; }
    const std::string& getName() const { return name_; }
    AlgorithmCategory getCategory() const { return category_; }
    std::string getCategoryName() const;
    const std::string& getBestTime() const { return bestTime_; }
    const std::string& getAverageTime() const { return averageTime_; }
    const std::string& getWorstTime() const { return worstTime_; }
    const std::string& getSpaceComplexity() const { return spaceComplexity_; }
    const std::string& getDescription() const { return description_; }

    static std::vector<Algorithm> getCatalog();
    static Algorithm fromType(AlgorithmType type);
    static AlgorithmType parseType(int choiceIndex);
};

} // namespace devcollab::algopro

#endif // DEVCOLLAB_ALGORITHM_HPP
