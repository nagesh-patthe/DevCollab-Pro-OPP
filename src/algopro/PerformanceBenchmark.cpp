#include "algopro/PerformanceBenchmark.hpp"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include <algorithm>
#include <chrono>
#include <numeric>
#include <queue>
#include <random>
#include <regex>
#include <stack>
#include <vector>

namespace devcollab::algopro {

namespace {

volatile long long g_benchmarkSink = 0;

int linearSearch(const std::vector<int>& arr, int target, long long& ops) {
    for (size_t i = 0; i < arr.size(); ++i) {
        ++ops;
        if (arr[i] == target) return static_cast<int>(i);
    }
    return -1;
}

int binarySearch(const std::vector<int>& arr, int target, long long& ops) {
    int lo = 0;
    int hi = static_cast<int>(arr.size()) - 1;
    while (lo <= hi) {
        ++ops;
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

void bubbleSort(std::vector<int>& a, long long& ops) {
    size_t n = a.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < n - i; ++j) {
            ++ops;
            if (a[j] > a[j + 1]) {
                std::swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(std::vector<int>& a, long long& ops) {
    size_t n = a.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t minIdx = i;
        for (size_t j = i + 1; j < n; ++j) {
            ++ops;
            if (a[j] < a[minIdx]) minIdx = j;
        }
        if (minIdx != i) std::swap(a[i], a[minIdx]);
    }
}

void insertionSort(std::vector<int>& a, long long& ops) {
    size_t n = a.size();
    for (size_t i = 1; i < n; ++i) {
        int key = a[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0) {
            ++ops;
            if (a[j] > key) {
                a[j + 1] = a[j];
                --j;
            } else {
                break;
            }
        }
        a[j + 1] = key;
    }
}

void mergeRange(std::vector<int>& a, std::vector<int>& tmp, int l, int m, int r, long long& ops) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        ++ops;
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
    }
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int x = l; x <= r; ++x) a[x] = tmp[x];
}

void mergeSortRec(std::vector<int>& a, std::vector<int>& tmp, int l, int r, long long& ops) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSortRec(a, tmp, l, m, ops);
    mergeSortRec(a, tmp, m + 1, r, ops);
    mergeRange(a, tmp, l, m, r, ops);
}

void quickSortRec(std::vector<int>& a, int lo, int hi, long long& ops, bool badPivot = false) {
    if (lo >= hi) return;
    int pivot = badPivot ? a[lo] : a[lo + (hi - lo) / 2];
    int i = lo, j = hi;
    while (i <= j) {
        while (a[i] < pivot) { ++i; ++ops; }
        while (a[j] > pivot) { --j; ++ops; }
        if (i <= j) {
            std::swap(a[i], a[j]);
            ++i;
            --j;
        }
    }
    if (lo < j) quickSortRec(a, lo, j, ops, badPivot);
    if (i < hi) quickSortRec(a, i, hi, ops, badPivot);
}

int runBFS(const std::vector<std::vector<int>>& adj, long long& ops) {
    std::vector<bool> vis(adj.size(), false);
    std::queue<int> q;
    int visitedCount = 0;
    for (size_t start = 0; start < adj.size(); ++start) {
        if (vis[start]) continue;
        vis[start] = true;
        q.push(static_cast<int>(start));
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++visitedCount;
            ++ops;
            for (int v : adj[u]) {
                ++ops;
                if (!vis[v]) {
                    vis[v] = true;
                    q.push(v);
                }
            }
        }
    }
    return visitedCount;
}

int runDFS(const std::vector<std::vector<int>>& adj, long long& ops) {
    std::vector<bool> vis(adj.size(), false);
    std::stack<int> st;
    int visitedCount = 0;
    for (size_t start = 0; start < adj.size(); ++start) {
        if (vis[start]) continue;
        st.push(static_cast<int>(start));
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            ++ops;
            if (vis[u]) continue;
            vis[u] = true;
            ++visitedCount;
            for (int v : adj[u]) {
                ++ops;
                if (!vis[v]) st.push(v);
            }
        }
    }
    return visitedCount;
}

