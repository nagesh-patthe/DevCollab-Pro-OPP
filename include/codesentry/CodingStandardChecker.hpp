#ifndef DEVCOLLAB_CODING_STANDARD_CHECKER_HPP
#define DEVCOLLAB_CODING_STANDARD_CHECKER_HPP

#include "codesentry/CodeMetrics.hpp"
#include "codesentry/CodeQualityReport.hpp"

#include <string>
#include <vector>

namespace devcollab::codesentry {

class CodingStandardChecker {
public:
    static std::vector<QualityFinding> inspectLines(const std::vector<std::string>& lines,
                                                    CodeMetrics& metrics);
};

} // namespace devcollab::codesentry

#endif // DEVCOLLAB_CODING_STANDARD_CHECKER_HPP
