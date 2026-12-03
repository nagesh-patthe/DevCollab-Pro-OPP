# DevCollab Pro 2.0

### Intelligent Developer Collaboration & Multi-Dimensional Code Assessment Platform (`C++17 OOP`)

- **Live Web Showcase & Browser Preview (Optional UI):** https://nagesh-patthe.github.io/DevCollab-Pro-OPP/
- **Standalone Windows Release (`v2.0.0`):** https://github.com/nagesh-patthe/DevCollab-Pro-OPP/releases/tag/v2.0.0

> **Vishwakarma Institute of Technology (VIT), Pune**  
> **Department of Computer Engineering**  
> **Group SY06 | Guide: Dr. Sachin Jadhav**  
> **Team Members:**
> - Shantanu Shokin Patil (Roll No. 04)
> - Jagdish Prakash Patole (Roll No. 10)
> - Nagesh Kishor Patthe (Roll No. 11)
> - Kunal Sanjay Rahangdale (Roll No. 50)

---

## 1. Project Introduction

**DevCollab Pro 2.0** is a standalone, modular, menu-driven **C++17 Object-Oriented Console Application** built from the ground up to automate software quality auditing, empirical algorithm benchmarking, delta-compressed version storage, fair team contribution tracking, and explainable developer skill assessment.

Every module in DevCollab Pro 2.0 solves a concrete software engineering and Object-Oriented Programming problem using modern portable **C++17 STL**, salted **SHA-256 cryptography**, **Longest Common Subsequence (LCS)** delta compression, **Win32 QPC / POSIX `steady_clock`** microbenchmarks, polymorphic assessment evaluators, and persistent disk storage with atomic `.bak` backups.

---

## 2. Problem Statement

Conventional coding platforms and manual project reviews suffer from four critical limitations:
1. **Binary Evaluation Only:** Online judges check only pass/fail output, ignoring code readability, modularity, naming standards, duplicated logic, and unsafe C patterns (`gets`, `strcpy`, `sprintf`).
2. **Opaque & Biased Contribution Tracking:** Team assessments often rely on raw line counts (LOC) or subjective impressions rather than weighted task complexity, peer reviews, quality, and consistent effort.
3. **Lack of Actionable Guidance:** Students receive scores without structured explanations showing *where* marks were deducted or *how* to improve (SDG 4).
4. **High Version Storage Overhead:** Storing naive full snapshots for every code revision wastes storage and bandwidth instead of delta-compressing incremental edits (SDG 12).

---

## 3. Project Objectives

- Build a **100% native C++17** console application with zero Python, Java, FastAPI, or JavaScript backend dependencies.
- Demonstrate all **20 core OOP concepts** (encapsulation, abstraction, inheritance, runtime & compile-time polymorphism, templates, operator overloading, friend functions, RAII/smart pointers, exceptions, composition, association, etc.) in genuine architectural roles.
- Deliver **transparent, explainable code & algorithm feedback** backed by itemized rubric rationales (`SDG 4`).
- Measure **fair, balanced team collaboration** combining weighted tasks, artifacts, code quality, and peer reviews (`SDG 8`).
- Achieve **>60% measured storage reduction** via line-based LCS delta compression with byte-exact SHA-256 reconstruction verification (`SDG 12`).

---

## 4. Proposed Solution

DevCollab Pro 2.0 integrates seven decoupled C++17 subsystems behind a clean ASCII-formatted console interface (`DevCollabApp`):
- **Authentication & Role Model:** Salted SHA-256 credential hashing supporting `Student`, `Developer`, and `Admin` roles.
- **CodeSentry:** Lexical and structural code analyzer computing line metrics, cyclomatic branching heuristic, nesting depth, 3-line normalized duplication blocks, naming/safety rule checks, maintainability estimate, and actionable guidance.
- **AlgoPro:** Empirical runtime profiler running timed C++ implementations across **9 classical algorithms** (`Linear Search`, `Binary Search`, `Bubble Sort`, `Selection Sort`, `Insertion Sort`, `Merge Sort`, `Quick Sort`, `BFS`, `DFS`) over 4 input scales and Best/Average/Worst inputs, plus loop-nesting inspection for custom code.
- **CodeVault:** Revision repository storing `v1` as a `.base` baseline and subsequent revisions `v2+` as compact run-length `DP1` delta patches with mandatory SHA-256 reconstruction checks.
- **Collaboration & Assessment Engine:** Polymorphic 5-criterion evaluation pipeline (`Code`, `Algorithm`, `Skills`, `Contribution`, `Consistency`) with configurable percentage weights, leaderboard ranking (`operator<`), side-by-side developer comparison (`operator+`), and TXT/CSV export.

