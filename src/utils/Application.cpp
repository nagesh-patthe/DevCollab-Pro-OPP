#include "utils/Application.hpp"
#include "analytics/AnalyticsDashboard.hpp"
#include "analytics/ReportGenerator.hpp"
#include "utils/AppException.hpp"
#include "utils/ConsoleUI.hpp"
#include "utils/DemoDataSeeder.hpp"
#include "utils/FileSystemHelper.hpp"

#include <iostream>
#include <vector>

namespace devcollab::utils {

DevCollabApp::DevCollabApp(const std::string& dataRoot)
    : dataRoot_(dataRoot),
      userMgr_(dataRoot + "/users.dat"),
      authMgr_(userMgr_),
      codeAnalyzer_(dataRoot + "/code_reports.dat"),
      algoAnalyzer_(dataRoot + "/algo_reports.dat"),
      codeVault_(dataRoot + "/codevault"),
      teamMgr_(userMgr_, dataRoot + "/teams.dat"),
      taskMgr_(dataRoot + "/tasks.dat"),
      assessmentEngine_(dataRoot + "/assessments.dat", dataRoot + "/settings.cfg") {

    FileSystemHelper::ensureDirectory(dataRoot_ + "/backups");
    FileSystemHelper::ensureDirectory(dataRoot_ + "/exports");

    if (DemoDataSeeder::seedIfEmpty(userMgr_, codeAnalyzer_, algoAnalyzer_,
                                    codeVault_, teamMgr_, taskMgr_, assessmentEngine_)) {
        ConsoleUI::printStatus("INIT", "Loaded verified Group SY06 demonstration dataset into '" + dataRoot_ + "/'.");
    }
}

std::string DevCollabApp::activeUsernameOrPrompt() const {
    if (authMgr_.isLoggedIn()) {
        return authMgr_.getCurrentUser()->getUsername();
    }
    return ConsoleUI::promptLine("Enter username (e.g., nagesh): ");
}

void DevCollabApp::run() {
    ConsoleUI::printBanner();

    while (true) {
        std::string sessionStatus = authMgr_.isLoggedIn()
            ? ("Logged in as @" + authMgr_.getCurrentUser()->getUsername() +
               " [" + authMgr_.getCurrentUser()->getRoleName() + "]")
            : "Guest Session (Use Menu 1 to Login or Register)";

        std::cout << "\n=============================================\n"
                  << "             DEVCOLLAB PRO 2.0\n"
                  << " Intelligent Developer Assessment Platform\n"
                  << "=============================================\n"
                  << "  Status: " << sessionStatus << "\n\n"
                  << "  1. User Management\n"
                  << "  2. CodeSentry - Code Quality Analysis\n"
                  << "  3. AlgoPro - Algorithm Assessment\n"
                  << "  4. CodeVault - Version Management\n"
                  << "  5. Team Collaboration\n"
                  << "  6. Intelligent Assessment\n"
                  << "  7. Analytics Dashboard\n"
                  << "  8. SDG Impact Reports\n"
                  << "  9. Settings\n"
                  << "  0. Exit\n\n"
                  << "=============================================\n";

        int choice = ConsoleUI::promptInt("Select option [0-9]: ", 0, 9, 0);
        if (choice == 0) {
            ConsoleUI::printStatus("EXIT", "All repositories persisted safely. Goodbye!");
            break;
        }

        try {
            switch (choice) {
                case 1: handleUserManagement(); break;
                case 2: handleCodeSentry(); break;
                case 3: handleAlgoPro(); break;
                case 4: handleCodeVault(); break;
                case 5: handleTeamCollaboration(); break;
                case 6: handleIntelligentAssessment(); break;
                case 7: handleAnalyticsDashboard(); break;
                case 8: handleSDGReports(); break;
                case 9: handleSettings(); break;
                default: break;
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.getErrorCode() + ": " + ex.what());
        } catch (const std::exception& ex) {
            ConsoleUI::printError(std::string("Unexpected error: ") + ex.what());
        }
    }
}

void DevCollabApp::handleUserManagement() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 1: USER MANAGEMENT & AUTHENTICATION");
        std::cout << "  1. Register Account (Student / Developer / Admin)\n"
                  << "  2. Login\n"
                  << "  3. Logout\n"
                  << "  4. View Current Profile / Search User\n"
                  << "  5. Update Profile & Add Technical Skill\n"
                  << "  6. List All Registered Users\n"
                  << "  7. Delete User Account (Requires Confirmation)\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-7]: ", 0, 7, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                std::cout << "  Role: 1=Student, 2=Developer, 3=Admin\n";
                int role = ConsoleUI::promptInt("Select role [1-3]: ", 1, 3, 2);
                std::string uname = ConsoleUI::promptLine("Username (3-32 chars): ");
                std::string fname = ConsoleUI::promptLine("Full Name: ");
                std::string email = ConsoleUI::promptLine("Email: ");
                std::string pass = ConsoleUI::promptLine("Password (min 6 chars, letters + digits): ");

