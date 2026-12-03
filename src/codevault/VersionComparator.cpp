#include "codevault/VersionComparator.hpp"
#include "codevault/DeltaCompressor.hpp"

#include <algorithm>
#include <iostream>

namespace devcollab::codevault {

ComparisonResult VersionComparator::compare(const std::string& textA, int verA,
                                            const std::string& textB, int verB) {
    DeltaPatch patch = DeltaCompressor::createPatch(textA, textB, verA, verB);
    auto oldLines = DeltaCompressor::splitExactLines(textA);

    ComparisonResult res;
    res.versionA = verA;
    res.versionB = verB;
    res.addedCount = 0;
    res.deletedCount = 0;
    res.unchangedCount = 0;
    res.modifiedApproxCount = 0;

    size_t idx = 0;
    int runDeleted = 0;
    int runAdded = 0;
    auto flushMod = [&]() {
        res.modifiedApproxCount += std::min(runDeleted, runAdded);
        runDeleted = 0;
        runAdded = 0;
    };

    for (const auto& op : patch.getOperations()) {
        if (op.type == PatchOpType::KEEP) {
            flushMod();
            for (size_t k = 0; k < op.count && idx < oldLines.size(); ++k) {
                res.diffLines.push_back({' ', oldLines[idx++]});
                ++res.unchangedCount;
            }
        } else if (op.type == PatchOpType::DELETE_LINES) {
            for (size_t k = 0; k < op.count && idx < oldLines.size(); ++k) {
                res.diffLines.push_back({'-', oldLines[idx++]});
                ++res.deletedCount;
                ++runDeleted;
            }
        } else {
            res.diffLines.push_back({'+', op.lineText});
            ++res.addedCount;
            ++runAdded;
        }
    }
    flushMod();
    return res;
}

void VersionComparator::printComparison(const ComparisonResult& res) {
    std::cout << "\n  [Version Diff: v" << res.versionA << " -> v" << res.versionB << "]\n"
              << "  Added: +" << res.addedCount
              << " | Deleted: -" << res.deletedCount
              << " | Modified (paired): ~" << res.modifiedApproxCount
              << " | Unchanged: " << res.unchangedCount << "\n"
              << "  ------------------------------------------------------------------------\n";
    int shown = 0;
    for (const auto& dl : res.diffLines) {
        if (dl.op != ' ' || shown < 40) {
            std::cout << "  " << dl.op << " " << dl.text << "\n";
            ++shown;
        }
    }
}

} // namespace devcollab::codevault
