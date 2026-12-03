#include "codesentry/CodeQualityReport.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/StorageUtils.hpp"

#include <iomanip>
#include <sstream>

namespace devcollab::codesentry {

int CodeQualityReport::nextReportId_ = 2001;

CodeQualityReport::CodeQualityReport()
    : reportId_(0), structureScore_(0), readabilityScore_(0),
      standardScore_(0), maintainabilityScore_(0), totalQualityScore_(0), grade_("F") {}

CodeQualityReport::CodeQualityReport(int id, const std::string& author, const std::string& filename,
                                     const std::string& timestamp, const CodeMetrics& metrics)
    : reportId_(id), authorUsername_(author), filename_(filename),
      timestamp_(timestamp), metrics_(metrics),
      structureScore_(0), readabilityScore_(0), standardScore_(0),
      maintainabilityScore_(0), totalQualityScore_(0), grade_("C") {
    syncNextId(id);
}

int CodeQualityReport::generateNextId() { return nextReportId_++; }
void CodeQualityReport::syncNextId(int observedId) {
    if (observedId >= nextReportId_) nextReportId_ = observedId + 1;
}

void CodeQualityReport::setScores(double structure, double readability, double standards, double maintainability) {
    structureScore_ = utils::clampValue(structure, 0.0, 30.0);
    readabilityScore_ = utils::clampValue(readability, 0.0, 20.0);
    standardScore_ = utils::clampValue(standards, 0.0, 25.0);
    maintainabilityScore_ = utils::clampValue(maintainability, 0.0, 25.0);
    totalQualityScore_ = utils::clampValue(
        structureScore_ + readabilityScore_ + standardScore_ + maintainabilityScore_, 0.0, 100.0);

    if (totalQualityScore_ >= 90.0) grade_ = "A+ (Excellent)";
    else if (totalQualityScore_ >= 80.0) grade_ = "A (Strong)";
    else if (totalQualityScore_ >= 70.0) grade_ = "B (Good)";
    else if (totalQualityScore_ >= 55.0) grade_ = "C (Needs Cleanup)";
    else grade_ = "D (High Technical Debt)";
}

void CodeQualityReport::addFinding(const QualityFinding& finding) {
    findings_.push_back(finding);
}

void CodeQualityReport::addRecommendation(const std::string& rec) {
    recommendations_.push_back(rec);
}

void CodeQualityReport::printDetailedReport(std::ostream& os) const {
    os << "\n  [CodeSentry Report #" << reportId_ << "] File: " << filename_
       << " | Author: @" << authorUsername_ << " | " << timestamp_ << "\n"
       << "  Note: Heuristic lexical/structural check (lightweight static text analyzer, not compiler AST).\n"
       << "  ------------------------------------------------------------------------\n"
       << std::fixed << std::setprecision(2)
       << "  Total Lines      : " << metrics_.totalLines
       << " (Code: " << metrics_.codeLines
       << ", Comments: " << metrics_.commentLines
       << ", Blank: " << metrics_.blankLines << ")\n"
       << "  Classes / Funcs  : " << metrics_.classCount << " classes, "
       << metrics_.functionCount << " functions (Long funcs: " << metrics_.longFunctionsCount << ")\n"
       << "  Complexity       : Branching Score = " << metrics_.cyclomaticComplexity
       << ", Max Nesting = " << metrics_.maxNestingDepth
       << ", Duplicated Windows = " << metrics_.duplicatedBlocks << "\n"
       << "  Comment Density  : " << metrics_.commentRatioPct << "%  |  Maintainability Est: "
       << metrics_.maintainabilityIndex << "/100\n"
       << "  ------------------------------------------------------------------------\n"
       << "  Score Breakdown  : Structure " << structureScore_ << "/30"
       << " + Readability " << readabilityScore_ << "/20"
       << " + Standards " << standardScore_ << "/25"
       << " + Maintainability " << maintainabilityScore_ << "/25\n"
       << "  FINAL QUALITY    : " << totalQualityScore_ << " / 100  [" << grade_ << "]\n";

    if (!findings_.empty()) {
        os << "  Findings (" << findings_.size() << "):\n";
        for (const auto& f : findings_) {
            os << "    - [" << f.severity << "][" << f.category << "] Line "
               << f.lineNumber << ": " << f.message << "\n";
        }
    } else {
        os << "  Findings         : None (clean against checked standards)\n";
    }

    if (!recommendations_.empty()) {
        os << "  Actionable Recommendations (SDG 4):\n";
        for (const auto& rec : recommendations_) {
            os << "    * " << rec << "\n";
        }
    }
}

std::string CodeQualityReport::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream fStr;
    for (size_t i = 0; i < findings_.size(); ++i) {
        if (i > 0) fStr << ";;";
        fStr << findings_[i].category << "~" << findings_[i].severity << "~"
             << findings_[i].lineNumber << "~" << findings_[i].message;
    }
    std::ostringstream rStr;
    for (size_t i = 0; i < recommendations_.size(); ++i) {
        if (i > 0) rStr << ";;";
        rStr << recommendations_[i];
    }

