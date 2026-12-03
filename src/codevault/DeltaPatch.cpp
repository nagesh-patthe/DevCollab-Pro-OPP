#include "codevault/DeltaPatch.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"

#include <sstream>

namespace devcollab::codevault {

DeltaPatch::DeltaPatch(int fromVer, int toVer, const std::string& srcHash,
                       const std::string& tgtHash, size_t rawBytes,
                       const std::vector<PatchOp>& ops)
    : fromVersion_(fromVer), toVersion_(toVer), sourceHash_(srcHash),
      targetHash_(tgtHash), rawTargetBytes_(rawBytes), operations_(ops) {}

size_t DeltaPatch::getAddedLineCount() const {
    size_t c = 0;
    for (const auto& op : operations_) {
        if (op.type == PatchOpType::ADD_LINE) ++c;
    }
    return c;
}

size_t DeltaPatch::getDeletedLineCount() const {
    size_t c = 0;
    for (const auto& op : operations_) {
        if (op.type == PatchOpType::DELETE_LINES) c += op.count;
    }
    return c;
}

size_t DeltaPatch::getKeptLineCount() const {
    size_t c = 0;
    for (const auto& op : operations_) {
        if (op.type == PatchOpType::KEEP) c += op.count;
    }
    return c;
}

std::string DeltaPatch::serialize() const {
    std::ostringstream ss;
    ss << "DP1|" << fromVersion_ << "|" << toVersion_ << "|"
       << sourceHash_ << "|" << targetHash_ << "|"
       << rawTargetBytes_ << "|" << operations_.size() << "\n";

    for (const auto& op : operations_) {
        if (op.type == PatchOpType::KEEP) {
            ss << "K " << op.count << "\n";
        } else if (op.type == PatchOpType::DELETE_LINES) {
            ss << "D " << op.count << "\n";
        } else {
            ss << "A " << utils::FileSystemHelper::encodeField(op.lineText) << "\n";
        }
    }
    return ss.str();
}

DeltaPatch DeltaPatch::deserialize(const std::string& payload) {
    if (payload.empty()) {
        throw utils::CorruptedPatchException("Empty delta patch payload.");
    }
    std::istringstream in(payload);
    std::string headerLine;
    if (!std::getline(in, headerLine)) {
        throw utils::CorruptedPatchException("Missing delta patch header.");
    }
    if (!headerLine.empty() && headerLine.back() == '\r') headerLine.pop_back();

    auto hdr = utils::FileSystemHelper::splitEscapedLine(headerLine, '|');
    if (hdr.size() != 7 || hdr[0] != "DP1") {
        throw utils::CorruptedPatchException("Malformed or unsupported delta patch header.");
    }

    int fromV = 0, toV = 0;
    size_t rawBytes = 0, expectedOps = 0;
    try {
        fromV = std::stoi(hdr[1]);
        toV = std::stoi(hdr[2]);
        rawBytes = static_cast<size_t>(std::stoull(hdr[5]));
        expectedOps = static_cast<size_t>(std::stoull(hdr[6]));
    } catch (...) {
        throw utils::CorruptedPatchException("Invalid numeric fields in delta patch header.");
    }

    std::vector<PatchOp> ops;
    ops.reserve(expectedOps);
    std::string opLine;
    while (std::getline(in, opLine)) {
        if (!opLine.empty() && opLine.back() == '\r') opLine.pop_back();
        if (opLine.empty()) continue;
        if (opLine.size() < 2 || opLine[1] != ' ') {
            throw utils::CorruptedPatchException("Malformed patch opcode line: " + opLine);
        }
        char code = opLine[0];
        std::string arg = opLine.substr(2);
        if (code == 'K') {
            try {
                ops.push_back({PatchOpType::KEEP, static_cast<size_t>(std::stoull(arg)), ""});
            } catch (...) {
                throw utils::CorruptedPatchException("Invalid KEEP count in delta patch.");
            }
        } else if (code == 'D') {
            try {
                ops.push_back({PatchOpType::DELETE_LINES, static_cast<size_t>(std::stoull(arg)), ""});
            } catch (...) {
                throw utils::CorruptedPatchException("Invalid DELETE count in delta patch.");
            }
        } else if (code == 'A') {
            ops.push_back({PatchOpType::ADD_LINE, 1, utils::FileSystemHelper::decodeField(arg)});
        } else {
            throw utils::CorruptedPatchException("Unknown opcode in delta patch.");
        }
    }

    if (ops.size() != expectedOps) {
        throw utils::CorruptedPatchException("Patch truncated: expected " + std::to_string(expectedOps) +
                                             " opcodes, got " + std::to_string(ops.size()) + ".");
    }

    return DeltaPatch(fromV, toV, hdr[3], hdr[4], rawBytes, ops);
}

} // namespace devcollab::codevault
