#include "codevault/DeltaCompressor.hpp"
#include "authentication/PasswordHasher.hpp"
#include "utils/AppException.hpp"

#include <algorithm>
#include <vector>

namespace devcollab::codevault {

std::vector<std::string> DeltaCompressor::splitExactLines(const std::string& content) {
    std::vector<std::string> lines;
    if (content.empty()) return lines;

    size_t start = 0;
    while (true) {
        size_t nl = content.find('\n', start);
        if (nl == std::string::npos) {
            lines.push_back(content.substr(start));
            break;
        }
        lines.push_back(content.substr(start, nl - start));
        start = nl + 1;
        if (start == content.size()) {
            lines.push_back("");
            break;
        }
    }
    return lines;
}

std::string DeltaCompressor::joinExactLines(const std::vector<std::string>& lines) {
    if (lines.empty()) return "";
    std::string out;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) out += '\n';
        out += lines[i];
    }
    return out;
}

DeltaPatch DeltaCompressor::createPatch(const std::string& oldContent,
                                        const std::string& newContent,
                                        int fromVersion,
                                        int toVersion) {
    std::string srcHash = authentication::PasswordHasher::sha256(oldContent);
    std::string tgtHash = authentication::PasswordHasher::sha256(newContent);

    auto a = splitExactLines(oldContent);
    auto b = splitExactLines(newContent);
    size_t n = a.size();
    size_t m = b.size();

    // Trim matching prefix & suffix first for speed and minimal DP memory on large files
    size_t prefix = 0;
    while (prefix < n && prefix < m && a[prefix] == b[prefix]) {
        ++prefix;
    }
    size_t suffix = 0;
    while (suffix + prefix < n && suffix + prefix < m &&
           a[n - 1 - suffix] == b[m - 1 - suffix]) {
        ++suffix;
    }

    std::vector<PatchOp> rawOps;
    if (prefix > 0) {
        rawOps.push_back({PatchOpType::KEEP, prefix, ""});
    }

    size_t midN = n - prefix - suffix;
    size_t midM = m - prefix - suffix;

    if (midN > 0 || midM > 0) {
        if (midN == 0) {
            for (size_t j = 0; j < midM; ++j) {
                rawOps.push_back({PatchOpType::ADD_LINE, 1, b[prefix + j]});
            }
        } else if (midM == 0) {
            rawOps.push_back({PatchOpType::DELETE_LINES, midN, ""});
        } else {
            // Standard bottom-up LCS DP on middle slice
            std::vector<std::vector<int>> dp(midN + 1, std::vector<int>(midM + 1, 0));
            for (size_t i = midN; i > 0; --i) {
                for (size_t j = midM; j > 0; --j) {
                    if (a[prefix + i - 1] == b[prefix + j - 1]) {
                        dp[i - 1][j - 1] = 1 + dp[i][j];
                    } else {
                        dp[i - 1][j - 1] = std::max(dp[i][j - 1], dp[i - 1][j]);
                    }
                }
            }

            size_t i = 0, j = 0;
            while (i < midN || j < midM) {
                if (i < midN && j < midM && a[prefix + i] == b[prefix + j]) {
                    rawOps.push_back({PatchOpType::KEEP, 1, ""});
                    ++i;
                    ++j;
                } else if (j < midM && (i == midN || dp[i][j + 1] >= dp[i + 1][j])) {
                    rawOps.push_back({PatchOpType::ADD_LINE, 1, b[prefix + j]});
                    ++j;
                } else {
                    rawOps.push_back({PatchOpType::DELETE_LINES, 1, ""});
                    ++i;
                }
            }
        }
    }

    if (suffix > 0) {
        rawOps.push_back({PatchOpType::KEEP, suffix, ""});
    }

    // Compact adjacent KEEP or DELETE_LINES operations
    std::vector<PatchOp> compacted;
    for (const auto& op : rawOps) {
        if (!compacted.empty() &&
            ((op.type == PatchOpType::KEEP && compacted.back().type == PatchOpType::KEEP) ||
             (op.type == PatchOpType::DELETE_LINES && compacted.back().type == PatchOpType::DELETE_LINES))) {
            compacted.back().count += op.count;
        } else {
            compacted.push_back(op);
        }
    }

    return DeltaPatch(fromVersion, toVersion, srcHash, tgtHash, newContent.size(), compacted);
}

std::string DeltaCompressor::applyPatch(const std::string& oldContent, const DeltaPatch& patch) {
    std::string actualSrcHash = authentication::PasswordHasher::sha256(oldContent);
    if (actualSrcHash != patch.getSourceHash()) {
        throw utils::CorruptedPatchException("Source checksum mismatch before applying patch v" +
                                             std::to_string(patch.getFromVersion()) + " -> v" +
                                             std::to_string(patch.getToVersion()) + ".");
    }

    auto baseLines = splitExactLines(oldContent);
    std::vector<std::string> rebuilt;
    size_t idx = 0;

    for (const auto& op : patch.getOperations()) {
        if (op.type == PatchOpType::KEEP) {
            if (idx + op.count > baseLines.size()) {
                throw utils::CorruptedPatchException("Patch KEEP range exceeds base line count.");
            }
            for (size_t k = 0; k < op.count; ++k) {
                rebuilt.push_back(baseLines[idx++]);
            }
        } else if (op.type == PatchOpType::DELETE_LINES) {
            if (idx + op.count > baseLines.size()) {
                throw utils::CorruptedPatchException("Patch DELETE range exceeds base line count.");
            }
            idx += op.count;
        } else {
            rebuilt.push_back(op.lineText);
        }
    }

    if (idx != baseLines.size()) {
        throw utils::CorruptedPatchException("Patch did not consume all lines of base file.");
    }

    std::string reconstructed = joinExactLines(rebuilt);
    std::string rebuiltHash = authentication::PasswordHasher::sha256(reconstructed);
    if (rebuiltHash != patch.getTargetHash()) {
        throw utils::CorruptedPatchException("Target SHA-256 verification failed after reconstruction!");
    }

    return reconstructed;
}

std::string DeltaCompressor::reconstructFromChain(const std::string& baselineContent,
                                                  const std::vector<DeltaPatch>& orderedPatches) {
    std::string current = baselineContent;
    for (const auto& patch : orderedPatches) {
        current = applyPatch(current, patch);
    }
    return current;
}

} // namespace devcollab::codevault
