#ifndef DEVCOLLAB_VERSION_COMPARATOR_HPP
#define DEVCOLLAB_VERSION_COMPARATOR_HPP

#include <string>
#include <vector>

namespace devcollab::codevault {

struct DiffLine {
    char op; // ' ', '+', '-'
    std::string text;
};

struct ComparisonResult {
    int versionA;
    int versionB;
    int addedCount;
    int deletedCount;
    int unchangedCount;
    int modifiedApproxCount;
    std::vector<DiffLine> diffLines;
};

class VersionComparator {
public:
    static ComparisonResult compare(const std::string& textA, int verA,
                                    const std::string& textB, int verB);
    static void printComparison(const ComparisonResult& res);
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_VERSION_COMPARATOR_HPP
