CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Iinclude
LDFLAGS = $(if $(findstring Windows_NT,$(OS)),-static -static-libgcc -static-libstdc++,)

CORE_SRCS = \
	src/utils/AppException.cpp \
	src/utils/FileSystemHelper.cpp \
	src/utils/InputValidator.cpp \
	src/utils/ConsoleUI.cpp \
	src/utils/DemoDataSeeder.cpp \
	src/utils/Application.cpp \
	src/authentication/PasswordHasher.cpp \
	src/authentication/AuthenticationManager.cpp \
	src/user/User.cpp \
	src/user/UserManager.cpp \
	src/codesentry/CodeQualityReport.cpp \
	src/codesentry/CodingStandardChecker.cpp \
	src/codesentry/CodeQualityScorer.cpp \
	src/codesentry/CodeAnalyzer.cpp \
	src/algopro/Algorithm.cpp \
	src/algopro/PerformanceBenchmark.cpp \
	src/algopro/ComplexityReport.cpp \
	src/algopro/AlgorithmScorer.cpp \
	src/algopro/AlgorithmAnalyzer.cpp \
	src/codevault/Version.cpp \
	src/codevault/DeltaPatch.cpp \
	src/codevault/DeltaCompressor.cpp \
	src/codevault/VersionComparator.cpp \
	src/codevault/StorageAnalyzer.cpp \
	src/codevault/VersionManager.cpp \
	src/codevault/CodeVault.cpp \
	src/collaboration/Task.cpp \
	src/collaboration/Team.cpp \
	src/collaboration/TaskManager.cpp \
	src/collaboration/TeamManager.cpp \
	src/collaboration/ContributionTracker.cpp \
	src/assessment/CodeAssessment.cpp \
	src/assessment/AlgorithmAssessment.cpp \
	src/assessment/SkillAssessment.cpp \
	src/assessment/ContributionAssessment.cpp \
	src/assessment/DeveloperScore.cpp \
	src/assessment/RecommendationEngine.cpp \
	src/assessment/AssessmentEngine.cpp \
	src/analytics/StatisticsManager.cpp \
	src/analytics/ReportGenerator.cpp \
	src/analytics/AnalyticsDashboard.cpp

all: devcollab_pro devcollab_tests

devcollab_pro: $(CORE_SRCS) src/main.cpp
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) src/main.cpp -o devcollab_pro $(LDFLAGS)

devcollab_tests: $(CORE_SRCS) tests/test_suite.cpp
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) tests/test_suite.cpp -o devcollab_tests $(LDFLAGS)

test: devcollab_tests
	./devcollab_tests

clean:
	rm -f devcollab_pro devcollab_pro.exe devcollab_tests devcollab_tests.exe
