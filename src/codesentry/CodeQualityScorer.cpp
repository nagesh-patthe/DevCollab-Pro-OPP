#include "codesentry/CodeQualityScorer.hpp"
#include "utils/StorageUtils.hpp"

namespace devcollab::codesentry {

void CodeQualityScorer::scoreAndRecommend(CodeQualityReport& report) {
    const CodeMetrics& m = report.getMetrics();
    const auto& findings = report.getFindings();

    // 1. Structure & Modularity (30 pts)
    double structure = 30.0;
    if (m.codeLines == 0) {
        structure = 0.0;
    } else {
        if (m.functionCount == 0 && m.codeLines > 15) structure -= 10.0;
        structure -= m.longFunctionsCount * 4.0;
        if (m.codeLines > 80 && m.classCount == 0 && m.functionCount < 2) structure -= 6.0;
    }

    // 2. Comments & Readability (20 pts)
    double readability = 20.0;
    if (m.codeLines > 10) {
        if (m.commentRatioPct < 5.0) readability -= 8.0;
        else if (m.commentRatioPct < 10.0) readability -= 4.0;
        else if (m.commentRatioPct > 55.0) readability -= 2.0;
    } else if (m.codeLines == 0) {
        readability = 0.0;
    }
    readability -= m.longLinesCount * 1.5;

    // 3. Coding Standards & Safety (25 pts)
    double standards = 25.0;
    for (const auto& f : findings) {
        if (f.category == "NAMING") standards -= 4.0;
        else if (f.category == "SAFETY") standards -= 7.0;
        else if (f.category == "STANDARDS") standards -= 2.5;
    }
    if (m.codeLines == 0) standards = 0.0;

    // 4. Maintainability & Low Duplication / Complexity (25 pts)
    double maintainability = 25.0;
    if (m.codeLines == 0) {
        maintainability = 0.0;
    } else {
        maintainability -= m.duplicatedBlocks * 4.0;
        if (m.maxNestingDepth > 4) maintainability -= (m.maxNestingDepth - 4) * 3.0;
        double avgBranchPerFunc = m.functionCount > 0
                                      ? static_cast<double>(m.cyclomaticComplexity) / m.functionCount
                                      : static_cast<double>(m.cyclomaticComplexity);
        if (avgBranchPerFunc > 8.0) maintainability -= (avgBranchPerFunc - 8.0) * 1.5;
    }

    report.setScores(structure, readability, standards, maintainability);

    // Generate transparent, actionable recommendations (SDG 4)
    if (m.commentRatioPct < 10.0 && m.codeLines > 10) {
        report.addRecommendation("Increase inline/doc comment density above 10% (currently " +
                                 std::to_string(static_cast<int>(m.commentRatioPct)) + "%) to explain non-obvious intent.");
    }
    if (m.duplicatedBlocks > 0) {
        report.addRecommendation("Refactor " + std::to_string(m.duplicatedBlocks) +
                                 " repeated code pattern(s) into shared helper functions/templates.");
    }
    if (m.longFunctionsCount > 0) {
        report.addRecommendation("Split " + std::to_string(m.longFunctionsCount) +
                                 " long function(s) (>50 LOC) into cohesive single-responsibility units.");
    }
    if (m.maxNestingDepth > 4) {
        report.addRecommendation("Reduce nesting depth (currently " + std::to_string(m.maxNestingDepth) +
                                 ") using guard clauses and early returns.");
    }
    for (const auto& f : findings) {
        if (f.category == "SAFETY") {
            report.addRecommendation("Replace unsafe C functions near line " + std::to_string(f.lineNumber) +
                                     " with std::string or bounded C++ alternatives.");
            break;
        }
    }
    if (report.getRecommendations().empty() && m.codeLines > 0) {
        report.addRecommendation("Code satisfies modular structure, naming, and safety baselines cleanly.");
    }
}

} // namespace devcollab::codesentry
