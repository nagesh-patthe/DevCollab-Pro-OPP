#ifndef DEVCOLLAB_CODE_QUALITY_SCORER_HPP
#define DEVCOLLAB_CODE_QUALITY_SCORER_HPP

#include "codesentry/CodeQualityReport.hpp"

namespace devcollab::codesentry {

class CodeQualityScorer {
public:
    static void scoreAndRecommend(CodeQualityReport& report);
};

} // namespace devcollab::codesentry

#endif // DEVCOLLAB_CODE_QUALITY_SCORER_HPP