                std::shared_ptr<user::User> created;
                if (role == 1) {
                    std::string inst = ConsoleUI::promptLine("Institution [VIT Pune]: ");
                    if (inst.empty()) inst = "VIT Pune";
                    int sem = ConsoleUI::promptInt("Semester [1-8]: ", 1, 8, 3);
                    created = userMgr_.registerStudent(uname, fname, email, pass, inst, sem);
                } else if (role == 3) {
                    std::string dept = ConsoleUI::promptLine("Department [Computer Engineering]: ");
                    if (dept.empty()) dept = "Computer Engineering";
                    created = userMgr_.registerAdmin(uname, fname, email, pass, dept);
                } else {
                    std::string lang = ConsoleUI::promptLine("Primary Language [C++17]: ");
                    if (lang.empty()) lang = "C++17";
                    std::string spec = ConsoleUI::promptLine("Specialization [Systems & OOP]: ");
                    if (spec.empty()) spec = "Systems & OOP";
                    created = userMgr_.registerDeveloper(uname, fname, email, pass, lang, spec);
                }
                ConsoleUI::printStatus("OK", "Registered " + created->getRoleName() +
                                       " #" + std::to_string(created->getUserId()) + " (@" + created->getUsername() + ") with salted SHA-256 hash.");
            } else if (ch == 2) {
                std::string uname = ConsoleUI::promptLine("Username: ");
                std::string pass = ConsoleUI::promptLine("Password: ");
                auto u = authMgr_.login(uname, pass);
                ConsoleUI::printStatus("LOGIN", "Welcome, " + u->getFullName() + " [" + u->getRoleName() + "]");
            } else if (ch == 3) {
                authMgr_.logout();
                ConsoleUI::printStatus("LOGOUT", "Session closed.");
            } else if (ch == 4) {
                std::string uname = activeUsernameOrPrompt();
                auto u = userMgr_.findByUsername(uname);
                if (!u) ConsoleUI::printError("User not found.");
                else u->displayProfile(std::cout);
            } else if (ch == 5) {
                std::string uname = activeUsernameOrPrompt();
                std::string fname = ConsoleUI::promptLine("New Full Name (leave blank to keep): ");
                std::string email = ConsoleUI::promptLine("New Email (leave blank to keep): ");
                userMgr_.updateProfile(uname, fname, email);
                std::string skill = ConsoleUI::promptLine("Add/Update Skill Name (or blank to skip): ");
                if (!skill.empty()) {
                    int lvl = ConsoleUI::promptInt("Proficiency [1-10]: ", 1, 10, 7);
                    userMgr_.updateSkill(uname, skill, lvl);
                }
                ConsoleUI::printStatus("OK", "Profile updated and persisted.");
            } else if (ch == 6) {
                std::vector<std::vector<std::string>> rows;
                for (const auto& u : userMgr_.getAllUsers()) {
                    rows.push_back({
                        std::to_string(u->getUserId()),
                        u->getUsername(),
                        u->getFullName(),
                        u->getRoleName(),
                        u->getEmail()
                    });
                }
                ConsoleUI::printTable({"ID", "Username", "Full Name", "Role", "Email"}, rows, {6, 12, 24, 10, 22});
            } else if (ch == 7) {
                std::string uname = ConsoleUI::promptLine("Username to delete: ");
                if (ConsoleUI::confirmAction("Permanently delete user @" + uname + "?")) {
                    if (authMgr_.isLoggedIn() && authMgr_.getCurrentUser()->getUsername() == uname) {
                        authMgr_.logout();
                    }
                    if (userMgr_.deleteUser(uname)) ConsoleUI::printStatus("DELETED", "Account removed.");
                    else ConsoleUI::printError("User not found.");
                }
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

void DevCollabApp::handleCodeSentry() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 2: CODESENTRY - CODE QUALITY ANALYSIS");
        std::cout << "  1. Submit & Analyze Source Code (Direct Input)\n"
                  << "  2. Analyze Source File From Disk\n"
                  << "  3. View Code Quality Reports History\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-3]: ", 0, 3, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                std::string author = activeUsernameOrPrompt();
                std::string fname = ConsoleUI::promptLine("Filename [module.cpp]: ");
                if (fname.empty()) fname = "module.cpp";
                std::string code = ConsoleUI::promptMultilineCode("END");
                auto rpt = codeAnalyzer_.analyze(code, author, fname);
                rpt.printDetailedReport(std::cout);
            } else if (ch == 2) {
                std::string author = activeUsernameOrPrompt();
                std::string path = ConsoleUI::promptLine("File path (e.g., src/main.cpp): ");
                auto rpt = codeAnalyzer_.analyzeFile(path, author);
                rpt.printDetailedReport(std::cout);
            } else if (ch == 3) {
                const auto& rpts = codeAnalyzer_.getAllReports();
                std::vector<std::vector<std::string>> rows;
                for (const auto& r : rpts) {
                    rows.push_back({
                        std::to_string(r->getReportId()),
                        "@" + r->getAuthorUsername(),
                        r->getFilename(),
                        std::to_string(r->getMetrics().codeLines),
                        ConsoleUI::formatDouble(r->getTotalQualityScore(), 1),
                        r->getGrade()
                    });
                }
                ConsoleUI::printTable({"ID", "Author", "Filename", "LOC", "Score", "Grade"}, rows, {6, 12, 22, 6, 8, 18});
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

void DevCollabApp::handleAlgoPro() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 3: ALGOPRO - ALGORITHM PERFORMANCE ANALYSIS");
        std::cout << "  1. Benchmark Standard Algorithm (Real Timed Suite)\n"
                  << "  2. Compare All Sorting Algorithms Side-by-Side\n"
                  << "  3. Inspect Custom Snippet Heuristic (Declared Complexity + Nesting)\n"
                  << "  4. View Algorithm Benchmark History\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-4]: ", 0, 4, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                auto cat = algopro::Algorithm::getCatalog();
                for (size_t i = 0; i < cat.size(); ++i) {
                    std::cout << "    " << (i + 1) << ". " << cat[i].getName()
                              << " [" << cat[i].getCategoryName() << "]\n";
                }
                int idx = ConsoleUI::promptInt("Select algorithm [1-9]: ", 1, static_cast<int>(cat.size()), 6);
                std::string author = activeUsernameOrPrompt();
                auto rpt = algoAnalyzer_.evaluateAlgorithm(algopro::Algorithm::parseType(idx), author);
                rpt.printReport(std::cout);
            } else if (ch == 2) {
                std::string author = activeUsernameOrPrompt();
                std::vector<algopro::AlgorithmType> sorts = {
                    algopro::AlgorithmType::BUBBLE_SORT,
                    algopro::AlgorithmType::SELECTION_SORT,
                    algopro::AlgorithmType::INSERTION_SORT,
                    algopro::AlgorithmType::MERGE_SORT,
                    algopro::AlgorithmType::QUICK_SORT
                };
                std::vector<std::vector<std::string>> rows;
                for (auto st : sorts) {
                    auto rpt = algoAnalyzer_.evaluateAlgorithm(st, author);
                    const auto& lastPt = rpt.getPoints().back();
                    rows.push_back({
                        rpt.getAlgorithmName(),
                        rpt.getAverageTime(),
                        rpt.getWorstTime(),
                        ConsoleUI::formatDouble(lastPt.averageCaseUs, 1) + " us",
                        ConsoleUI::formatDouble(lastPt.worstCaseUs, 1) + " us",
                        ConsoleUI::formatDouble(rpt.getEfficiencyScore(), 1)
                    });
                }
                ConsoleUI::printTable(
                    {"Algorithm", "Avg Big-O", "Worst Big-O", "Avg(N=1200)", "Worst(N=1200)", "Score"},
                    rows,
                    {16, 11, 11, 13, 14, 7}
                );
            } else if (ch == 3) {
                std::string decl = ConsoleUI::promptLine("Declared complexity (e.g., O(n log n)): ");
                std::string code = ConsoleUI::promptMultilineCode("END");
                auto res = algoAnalyzer_.evaluateCustomCode(code, decl);
                std::cout << "  Declared Complexity : " << res.declaredComplexity << "\n"
                          << "  Max Loop Nesting    : " << res.maxLoopNesting << "\n"
                          << "  Recursion Detected  : " << (res.recursionDetected ? "Yes" : "No") << "\n"
                          << "  Heuristic Estimate  : " << res.heuristicEstimate << "\n"
                          << "  Note                : " << res.disclaimer << "\n";
            } else if (ch == 4) {
                std::vector<std::vector<std::string>> rows;
                for (const auto& r : algoAnalyzer_.getAllReports()) {
                    rows.push_back({
                        std::to_string(r->getReportId()),
                        "@" + r->getAuthorUsername(),
                        r->getAlgorithmName(),
                        r->getWorstTime(),
                        ConsoleUI::formatDouble(r->getEfficiencyScore(), 1)
                    });
                }
                ConsoleUI::printTable({"ID", "Author", "Algorithm", "Worst Case", "Score"}, rows, {6, 12, 24, 14, 8});
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

void DevCollabApp::handleCodeVault() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 4: CODEVAULT - VERSION MANAGEMENT & GREEN IT DELTA COMPRESSION");
        std::cout << "  1. Commit New Code Version (Auto Delta Compression)\n"
                  << "  2. View Repository Version History\n"
                  << "  3. Restore & Verify Version (SHA-256 Reconstruct)\n"
                  << "  4. Compare Two Versions (Line Diff)\n"
                  << "  5. View Storage Optimization & Compression Report (SDG 12)\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-5]: ", 0, 5, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                std::string repo = ConsoleUI::promptLine("Repository name [DevCollabCore]: ");
                if (repo.empty()) repo = "DevCollabCore";
                std::string author = activeUsernameOrPrompt();
                std::string msg = ConsoleUI::promptLine("Commit message: ");
                std::string code = ConsoleUI::promptMultilineCode("END");
                auto v = codeVault_.commitVersion(repo, author, msg, code);
                ConsoleUI::printStatus("COMMITTED", "Saved v" + std::to_string(v.getVersionNumber()) +
                                       " (" + (v.isBaseline() ? "Full Baseline" : "LCS Delta Patch") + "): raw=" +
                                       std::to_string(v.getRawBytes()) + "B, stored=" +
                                       std::to_string(v.getStoredBytes()) + "B (" +
                                       ConsoleUI::formatDouble(v.getVersionSavingsPct(), 1) + "% saved)");
            } else if (ch == 2) {
                auto repos = codeVault_.getManager().listRepositories();
                if (repos.empty()) {
                    ConsoleUI::printWarning("No repositories found.");
                    continue;
                }
                std::cout << "  Available repositories: ";
                for (size_t i = 0; i < repos.size(); ++i) std::cout << (i > 0 ? ", " : "") << repos[i];
                std::cout << "\n";
                std::string repo = ConsoleUI::promptLine("Repository name [" + repos.front() + "]: ");
                if (repo.empty()) repo = repos.front();

                auto hist = codeVault_.getManager().getHistory(repo);
                std::vector<std::vector<std::string>> rows;
                for (const auto& v : hist) {
                    rows.push_back({
                        "v" + std::to_string(v.getVersionNumber()),
                        "@" + v.getAuthor(),
                        v.isBaseline() ? "Baseline" : "DeltaPatch",
                        std::to_string(v.getRawBytes()) + " B",
                        std::to_string(v.getStoredBytes()) + " B",
                        ConsoleUI::formatDouble(v.getVersionSavingsPct(), 1) + "%",
                        v.getCommitMessage()
                    });
                }
                ConsoleUI::printTable({"Ver", "Author", "Storage", "Raw", "Stored", "Saved", "Message"},
                                     rows, {5, 10, 10, 8, 8, 8, 42});
            } else if (ch == 3) {
                std::string repo = ConsoleUI::promptLine("Repository name [DevCollabCore]: ");
                if (repo.empty()) repo = "DevCollabCore";
                int ver = ConsoleUI::promptInt("Version number to restore: ", 1, 1000, 1);
                std::string content = codeVault_.restore(repo, ver);
                ConsoleUI::printStatus("VERIFIED", "SHA-256 matched! Reconstructed " +
                                       std::to_string(content.size()) + " bytes for v" + std::to_string(ver));
                std::cout << "  --- Begin Preview (first 350 chars) ---\n"
                          << content.substr(0, 350) << "\n  --- End Preview ---\n";
            } else if (ch == 4) {
                std::string repo = ConsoleUI::promptLine("Repository name [DevCollabCore]: ");
                if (repo.empty()) repo = "DevCollabCore";
                int vA = ConsoleUI::promptInt("Base version number: ", 1, 1000, 1);
                int vB = ConsoleUI::promptInt("Target version number: ", 1, 1000, 2);
                auto diffRes = codeVault_.diff(repo, vA, vB);
                codevault::VersionComparator::printComparison(diffRes);
            } else if (ch == 5) {
                std::string repo = ConsoleUI::promptLine("Repository name (blank for ALL): ");
                codeVault_.printStorageReport(repo, std::cout);
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

void DevCollabApp::handleTeamCollaboration() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 5: TEAM COLLABORATION & CONTRIBUTION TRACKING");
        std::cout << "  1. Create Team\n"
                  << "  2. Add / Remove Team Member\n"
                  << "  3. Assign Task\n"
                  << "  4. Update Task Status & Record Peer Review\n"
                  << "  5. View Team Productivity & Contribution Report (SDG 8)\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-5]: ", 0, 5, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                std::string name = ConsoleUI::promptLine("Team Name: ");
                std::string proj = ConsoleUI::promptLine("Project Title: ");
                std::string lead = activeUsernameOrPrompt();
                auto t = teamMgr_.createTeam(name, proj, lead);
                ConsoleUI::printStatus("OK", "Created Team #" + std::to_string(t->getTeamId()) + " (" + t->getTeamName() + ")");
            } else if (ch == 2) {
                int tid = ConsoleUI::promptInt("Team ID (e.g., 5001): ", 1, 100000, 5001);
                std::cout << "  1. Add Member   2. Remove Member\n";
                int op = ConsoleUI::promptInt("Select [1-2]: ", 1, 2, 1);
                std::string uname = ConsoleUI::promptLine("Username: ");
                if (op == 1) {
                    std::string role = ConsoleUI::promptLine("Role in team: ");
                    teamMgr_.addMember(tid, uname, role);
                    ConsoleUI::printStatus("OK", "Added @" + uname + " to Team #" + std::to_string(tid));
                } else {
                    if (ConsoleUI::confirmAction("Remove @" + uname + " from Team #" + std::to_string(tid) + "?")) {
                        teamMgr_.removeMember(tid, uname);
                        ConsoleUI::printStatus("OK", "Removed @" + uname);
                    }
                }
            } else if (ch == 3) {
                int tid = ConsoleUI::promptInt("Team ID (e.g., 5001): ", 1, 100000, 5001);
                std::string title = ConsoleUI::promptLine("Task Title: ");
                std::string assignee = ConsoleUI::promptLine("Assignee Username: ");
                int comp = ConsoleUI::promptInt("Complexity Weight [1=Low, 2=Med, 3=High]: ", 1, 3, 2);
                auto task = taskMgr_.assignTask(tid, title, assignee, comp);
                ConsoleUI::printStatus("OK", "Assigned Task #" + std::to_string(task->getTaskId()));
            } else if (ch == 4) {
                int tid = ConsoleUI::promptInt("Team ID to view tasks [5001]: ", 1, 100000, 5001);
                auto tasks = taskMgr_.getTasksByTeam(tid);
                std::vector<std::vector<std::string>> rows;
                for (const auto& t : tasks) {
                    rows.push_back({
                        std::to_string(t->getTaskId()),
                        t->getTitle(),
                        "@" + t->getAssignedUsername(),
                        "W=" + std::to_string(t->getComplexity()),
                        t->getStatusString(),
                        std::to_string(t->getReviewCount())
                    });
                }
                ConsoleUI::printTable({"ID", "Title", "Assignee", "Wt", "Status", "Rev"}, rows, {6, 32, 12, 5, 13, 4});
                int taskId = ConsoleUI::promptInt("Task ID to update (0 to cancel): ", 0, 100000, 0);
                if (taskId > 0) {
                    std::cout << "  New Status: 1=PENDING, 2=IN_PROGRESS, 3=COMPLETED, 4=+1 Peer Review\n";
                    int st = ConsoleUI::promptInt("Action [1-4]: ", 1, 4, 3);
                    if (st == 1) taskMgr_.updateTaskStatus(taskId, collaboration::TaskStatus::PENDING);
                    else if (st == 2) taskMgr_.updateTaskStatus(taskId, collaboration::TaskStatus::IN_PROGRESS);
                    else if (st == 3) taskMgr_.updateTaskStatus(taskId, collaboration::TaskStatus::COMPLETED);
                    else taskMgr_.recordPeerReview(taskId);
                    ConsoleUI::printStatus("OK", "Task #" + std::to_string(taskId) + " updated.");
                }
            } else if (ch == 5) {
                const auto& teams = teamMgr_.getAllTeams();
                if (teams.empty()) {
                    ConsoleUI::printWarning("No teams exist yet.");
                    continue;
                }
                for (const auto& t : teams) {
                    auto rpt = collaboration::ContributionTracker::evaluateTeam(
                        *t, taskMgr_, codeAnalyzer_, codeVault_);
                    collaboration::ContributionTracker::printTeamReport(rpt, std::cout);
                }
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

void DevCollabApp::handleIntelligentAssessment() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 6: INTELLIGENT ASSESSMENT ENGINE");
        std::cout << "  1. Evaluate Individual Developer (Explainable Scorecard + SDG 4 Feedback)\n"
                  << "  2. Rank All Developers (Leaderboard & Operator Comparison)\n"
                  << "  3. Compare Two Developers Side-by-Side\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-3]: ", 0, 3, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                std::string uname = activeUsernameOrPrompt();
                auto u = userMgr_.findByUsername(uname);
                if (!u) {
                    ConsoleUI::printError("User not found: @" + uname);
                    continue;
                }
                assessment::AssessmentContext ctx{u, &codeAnalyzer_, &algoAnalyzer_, &taskMgr_, &codeVault_};
                auto score = assessmentEngine_.evaluateDeveloper(ctx);
                score.printScorecard(std::cout);
            } else if (ch == 2) {
                auto ranked = assessmentEngine_.rankAllDevelopers(
                    userMgr_.getAllUsers(), codeAnalyzer_, algoAnalyzer_, taskMgr_, codeVault_);
                std::vector<std::vector<std::string>> rows;
                int rank = 1;
                for (const auto& ds : ranked) {
                    rows.push_back({
                        "#" + std::to_string(rank++),
                        "@" + ds.getUsername(),
                        ds.getFullName(),
                        ConsoleUI::formatDouble(ds.getTotalWeightedScore(), 2),
                        ds.getPerformanceBand()
                    });
                }
                ConsoleUI::printTable({"Rank", "Username", "Name", "Total", "Performance Band"}, rows, {6, 12, 24, 9, 23});
            } else if (ch == 3) {
                std::string u1 = ConsoleUI::promptLine("First developer username: ");
                std::string u2 = ConsoleUI::promptLine("Second developer username: ");
                auto p1 = userMgr_.findByUsername(u1);
                auto p2 = userMgr_.findByUsername(u2);
                if (!p1 || !p2) {
                    ConsoleUI::printError("Both usernames must exist.");
                    continue;
                }
                auto s1 = assessmentEngine_.evaluateDeveloper({p1, &codeAnalyzer_, &algoAnalyzer_, &taskMgr_, &codeVault_});
                auto s2 = assessmentEngine_.evaluateDeveloper({p2, &codeAnalyzer_, &algoAnalyzer_, &taskMgr_, &codeVault_});
                std::cout << "\n  1) " << s1 << "\n  2) " << s2 << "\n";
                auto pairCombined = s1 + s2;
                std::cout << "  Pair Mean (operator+): " << ConsoleUI::formatDouble(pairCombined.getTotalWeightedScore(), 2) << "/100\n";
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

void DevCollabApp::handleAnalyticsDashboard() {
    auto snap = analytics::StatisticsManager::computeSnapshot(
        userMgr_, codeAnalyzer_, algoAnalyzer_, codeVault_, teamMgr_, taskMgr_, assessmentEngine_);
    analytics::AnalyticsDashboard::displayOverview(snap, std::cout);

    std::cout << "\n  Export Options: 1=Export TXT Summary, 2=Export CSV Summary, 0=Return\n";
    int ch = ConsoleUI::promptInt("Choice [0-2]: ", 0, 2, 0);
    if (ch == 1 || ch == 2) {
        auto fmt = (ch == 2) ? analytics::ExportFormat::CSV : analytics::ExportFormat::TXT;
        std::string p1 = analytics::ReportGenerator::exportCodeQualitySummary(codeAnalyzer_, fmt, dataRoot_ + "/exports");
        std::string p2 = analytics::ReportGenerator::exportAlgorithmSummary(algoAnalyzer_, fmt, dataRoot_ + "/exports");
        std::string p3 = analytics::ReportGenerator::exportStorageAndSDGReport(snap, fmt, dataRoot_ + "/exports");
        if (!snap.topDevelopers.empty()) {
            analytics::ReportGenerator::exportDeveloperReport(snap.topDevelopers.front(), fmt, dataRoot_ + "/exports");
        }
        if (!snap.teamReports.empty()) {
            analytics::ReportGenerator::exportTeamReport(snap.teamReports.front(), fmt, dataRoot_ + "/exports");
        }
        ConsoleUI::printStatus("EXPORTED", "Saved reports into '" + dataRoot_ + "/exports/':");
        std::cout << "    - " << p1 << "\n    - " << p2 << "\n    - " << p3 << "\n";
    }
}

void DevCollabApp::handleSDGReports() {
    auto snap = analytics::StatisticsManager::computeSnapshot(
        userMgr_, codeAnalyzer_, algoAnalyzer_, codeVault_, teamMgr_, taskMgr_, assessmentEngine_);
    analytics::AnalyticsDashboard::displaySDGImpactReport(snap, std::cout);

    if (ConsoleUI::confirmAction("Export SDG Impact Report to TXT & CSV files?")) {
        std::string txtPath = analytics::ReportGenerator::exportStorageAndSDGReport(
            snap, analytics::ExportFormat::TXT, dataRoot_ + "/exports");
        std::string csvPath = analytics::ReportGenerator::exportStorageAndSDGReport(
            snap, analytics::ExportFormat::CSV, dataRoot_ + "/exports");
        ConsoleUI::printStatus("EXPORTED", "Saved:\n    " + txtPath + "\n    " + csvPath);
    }
}

void DevCollabApp::handleSettings() {
    while (true) {
        ConsoleUI::printSectionHeader("MODULE 9: SETTINGS & DATA RECOVERY");
        const auto& w = assessmentEngine_.getWeights();
        std::cout << "  Current Assessment Weights (Must Sum to 100%):\n"
                  << "    Code Quality         : " << w.codeQuality << "%\n"
                  << "    Algorithm Efficiency : " << w.algorithmEfficiency << "%\n"
                  << "    Technical Skills     : " << w.technicalSkills << "%\n"
                  << "    Contribution         : " << w.contribution << "%\n"
                  << "    Consistency          : " << w.consistency << "%\n\n"
                  << "  1. Configure Custom Assessment Weights\n"
                  << "  2. Reset Weights to Defaults (30/25/20/15/10)\n"
                  << "  3. Create Timestamped Data Backup Snapshot\n"
                  << "  0. Back to Main Menu\n";

        int ch = ConsoleUI::promptInt("Choice [0-3]: ", 0, 3, 0);
        if (ch == 0) break;

        try {
            if (ch == 1) {
                assessment::AssessmentWeights nw;
                nw.codeQuality = ConsoleUI::promptDouble("Code Quality %: ", 0.0, 100.0);
                nw.algorithmEfficiency = ConsoleUI::promptDouble("Algorithm Efficiency %: ", 0.0, 100.0);
                nw.technicalSkills = ConsoleUI::promptDouble("Technical Skills %: ", 0.0, 100.0);
                nw.contribution = ConsoleUI::promptDouble("Contribution %: ", 0.0, 100.0);
                nw.consistency = ConsoleUI::promptDouble("Consistency %: ", 0.0, 100.0);
                assessmentEngine_.setWeights(nw);
                ConsoleUI::printStatus("SAVED", "Updated assessment weights.");
            } else if (ch == 2) {
                assessmentEngine_.resetDefaultWeights();
                ConsoleUI::printStatus("RESET", "Restored default 30/25/20/15/10 weights.");
            } else if (ch == 3) {
                std::string stamp = FileSystemHelper::sanitizeFilename(FileSystemHelper::getCurrentTimestamp());
                std::string bakDir = dataRoot_ + "/backups/snapshot_" + stamp;
                FileSystemHelper::ensureDirectory(bakDir);
                for (const auto& f : FileSystemHelper::listFiles(dataRoot_, ".dat")) {
                    size_t sl = f.find_last_of("/\\");
                    std::string bn = (sl == std::string::npos) ? f : f.substr(sl + 1);
                    FileSystemHelper::copyFile(f, bakDir + "/" + bn);
                }
                ConsoleUI::printStatus("BACKUP", "Snapshot written to " + bakDir);
            }
        } catch (const AppException& ex) {
            ConsoleUI::printError(ex.what());
        }
    }
}

} // namespace devcollab::utils
