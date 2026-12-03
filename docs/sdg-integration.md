# UN Sustainable Development Goals (SDG) Integration

**DevCollab Pro 2.0** embeds four UN SDGs directly into its core algorithms and reports. Every metric displayed in Menu 8 (`SDG Impact Reports`) is computed live from persisted application data—no fabricated statistics.

---

## 1. SDG 4 — Quality Education
- **Objective:** Provide transparent, explainable, and actionable technical feedback so students know both *why* they earned a score and *how* to improve.
- **Technical Implementation:**
  - `CodeQualityScorer` outputs itemized deductions (Structure, Readability, Standards, Maintainability) alongside exact line numbers and specific recommendations (e.g., refactoring duplicated 3-line windows or replacing `strcpy`).
  - `AlgorithmScorer` pairs real timed benchmark results with complexity guidance (e.g., moving from $O(n^2)$ Bubble Sort to $O(n \log n)$ Merge Sort).
  - `RecommendationEngine` generates personalized learning steps per `DeveloperScore`.

## 2. SDG 8 — Decent Work & Economic Growth
- **Objective:** Replace opaque subjective impressions or naive LOC-counting with fair, multi-dimensional skill and team contribution evaluation.
- **Technical Implementation:**
  - `ContributionTracker` weights **Task Complexity Completed**, **Code Submissions & Version History**, **Average Code Quality**, and **Peer Reviews & Multi-Day Consistency**—deliberately avoiding LOC-only gaming.
  - `ContributionTracker::evaluateTeam()` computes each team member's percentage share and flags uneven vs. balanced collaboration (`Fairness Verdict`).
  - `AssessmentEngine` uses configurable rubric weights (`30/25/20/15/10` default) applied uniformly across all developers.

## 3. SDG 9 — Industry, Innovation & Infrastructure
- **Objective:** Deliver modern, automated, maintainable C++17 engineering assessment tooling.
- **Technical Implementation:**
  - Modular multi-subsystem architecture (`CodeSentry`, `AlgoPro`, `CodeVault`, `ContributionTracker`, `AssessmentEngine`, `AnalyticsDashboard`).
  - Portable CMake / Makefile / MinGW build pipeline with unit & integration test coverage (`tests/test_suite.cpp`).

## 4. SDG 12 — Responsible Consumption & Production (Green IT)
- **Objective:** Minimize digital storage waste across iterative source revisions by targeting **>60% storage reduction** through delta compression.
- **Technical Implementation:**
  - `CodeVault` stores `v1` as a complete `.base` baseline and stores subsequent revisions (`v2, v3, ...`) strictly as compact LCS `DeltaPatch` files (`K <count>`, `D <count>`, `A <line>`).
  - `StorageAnalyzer` compares total naive full-snapshot bytes against actual disk bytes (`baseline + sum(delta patches)`).
  - In verified automated testing (`DevCollabCore` 6-version C++ dataset), measured reduction exceeds **60%** while guaranteeing byte-exact SHA-256 reconstruction.
