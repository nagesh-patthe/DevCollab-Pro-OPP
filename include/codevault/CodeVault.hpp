#ifndef DEVCOLLAB_CODEVAULT_HPP
#define DEVCOLLAB_CODEVAULT_HPP

#include "codevault/VersionManager.hpp"

#include <iostream>
#include <string>

namespace devcollab::codevault {

/**
 * @brief High-level CodeVault facade unifying version control, Green IT delta storage,
 * version restoration, and comparison.
 */
class CodeVault {
private:
    VersionManager manager_;

public:
    explicit CodeVault(const std::string& baseDir = "data/codevault");

    Version commitVersion(const std::string& repoName, const std::string& author,
                          const std::string& message, const std::string& content);
    Version commitFile(const std::string& repoName, const std::string& author,
                       const std::string& message, const std::string& filePath);

    std::string restore(const std::string& repoName, int versionNumber) const;
    ComparisonResult diff(const std::string& repoName, int verA, int verB) const;

    const VersionManager& getManager() const { return manager_; }
    StorageStats getStorageStats(const std::string& repoName = "") const;
    void printStorageReport(const std::string& repoName = "", std::ostream& os = std::cout) const;
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_CODEVAULT_HPP
