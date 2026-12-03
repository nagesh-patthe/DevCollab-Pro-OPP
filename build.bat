@echo off
echo =============================================
echo  Building DevCollab Pro 2.0 (C++17 / MinGW)
echo =============================================

set CXX=g++
set CXXFLAGS=-std=c++17 -O2 -Wall -Wextra -Iinclude
set LDFLAGS=-static -static-libgcc -static-libstdc++

set CORE_SRCS=src\utils\AppException.cpp src\utils\FileSystemHelper.cpp src\utils\InputValidator.cpp src\utils\ConsoleUI.cpp src\utils\DemoDataSeeder.cpp src\utils\Application.cpp src\authentication\PasswordHasher.cpp src\authentication\AuthenticationManager.cpp src\user\User.cpp src\user\UserManager.cpp src\codesentry\CodeQualityReport.cpp src\codesentry\CodingStandardChecker.cpp src\codesentry\CodeQualityScorer.cpp src\codesentry\CodeAnalyzer.cpp src\algopro\Algorithm.cpp src\algopro\PerformanceBenchmark.cpp src\algopro\ComplexityReport.cpp src\algopro\AlgorithmScorer.cpp src\algopro\AlgorithmAnalyzer.cpp src\codevault\Version.cpp src\codevault\DeltaPatch.cpp src\codevault\DeltaCompressor.cpp src\codevault\VersionComparator.cpp src\codevault\StorageAnalyzer.cpp src\codevault\VersionManager.cpp src\codevault\CodeVault.cpp src\collaboration\Task.cpp src\collaboration\Team.cpp src\collaboration\TaskManager.cpp src\collaboration\TeamManager.cpp src\collaboration\ContributionTracker.cpp src\assessment\CodeAssessment.cpp src\assessment\AlgorithmAssessment.cpp src\assessment\SkillAssessment.cpp src\assessment\ContributionAssessment.cpp src\assessment\DeveloperScore.cpp src\assessment\RecommendationEngine.cpp src\assessment\AssessmentEngine.cpp src\analytics\StatisticsManager.cpp src\analytics\ReportGenerator.cpp src\analytics\AnalyticsDashboard.cpp

%CXX% %CXXFLAGS% %CORE_SRCS% src\main.cpp -o devcollab_pro.exe %LDFLAGS%
if %ERRORLEVEL% neq 0 (
    echo [FAILED] Application build failed!
    exit /b %ERRORLEVEL%
)
echo [OK] Built devcollab_pro.exe

if exist tests\test_suite.cpp (
    %CXX% %CXXFLAGS% %CORE_SRCS% tests\test_suite.cpp -o devcollab_tests.exe %LDFLAGS%
    if %ERRORLEVEL% neq 0 (
        echo [FAILED] Test suite build failed!
        exit /b %ERRORLEVEL%
    )
    echo [OK] Built devcollab_tests.exe
)