---

## 5. Technology Stack

| Component | Implementation Choice |
|---|---|
| **Language** | Portable **C++17** (`-std=c++17 -O2 -Wall -Wextra`) |
| **Compilers** | MinGW GCC `6.3.0+` / Linux GCC / Clang (`CMake`, `Makefile`, `build.bat`) |
| **Standard Library** | `<vector>`, `<map>`, `<unordered_map>`, `<memory>`, `<algorithm>`, `<chrono>`, `<sstream>`, `<fstream>`, `<regex>` |
| **Timing** | Hardware Win32 `QueryPerformanceCounter` (`_WIN32`) / `std::chrono::steady_clock` fallback |
| **Cryptography & Diffing** | Self-contained C++17 SHA-256 (`PasswordHasher`) + Prefix/Suffix Trimmed LCS DP (`DeltaCompressor`) |
| **Persistence** | Custom length-safe delimited stores (`.dat`, `.cfg`, `.base`, `.delta`) with `.bak` pre-write backups |

---

## 6. System Architecture

DevCollab Pro 2.0 follows a layered architecture separating the interactive console shell, domain modules, generic `Repository<T>` persistence template, filesystem utilities, and analytics exporter.

Full layered block diagrams and **Mermaid UML Class, Use Case, Activity, and Data Flow (DFD) diagrams** are documented in:
- **[System Architecture & UML Diagrams (`docs/architecture.md`)](docs/architecture.md)**

---

## 7. Module Descriptions

1. **Module 1 — User Management & Authentication (`user/`, `authentication/`)**
   - Role hierarchy: abstract `User` -> `Student`, `Developer`, `Admin`.
   - Salted SHA-256 password storage (`salt$digest`), strength/email validation, skill proficiency tracking, and profile CRUD.
2. **Module 2 — CodeSentry: Code Quality Analysis (`codesentry/`)**
   - Strips comments and string literals before computing modularity, readability, coding standards compliance (PascalCase classes, unsafe C functions, `using namespace std;`, line length > 120), 3-line normalized duplication blocks, and SDG 4 recommendations.
3. **Module 3 — AlgoPro: Algorithm Performance Analysis (`algopro/`)**
   - Executes real timed suites for **9 searching, sorting, and graph traversal algorithms** across Best, Average, and Worst cases using `volatile` anti-elision sinks and microsecond precision timers, plus a custom loop-nesting/recursion inspector.
4. **Module 4 — CodeVault & Green IT Delta Compression (`codevault/`)**
   - Manages versioned source repositories, computes minimal LCS delta patches, verifies source/target SHA-256 hashes on restoration, renders line-by-line diffs, and reports storage savings (`StorageAnalyzer`).
5. **Module 5 — Team Collaboration & Contribution Tracking (`collaboration/`)**
   - Composes `TeamMember` records inside `Team`, manages complexity-weighted `Task` assignments (`LOW=1`, `MEDIUM=2`, `HIGH=3`) and peer reviews, and evaluates team fairness share percentages (`SDG 8`).
6. **Module 6 — Intelligent Assessment Engine (`assessment/`)**
   - Dynamically evaluates developers across 5 configurable criteria (default weights: **Code Quality 30%**, **Algorithm Efficiency 25%**, **Technical Skills 20%**, **Contribution 15%**, **Consistency 10%**), produces explained scorecards, ranks developers via `operator<`, pairs via `operator+`, and generates `RecommendationEngine` learning guidance.
7. **Module 7 — Analytics Dashboard, Exports & Settings (`analytics/`, `utils/`)**
   - Dynamically aggregates live system statistics, displays UN SDG Impact Reports, exports TXT and CSV reports to `data/exports/`, validates custom weight updates (enforcing 100.0% sum), and creates timestamped data recovery backups in `data/backups/`.

---

## 8. Object-Oriented Programming Concepts Implemented

All **20 core OOP concepts** are implemented in genuine production paths across the codebase — zero artificial dummy classes. See the full file-by-file matrix in:
- **[OOP Implementation Matrix (`docs/oop-concepts.md`)](docs/oop-concepts.md)**

