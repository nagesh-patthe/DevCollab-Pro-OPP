#include "codevault/VersionManager.hpp"
#include "authentication/PasswordHasher.hpp"
#include "codevault/DeltaCompressor.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"

#include <algorithm>
#include <set>
#include <sstream>

namespace devcollab::codevault {

VersionManager::VersionManager(const std::string& baseDir)
    : baseDir_(baseDir), indexPath_(baseDir + "/versions_index.dat") {
    utils::FileSystemHelper::ensureDirectory(baseDir_);
    loadIndex();
}

void VersionManager::loadIndex() {
    versions_.clear();
    if (!utils::FileSystemHelper::fileExists(indexPath_)) return;

    std::string raw = utils::FileSystemHelper::readFile(indexPath_);
    std::istringstream in(raw);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        versions_.push_back(Version::deserialize(line));
    }
}

void VersionManager::saveIndex() const {
    std::ostringstream out;
    for (const auto& v : versions_) {
        out << v.serialize() << "\n";
    }
    utils::FileSystemHelper::writeFile(indexPath_, out.str(), true);
}

std::vector<Version> VersionManager::getHistory(const std::string& repoName) const {
    std::vector<Version> hist;
    for (const auto& v : versions_) {
        if (v.getRepoName() == repoName) {
            hist.push_back(v);
        }
    }
    std::sort(hist.begin(), hist.end(), [](const Version& a, const Version& b) {
        return a.getVersionNumber() < b.getVersionNumber();
    });
    return hist;
}

std::vector<std::string> VersionManager::listRepositories() const {
    std::set<std::string> names;
    for (const auto& v : versions_) names.insert(v.getRepoName());
    return std::vector<std::string>(names.begin(), names.end());
}

Version VersionManager::createVersion(const std::string& repoName, const std::string& author,
                                      const std::string& message, const std::string& content) {
    if (repoName.empty()) {
        throw utils::ValidationException("Repository name cannot be empty.");
    }
    auto hist = getHistory(repoName);
    int nextVer = hist.empty() ? 1 : (hist.back().getVersionNumber() + 1);

    std::string safeRepo = utils::FileSystemHelper::sanitizeFilename(repoName);
    std::string repoDir = baseDir_ + "/" + safeRepo;
    utils::FileSystemHelper::ensureDirectory(repoDir);

    std::string hash = authentication::PasswordHasher::sha256(content);
    std::string ts = utils::FileSystemHelper::getCurrentTimestamp();

    if (hist.empty()) {
        // Version 1 stored as full baseline
        std::string baselineFile = repoDir + "/v1.base";
        utils::FileSystemHelper::writeFile(baselineFile, content, false);
        Version v(1, repoName, author, message, ts, true,
                  content.size(), content.size(), hash, baselineFile);
        versions_.push_back(v);
        saveIndex();
        return v;
    }

    int prevVer = hist.back().getVersionNumber();
    std::string prevContent = restoreVersion(repoName, prevVer);
    DeltaPatch patch = DeltaCompressor::createPatch(prevContent, content, prevVer, nextVer);
    std::string patchPayload = patch.serialize();

    // Immediately verify round-trip reconstruction before committing version
    std::string verifyContent = DeltaCompressor::applyPatch(prevContent, patch);
    if (verifyContent != content) {
        throw utils::CorruptedPatchException("Delta self-check failed during commit.");
    }

    std::string patchFile = repoDir + "/v" + std::to_string(nextVer) + ".delta";
    utils::FileSystemHelper::writeFile(patchFile, patchPayload, false);

    Version v(nextVer, repoName, author, message, ts, false,
              content.size(), patchPayload.size(), hash, patchFile);
    versions_.push_back(v);
    saveIndex();
    return v;
}

std::string VersionManager::restoreVersion(const std::string& repoName, int versionNumber) const {
    auto hist = getHistory(repoName);
    if (hist.empty()) {
        throw utils::StorageException("Repository not found: " + repoName);
    }

    bool targetExists = false;
    for (const auto& v : hist) {
        if (v.getVersionNumber() == versionNumber) targetExists = true;
    }
    if (!targetExists) {
        throw utils::ValidationException("Version v" + std::to_string(versionNumber) +
                                         " does not exist in '" + repoName + "'.");
    }

    const Version& v1 = hist.front();
    if (!v1.isBaseline() || !utils::FileSystemHelper::fileExists(v1.getStorageFile())) {
        throw utils::StorageException("Baseline version missing for repository: " + repoName);
    }
    std::string baseline = utils::FileSystemHelper::readFile(v1.getStorageFile());
    if (authentication::PasswordHasher::sha256(baseline) != v1.getContentHash()) {
        throw utils::CorruptedPatchException("Baseline integrity checksum mismatch in '" + repoName + "'.");
    }

    if (versionNumber == v1.getVersionNumber()) {
        return baseline;
    }

    std::vector<DeltaPatch> chain;
    for (size_t i = 1; i < hist.size(); ++i) {
        const Version& vi = hist[i];
        if (!utils::FileSystemHelper::fileExists(vi.getStorageFile())) {
            throw utils::CorruptedPatchException("Missing delta patch file: " + vi.getStorageFile());
        }
        std::string payload = utils::FileSystemHelper::readFile(vi.getStorageFile());
        chain.push_back(DeltaPatch::deserialize(payload));
        if (vi.getVersionNumber() == versionNumber) break;
    }

    return DeltaCompressor::reconstructFromChain(baseline, chain);
}

ComparisonResult VersionManager::compareVersions(const std::string& repoName, int verA, int verB) const {
    std::string textA = restoreVersion(repoName, verA);
    std::string textB = restoreVersion(repoName, verB);
    return VersionComparator::compare(textA, verA, textB, verB);
}

StorageStats VersionManager::getRepositoryStorageStats(const std::string& repoName) const {
    return StorageAnalyzer::analyze(getHistory(repoName));
}

StorageStats VersionManager::getGlobalStorageStats() const {
    return StorageAnalyzer::analyze(versions_);
}

} // namespace devcollab::codevault
