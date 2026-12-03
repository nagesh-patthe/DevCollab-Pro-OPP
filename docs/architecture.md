# System Architecture & Diagrams — DevCollab Pro 2.0

## 1. Layered Modular C++17 Architecture

**DevCollab Pro 2.0** is organized into strictly decoupled namespaces under `devcollab::`, separating domain models, business engines, generic template repositories, portable filesystem helpers, and console presentation:

```
+-------------------------------------------------------------------------+
|                 PRESENTATION LAYER (src/main.cpp + ConsoleUI)           |
|   DevCollabApp (10-Menu Console Controller) & Formatted ASCII Tables    |
+------------------------------------+------------------------------------+
                                     |
         +---------------------------+---------------------------+
         v                           v                           v
+------------------+       +-------------------+       +------------------+
|  MODULE 1: USER  |       | MODULE 2: SENTRY  |       | MODULE 3: ALGO   |
|  & AUTHENTICATION|       |  Code Quality     |       |  Performance     |
+------------------+       +-------------------+       +------------------+
| - User Hierarchy |       | - CodeMetrics     |       | - 9 Algorithms   |
|   (Student/Dev/  |       | - StandardChecker |       | - Timed Chrono   |
|    Admin)        |       | - Shingle Dup     |       |   Microbenchmarks|
| - Salted SHA-256 |       | - QualityScorer   |       | - Best/Avg/Worst |
+--------+---------+       +---------+---------+       +---------+--------+
         |                           |                           |
         +---------------------------+---------------------------+
                                     |
         +---------------------------+---------------------------+
         v                           v                           v
+------------------+       +-------------------+       +------------------+
| MODULE 4: VAULT  |       | MODULE 5: COLLAB  |       | MODULE 6: ENGINE |
|  VCS & Green IT  |       |  Team & Tasks     |       |  Smart Scoring   |
+------------------+       +-------------------+       +------------------+
| - LCS Diff Patch |       | - Team (Composes  |       | - Abstract Base  |
| - Run-Length K/D |       |   TeamMember)     |       |   Assessment     |
| - SHA-256 Verify |       | - Weighted Tasks  |       | - Config Weights |
| - >60% Reduction |       | - Holistic Tracker|       | - SDG 4 Advisor  |
+--------+---------+       +---------+---------+       +---------+--------+
         |                           |                           |
         +---------------------------+---------------------------+
                                     |
                                     v
+-------------------------------------------------------------------------+
|          CORE INFRASTRUCTURE & ANALYTICS (utils/ & analytics/)          |
|  Repository<T> Template | FileSystemHelper (.bak) | StatisticsManager   |
|  ReportGenerator (.txt / .csv) | AnalyticsDashboard | SDG 4/8/9/12      |
+-------------------------------------------------------------------------+
```

---

## 2. System Architecture Diagram (Mermaid)

```mermaid
flowchart TB
    CLI["ConsoleUI & DevCollabApp\n(Menu Controller)"]
    AUTH["UserManager & AuthManager\n(Salted SHA-256)"]
    SENTRY["CodeSentry\n(CodeAnalyzer & Scorer)"]
    ALGO["AlgoPro\n(PerformanceBenchmark)"]
    VAULT["CodeVault\n(DeltaCompressor & StorageAnalyzer)"]
    COLLAB["TeamManager, TaskManager\n& ContributionTracker"]
    ENGINE["AssessmentEngine\n(Polymorphic Criteria)"]
    ANALYTICS["StatisticsManager, Dashboard\n& ReportGenerator"]
    DATA[("Persistent File Store\ndata/*.dat, .cfg, codevault/")]

    CLI --> AUTH
    CLI --> SENTRY
    CLI --> ALGO
    CLI --> VAULT
    CLI --> COLLAB
    CLI --> ENGINE
    CLI --> ANALYTICS

    ENGINE --> SENTRY
    ENGINE --> ALGO
    ENGINE --> AUTH
    ENGINE --> COLLAB
    ENGINE --> VAULT

    ANALYTICS --> ENGINE
    ANALYTICS --> VAULT
    ANALYTICS --> COLLAB

    AUTH --> DATA
    SENTRY --> DATA
    ALGO --> DATA
    VAULT --> DATA
    COLLAB --> DATA
    ENGINE --> DATA
    ANALYTICS --> DATA
```

---

## 3. UML Class Diagram

