#ifndef DEVCOLLAB_VERSION_HPP
#define DEVCOLLAB_VERSION_HPP

#include <cstddef>
#include <string>

namespace devcollab::codevault {

class Version {
private:
    int versionNumber_;
    std::string repoName_;
    std::string author_;
    std::string commitMessage_;
    std::string timestamp_;
    bool isBaseline_;
    size_t rawBytes_;
    size_t storedBytes_;
    std::string contentHash_;
    std::string storageFile_; // path to baseline file or delta patch file

public:
    Version() = default;
    Version(int versionNum, const std::string& repoName, const std::string& author,
            const std::string& message, const std::string& timestamp, bool isBaseline,
            size_t rawBytes, size_t storedBytes, const std::string& hash,
            const std::string& storageFile);

    int getVersionNumber() const { return versionNumber_; }
    const std::string& getRepoName() const { return repoName_; }
    const std::string& getAuthor() const { return author_; }
    const std::string& getCommitMessage() const { return commitMessage_; }
    const std::string& getTimestamp() const { return timestamp_; }
    bool isBaseline() const { return isBaseline_; }
    size_t getRawBytes() const { return rawBytes_; }
    size_t getStoredBytes() const { return storedBytes_; }
    const std::string& getContentHash() const { return contentHash_; }
    const std::string& getStorageFile() const { return storageFile_; }

    double getVersionSavingsPct() const;

    std::string serialize() const;
    static Version deserialize(const std::string& line);
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_VERSION_HPP
