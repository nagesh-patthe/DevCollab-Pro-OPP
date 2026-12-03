#ifndef DEVCOLLAB_CODE_METRICS_HPP
#define DEVCOLLAB_CODE_METRICS_HPP

#include <string>

namespace devcollab::codesentry {

struct CodeMetrics {
    int totalLines = 0;
    int codeLines = 0;
    int commentLines = 0;
    int blankLines = 0;
    int functionCount = 0;
    int classCount = 0;
    int cyclomaticComplexity = 1;
    int maxNestingDepth = 0;
    int duplicatedBlocks = 0;
    int longLinesCount = 0;
    int longFunctionsCount = 0;
    double commentRatioPct = 0.0;
    double maintainabilityIndex = 100.0;
};

} // namespace devcollab::codesentry

#endif // DEVCOLLAB_CODE_METRICS_HPP