```mermaid
classDiagram
    class User {
        <<abstract>>
        #int userId_
        #string username_
        #string passwordHash_
        #map~string,int~ skills_
        +generateNextId()$ int
        +getRoleName()* string
        +displayProfile() void
    }
    class Student {
        -string institution_
        -int semester_
        +getRoleName() string
    }
    class Developer {
        -string primaryLanguage_
        -string specialization_
        +getRoleName() string
    }
    class Admin {
        -string department_
        -int clearanceLevel_
        +getRoleName() string
    }
    User <|-- Student
    User <|-- Developer
    User <|-- Admin

    class Assessment {
        <<abstract>>
        -double weightPct_
        +getCategoryName()* string
        +evaluate(ctx)* AssessmentDimensionResult
    }
    class CodeAssessment
    class AlgorithmAssessment
    class SkillAssessment
    class ContributionAssessment
    class ConsistencyAssessment
    Assessment <|-- CodeAssessment
    Assessment <|-- AlgorithmAssessment
    Assessment <|-- SkillAssessment
    Assessment <|-- ContributionAssessment
    Assessment <|-- ConsistencyAssessment

    class AssessmentEngine {
        -vector~unique_ptr~Assessment~~ evaluators_
        -Repository~DeveloperScore~ repo_
        +evaluateDeveloper(ctx) DeveloperScore
        +rankAllDevelopers(...) vector~DeveloperScore~
    }
    AssessmentEngine *-- Assessment

    class Team {
        -int teamId_
        -vector~TeamMember~ members_
        +addMember(m) void
    }
    class TeamMember {
        -string username_
        -string roleInTeam_
    }
    Team *-- TeamMember

    class CodeVault {
        -VersionManager manager_
        +commitVersion(...) Version
        +restore(repo, ver) string
        +diff(repo, vA, vB) ComparisonResult
    }
    class VersionManager {
        -vector~Version~ versions_
        +createVersion(...) Version
    }
    CodeVault *-- VersionManager
```

---

## 4. Use Case Diagram

```mermaid
flowchart LR
    S(["Student / Developer"])
    A(["Admin / Guide"])

    UC1(["Register & Login (Salted SHA-256)"])
    UC2(["Submit Code to CodeSentry"])
    UC3(["Run AlgoPro Timed Benchmarks"])
    UC4(["Commit / Restore / Diff in CodeVault"])
    UC5(["Manage Teams & Weighted Tasks"])
    UC6(["View Explainable Scorecard & SDG 4 Plan"])
    UC7(["View Analytics & Export TXT/CSV Reports"])
    UC8(["Configure Weights & Backup Data"])

    S --> UC1
    S --> UC2
    S --> UC3
    S --> UC4
    S --> UC5
    S --> UC6
    S --> UC7

    A --> UC1
    A --> UC6
    A --> UC7
    A --> UC8
```

---

## 5. Activity Diagram (Developer Evaluation Workflow)

```mermaid
flowchart TD
    Start(["Start Assessment"]) --> CheckUser{"User Exists?"}
    CheckUser -- "No" --> Err["Throw ValidationException"]
    CheckUser -- "Yes" --> CreateScore["Initialize DeveloperScore"]
    CreateScore --> LoopStart["Iterate Polymorphic Assessment Evaluators"]
    LoopStart --> EvalCode["CodeAssessment: Avg CodeSentry Reports"]
    EvalCode --> EvalAlgo["AlgorithmAssessment: Avg AlgoPro Benchmarks"]
    EvalAlgo --> EvalSkill["SkillAssessment: Depth + Breadth"]
    EvalSkill --> EvalContrib["ContributionAssessment & Consistency"]
    EvalContrib --> Sum["Compute Weighted Total (Sum = 100%)"]
    Sum --> Rec["RecommendationEngine: Generate SDG 4 Advice"]
    Rec --> Persist["Save via Repository<DeveloperScore> to assessments.dat"]
    Persist --> Done(["Display Scorecard & Rank"])
```

---

## 6. Data Flow Diagram (Level 1 — CodeVault Green IT Pipeline)

```mermaid
flowchart LR
    Src["User Source Code"] -->|"Commit vN"| VM["VersionManager"]
    VM -->|"v1?"| Base["Store Full v1.base + SHA-256"]
    VM -->|"v2+"| Prev["Restore v(N-1) Chain"]
    Prev -->|"oldContent + newContent"| Diff["DeltaCompressor (LCS DP)"]
    Diff -->|"K / D / A Opcodes + Hash"| Patch["Write vN.delta File"]
    Patch -->|"Compute Actual Bytes"| SA["StorageAnalyzer (SDG 12)"]
    Base --> SA
    SA -->|"Full vs Stored Bytes"| Dash["SDG Impact Report / CSV Export"]
```
