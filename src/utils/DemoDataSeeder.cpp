#include "utils/DemoDataSeeder.hpp"

#include <sstream>

namespace devcollab::utils {

namespace {
std::string makeCleanSampleCpp(int version) {
    // Realistic ~65-line clean C++ service header/source file so incremental edits measure authentic LCS delta compression
    std::ostringstream ss;
    ss << "// DevCollab Sample Service Module - Revision " << version << "\n"
       << "#include <iostream>\n"
       << "#include <string>\n"
       << "#include <vector>\n"
       << "#include <algorithm>\n\n"
       << "// Encapsulates student evaluation records safely\n"
       << "class SubmissionProcessor {\n"
       << "private:\n"
       << "    std::vector<int> scores_;\n"
       << "    std::string moduleName_;\n"
       << "    bool initialized_;\n"
       << "public:\n"
       << "    explicit SubmissionProcessor(const std::string& name)\n"
       << "        : moduleName_(name), initialized_(true) {}\n\n"
       << "    // Adds a validated score within [0, 100]\n"
       << "    void addScore(int score) {\n"
       << "        if (score < 0) score = 0;\n"
       << "        if (score > 100) score = 100;\n"
       << "        scores_.push_back(score);\n"
       << "    }\n\n"
       << "    // Computes arithmetic mean across recorded scores\n"
       << "    double computeMean() const {\n"
       << "        if (scores_.empty()) return 0.0;\n"
       << "        long sum = 0;\n"
       << "        for (int s : scores_) sum += s;\n"
       << "        return static_cast<double>(sum) / scores_.size();\n"
       << "    }\n\n"
       << "    // Finds peak score using standard algorithm\n"
       << "    int getPeakScore() const {\n"
       << "        if (scores_.empty()) return 0;\n"
       << "        return *std::max_element(scores_.begin(), scores_.end());\n"
       << "    }\n\n"
       << "    // Returns active submission count\n"
       << "    size_t count() const { return scores_.size(); }\n"
       << "    const std::string& name() const { return moduleName_; }\n";

    if (version >= 2) {
        ss << "    // v2 addition: reset stored metrics cleanly\n"
           << "    void reset() { scores_.clear(); }\n";
    }
    if (version >= 3) {
        ss << "    // v3 addition: check initialization status\n"
           << "    bool isReady() const { return initialized_; }\n";
    }
    if (version >= 4) {
        ss << "    // v4 addition: print summary line to stdout\n"
           << "    void printSummary() const {\n"
           << "        std::cout << moduleName_ << \": mean=\" << computeMean() << \"\\n\";\n"
           << "    }\n";
    }
    if (version >= 5) {
        ss << "    // v5 addition: count passing scores >= 60\n"
           << "    int countPassing() const {\n"
           << "        return static_cast<int>(std::count_if(scores_.begin(), scores_.end(),\n"
           << "            [](int x) { return x >= 60; }));\n"
           << "    }\n";
    }
    if (version >= 6) {
        ss << "    // v6 addition: compute minimum recorded score\n"
           << "    int getMinimumScore() const {\n"
           << "        if (scores_.empty()) return 0;\n"
           << "        return *std::min_element(scores_.begin(), scores_.end());\n"
           << "    }\n";
    }

    ss << "};\n\n"
       << "// Helper verifying batch validity\n"
       << "bool validateBatchSize(size_t count) {\n"
       << "    return count > 0 && count <= 1000;\n"
       << "}\n";
    return ss.str();
}

std::string makeLeakySampleCpp() {
    return
        "#include <cstdio>\n"
        "#include <cstring>\n"
        "using namespace std;\n"
        "class helperNode {\n"
        "public:\n"
        "    char buf[32];\n"
        "    void copyUnsafe(const char* src) {\n"
        "        strcpy(buf, src);\n"
        "        if (strlen(buf) > 5) {\n"
        "            if (buf[0] == 'A') {\n"
        "                if (buf[1] == 'B') {\n"
        "                    if (buf[2] == 'C') {\n"
        "                        if (buf[3] == 'D') {\n"
        "                            printf(\"Matched deep branch!\\n\");\n"
        "                        }\n"
        "                    }\n"
        "                }\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "};\n";
}
} // namespace

