#ifndef DEVCOLLAB_VERSION_MANAGER_HPP
#define DEVCOLLAB_VERSION_MANAGER_HPP

#include "codevault/StorageAnalyzer.hpp"
#include "codevault/Version.hpp"
#include "codevault/VersionComparator.hpp"

#include <string>
#include <vector>

namespace devcollab::codevault {

class VersionManager {
private:
    std::string baseDir_;
    std::string indexPath_;
    std::vector<Version> versions_;

    void loadIndex();
    void saveIndex() const;

public:
    explicit VersionManager(const std::string& baseDir = "data/codevault");

    Version createVersion(const std::string& repoName, const std::string& author,
                          const std::string& message, const std::string& content);

    std::string restoreVersion(const std::string& repoName, int versionNumber) const;
    ComparisonResult compareVersions(const std::string& repoName, int verA, int verB) const;

    std::vector<std::string> listRepositories() const;
    std::vector<Version> getHistory(const std::string& repoName) const;
    const std::vector<Version>& getAllVersions() const { return versions_; }

    StorageStats getRepositoryStorageStats(const std::string& repoName) const;
    StorageStats getGlobalStorageStats() const;
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_VERSION_MANAGER_HPP
