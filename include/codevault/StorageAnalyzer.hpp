#ifndef DEVCOLLAB_STORAGE_ANALYZER_HPP
#define DEVCOLLAB_STORAGE_ANALYZER_HPP

#include "codevault/Version.hpp"

#include <cstddef>
#include <vector>

namespace devcollab::codevault {

struct StorageStats {
    size_t totalVersions = 0;
    size_t baselineCount = 0;
    size_t deltaCount = 0;
    size_t fullVersionBytes = 0;
    size_t actualStoredBytes = 0;
    size_t bytesSaved = 0;
    double compressionRatioPct = 0.0; // Percentage reduction vs full snapshot storage
};

class StorageAnalyzer {
public:
    static StorageStats analyze(const std::vector<Version>& versions);
};

} // namespace devcollab::codevault

#endif // DEVCOLLAB_STORAGE_ANALYZER_HPP