bool DemoDataSeeder::seedIfEmpty(
    user::UserManager& userMgr,
    codesentry::CodeAnalyzer& codeAnalyzer,
    algopro::AlgorithmAnalyzer& algoAnalyzer,
    codevault::CodeVault& codeVault,
    collaboration::TeamManager& teamMgr,
    collaboration::TaskManager& taskMgr,
    assessment::AssessmentEngine& assessmentEngine) {

    if (userMgr.getUserCount() > 0) {
        return false;
    }

    // 1. Seed Users (passwords securely salted + SHA-256 hashed)
    userMgr.registerDeveloper("nagesh", "Nagesh Kishor Patthe", "nagesh@vit.edu", "DevCollab2026", "C++17", "Distributed Systems & OOP");
    userMgr.registerDeveloper("shantanu", "Shantanu Shokin Patil", "shantanu@vit.edu", "DevCollab2026", "C++17", "Version Control & Storage");
    userMgr.registerStudent("jagdish", "Jagdish Prakash Patole", "jagdish@vit.edu", "DevCollab2026", "VIT Pune", 3);
    userMgr.registerDeveloper("kunal", "Kunal Sanjay Rahangdale", "kunal@vit.edu", "DevCollab2026", "C++17", "Architecture & Algorithms");
    userMgr.registerAdmin("admin", "Dr. Sachin Jadhav", "sachin.jadhav@vit.edu", "Admin2026", "Computer Engineering");

    // 2. Seed Technical Skills
    userMgr.updateSkill("nagesh", "C++17", 9);
    userMgr.updateSkill("nagesh", "DSA", 9);
    userMgr.updateSkill("nagesh", "OOP", 9);
    userMgr.updateSkill("nagesh", "DBMS", 8);

    userMgr.updateSkill("shantanu", "C++17", 8);
    userMgr.updateSkill("shantanu", "FileHandling", 8);
    userMgr.updateSkill("shantanu", "Git", 8);

    userMgr.updateSkill("jagdish", "C++", 7);
    userMgr.updateSkill("jagdish", "Algorithms", 7);
    userMgr.updateSkill("jagdish", "Testing", 8);

    userMgr.updateSkill("kunal", "C++17", 9);
    userMgr.updateSkill("kunal", "SystemDesign", 8);
    userMgr.updateSkill("kunal", "OOP", 9);

    // 3. Seed CodeSentry Real Submissions
    std::string cleanV6 = makeCleanSampleCpp(6);
    codeAnalyzer.analyze(cleanV6, "nagesh", "SubmissionProcessor.cpp");
    codeAnalyzer.analyze(makeCleanSampleCpp(4), "kunal", "CoreModule.cpp");
    codeAnalyzer.analyze(makeCleanSampleCpp(3), "shantanu", "StorageHelper.cpp");
    codeAnalyzer.analyze(makeLeakySampleCpp(), "jagdish", "LegacyInputParser.cpp");

    // 4. Seed AlgoPro Real Timed Benchmarks
    algoAnalyzer.evaluateAlgorithm(algopro::AlgorithmType::MERGE_SORT, "nagesh");
    algoAnalyzer.evaluateAlgorithm(algopro::AlgorithmType::BINARY_SEARCH, "kunal");
    algoAnalyzer.evaluateAlgorithm(algopro::AlgorithmType::BFS, "shantanu");
    algoAnalyzer.evaluateAlgorithm(algopro::AlgorithmType::BUBBLE_SORT, "jagdish");

    // 5. Seed CodeVault 6 Incremental Versions -> Real >60% LCS Delta Compression
    codeVault.commitVersion("DevCollabCore", "kunal", "v1: Initial SubmissionProcessor baseline", makeCleanSampleCpp(1));
    codeVault.commitVersion("DevCollabCore", "nagesh", "v2: Add reset() cleanup method", makeCleanSampleCpp(2));
    codeVault.commitVersion("DevCollabCore", "shantanu", "v3: Add isReady() state check", makeCleanSampleCpp(3));
    codeVault.commitVersion("DevCollabCore", "nagesh", "v4: Add printSummary() helper", makeCleanSampleCpp(4));
    codeVault.commitVersion("DevCollabCore", "kunal", "v5: Add countPassing() threshold metric", makeCleanSampleCpp(5));
    codeVault.commitVersion("DevCollabCore", "shantanu", "v6: Add getMinimumScore() query", cleanV6);

    // 6. Seed Collaboration Team & Tasks (Group SY06)
    auto team = teamMgr.createTeam("Group SY06", "DevCollab Pro 2.0", "kunal");
    teamMgr.addMember(team->getTeamId(), "shantanu", "CodeVault & Storage");
    teamMgr.addMember(team->getTeamId(), "jagdish", "QA & Benchmarking");
    teamMgr.addMember(team->getTeamId(), "nagesh", "Assessment & Ranking");

    auto t1 = taskMgr.assignTask(team->getTeamId(), "Implement OOP User & Auth Hierarchy", "kunal", 3);
    taskMgr.updateTaskStatus(t1->getTaskId(), collaboration::TaskStatus::COMPLETED);
    taskMgr.recordPeerReview(t1->getTaskId());
    taskMgr.recordPeerReview(t1->getTaskId());

    auto t2 = taskMgr.assignTask(team->getTeamId(), "Build LCS Delta Compressor & Reconstructor", "shantanu", 3);
    taskMgr.updateTaskStatus(t2->getTaskId(), collaboration::TaskStatus::COMPLETED);
    taskMgr.recordPeerReview(t2->getTaskId());
    taskMgr.recordPeerReview(t2->getTaskId());

    auto t3 = taskMgr.assignTask(team->getTeamId(), "Build Assessment Engine & Ranking Views", "nagesh", 3);
    taskMgr.updateTaskStatus(t3->getTaskId(), collaboration::TaskStatus::COMPLETED);
    taskMgr.recordPeerReview(t3->getTaskId());
    taskMgr.recordPeerReview(t3->getTaskId());

    auto t4 = taskMgr.assignTask(team->getTeamId(), "Run AlgoPro Comparison & Legacy Audit", "jagdish", 2);
    taskMgr.updateTaskStatus(t4->getTaskId(), collaboration::TaskStatus::COMPLETED);
    taskMgr.recordPeerReview(t4->getTaskId());

    auto t5 = taskMgr.assignTask(team->getTeamId(), "Add Multi-File Batch Export Automation", "jagdish", 2);
    taskMgr.updateTaskStatus(t5->getTaskId(), collaboration::TaskStatus::IN_PROGRESS);

    // 7. Compute & Persist Initial Assessments
    assessmentEngine.rankAllDevelopers(
        userMgr.getAllUsers(), codeAnalyzer, algoAnalyzer, taskMgr, codeVault);

    return true;
}

} // namespace devcollab::utils