std::vector<std::vector<int>> buildGraph(int V, int edgesPerNode) {
    std::vector<std::vector<int>> adj(static_cast<size_t>(V));
    for (int u = 0; u < V; ++u) {
        for (int step = 1; step <= edgesPerNode; ++step) {
            int v = (u + step) % V;
            if (v != u) adj[u].push_back(v);
        }
    }
    return adj;
}

double nowMicros() {
#ifdef _WIN32
    static LARGE_INTEGER freq = []() {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (static_cast<double>(counter.QuadPart) * 1000000.0) / static_cast<double>(freq.QuadPart);
#else
    using Clock = std::chrono::steady_clock;
    return std::chrono::duration<double, std::micro>(Clock::now().time_since_epoch()).count();
#endif
}

template <typename Fn>
double measureMicros(int repeats, Fn fn) {
    int safeRepeats = std::max(1, repeats);
    double t0 = nowMicros();
    for (int r = 0; r < safeRepeats; ++r) {
        fn();
    }
    double t1 = nowMicros();
    return (t1 - t0) / static_cast<double>(safeRepeats);
}

} // namespace

std::vector<BenchmarkPoint> PerformanceBenchmark::runSuite(AlgorithmType type) {
    std::vector<BenchmarkPoint> results;
    std::mt19937 rng(42);
    auto cat = Algorithm::fromType(type).getCategory();

    if (cat == AlgorithmCategory::SEARCHING) {
        std::vector<int> sizes = {500, 2000, 8000, 20000};
        for (int n : sizes) {
            std::vector<int> data(static_cast<size_t>(n));
            std::iota(data.begin(), data.end(), 0);
            int repeats = (n >= 8000) ? 200 : 400;

            int bestTarget = (type == AlgorithmType::BINARY_SEARCH) ? data[n / 2] : data[0];
            int avgTarget = data[n / 3];
            int worstTarget = -1;

            long long opsBest = 0, opsAvg = 0, opsWorst = 0;
            auto exec = [&](int tgt, long long& ops) {
                int idx = (type == AlgorithmType::BINARY_SEARCH)
                              ? binarySearch(data, tgt, ops)
                              : linearSearch(data, tgt, ops);
                g_benchmarkSink += idx;
            };

            double bestUs = measureMicros(repeats, [&]() { exec(bestTarget, opsBest); });
            double avgUs = measureMicros(repeats, [&]() { exec(avgTarget, opsAvg); });
            double worstUs = measureMicros(repeats, [&]() { exec(worstTarget, opsWorst); });
            results.push_back({n, bestUs, avgUs, worstUs, opsWorst / repeats});
        }
    } else if (cat == AlgorithmCategory::SORTING) {
        std::vector<int> sizes = {100, 300, 600, 1200};
        for (int n : sizes) {
            std::vector<int> sorted(static_cast<size_t>(n));
            std::iota(sorted.begin(), sorted.end(), 0);
            std::vector<int> reversed = sorted;
            std::reverse(reversed.begin(), reversed.end());
            std::vector<int> randomArr = sorted;
            std::shuffle(randomArr.begin(), randomArr.end(), rng);

            int repeats = (n >= 600) ? 3 : 8;
            auto runSort = [&](const std::vector<int>& src, bool badPivot, long long& opsOut) {
                std::vector<int> work = src;
                if (type == AlgorithmType::BUBBLE_SORT) bubbleSort(work, opsOut);
                else if (type == AlgorithmType::SELECTION_SORT) selectionSort(work, opsOut);
                else if (type == AlgorithmType::INSERTION_SORT) insertionSort(work, opsOut);
                else if (type == AlgorithmType::MERGE_SORT) {
                    std::vector<int> tmp(work.size());
                    mergeSortRec(work, tmp, 0, static_cast<int>(work.size()) - 1, opsOut);
                } else {
                    quickSortRec(work, 0, static_cast<int>(work.size()) - 1, opsOut, badPivot);
                }
                g_benchmarkSink += work.front();
            };

            long long opsB = 0, opsA = 0, opsW = 0;
            double bestUs = measureMicros(repeats, [&]() { runSort(sorted, false, opsB); });
            double avgUs = measureMicros(repeats, [&]() { runSort(randomArr, false, opsA); });
            double worstUs = measureMicros(repeats, [&]() { runSort(reversed, type == AlgorithmType::QUICK_SORT, opsW); });
            results.push_back({n, bestUs, avgUs, worstUs, opsW / repeats});
        }
    } else {
        std::vector<int> sizes = {100, 300, 600, 1200};
        for (int v : sizes) {
            auto sparse = buildGraph(v, 2);
            auto medium = buildGraph(v, 6);
            auto dense = buildGraph(v, std::min(v - 1, 20));
            int repeats = 10;

            auto runG = [&](const std::vector<std::vector<int>>& g, long long& opsOut) {
                int cnt = (type == AlgorithmType::BFS) ? runBFS(g, opsOut) : runDFS(g, opsOut);
                g_benchmarkSink += cnt;
            };

            long long opsB = 0, opsA = 0, opsW = 0;
            double bestUs = measureMicros(repeats, [&]() { runG(sparse, opsB); });
            double avgUs = measureMicros(repeats, [&]() { runG(medium, opsA); });
            double worstUs = measureMicros(repeats, [&]() { runG(dense, opsW); });
            results.push_back({v, bestUs, avgUs, worstUs, opsW / repeats});
        }
    }

    return results;
}

