# Algorithms & Technical Integrity Notes

## 1. CodeVault: Line-Based LCS Delta Compression
- **Files:** `include/codevault/DeltaCompressor.hpp`, `src/codevault/DeltaCompressor.cpp`
- **How it works:**
  1. Split old and new content bijectively into lines (`splitExactLines` preserving presence/absence of trailing newlines).
  2. Trim identical leading prefix and trailing suffix lines in $O(L)$ time to reduce the DP matrix size.
  3. Run Longest Common Subsequence (LCS) dynamic programming (`dp[i][j]`) on the differing middle slice to generate minimal `KEEP`, `DELETE_LINES`, and `ADD_LINE` opcodes.
  4. Compact adjacent `KEEP` and `DELETE_LINES` operations into single run-length records (`K <count>`, `D <count>`).
  5. Compute SHA-256 digests (`PasswordHasher::sha256`) for both source and target strings and embed them in the `DP1` patch header.
  6. During restoration (`applyPatch` / `reconstructFromChain`), verify source and target SHA-256 checksums and throw `CorruptedPatchException` on any mismatch or truncation.

## 2. AlgoPro: Live Empirical Benchmarking (9 Algorithms)
- **Files:** `include/algopro/PerformanceBenchmark.hpp`, `src/algopro/PerformanceBenchmark.cpp`
- **Supported Algorithms:**
  - Searching (`N = 500, 2000, 8000, 20000`): Linear Search, Binary Search
  - Sorting (`N = 100, 300, 600, 1200`): Bubble Sort, Selection Sort, Insertion Sort, Merge Sort, Quick Sort
  - Graph Traversal (`V = 100, 300, 600, 1200`): Breadth-First Search (BFS), Depth-First Search (DFS)
- **Honest Complexity Handling:**
  - Benchmarks actually execute using Win32 `QueryPerformanceCounter` (`std::chrono::steady_clock` fallback on POSIX) and a `volatile` sink so `-O2` optimization cannot elide loops.
  - Best Case, Average Case, and Worst Case inputs are constructed explicitly (e.g., sorted vs. random vs. reverse-sorted arrays, and left-pivot $O(n^2)$ trigger on Quick Sort worst case).
  - For arbitrary custom code snippets (`inspectCustomSnippet`), the system inspects loop-nesting depth and self-calls and **explicitly warns** users that static text inspection is heuristic rather than formal asymptotic proof.

## 3. CodeSentry: Lexical & Structural Heuristic Scanning
- **Files:** `include/codesentry/CodeAnalyzer.hpp`, `src/codesentry/CodeAnalyzer.cpp`, `CodingStandardChecker.cpp`
- Strips string literals and `//` / `/* ... */` comments cleanly before counting braces, nesting depth, function/class definitions, and branching tokens.
- Uses a 3-line normalized sliding window hash map to flag duplicated logic blocks without claiming to perform full compiler semantic AST resolution.
