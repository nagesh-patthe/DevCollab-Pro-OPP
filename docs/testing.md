# Testing & Verification Documentation

## Automated Test Suite (`tests/test_suite.cpp`)

DevCollab Pro 2.0 includes an automated self-contained test suite (`devcollab_tests.exe`) testing every domain module and file-persistence contract inside isolated sandbox directories (`data/test_sandbox` and `data/test_sandbox_seed`):

### Test Coverage Matrix

1. **User Registration, Auth & Persistence (`testUserRegistrationAuthAndPersistence`):**
   - Registers `Student`, `Developer`, and `Admin` entities.
   - Verifies passwords are stored as salted SHA-256 (`salt$digest`) and never plaintext.
   - Verifies `AuthenticationManager` login/logout and `AuthException` on wrong password.
   - Verifies `ValidationException` on weak passwords, invalid emails, and duplicate usernames.
   - Reloads a fresh `UserManager` instance from `users.dat` and asserts user roles and skills survive intact.

2. **CodeSentry Quality Analysis (`testCodeSentryQualityAnalysis`):**
   - Evaluates both clean modular C++ code and intentionally problematic C++ code (`strcpy`, `using namespace std;`, deep nesting, bad class casing, repeated 3-line windows).
   - Verifies clean score > problematic score, non-empty findings, actionable recommendations, and `analyzeFile()` overload.

3. **AlgoPro Timed Benchmarking (`testAlgoProAllNineAlgorithms`):**
   - Executes live timed benchmark suites for all **9 algorithms** (`Linear Search`, `Binary Search`, `Bubble Sort`, `Selection Sort`, `Insertion Sort`, `Merge Sort`, `Quick Sort`, `BFS`, `DFS`).
   - Verifies 4 input scales, Best/Average/Worst microsecond timings, monotonic operation growth, and custom nested-loop heuristic detection.

4. **CodeVault Delta Compression & Edge Cases (`testDeltaCompressionEdgeCasesAndCorruption`):**
   - Empty files (`""` ↔ non-empty, `""` ↔ `""`).
   - Identical versions.
   - Small modifications (line insert, replace, delete, no trailing newline).
   - Large rewrites.
   - Corrupted patches: malformed header, truncated opcodes, and tampered text causing SHA-256 mismatch (`CorruptedPatchException`).
   - Multi-version repository (`RepoTest` 7 revisions) verifying byte-exact reconstruction of `v1..v7` and **>60% actual measured storage reduction**.

5. **Team Collaboration, Assessment & Exports (`testTeamCollaborationAssessmentAndReports`):**
   - Team creation, member roles, weighted task assignment, completion tracking, and peer reviews.
   - Weight sum validation (rejecting non-100% weights), polymorphic `AssessmentEngine` ranking, `DeveloperScore` operator overloading (`+`, `==`, `<`), and `.txt`/`.csv` report file exports.

6. **Demo Data Seeder & SDG Metrics (`testDemoSeederEndToEnd`):**
   - Populates initial Group SY06 showcase dataset cleanly from scratch and verifies >60% compression on `DevCollabCore` plus balanced team fairness (`SDG 8`).

---

## Latest Observed Verification Output (`g++ 6.3.0 -std=c++17 -O2 -Wall -Wextra`)

```text
[OK] Built devcollab_pro.exe
[OK] Built devcollab_tests.exe

  [PASS] (1) User Registration, Salted SHA-256 Auth, Validation & Persistence
  [PASS] (2) CodeSentry Lexical/Structural Analysis, Scoring, Safety Checks & File Overload
  [PASS] (3) AlgoPro Timed Benchmarks (All 9 Algorithms) & Custom Loop-Nesting Heuristic
    [Info] Multi-version measured savings: 83.0654% (33021/39753 bytes saved)
  [PASS] (4) CodeVault LCS Delta Compression (>60% Verified Savings), Edge Cases & Corruption Guards
  [PASS] (5) Team Collaboration, Polymorphic Assessment Engine, Operators & TXT/CSV Export
    [Info] Demo DevCollabCore measured storage reduction: 68.0386%
  [PASS] (6) DemoDataSeeder Full Integration & SDG 12 (>60% Compression) Verification

  ALL 6 COMPREHENSIVE TEST SUITES PASSED (100%)
```

In addition, automated interactive CLI end-to-end verification exercised every menu (`1..9` and `0` exit) across two consecutive restarts to verify persistence of newly registered developers, technical skills, CodeSentry analysis, CodeVault commits & SHA-256 restoration, team tasks/reviews, custom assessment weight validation/resets, timestamped snapshots in `data/backups/`, and TXT/CSV export artifacts in `data/exports/`.
