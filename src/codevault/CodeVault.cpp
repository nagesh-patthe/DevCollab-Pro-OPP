#include "codevault/CodeVault.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/FileSystemHelper.hpp"

#include <iomanip>

namespace devcollab::codevault {

CodeVault::CodeVault(const std::string& baseDir) : manager_(baseDir) {}

Version CodeVault::commitVersion(const std::string& repoName, const std::string& author,
                               const std::string& message, const std::string& content) {
    return manager_.createVersion(repoName, author, message, content);
}

Version CodeVault::commitFile(const std::string& repoName, const std::string& author,
                            const std::string& message, const std::string& filePath) {
    std::string content = utils::FileSystemHelper::readFile(filePath);
    return manager_.createVersion(repoName, author, message, content);
}

std::string CodeVault::restore(const std::string& repoName, int versionNumber) const {
    return manager_.restoreVersion(repoName, versionNumber);
}

ComparisonResult CodeVault::diff(const std::string& repoName, int verA, int verB) const {
    return manager_.compareVersions(repoName, verA, verB);
}

StorageStats CodeVault::getStorageStats(const std::string& repoName) const {
    if (repoName.empty()) {
        return manager_.getGlobalStorageStats();
    }
    return manager_.getRepositoryStorageStats(repoName);
}

void CodeVault::printStorageReport(const std::string& repoName, std::ostream& os) const {
    StorageStats st = getStorageStats(repoName);
    std::string scope = repoName.empty() ? "All CodeVault Repositories" : ("Repository: " + repoName);
    os << "\n  [Green IT Storage Report - " << scope << "]\n"
       << "  Total Versions      : " << st.totalVersions
       << " (Baselines: " << st.baselineCount << ", Delta Patches: " << st.deltaCount << ")\n"
       << "  Full Snapshot Size  : " << st.fullVersionBytes << " bytes\n"
       << "  Delta Stored Size   : " << st.actualStoredBytes << " bytes\n"
       << "  Storage Saved       : " << st.bytesSaved << " bytes\n"
       << std::fixed << std::setprecision(2)
       << "  Compression Ratio   : " << st.compressionRatioPct << "% reduction  "
       << utils::ConsoleUI::makeProgressBar(st.compressionRatioPct, 20) << "\n";
}

} // namespace devcollab::codevault
