#include "codevault/Version.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"

#include <sstream>

namespace devcollab::codevault {

Version::Version(int versionNum, const std::string& repoName, const std::string& author,
                 const std::string& message, const std::string& timestamp, bool isBaseline,
                 size_t rawBytes, size_t storedBytes, const std::string& hash,
                 const std::string& storageFile)
    : versionNumber_(versionNum), repoName_(repoName), author_(author),
      commitMessage_(message), timestamp_(timestamp), isBaseline_(isBaseline),
      rawBytes_(rawBytes), storedBytes_(storedBytes), contentHash_(hash),
      storageFile_(storageFile) {}

double Version::getVersionSavingsPct() const {
    if (rawBytes_ == 0 || storedBytes_ >= rawBytes_) return 0.0;
    return (static_cast<double>(rawBytes_ - storedBytes_) / static_cast<double>(rawBytes_)) * 100.0;
}

std::string Version::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream ss;
    ss << versionNumber_ << "|"
       << FileSystemHelper::encodeField(repoName_) << "|"
       << FileSystemHelper::encodeField(author_) << "|"
       << FileSystemHelper::encodeField(commitMessage_) << "|"
       << FileSystemHelper::encodeField(timestamp_) << "|"
       << (isBaseline_ ? "1" : "0") << "|"
       << rawBytes_ << "|"
       << storedBytes_ << "|"
       << FileSystemHelper::encodeField(contentHash_) << "|"
       << FileSystemHelper::encodeField(storageFile_);
    return ss.str();
}

Version Version::deserialize(const std::string& line) {
    auto p = utils::FileSystemHelper::splitEscapedLine(line, '|');
    if (p.size() < 10) {
        throw utils::StorageException("Corrupted Version metadata record.");
    }
    return Version(
        std::stoi(p[0]),
        p[1],
        p[2],
        p[3],
        p[4],
        p[5] == "1",
        static_cast<size_t>(std::stoull(p[6])),
        static_cast<size_t>(std::stoull(p[7])),
        p[8],
        p[9]
    );
}

} // namespace devcollab::codevault
