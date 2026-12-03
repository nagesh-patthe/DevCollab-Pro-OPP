#ifndef DEVCOLLAB_DELTA_PATCH_HPP
#define DEVCOLLAB_DELTA_PATCH_HPP

#include <cstddef>
#include <string>
#include <vector>

namespace devcollab::codevault {

enum class PatchOpType {
    KEEP,
    DELETE_LINES,
    ADD_LINE
};

struct PatchOp {
    PatchOpType type;
    size_t count = 1;       // Used by KEEP and DELETE_LINES
    std::string lineText;   // Used by ADD_LINE
};

class DeltaPatch {
private:
    int fromVersion_;
    int toVersion_;
    std::string sourceHash_;
    std::string targetHash_;
    size_t rawTargetBytes_;
    std::vector<PatchOp> operations_;

public:
    DeltaPatch() = default;
    DeltaPatch(int fromVer, int toVer, const std::string& srcHash,
               const std::string& tgtHash, size_t rawBytes,
               const std::vector<PatchOp>& ops);

    int getFromVersion() const { return fromVersion_; }
    int getToVersion() const { return toVersion_; }
    const std::string& getSourceHash() const { return sourceHash_; }
    const std::string& getTargetHash() const { return targetHash_; }
    size_t getRawTargetBytes() const { return rawTargetBytes_; }
    const std::vector<PatchOp>& getOperations() const { return operations_; }

    size_t getAddedLineCount() const;
    size_t getDeletedLineCount() const;
    size_t getKeptLineCount() const;

    std::string serialize() const;
    static DeltaPatch deserialize(const std::string& payload);
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_DELTA_PATCH_HPP
