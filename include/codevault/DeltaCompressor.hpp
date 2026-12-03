#ifndef DEVCOLLAB_DELTA_COMPRESSOR_HPP
#define DEVCOLLAB_DELTA_COMPRESSOR_HPP

#include "codevault/DeltaPatch.hpp"

#include <string>
#include <vector>

namespace devcollab::codevault {

/**
 * @brief Line-based Longest Common Subsequence (LCS) diff and exact patch reconstruction engine.
 * Compacts consecutive KEEP and DELETE operations and enforces SHA-256 checksum integrity.
 */
class DeltaCompressor {
public:
    static std::vector<std::string> splitExactLines(const std::string& content);
    static std::string joinExactLines(const std::vector<std::string>& lines);

    static DeltaPatch createPatch(const std::string& oldContent,
                                  const std::string& newContent,
                                  int fromVersion,
                                  int toVersion);

    static std::string applyPatch(const std::string& oldContent, const DeltaPatch& patch);

    static std::string reconstructFromChain(const std::string& baselineContent,
                                            const std::vector<DeltaPatch>& orderedPatches);
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_DELTA_COMPRESSOR_HPP