Highlights:
- **Abstraction & Inheritance:** `User` (`Student`, `Developer`, `Admin`) and `Assessment` (`CodeAssessment`, `AlgorithmAssessment`, `SkillAssessment`, `ContributionAssessment`, `ConsistencyAssessment`).
- **Runtime & Compile-time Polymorphism:** `std::vector<std::unique_ptr<Assessment>>` dynamic evaluation loop; overloaded `CodeAnalyzer::analyze()` / `analyzeFile()`, `AlgorithmAnalyzer`, and template utilities.
- **Templates:** Generic `Repository<T>` persistence/CRUD container plus `clampValue<T>`, `calculatePercentage<T>`, `computeAverage<Container, Extractor>`, `findIndexWhere<Container, Predicate>`.
- **Operator & Friend Overloading:** `DeveloperScore::operator<`, `operator==`, `operator+`, and `friend operator<<` across core domain models.
- **Exception Handling & RAII:** Custom `AppException` hierarchy (`AuthException`, `ValidationException`, `StorageException`, `CorruptedPatchException`), smart pointers, virtual destructors (`User::activeInstances_` counter), and scoped file streams.

---

## 9. UN Sustainable Development Goals (SDG) Integration

DevCollab Pro 2.0 measures all SDG indicators live from persisted application telemetry rather than hardcoded claims. Detailed rubric mapping is available in **[SDG Integration (`docs/sdg-integration.md`)](docs/sdg-integration.md)**.

| SDG | Domain Focus | Verified Implementation & Measured Behavior |
|---|---|---|
| **SDG 4** | **Quality Education** | Itemized CodeSentry deductions, real microsecond AlgoPro tradeoffs, and `RecommendationEngine` learning steps per scorecard. |
| **SDG 8** | **Decent Work & Economic Growth** | Multi-factor `ContributionTracker` (task complexity, commits, quality, peer reviews) computing fair member share percentages (`1/1` balanced in Group SY06). |
| **SDG 9** | **Industry, Innovation & Infrastructure** | Automated C++17 assessment tooling across 7 modular namespaces with repeatable automated unit + integration verification. |
| **SDG 12** | **Responsible Consumption & Production** | Green IT LCS delta storage achieving **68.04%** reduction on `DevCollabCore` (`3145 B` vs `9840 B` raw) and **83.07%** on the 7-version `RepoTest` suite (`6732 B` vs `39753 B`). |

---

## 10. Delta Compression Explanation (Green IT)

Rather than duplicating unchanged source lines on every commit, `DeltaCompressor` stores `v1` cleanly as `v1.base` and compresses `v2..vN` into lightweight `DP1` delta patch files:
1. **Bijective Line Splitting:** Preserves exact trailing-newline presence so reconstruction is 100% byte-identical even on empty files or files lacking a trailing `\n`.
2. **O(L) Prefix/Suffix Trimming:** Skips identical leading and trailing lines before running LCS dynamic programming on the modified center block.
3. **Run-Length Compact Opcodes:** Consecutive kept lines collapse to `K <count>`, deleted lines collapse to `D <count>`, and inserted lines emit `A <encoded_line>`.
4. **Cryptographic Integrity:** Source and target **SHA-256 checksums** are stored in the `DP1` patch header; `applyPatch()` rejects truncated, malformed, or tampered patches with `CorruptedPatchException`.

Detailed algorithm notes & honesty disclaimers live in **[Algorithms & Technical Integrity (`docs/algorithms.md`)](docs/algorithms.md)**.

---

## 11. Project Directory Structure

```text
DevCollab-Pro-OPP/
├── assets/                          # Live console execution PNG screenshots
├── data/
│   ├── backups/                     # Timestamped .dat backup snapshots (Menu 9)
│   └── exports/                     # Exported TXT and CSV analytics/SDG reports
├── docs/
│   ├── algorithms.md                # LCS delta, QPC benchmarks, lexical scope notes
│   ├── architecture.md              # Layered ASCII + Mermaid UML/Architecture/DFD
│   ├── oop-concepts.md              # All 20 OOP concepts mapped to C++ files
│   ├── sdg-integration.md           # SDG 4, 8, 9, 12 design details
│   └── testing.md                   # Unit, integration & E2E verification guide
├── include/
│   ├── algopro/                     # Algorithm, PerformanceBenchmark, Scorer, Analyzer
│   ├── analytics/                   # StatisticsManager, ReportGenerator, Dashboard
│   ├── assessment/                  # Abstract Assessment, 5 Evaluators, Engine, Score
│   ├── authentication/              # PasswordHasher (SHA-256), AuthenticationManager
│   ├── codesentry/                  # CodeMetrics, StandardChecker, Scorer, Analyzer
│   ├── codevault/                   # Version, DeltaPatch, LCS Compressor, CodeVault
│   ├── collaboration/               # Team, TeamMember, Task, ContributionTracker
│   ├── user/                        # Abstract User, Student, Developer, Admin, UserManager
│   └── utils/                       # AppException, Repository<T>, StorageUtils, UI, App
├── src/                             # Corresponding C++17 implementations + main.cpp
├── tests/
│   └── test_suite.cpp               # Automated 6-suite sandbox verification harness
├── build.bat                        # Windows MinGW G++ build script
├── CMakeLists.txt                   # CMake 3.12+ C++17 build configuration
├── Makefile                         # POSIX / MinGW Make build configuration
└── README.md
```

