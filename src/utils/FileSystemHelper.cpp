#include "utils/FileSystemHelper.hpp"
#include "utils/AppException.hpp"

#include <chrono>
#include <ctime>
#include <dirent.h>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <unistd.h>
#define MKDIR(p) mkdir(p, 0755)
#endif

namespace devcollab::utils {

bool FileSystemHelper::directoryExists(const std::string& path) {
    if (path.empty()) return false;
    std::string p = path;
    while (p.size() > 1 && (p.back() == '/' || p.back() == '\\')) {
        if (p.size() == 3 && p[1] == ':') break;
        p.pop_back();
    }
    struct stat info;
    if (stat(p.c_str(), &info) != 0) {
        return false;
    }
    return (info.st_mode & S_IFDIR) != 0;
}

bool FileSystemHelper::fileExists(const std::string& path) {
    struct stat info;
    if (stat(path.c_str(), &info) != 0) {
        return false;
    }
    return (info.st_mode & S_IFREG) != 0;
}

bool FileSystemHelper::ensureDirectory(const std::string& path) {
    if (path.empty()) return false;
    if (directoryExists(path)) return true;

    std::string normalized = path;
    for (char& ch : normalized) {
        if (ch == '\\') ch = '/';
    }
    while (normalized.size() > 1 && normalized.back() == '/') {
        if (normalized.size() == 3 && normalized[1] == ':') break;
        normalized.pop_back();
    }

    std::string current;
    for (size_t i = 0; i < normalized.size(); ++i) {
        current += normalized[i];
        if (normalized[i] == '/' || i + 1 == normalized.size()) {
            std::string step = current;
            if (step.size() > 1 && step.back() == '/') {
                if (step.size() == 3 && step[1] == ':') continue;
                step.pop_back();
            }
            if (step.empty() || step == "/") continue;
            if (!directoryExists(step)) {
                if (MKDIR(step.c_str()) != 0 && !directoryExists(step)) {
                    return false;
                }
            }
        }
    }
    return directoryExists(normalized);
}

std::string FileSystemHelper::readFile(const std::string& path) {
    std::ifstream in(path, std::ios::in | std::ios::binary);
    if (!in.is_open()) {
        throw StorageException("Cannot open file for reading: " + path);
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void FileSystemHelper::writeFile(const std::string& path, const std::string& content, bool createBackup) {
    size_t slash = path.find_last_of("/\\");
    if (slash != std::string::npos) {
        std::string parent = path.substr(0, slash);
        if (!parent.empty() && !ensureDirectory(parent)) {
            throw StorageException("Failed to create parent directory: " + parent);
        }
    }

    if (createBackup && fileExists(path)) {
        copyFile(path, path + ".bak");
    }

    std::ofstream out(path, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        throw StorageException("Cannot open file for writing: " + path);
    }
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    if (!out.good()) {
        throw StorageException("Write error occurred on file: " + path);
    }
}

bool FileSystemHelper::copyFile(const std::string& srcPath, const std::string& dstPath) {
    std::ifstream in(srcPath, std::ios::binary);
    if (!in.is_open()) return false;
    std::ofstream out(dstPath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out << in.rdbuf();
    return out.good();
}

std::vector<std::string> FileSystemHelper::listFiles(const std::string& dirPath, const std::string& extension) {
    std::vector<std::string> files;
    DIR* dir = opendir(dirPath.c_str());
    if (!dir) return files;

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string name(entry->d_name);
        if (name == "." || name == "..") continue;
        std::string fullPath = dirPath + "/" + name;
        if (fileExists(fullPath)) {
            if (extension.empty() ||
                (name.size() >= extension.size() &&
                 name.compare(name.size() - extension.size(), extension.size(), extension) == 0)) {
                files.push_back(fullPath);
            }
        }
    }
    closedir(dir);
    return files;
}

std::string FileSystemHelper::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm tmBuf{};
#ifdef _MSC_VER
    localtime_s(&tmBuf, &tt);
#elif defined(_WIN32)
    std::tm* lt = std::localtime(&tt);
    if (lt) tmBuf = *lt;
#else
    localtime_r(&tt, &tmBuf);
#endif
    std::ostringstream ss;
    ss << std::put_time(&tmBuf, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string FileSystemHelper::sanitizeFilename(const std::string& name) {
    std::string out;
    for (char ch : name) {
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            out += ch;
        } else {
            out += '_';
        }
    }
    return out.empty() ? "default" : out;
}

std::string FileSystemHelper::encodeField(const std::string& raw) {
    std::string out;
    out.reserve(raw.size());
    for (char ch : raw) {
        if (ch == '\\') out += "\\\\";
        else if (ch == '|') out += "\\p";
        else if (ch == '\n') out += "\\n";
        else if (ch == '\r') out += "\\r";
        else out += ch;
    }
    return out;
}

std::string FileSystemHelper::decodeField(const std::string& encoded) {
    std::string out;
    out.reserve(encoded.size());
    for (size_t i = 0; i < encoded.size(); ++i) {
        if (encoded[i] == '\\' && i + 1 < encoded.size()) {
            char next = encoded[++i];
            if (next == '\\') out += '\\';
            else if (next == 'p') out += '|';
            else if (next == 'n') out += '\n';
            else if (next == 'r') out += '\r';
            else {
                out += '\\';
                out += next;
            }
        } else {
            out += encoded[i];
        }
    }
    return out;
}

std::vector<std::string> FileSystemHelper::splitEscapedLine(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] == delimiter) {
            parts.push_back(decodeField(current));
            current.clear();
        } else {
            current += line[i];
        }
    }
    parts.push_back(decodeField(current));
    return parts;
}

} // namespace devcollab::utils