    std::ostringstream ss;
    ss << reportId_ << "|" << FileSystemHelper::encodeField(authorUsername_) << "|"
       << FileSystemHelper::encodeField(filename_) << "|" << FileSystemHelper::encodeField(timestamp_) << "|"
       << metrics_.totalLines << "|" << metrics_.codeLines << "|" << metrics_.commentLines << "|"
       << metrics_.blankLines << "|" << metrics_.functionCount << "|" << metrics_.classCount << "|"
       << metrics_.cyclomaticComplexity << "|" << metrics_.maxNestingDepth << "|"
       << metrics_.duplicatedBlocks << "|" << metrics_.longLinesCount << "|" << metrics_.longFunctionsCount << "|"
       << metrics_.commentRatioPct << "|" << metrics_.maintainabilityIndex << "|"
       << structureScore_ << "|" << readabilityScore_ << "|" << standardScore_ << "|" << maintainabilityScore_ << "|"
       << FileSystemHelper::encodeField(fStr.str()) << "|" << FileSystemHelper::encodeField(rStr.str());
    return ss.str();
}

CodeQualityReport CodeQualityReport::deserialize(const std::string& line) {
    auto p = utils::FileSystemHelper::splitEscapedLine(line, '|');
    if (p.size() < 21) {
        throw utils::StorageException("Corrupted CodeQualityReport record.");
    }
    CodeMetrics m;
    m.totalLines = std::stoi(p[4]);
    m.codeLines = std::stoi(p[5]);
    m.commentLines = std::stoi(p[6]);
    m.blankLines = std::stoi(p[7]);
    m.functionCount = std::stoi(p[8]);
    m.classCount = std::stoi(p[9]);
    m.cyclomaticComplexity = std::stoi(p[10]);
    m.maxNestingDepth = std::stoi(p[11]);
    m.duplicatedBlocks = std::stoi(p[12]);
    m.longLinesCount = std::stoi(p[13]);
    m.longFunctionsCount = std::stoi(p[14]);
    m.commentRatioPct = std::stod(p[15]);
    m.maintainabilityIndex = std::stod(p[16]);

    CodeQualityReport rpt(std::stoi(p[0]), p[1], p[2], p[3], m);
    rpt.setScores(std::stod(p[17]), std::stod(p[18]), std::stod(p[19]), std::stod(p[20]));

    if (p.size() > 21 && !p[21].empty()) {
        std::string raw = p[21];
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t next = raw.find(";;", pos);
            std::string tok = (next == std::string::npos) ? raw.substr(pos) : raw.substr(pos, next - pos);
            auto sub = utils::FileSystemHelper::splitEscapedLine(tok, '~');
            if (sub.size() >= 4) {
                rpt.addFinding({sub[0], sub[1], std::stoi(sub[2]), sub[3]});
            }
            if (next == std::string::npos) break;
            pos = next + 2;
        }
    }
    if (p.size() > 22 && !p[22].empty()) {
        std::string raw = p[22];
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t next = raw.find(";;", pos);
            std::string tok = (next == std::string::npos) ? raw.substr(pos) : raw.substr(pos, next - pos);
            rpt.addRecommendation(tok);
            if (next == std::string::npos) break;
            pos = next + 2;
        }
    }
    return rpt;
}

std::ostream& operator<<(std::ostream& os, const CodeQualityReport& rpt) {
    os << "[Report #" << rpt.reportId_ << "] " << rpt.filename_
       << " (@" << rpt.authorUsername_ << ") => " << std::fixed << std::setprecision(1)
       << rpt.totalQualityScore_ << "/100 (" << rpt.grade_ << ")";
    return os;
}

} // namespace devcollab::codesentry