---

## 12. Installation & Prerequisites

- **Windows:** MinGW / MSYS2 / MinGW-w64 `g++` supporting `-std=c++17` (verified on `MinGW.org GCC-6.3.0-1`).
- **Linux / macOS:** `g++` 7+ or `clang++` 6+ with `make` or `cmake` 3.12+.
- Zero external libraries or runtime servers required.

---

## 13. Compilation Instructions

### Option A — Windows Batch Script (Tested with MinGW `g++ 6.3.0`)
```bat
build.bat
```
Builds both `devcollab_pro.exe` and `devcollab_tests.exe` cleanly with `-std=c++17 -O2 -Wall -Wextra -Iinclude`.

### Option B — GNU Make
```bash
make all
make test
```

### Option C — CMake
```bash
cmake -B build -S .
cmake --build build
ctest --test-dir build --output-on-failure
```

---

## 14. Execution & Testing Instructions

### Run the Interactive Console Application
```powershell
.\devcollab_pro.exe
```
On first startup with an empty `data/` folder, **DevCollab Pro 2.0** initializes the verified **Group SY06** showcase dataset automatically (`[INIT] Loaded verified Group SY06 demonstration dataset into 'data/'.`).

**Sample Demonstration Credentials (Seeded):**
| Username | Role | Password |
|---|---|---|
| `nagesh` | Developer | `DevCollab2026` |
| `kunal` | Developer | `DevCollab2026` |
| `shantanu` | Developer | `DevCollab2026` |
| `jagdish` | Student | `DevCollab2026` |
| `admin` | Admin | `Admin2026` |

### Run the Automated C++17 Verification Suite
```powershell
.\devcollab_tests.exe
```
Latest verified run executed **6/6 comprehensive test suites (100% pass)** covering salted SHA-256 authentication, CodeSentry heuristic auditing, all 9 timed AlgoPro benchmarks, CodeVault LCS delta edge cases & corruption guards (**83.07%** test savings & **68.04%** demo savings), team collaboration/assessment ranking, and TXT/CSV export generation. Full verification results are recorded in **[Testing & Verification (`docs/testing.md`)](docs/testing.md)**.

---

## 15. Screenshots of the Running Application

### Main Menu & Analytics Dashboard
![Main Console Menu & Live Analytics Dashboard](assets/01_main_dashboard_menu.png)

### CodeSentry Quality Audit & AlgoPro Sorting Benchmarks
![CodeSentry Analysis & AlgoPro Real Timed Benchmarks](assets/02_codesentry_and_algopro.png)

### CodeVault Versioning, SHA-256 Reconstruction & Green IT Savings (SDG 12)
![CodeVault Versioning & Green IT Delta Compression](assets/03_codevault_sdg12.png)

### Explainable Assessment Scorecard, Leaderboard & UN SDG Impact Report
![Intelligent Assessment Scorecard & UN SDG Impact Report](assets/04_assessment_and_sdg_report.png)

---

## 16. Future Scope & Honest Engineering Notes

- **Technical Honesty:**
  - `CodeSentry` performs lightweight lexical and structural scanning (after stripping strings and comments) rather than full compiler-grade semantic C++ AST resolution.
  - `AlgoPro`'s empirical benchmark menu executes real C++ algorithm runs timed with hardware `QueryPerformanceCounter`/`steady_clock`, whereas its arbitrary custom-snippet inspector (`Menu 3 -> Option 3`) explicitly labels its loop-nesting and recursion check as a static heuristic rather than formal asymptotic proof.
- **Planned Future Extensions:**
  1. Multi-branch DAG merging and three-way structural conflict resolution in `CodeVault`.
  2. External `clang-tidy` / libclang AST plugin adapter while keeping the standalone C++17 core intact.
  3. Optional web dashboard consuming the exported `.csv` / report artifacts without coupling backend business logic out of C++17.
