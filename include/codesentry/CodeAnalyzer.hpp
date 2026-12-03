#ifndef DEVCOLLAB_CODE_ANALYZER_HPP
#define DEVCOLLAB_CODE_ANALYZER_HPP

#include "codesentry/CodeQualityReport.hpp"
#include "utils/Repository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace devcollab::codesentry {

class CodeAnalyzer {
private:
    utils::Repository<CodeQualityReport> repo_;

public:
    explicit CodeAnalyzer(const std::string& storagePath = "data/code_reports.dat");

    void load();
    void save() const;

    // Function overloading: analyze raw code string vs file on disk
    CodeQualityReport analyze(const std::string& sourceCode,
                              const std::string& authorUsername,
                              const std::string& filename = "submission.cpp");

    CodeQualityReport analyzeFile(const std::string& filePath,
                                  const std::string& authorUsername);

    std::vector<std::shared_ptr<CodeQualityReport>> getReportsByUser(const std::string& username) const;
    const std::vector<std::shared_ptr<CodeQualityReport>>& getAllReports() const;
    double getAverageQualityScore() const;
};

} // namespace devcollab::codesentry

#endif // DEVCOLLAB_CODE_ANALYZER_HPP
