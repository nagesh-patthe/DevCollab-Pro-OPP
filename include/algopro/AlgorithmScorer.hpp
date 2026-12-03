#ifndef DEVCOLLAB_ALGORITHM_SCORER_HPP
#define DEVCOLLAB_ALGORITHM_SCORER_HPP

#include "algopro/Algorithm.hpp"
#include "algopro/ComplexityReport.hpp"

namespace devcollab::algopro {

class AlgorithmScorer {
public:
    static void scoreReport(const Algorithm& alg, ComplexityReport& report);
};

} // namespace devcollab::algopro

#endif // DEVCOLLAB_ALGORITHM_SCORER_HPP
