#ifndef DEVCOLLAB_FILESYSTEM_HELPER_HPP
#define DEVCOLLAB_FILESYSTEM_HELPER_HPP

#include <string>
#include <vector>

namespace devcollab::utils {

/**
 * @brief Cross-platform file I/O and serialization utilities.
 * Uses POSIX/Win32 stat/mkdir and dirent so it builds cleanly on MinGW GCC 6.3+ and modern toolchains.
 */
class FileSystemHelper {
public:
    static bool directoryExists(const std::string& path);
    static bool fileExists(const std::string& path);
    static bool ensureDirectory(const std::string& path);

    static std::string readFile(const std::string& path);
    static void writeFile(const std::string& path, const std::string& content, bool createBackup = true);
    static bool copyFile(const std::string& srcPath, const std::string& dstPath);
    static std::vector<std::string> listFiles(const std::string& dirPath, const std::string& extension = "");

    static std::string getCurrentTimestamp();
    static std::string sanitizeFilename(const std::string& name);

    // Lossless field encoding for pipe-delimited record persistence
    static std::string encodeField(const std::string& raw);
    static std::string decodeField(const std::string& encoded);
    static std::vector<std::string> splitEscapedLine(const std::string& line, char delimiter = '|');
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_FILESYSTEM_HELPER_HPP
