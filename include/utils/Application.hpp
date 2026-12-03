#ifndef DEVCOLLAB_APPLICATION_HPP
#define DEVCOLLAB_APPLICATION_HPP

#include "algopro/AlgorithmAnalyzer.hpp"
#include "analytics/StatisticsManager.hpp"
#include "assessment/AssessmentEngine.hpp"
#include "authentication/AuthenticationManager.hpp"
#include "codesentry/CodeAnalyzer.hpp"
#include "codevault/CodeVault.hpp"
#include "collaboration/TaskManager.hpp"
#include "collaboration/TeamManager.hpp"
#include "user/UserManager.hpp"

#include <string>

namespace devcollab::utils {

class DevCollabApp {
private:
    std::string dataRoot_;
    user::UserManager userMgr_;
    authentication::AuthenticationManager authMgr_;
    codesentry::CodeAnalyzer codeAnalyzer_;
    algopro::AlgorithmAnalyzer algoAnalyzer_;
    codevault::CodeVault codeVault_;
    collaboration::TeamManager teamMgr_;
    collaboration::TaskManager taskMgr_;
    assessment::AssessmentEngine assessmentEngine_;

    std::string activeUsernameOrPrompt() const;

    void handleUserManagement();
    void handleCodeSentry();
    void handleAlgoPro();
    void handleCodeVault();
    void handleTeamCollaboration();
    void handleIntelligentAssessment();
    void handleAnalyticsDashboard();
    void handleSDGReports();
    void handleSettings();

public:
    explicit DevCollabApp(const std::string& dataRoot = "data");
    void run();
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_APPLICATION_HPP
