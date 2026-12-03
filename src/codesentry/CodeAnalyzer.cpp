#include "codesentry/CodeAnalyzer.hpp"
#include "codesentry/CodeQualityScorer.hpp"
#include "codesentry/CodingStandardChecker.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/InputValidator.hpp"
#include "utils/StorageUtils.hpp"

#include <cmath>
#include <regex>
#include <sstream>

namespace devcollab::codesentry {

CodeAnalyzer::CodeAnalyzer(const std::string& storagePath) : repo_(storagePath) {
    load();
}

void CodeAnalyzer::load() {
    repo_.loadFromFile([](const std::string& line) {
        return std::make_shared<CodeQualityReport>(CodeQualityReport::deserialize(line));
    });
}

void CodeAnalyzer::save() const {
    repo_.saveToFile([](const CodeQualityReport& r) {
        return r.serialize();
    });
}

CodeQualityReport CodeAnalyzer::analyze(const std::string& sourceCode,
                                        const std::string& authorUsername,
                                        const std::string& filename) {
    if (!utils::InputValidator::isNonEmpty(sourceCode)) {
        throw utils::ValidationException("Cannot analyze empty source submission.");
    }

    std::vector<std::string> lines;
    {
        std::istringstream ss(sourceCode);
        std::string ln;
        while (std::getline(ss, ln)) {
            if (!ln.empty() && ln.back() == '\r') ln.pop_back();
            lines.push_back(ln);
        }
    }

    CodeMetrics metrics;
    metrics.totalLines = static_cast<int>(lines.size());

    static const std::regex classRegex(R"(\b(?:class|struct)\s+[A-Za-z_][A-Za-z0-9_]*)");
    static const std::regex funcRegex(R"(\b[A-Za-z_][A-Za-z0-9_:<>]*\s+[A-Za-z_~][A-Za-z0-9_]*\s*\([^;]*\)\s*(?:const\s*)?(?:override\s*)?\{?)");
    static const std::regex branchRegex(R"(\b(?:if|else\s+if|for|while|case|catch)\b|&&|\|\||\?)");

    bool inBlockComment = false;
    int braceDepth = 0;
    int funcStartDepth = -1;
    int funcStartLine = -1;

    for (size_t i = 0; i < lines.size(); ++i) {
        std::string trimmed = utils::InputValidator::trim(lines[i]);
        if (trimmed.empty()) {
            ++metrics.blankLines;
            continue;
        }

        bool lineHasCode = false;
        bool lineHasComment = false;
        std::string codeOnly;
        codeOnly.reserve(lines[i].size());

        bool inStr = false;
        char strQuote = '\0';
        for (size_t j = 0; j < lines[i].size(); ++j) {
            char ch = lines[i][j];
            if (inBlockComment) {
                lineHasComment = true;
                if (ch == '*' && j + 1 < lines[i].size() && lines[i][j + 1] == '/') {
                    inBlockComment = false;
                    ++j;
                }
                continue;
            }
            if (inStr) {
                lineHasCode = true;
                if (ch == '\\' && j + 1 < lines[i].size()) {
                    ++j;
                    continue;
                }
                if (ch == strQuote) inStr = false;
                continue;
            }
            if (ch == '"' || ch == '\'') {
                inStr = true;
                strQuote = ch;
                lineHasCode = true;
                codeOnly += ' ';
                continue;
            }
            if (ch == '/' && j + 1 < lines[i].size() && lines[i][j + 1] == '/') {
                lineHasComment = true;
                break;
            }
            if (ch == '/' && j + 1 < lines[i].size() && lines[i][j + 1] == '*') {
                lineHasComment = true;
                inBlockComment = true;
                ++j;
                continue;
            }
            if (!std::isspace(static_cast<unsigned char>(ch))) {
                lineHasCode = true;
            }
            codeOnly += ch;
        }

        if (lineHasComment) ++metrics.commentLines;
        if (lineHasCode) ++metrics.codeLines;

        if (!codeOnly.empty()) {
            if (std::regex_search(codeOnly, classRegex)) {
                ++metrics.classCount;
            } else if (codeOnly.find('(') != std::string::npos &&
                       codeOnly.find("if") == std::string::npos &&
                       codeOnly.find("for") == std::string::npos &&
                       codeOnly.find("while") == std::string::npos &&
                       codeOnly.find("switch") == std::string::npos &&
                       codeOnly.find(';') == std::string::npos &&
                       std::regex_search(codeOnly, funcRegex)) {
                ++metrics.functionCount;
                if (funcStartDepth == -1) {
                    funcStartDepth = braceDepth;
                    funcStartLine = static_cast<int>(i) + 1;
                }
            }

            // Count control-flow branches
            auto beginIt = std::sregex_iterator(codeOnly.begin(), codeOnly.end(), branchRegex);
            metrics.cyclomaticComplexity += static_cast<int>(std::distance(beginIt, std::sregex_iterator()));

            for (char c : codeOnly) {
                if (c == '{') {
                    ++braceDepth;
                    if (braceDepth > metrics.maxNestingDepth) metrics.maxNestingDepth = braceDepth;
                } else if (c == '}') {
                    braceDepth = std::max(0, braceDepth - 1);
                    if (funcStartDepth != -1 && braceDepth <= funcStartDepth) {
                        int funcLen = (static_cast<int>(i) + 1) - funcStartLine + 1;
                        if (funcLen > 50) ++metrics.longFunctionsCount;
                        funcStartDepth = -1;
                    }
                }
            }
        }
    }

    metrics.commentRatioPct = utils::calculatePercentage(metrics.commentLines, std::max(1, metrics.codeLines));
    double rawMi = 171.0 - 5.2 * std::log(std::max(1.0, metrics.codeLines * std::log2(std::max(2, metrics.codeLines))))
                   - 0.23 * metrics.cyclomaticComplexity - 16.2 * std::log(std::max(1, metrics.codeLines));
    metrics.maintainabilityIndex = utils::clampValue((rawMi / 171.0) * 100.0, 0.0, 100.0);

    CodeQualityReport report(
        CodeQualityReport::generateNextId(),
        authorUsername,
        filename,
        utils::FileSystemHelper::getCurrentTimestamp(),
        metrics
    );

    auto findings = CodingStandardChecker::inspectLines(lines, metrics);
    // Sync updated duplication/long-line metrics back into report
    report = CodeQualityReport(
        report.getReportId(), authorUsername, filename, report.getTimestamp(), metrics);
    for (const auto& f : findings) {
        report.addFinding(f);
    }

    CodeQualityScorer::scoreAndRecommend(report);

    repo_.add(std::make_shared<CodeQualityReport>(report));
    save();
    return report;
}

CodeQualityReport CodeAnalyzer::analyzeFile(const std::string& filePath, const std::string& authorUsername) {
    if (!utils::FileSystemHelper::fileExists(filePath)) {
        throw utils::StorageException("Source file does not exist: " + filePath);
    }
    std::string content = utils::FileSystemHelper::readFile(filePath);
    size_t slash = filePath.find_last_of("/\\");
    std::string baseName = (slash == std::string::npos) ? filePath : filePath.substr(slash + 1);
    return analyze(content, authorUsername, baseName);
}

std::vector<std::shared_ptr<CodeQualityReport>> CodeAnalyzer::getReportsByUser(const std::string& username) const {
    return repo_.findAll([&](const CodeQualityReport& r) { return r.getAuthorUsername() == username; });
}

const std::vector<std::shared_ptr<CodeQualityReport>>& CodeAnalyzer::getAllReports() const {
    return repo_.getAll();
}

double CodeAnalyzer::getAverageQualityScore() const {
    return utils::computeAverage(repo_.getAll(), [](const std::shared_ptr<CodeQualityReport>& r) {
        return r ? r->getTotalQualityScore() : 0.0;
    });
}

} // namespace devcollab::codesentry
