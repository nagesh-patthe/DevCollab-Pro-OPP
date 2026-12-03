#include "algopro/AlgorithmAnalyzer.hpp"
#include "analytics/AnalyticsDashboard.hpp"
#include "analytics/ReportGenerator.hpp"
#include "analytics/StatisticsManager.hpp"
#include "assessment/AssessmentEngine.hpp"
#include "authentication/AuthenticationManager.hpp"
#include "authentication/PasswordHasher.hpp"
#include "codesentry/CodeAnalyzer.hpp"
#include "codevault/CodeVault.hpp"
#include "codevault/DeltaCompressor.hpp"
#include "codevault/DeltaPatch.hpp"
#include "collaboration/ContributionTracker.hpp"
#include "collaboration/TaskManager.hpp"
#include "collaboration/TeamManager.hpp"
#include "user/UserManager.hpp"
#include "utils/AppException.hpp"
#include "utils/DemoDataSeeder.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/StorageUtils.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace devcollab;

namespace {

int g_testsPassed = 0;

void passTest(const std::string& name) {
    ++g_testsPassed;
    std::cout << "  [PASS] (" << g_testsPassed << ") " << name << "\n";
}

void cleanSandbox(const std::string& dir) {
    // Remove known sandbox test files if re-run
    for (const auto& f : utils::FileSystemHelper::listFiles(dir)) {
        std::remove(f.c_str());
    }
    for (const auto& sub : {"codevault/RepoTest", "codevault/EdgeRepo", "codevault/DevCollabCore", "codevault", "exports", "backups"}) {
        std::string subDir = dir + "/" + sub;
        for (const auto& f : utils::FileSystemHelper::listFiles(subDir)) {
            std::remove(f.c_str());
        }
    }
}

void testUserRegistrationAuthAndPersistence(const std::string& dir) {
    {
        user::UserManager um(dir + "/users.dat");
        auto s = um.registerStudent("alice_s", "Alice Student", "alice@vit.edu", "Pass123", "VIT Pune", 4);
        auto d = um.registerDeveloper("bob_dev", "Bob Developer", "bob@vit.edu", "Code999", "C++17", "Systems");
        auto a = um.registerAdmin("root_adm", "Admin User", "admin@vit.edu", "Admin99", "CE");

        // Verify password never stored as plaintext
        assert(s->getPasswordHash() != "Pass123");
        assert(s->getPasswordHash().find('$') != std::string::npos);
        assert(authentication::PasswordHasher::verifyPassword("Pass123", s->getPasswordHash()));
        assert(!authentication::PasswordHasher::verifyPassword("Wrong123", s->getPasswordHash()));

        um.updateSkill("bob_dev", "C++17", 9);
        um.updateSkill("bob_dev", "DSA", 8);

        // Login/Logout
        authentication::AuthenticationManager auth(um);
        auto logged = auth.login("bob_dev", "Code999");
        assert(logged && logged->getUsername() == "bob_dev");
        assert(auth.isLoggedIn());
        auth.logout();
        assert(!auth.isLoggedIn());

        // Invalid inputs
        bool caughtBadPass = false;
        try { um.registerStudent("carl_s", "Carl", "carl@vit.edu", "weak"); }
        catch (const utils::ValidationException&) { caughtBadPass = true; }
        assert(caughtBadPass);

        bool caughtDup = false;
        try { um.registerStudent("alice_s", "Alice2", "a2@vit.edu", "Pass123"); }
        catch (const utils::ValidationException&) { caughtDup = true; }
        assert(caughtDup);

        bool caughtBadEmail = false;
        try { um.registerStudent("dave_s", "Dave", "bad-email", "Pass123"); }
        catch (const utils::ValidationException&) { caughtBadEmail = true; }
        assert(caughtBadEmail);

        bool caughtAuth = false;
        try { auth.login("bob_dev", "WrongPass1"); }
        catch (const utils::AuthException&) { caughtAuth = true; }
        assert(caughtAuth);
        (void)a;
    }

    // Reload from disk in fresh instance
    {
        user::UserManager reloaded(dir + "/users.dat");
        assert(reloaded.getUserCount() == 3);
        auto bob = reloaded.findByUsername("bob_dev");
        assert(bob != nullptr);
        assert(bob->getRoleName() == "DEVELOPER");
        assert(bob->getSkills().size() == 2);
        assert(bob->getSkills().at("C++17") == 9);
    }
    passTest("User Registration, Salted SHA-256 Auth, Validation & Persistence");
}

void testCodeSentryQualityAnalysis(const std::string& dir) {
    codesentry::CodeAnalyzer ca(dir + "/code_reports.dat");

    std::string cleanCode =
        "// Clean modular vector summation helper\n"
        "#include <vector>\n"
        "class CleanCalculator {\n"
        "public:\n"
        "    // Returns sum of positive elements\n"
        "    int sumPositives(const std::vector<int>& values) const {\n"
        "        int total = 0;\n"
        "        for (int v : values) {\n"
        "            if (v > 0) total += v;\n"
        "        }\n"
        "        return total;\n"
        "    }\n"
        "};\n";

    std::string messyCode =
        "using namespace std;\n"
        "class badClassName {\n"
        "public:\n"
        "    char buf[16];\n"
        "    void f(const char* s) {\n"
        "        strcpy(buf, s);\n"
        "        int alphaBetaGamma = 1;\n"
        "        alphaBetaGamma += 2;\n"
        "        alphaBetaGamma += 3;\n"
        "        int alphaBetaGamma2 = 1;\n"
        "        alphaBetaGamma2 += 2;\n"
        "        alphaBetaGamma2 += 3;\n"
        "        int duplicateBlockAlpha = 10;\n"
        "        duplicateBlockAlpha += 20;\n"
        "        duplicateBlockAlpha += 30;\n"
        "        int duplicateBlockBeta = 10;\n"
        "        duplicateBlockBeta += 20;\n"
        "        duplicateBlockBeta += 30;\n"
        "        int x = duplicateBlockAlpha + alphaBetaGamma;\n"
        "        if (x > 0) { if (x > 1) { if (x > 2) { if (x > 3) { if (x > 4) { x++; } } } } }\n"
        "    }\n"
        "};\n";

    auto rClean = ca.analyze(cleanCode, "bob_dev", "CleanCalculator.cpp");
    auto rMessy = ca.analyze(messyCode, "alice_s", "messy.cpp");

    assert(rClean.getMetrics().classCount == 1);
    assert(rClean.getMetrics().commentLines >= 2);
    assert(rClean.getTotalQualityScore() > rMessy.getTotalQualityScore());
    assert(!rMessy.getFindings().empty());
    assert(!rMessy.getRecommendations().empty());

    // File analysis overload
    std::string samplePath = dir + "/sample_probe.cpp";
    utils::FileSystemHelper::writeFile(samplePath, cleanCode, false);
    auto rFile = ca.analyzeFile(samplePath, "bob_dev");
    assert(rFile.getFilename() == "sample_probe.cpp");

    passTest("CodeSentry Lexical/Structural Analysis, Scoring, Safety Checks & File Overload");
}

void testAlgoProAllNineAlgorithms(const std::string& dir) {
    algopro::AlgorithmAnalyzer aa(dir + "/algo_reports.dat");
    auto catalog = algopro::Algorithm::getCatalog();
    assert(catalog.size() == 9);

    for (size_t i = 0; i < catalog.size(); ++i) {
        auto rpt = aa.evaluateAlgorithm(catalog[i].getType(), "bob_dev");
        assert(rpt.getPoints().size() == 4);
        assert(rpt.getEfficiencyScore() > 0.0);
        // Worst-case ops must grow strictly for larger N on all non-constant worst cases
        assert(rpt.getPoints().back().operationCount >= rpt.getPoints().front().operationCount);
    }

    auto customRes = aa.evaluateCustomCode(
        "void matMul(int n){ for(int i=0;i<n;i++){ for(int j=0;j<n;j++){ } } }",
        "O(n^2)");
    assert(customRes.maxLoopNesting == 2);
    assert(customRes.heuristicEstimate.find("O(n^2)") != std::string::npos);

    passTest("AlgoPro Timed Benchmarks (All 9 Algorithms) & Custom Loop-Nesting Heuristic");
}

void testDeltaCompressionEdgeCasesAndCorruption(const std::string& dir) {
    using codevault::DeltaCompressor;
    using codevault::DeltaPatch;

    // 1. Empty file
    {
        std::string empty = "";
        std::string nonEmpty = "int x = 1;\nint y = 2;";
        auto p1 = DeltaCompressor::createPatch(empty, empty, 1, 2);
        assert(DeltaCompressor::applyPatch(empty, p1) == empty);
        auto p2 = DeltaCompressor::createPatch(empty, nonEmpty, 1, 2);
        assert(DeltaCompressor::applyPatch(empty, p2) == nonEmpty);
        auto p3 = DeltaCompressor::createPatch(nonEmpty, empty, 2, 3);
        assert(DeltaCompressor::applyPatch(nonEmpty, p3) == empty);
    }

    // 2. Identical, Added lines, Deleted lines, Small & Large edits (with and without trailing newline)
    {
        std::vector<std::string> baseVec;
        for (int i = 1; i <= 80; ++i) {
            baseVec.push_back("int item_" + std::to_string(i) + " = " + std::to_string(i * 10) + "; // line");
        }
        std::string v1 = DeltaCompressor::joinExactLines(baseVec) + "\n";

        // Identical
        auto pSame = DeltaCompressor::createPatch(v1, v1, 1, 2);
        assert(DeltaCompressor::applyPatch(v1, pSame) == v1);

        // Small add + modify + delete
        auto v2Vec = baseVec;
        v2Vec[10] = "int item_11_modified = 999;";
        v2Vec.erase(v2Vec.begin() + 40);
        v2Vec.push_back("int appendedLine = 1000;");
        std::string v2 = DeltaCompressor::joinExactLines(v2Vec); // Note: no trailing newline

        auto pSmall = DeltaCompressor::createPatch(v1, v2, 1, 2);
        std::string ser = pSmall.serialize();
        auto deserialized = DeltaPatch::deserialize(ser);
        assert(DeltaCompressor::applyPatch(v1, deserialized) == v2);

        // Large modification (>60% rewrite)
        std::vector<std::string> v3Vec;
        for (int i = 0; i < 60; ++i) v3Vec.push_back("// rewritten line " + std::to_string(i));
        std::string v3 = DeltaCompressor::joinExactLines(v3Vec);
        auto pLarge = DeltaCompressor::createPatch(v2, v3, 2, 3);
        assert(DeltaCompressor::applyPatch(v2, pLarge) == v3);
    }

    // 3. Corrupted patches must throw CorruptedPatchException
    {
        bool caughtBadHdr = false;
        try { DeltaPatch::deserialize("BAD_HEADER|1|2"); }
        catch (const utils::CorruptedPatchException&) { caughtBadHdr = true; }
        assert(caughtBadHdr);

        bool caughtTruncated = false;
        try { DeltaPatch::deserialize("DP1|1|2|abc|def|10|5\nK 1\n"); }
        catch (const utils::CorruptedPatchException&) { caughtTruncated = true; }
        assert(caughtTruncated);

        std::string a = "alpha\nbeta\ngamma";
        std::string b = "alpha\ndelta\ngamma";
        auto p = DeltaCompressor::createPatch(a, b, 1, 2);
        std::string tampered = p.serialize();
        tampered += ""; // still valid; now tamper content hash or line text:
        size_t pos = tampered.find("delta");
        tampered.replace(pos, 5, "xxxxx");
        auto pBad = DeltaPatch::deserialize(tampered);

        bool caughtHash = false;
        try { DeltaCompressor::applyPatch(a, pBad); }
        catch (const utils::CorruptedPatchException&) { caughtHash = true; }
        assert(caughtHash);
    }

    // 4. Multi-version CodeVault repository achieving >60% real measured storage savings
    {
        codevault::CodeVault vault(dir + "/codevault");
        std::ostringstream base;
        for (int i = 1; i <= 90; ++i) {
            base << "// Core algorithm module line " << i << ": std::vector<int> buffer_" << i << ";\n";
        }
        std::string bStr = base.str();
        std::vector<std::string> revs;
        revs.push_back(bStr);
        for (int r = 2; r <= 7; ++r) {
            revs.push_back(revs.back() + "void incrementalHelper_" + std::to_string(r) + "() { return; }\n");
        }
        for (size_t i = 0; i < revs.size(); ++i) {
            vault.commitVersion("RepoTest", "bob_dev", "rev " + std::to_string(i + 1), revs[i]);
        }

        // Verify exact reconstruction of every single version
        for (size_t i = 0; i < revs.size(); ++i) {
            std::string restored = vault.restore("RepoTest", static_cast<int>(i + 1));
            assert(restored == revs[i]);
        }

        auto diffRes = vault.diff("RepoTest", 1, 7);
        assert(diffRes.addedCount == 6);
        assert(diffRes.deletedCount == 0);

        auto stats = vault.getStorageStats("RepoTest");
        std::cout << "    [Info] Multi-version measured savings: " << stats.compressionRatioPct
                  << "% (" << stats.bytesSaved << "/" << stats.fullVersionBytes << " bytes saved)\n";
        assert(stats.compressionRatioPct > 60.0);
    }

    passTest("CodeVault LCS Delta Compression (>60% Verified Savings), Edge Cases & Corruption Guards");
}

void testTeamCollaborationAssessmentAndReports(const std::string& dir) {
    user::UserManager um(dir + "/users.dat");
    codesentry::CodeAnalyzer ca(dir + "/code_reports.dat");
    algopro::AlgorithmAnalyzer aa(dir + "/algo_reports.dat");
    codevault::CodeVault vault(dir + "/codevault");

    collaboration::TeamManager tm(um, dir + "/teams.dat");
    collaboration::TaskManager taskMgr(dir + "/tasks.dat");

    auto team = tm.createTeam("CoreTeam", "DevCollab Engine", "bob_dev");
    tm.addMember(team->getTeamId(), "alice_s", "QA Engineer");

    auto t1 = taskMgr.assignTask(team->getTeamId(), "Build Serializer", "bob_dev", 3);
    taskMgr.updateTaskStatus(t1->getTaskId(), collaboration::TaskStatus::COMPLETED);
    taskMgr.recordPeerReview(t1->getTaskId());

    auto t2 = taskMgr.assignTask(team->getTeamId(), "Write Tests", "alice_s", 2);
    taskMgr.updateTaskStatus(t2->getTaskId(), collaboration::TaskStatus::COMPLETED);

    auto teamRpt = collaboration::ContributionTracker::evaluateTeam(*team, taskMgr, ca, vault);
    assert(teamRpt.totalTasks == 2);
    assert(teamRpt.completedTasks == 2);
    assert(teamRpt.memberBreakdown.size() == 2);

    // Assessment engine, weight validation & operator overloading
    assessment::AssessmentEngine ae(dir + "/assessments.dat", dir + "/settings.cfg");
    bool caughtBadWeights = false;
    try { ae.setWeights({50, 50, 10, 0, 0}); }
    catch (const utils::ValidationException&) { caughtBadWeights = true; }
    assert(caughtBadWeights);

    auto ranked = ae.rankAllDevelopers(um.getAllUsers(), ca, aa, taskMgr, vault);
    assert(ranked.size() == 2); // alice_s & bob_dev (admin excluded)
    assert(ranked[0].getTotalWeightedScore() >= ranked[1].getTotalWeightedScore());
    assert(!ranked[0].getImprovementActions().empty());

    // Operator overloading checks
    auto pairSum = ranked[0] + ranked[1];
    assert(pairSum.getTotalWeightedScore() > 0.0);
    assert(!(ranked[0] == ranked[1]));

    // Analytics & TXT/CSV Export verification
    auto snap = analytics::StatisticsManager::computeSnapshot(um, ca, aa, vault, tm, taskMgr, ae);
    assert(snap.totalUsers == 3);
    assert(snap.totalTeams == 1);
    assert(snap.storageStats.totalVersions > 0);

    std::string txtOut = analytics::ReportGenerator::exportStorageAndSDGReport(
        snap, analytics::ExportFormat::TXT, dir + "/exports");
    std::string csvOut = analytics::ReportGenerator::exportStorageAndSDGReport(
        snap, analytics::ExportFormat::CSV, dir + "/exports");
    std::string devOut = analytics::ReportGenerator::exportDeveloperReport(
        ranked[0], analytics::ExportFormat::CSV, dir + "/exports");

    assert(utils::FileSystemHelper::fileExists(txtOut));
    assert(utils::FileSystemHelper::fileExists(csvOut));
    assert(utils::FileSystemHelper::fileExists(devOut));
    assert(utils::FileSystemHelper::readFile(csvOut).find("CompressionRatioPct") != std::string::npos);

    passTest("Team Collaboration, Polymorphic Assessment Engine, Operators & TXT/CSV Export");
}

void testDemoSeederEndToEnd(const std::string& dir) {
    std::string seedDir = dir + "_seed";
    cleanSandbox(seedDir);
    utils::FileSystemHelper::ensureDirectory(seedDir);

    user::UserManager um(seedDir + "/users.dat");
    codesentry::CodeAnalyzer ca(seedDir + "/code_reports.dat");
    algopro::AlgorithmAnalyzer aa(seedDir + "/algo_reports.dat");
    codevault::CodeVault vault(seedDir + "/codevault");
    collaboration::TeamManager tm(um, seedDir + "/teams.dat");
    collaboration::TaskManager taskMgr(seedDir + "/tasks.dat");
    assessment::AssessmentEngine ae(seedDir + "/assessments.dat", seedDir + "/settings.cfg");

    bool seeded = utils::DemoDataSeeder::seedIfEmpty(um, ca, aa, vault, tm, taskMgr, ae);
    assert(seeded);
    assert(um.getUserCount() == 5);
    assert(ca.getAllReports().size() == 4);
    assert(aa.getAllReports().size() == 4);

    auto stats = vault.getStorageStats("DevCollabCore");
    std::cout << "    [Info] Demo DevCollabCore measured storage reduction: "
              << stats.compressionRatioPct << "%\n";
    assert(stats.totalVersions == 6);
    assert(stats.compressionRatioPct > 60.0);

    auto snap = analytics::StatisticsManager::computeSnapshot(um, ca, aa, vault, tm, taskMgr, ae);
    assert(snap.balancedTeamsCount == 1);
    passTest("DemoDataSeeder Full Integration & SDG 12 (>60% Compression) Verification");
}

} // namespace

int main() {
    std::cout << "\n======================================================\n"
              << "   DEVCOLLAB PRO 2.0 - AUTOMATED C++17 TEST SUITE\n"
              << "======================================================\n";

    std::string sandbox = "data/test_sandbox";
    cleanSandbox(sandbox);
    utils::FileSystemHelper::ensureDirectory(sandbox);

    testUserRegistrationAuthAndPersistence(sandbox);
    testCodeSentryQualityAnalysis(sandbox);
    testAlgoProAllNineAlgorithms(sandbox);
    testDeltaCompressionEdgeCasesAndCorruption(sandbox);
    testTeamCollaborationAssessmentAndReports(sandbox);
    testDemoSeederEndToEnd(sandbox);

    std::cout << "\n------------------------------------------------------\n"
              << "  ALL " << g_testsPassed << " COMPREHENSIVE TEST SUITES PASSED (100%)\n"
              << "------------------------------------------------------\n";
    return 0;
}