CustomHeuristicResult PerformanceBenchmark::inspectCustomSnippet(const std::string& sourceCode,
                                                                 const std::string& declaredComplexity) {
    static const std::regex loopRe(R"(\b(?:for|while)\s*\()");
    int currentLoopDepth = 0;
    int maxLoopNesting = 0;
    int braceDepth = 0;
    std::vector<int> loopEntryBraceDepths;

    for (size_t i = 0; i < sourceCode.size(); ++i) {
        if (sourceCode.compare(i, 3, "for") == 0 || sourceCode.compare(i, 5, "while") == 0) {
            std::string slice = sourceCode.substr(i, std::min<size_t>(16, sourceCode.size() - i));
            if (std::regex_search(slice, loopRe)) {
                ++currentLoopDepth;
                if (currentLoopDepth > maxLoopNesting) maxLoopNesting = currentLoopDepth;
                loopEntryBraceDepths.push_back(braceDepth);
            }
        }
        if (sourceCode[i] == '{') {
            ++braceDepth;
        } else if (sourceCode[i] == '}') {
            braceDepth = std::max(0, braceDepth - 1);
            while (!loopEntryBraceDepths.empty() && braceDepth <= loopEntryBraceDepths.back()) {
                loopEntryBraceDepths.pop_back();
                currentLoopDepth = std::max(0, currentLoopDepth - 1);
            }
        }
    }

    bool rec = false;
    static const std::regex fnNameRe(R"(\b[A-Za-z_][A-Za-z0-9_<>:]*\s+([A-Za-z_][A-Za-z0-9_]*)\s*\()");
    std::smatch m;
    if (std::regex_search(sourceCode, m, fnNameRe)) {
        std::string fname = m[1].str();
        size_t bodyStart = static_cast<size_t>(m.position(0) + m.length(0));
        if (sourceCode.find(fname + "(", bodyStart) != std::string::npos) {
            rec = true;
        }
    }

    std::string est = "O(1)";
    if (maxLoopNesting >= 3) est = "O(n^3) or higher (heuristic)";
    else if (maxLoopNesting == 2) est = "O(n^2) (nested loop heuristic)";
    else if (maxLoopNesting == 1) est = rec ? "O(n log n) / Recursive + Loop (heuristic)" : "O(n) (single loop heuristic)";
    else if (rec) est = "Recursive (logarithmic/linear/exponential depending on branching)";

    return {
        declaredComplexity.empty() ? "Not declared" : declaredComplexity,
        maxLoopNesting,
        rec,
        est,
        "Heuristic loop-depth check only; exact asymptotic complexity cannot be proven automatically from arbitrary source text."
    };
}

} // namespace devcollab::algopro
