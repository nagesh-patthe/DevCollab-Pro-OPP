# Object-Oriented Programming (OOP) Implementation Matrix

Every required C++17 OOP concept in **DevCollab Pro 2.0** solves an actual architectural problem rather than serving as a synthetic example.

| # | OOP Concept | Concrete Implementation | Files & Purpose |
|:-:|:---|:---|:---|
| 1 | **Classes & Objects** | `User`, `CodeQualityReport`, `Algorithm`, `Version`, `DeltaPatch`, `Team`, `Task`, `DeveloperScore`, `DevCollabApp` | Domain-driven decomposition across 8 header directories. |
| 2 | **Encapsulation** | Private member variables with validated mutators (`setEmail`, `setSkill`, `setWeights`, `setStatus`) | Prevents invalid states (e.g., weights not summing to 100%, malformed emails). |
| 3 | **Abstraction** | `User` (pure virtual `getRoleName()`, `getPermissionsSummary()`) and `Assessment` (pure virtual `evaluate()`, `getCategoryName()`) | Defines strict interfaces decoupling callers from concrete rules. |
| 4 | **Inheritance** | `Student`, `Developer`, and `Admin` inherit publicly from `User`; 5 concrete assessors inherit from `Assessment` | Shares common identity/skill/weight logic while specializing behavior. |
| 5 | **Compile-time Polymorphism** | Overloaded `CodeAnalyzer::analyze` vs `analyzeFile`, `AlgorithmAnalyzer::evaluateAlgorithm` vs `evaluateCustomCode`, and generic templates | Clean API dispatch resolved statically at compile time. |
| 6 | **Runtime Polymorphism** | `AssessmentEngine` holds `std::vector<std::unique_ptr<Assessment>>` and dispatches `evaluator->evaluate(ctx)` dynamically; `User::displayProfile()` overrides | Adding new evaluation dimensions requires zero changes to the engine loop. |
| 7 | **Function Overloading** | `CodeAnalyzer` overloads (`analyze` string vs file path), `AlgorithmAnalyzer` overloads, `ReportGenerator` format dispatch | Ergonomic interfaces for memory strings and disk artifacts. |
| 8 | **Operator Overloading** | `DeveloperScore::operator<` (ranking), `operator==`, `operator+` (team pair average), and `operator<<` (formatted streams) | Enables `std::sort` ranking and expressive scorecard printing. |
| 9 | **Constructors** | Parameterized constructors + `explicit` constructors + member initializer lists across all domain entities | Guarantees valid object invariants immediately upon construction. |
| 10 | **Destructors & RAII** | Virtual `User::~User()` decrementing active instance counter; `virtual ~Assessment() = default`; `std::unique_ptr`/`std::shared_ptr` and `std::ifstream`/`std::ofstream` | Ensures zero memory leaks and automatic file descriptor cleanup. |
| 11 | **Friend Functions** | `friend std::ostream& operator<<(std::ostream&, const User&)`, `CodeQualityReport`, and `DeveloperScore` | Controlled formatted printing of encapsulated private fields. |
| 12 | **Static Data Members** | `User::nextUserId_`, `User::activeInstances_`, `CodeQualityReport::nextReportId_`, `Task::nextTaskId_`, `Team::nextTeamId_` | Unique monotonic ID generation and live memory tracking across modules. |
| 13 | **Static Member Functions** | `User::generateNextId()`, `PasswordHasher::sha256()`, `DeltaCompressor::createPatch()`, `FileSystemHelper::writeFile()` | Stateless utility and factory operations bound to class scope. |
| 14 | **Function Templates** | `utils::clampValue<T>`, `utils::calculatePercentage<T>`, `utils::computeAverage<Container, Extractor>`, `utils::findIndexWhere<Container, Predicate>` | Reused across CodeSentry, CodeVault, Collaboration, and Assessment without duplication. |
| 15 | **Class Templates** | `utils::Repository<T>` (`include/utils/Repository.hpp`) | Unified CRUD, predicate search, and persistent file serialization across entities. |
| 16 | **Exception Handling** | `AppException` hierarchy (`AuthException`, `ValidationException`, `StorageException`, `CorruptedPatchException`) | Clean propagation & graceful recovery inside console menus without crashes. |
| 17 | **File Handling** | `FileSystemHelper` + `VersionManager` + `Repository<T>` + `ReportGenerator` managing `.dat`, `.cfg`, `.base`, `.delta`, `.bak`, `.txt`, `.csv` | Full persistence across sessions plus `.bak` safeguards before overwrites. |
| 18 | **Dynamic Memory & Smart Pointers** | `std::shared_ptr<User>`, `std::shared_ptr<CodeQualityReport>`, `std::unique_ptr<Assessment>` inside containers | Safe ownership semantics without raw `new`/`delete` leaks. |
| 19 | **Composition** | `Team` owns `std::vector<TeamMember>`; `CodeVault` owns `VersionManager`; `DeltaPatch` owns `std::vector<PatchOp>`; `DevCollabApp` owns all managers | Lifetime of child parts is bound cleanly to owning parent aggregate. |
| 20 | **Association** | `TeamManager` holds reference `UserManager&`; `AssessmentContext` links `User`, `CodeAnalyzer`, `AlgorithmAnalyzer`, `TaskManager`, `CodeVault` | Cross-module collaboration without tight ownership coupling. |
