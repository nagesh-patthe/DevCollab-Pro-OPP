cmake_minimum_required(VERSION 3.12)
project(DevCollabPro20 VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

set(CORE_SOURCES
    src/utils/AppException.cpp
    src/utils/FileSystemHelper.cpp
    src/utils/InputValidator.cpp
    src/utils/ConsoleUI.cpp
    src/utils/DemoDataSeeder.cpp
    src/utils/Application.cpp
    src/authentication/PasswordHasher.cpp
    src/authentication/AuthenticationManager.cpp
    src/user/User.cpp
    src/user/UserManager.cpp
    src/codesentry/CodeQualityReport.cpp
    src/codesentry/CodingStandardChecker.cpp
    src/codesentry/CodeQualityScorer.cpp
    src/codesentry/CodeAnalyzer.cpp
    src/algopro/Algorithm.cpp
    src/algopro/PerformanceBenchmark.cpp
    src/algopro/ComplexityReport.cpp
    src/algopro/AlgorithmScorer.cpp
    src/algopro/AlgorithmAnalyzer.cpp
    src/codevault/Version.cpp
    src/codevault/DeltaPatch.cpp
    src/codevault/DeltaCompressor.cpp
    src/codevault/VersionComparator.cpp
    src/codevault/StorageAnalyzer.cpp
    src/codevault/VersionManager.cpp
    src/codevault/CodeVault.cpp
    src/collaboration/Task.cpp
    src/collaboration/Team.cpp
    src/collaboration/TaskManager.cpp
    src/collaboration/TeamManager.cpp
    src/collaboration/ContributionTracker.cpp
    src/assessment/CodeAssessment.cpp
    src/assessment/AlgorithmAssessment.cpp
    src/assessment/SkillAssessment.cpp
    src/assessment/ContributionAssessment.cpp
    src/assessment/DeveloperScore.cpp
    src/assessment/RecommendationEngine.cpp
    src/assessment/AssessmentEngine.cpp
    src/analytics/StatisticsManager.cpp
    src/analytics/ReportGenerator.cpp
    src/analytics/AnalyticsDashboard.cpp
)

add_library(devcollab_core STATIC ${CORE_SOURCES})

add_executable(devcollab_pro src/main.cpp)
target_link_libraries(devcollab_pro PRIVATE devcollab_core)
if(MINGW)
    target_link_options(devcollab_pro PRIVATE -static -static-libgcc -static-libstdc++)
endif()

enable_testing()
add_executable(devcollab_tests tests/test_suite.cpp)
target_link_libraries(devcollab_tests PRIVATE devcollab_core)
if(MINGW)
    target_link_options(devcollab_tests PRIVATE -static -static-libgcc -static-libstdc++)
endif()
add_test(NAME DevCollabSuite COMMAND devcollab_tests)
