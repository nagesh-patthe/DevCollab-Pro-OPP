#include "codesentry/CodingStandardChecker.hpp"
#include "utils/InputValidator.hpp"

#include <cctype>
#include <regex>
#include <unordered_map>

namespace devcollab::codesentry {

namespace {
bool startsWithUpper(const std::string& s) {
    return !s.empty() && std::isupper(static_cast<unsigned char>(s[0]));
}
} // namespace

std::vector<QualityFinding> CodingStandardChecker::inspectLines(const std::vector<std::string>& lines,
                                                                CodeMetrics& metrics) {
    std::vector<QualityFinding> findings;
    static const std::regex classRegex(R"(\b(?:class|struct)\s+([A-Za-z_][A-Za-z0-9_]*))");
    static const std::regex unsafeFuncRegex(R"(\b(gets|strcpy|strcat|sprintf|scanf)\s*\()");
    static const std::regex usingNsRegex(R"(^\s*using\s+namespace\s+std\s*;)");

    std::unordered_map<std::string, int> windowCounts;
    std::vector<std::string> normalizedNonBlank;
    std::vector<int> normalizedLineNums;

    for (size_t i = 0; i < lines.size(); ++i) {
        int lineNo = static_cast<int>(i) + 1;
        const std::string& line = lines[i];
        std::string trimmed = utils::InputValidator::trim(line);

        if (line.size() > 120) {
            ++metrics.longLinesCount;
            if (metrics.longLinesCount <= 5) {
                findings.push_back({"READABILITY", "LOW", lineNo,
                                    "Line exceeds 120 characters (" + std::to_string(line.size()) + " chars)."});
            }
        }

        if (trimmed.empty() || trimmed.rfind("//", 0) == 0 || trimmed.rfind("/*", 0) == 0 || trimmed[0] == '*') {
            continue;
        }

        std::smatch match;
        if (std::regex_search(line, match, classRegex)) {
            std::string cname = match[1].str();
            if (!startsWithUpper(cname)) {
                findings.push_back({"NAMING", "MEDIUM", lineNo,
                                    "Class/struct '" + cname + "' should use PascalCase naming convention."});
            }
        }

        if (std::regex_search(line, match, unsafeFuncRegex)) {
            findings.push_back({"SAFETY", "HIGH", lineNo,
                                "Unsafe C-style call '" + match[1].str() + "' detected; prefer safe C++ std::string/bounds-checked APIs."});
        }

        if (std::regex_search(line, usingNsRegex)) {
            findings.push_back({"STANDARDS", "LOW", lineNo,
                                "Avoid broad 'using namespace std;' especially at top/header scope."});
        }

        if (trimmed.size() >= 10) {
            normalizedNonBlank.push_back(trimmed);
            normalizedLineNums.push_back(lineNo);
        }
    }

    // 3-line normalized sliding window duplication indicator
    if (normalizedNonBlank.size() >= 3) {
        for (size_t i = 0; i + 2 < normalizedNonBlank.size(); ++i) {
            std::string key = normalizedNonBlank[i] + "\n" + normalizedNonBlank[i + 1] + "\n" + normalizedNonBlank[i + 2];
            int count = ++windowCounts[key];
            if (count == 2) {
                ++metrics.duplicatedBlocks;
                if (metrics.duplicatedBlocks <= 5) {
                    findings.push_back({"DUPLICATION", "MEDIUM", normalizedLineNums[i],
                                        "Repeated 3-line logic block detected; consider extracting a reusable helper function."});
                }
            }
        }
    }

    return findings;
}

} // namespace devcollab::codesentry
