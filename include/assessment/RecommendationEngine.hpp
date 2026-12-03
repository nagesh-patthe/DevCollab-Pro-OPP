#ifndef DEVCOLLAB_RECOMMENDATION_ENGINE_HPP
#define DEVCOLLAB_RECOMMENDATION_ENGINE_HPP

#include "assessment/DeveloperScore.hpp"

#include <string>
#include <vector>

namespace devcollab::assessment {

class RecommendationEngine {
public:
    static std::vector<std::string> generateRecommendations(const DeveloperScore& score);
};

} // namespace devcollab::assessment

#endif // DEVCOLLAB_RECOMMENDATION_ENGINE_HPP
