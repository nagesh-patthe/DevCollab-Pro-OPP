#ifndef DEVCOLLAB_DEMO_DATA_SEEDER_HPP
#define DEVCOLLAB_DEMO_DATA_SEEDER_HPP

#include "algopro/AlgorithmAnalyzer.hpp"
#include "assessment/AssessmentEngine.hpp"
#include "codesentry/CodeAnalyzer.hpp"
#include "codevault/CodeVault.hpp"
#include "collaboration/TaskManager.hpp"
#include "collaboration/TeamManager.hpp"
#include "user/UserManager.hpp"

namespace devcollab::utils {

class DemoDataSeeder {
public:
    static bool seedIfEmpty(
        user::UserManager& userMgr,
        codesentry::CodeAnalyzer& codeAnalyzer,
        algopro::AlgorithmAnalyzer& algoAnalyzer,
        codevault::CodeVault& codeVault,
        collaboration::TeamManager& teamMgr,
        collaboration::TaskManager& taskMgr,
        assessment::AssessmentEngine& assessmentEngine);
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_DEMO_DATA_SEEDER_HPP
