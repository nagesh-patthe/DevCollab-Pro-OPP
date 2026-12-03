#ifndef DEVCOLLAB_CODE_QUALITY_REPORT_HPP
#define DEVCOLLAB_CODE_QUALITY_REPORT_HPP

#include "codesentry/CodeMetrics.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace devcollab::codesentry {

struct QualityFinding {
    std::string category; // "NAMING", "COMPLEXITY", "DUPLICATION", "SAFETY", "READABILITY"
    std::string severity; // "HIGH", "MEDIUM", "LOW"
    int lineNumber;
    std::string message;
};

class CodeQualityReport {
private:
    static int nextReportId_;

    int reportId_;
    std::string authorUsername_;
    std::string filename_;
    std::string timestamp_;
    CodeMetrics metrics_;
    double structureScore_;
    double readabilityScore_;
    double standardScore_;
    double maintainabilityScore_;
    double totalQualityScore_;
    std::string grade_;
    std::vector<QualityFinding> findings_;
    std::vector<std::string> recommendations_;

public:
    CodeQualityReport();
    CodeQualityReport(int id, const std::string& author, const std::string& filename,
                      const std::string& timestamp, const CodeMetrics& metrics);

    static int generateNextId();
    static void syncNextId(int observedId);

    int getReportId() const { return reportId_; }
    const std::string& getAuthorUsername() const { return authorUsername_; }
    const std::string& getFilename() const { return filename_; }
    const std::string& getTimestamp() const { return timestamp_; }
    const CodeMetrics& getMetrics() const { return metrics_; }

    double getStructureScore() const { return structureScore_; }
    double getReadabilityScore() const { return readabilityScore_; }
    double getStandardScore() const { return standardScore_; }
    double getMaintainabilityScore() const { return maintainabilityScore_; }
    double getTotalQualityScore() const { return totalQualityScore_; }
    const std::string& getGrade() const { return grade_; }
    const std::vector<QualityFinding>& getFindings() const { return findings_; }
    const std::vector<std::string>& getRecommendations() const { return recommendations_; }

    void setScores(double structure, double readability, double standards, double maintainability);
    void addFinding(const QualityFinding& finding);
    void addRecommendation(const std::string& rec);

    void printDetailedReport(std::ostream& os = std::cout) const;
    std::string serialize() const;
    static CodeQualityReport deserialize(const std::string& line);

    friend std::ostream& operator<<(std::ostream& os, const CodeQualityReport& rpt);
};

} // namespace devcollab::codesentry

#endif // DEVCOLLAB_CODE_QUALITY_REPORT_HPP
