// DevCollab Pro 2.0 — Optional Static Web Showcase Controller
// Strictly browser-side interactive preview complementing the standalone C++17 console application.

const TAB_BUTTONS = Array.from(document.querySelectorAll('[role="tab"]'));
const TAB_PANELS = Array.from(document.querySelectorAll('[role="tabpanel"]'));

function activateTab(btn) {
  TAB_BUTTONS.forEach((b) => {
    const selected = b === btn;
    b.setAttribute("aria-selected", String(selected));
    b.tabIndex = selected ? 0 : -1;
  });
  TAB_PANELS.forEach((p) => {
    p.hidden = p.id !== btn.getAttribute("aria-controls");
  });
}

TAB_BUTTONS.forEach((btn, idx) => {
  btn.addEventListener("click", () => activateTab(btn));
  btn.addEventListener("keydown", (e) => {
    if (e.key === "ArrowRight") {
      const next = TAB_BUTTONS[(idx + 1) % TAB_BUTTONS.length];
      next.focus();
      activateTab(next);
    } else if (e.key === "ArrowLeft") {
      const prev = TAB_BUTTONS[(idx - 1 + TAB_BUTTONS.length) % TAB_BUTTONS.length];
      prev.focus();
      activateTab(prev);
    }
  });
});

// 1. CodeSentry Interactive Browser Heuristic Preview (matches src/codesentry rules)
const PRESET_CLEAN = `// Clean Modular C++ Service Example
#include <iostream>
#include <vector>
#include <algorithm>

class SubmissionProcessor {
private:
    std::vector<int> scores_;
    std::string moduleName_;
public:
    explicit SubmissionProcessor(const std::string& name)
        : moduleName_(name) {}

    // Adds a clamped score within [0, 100]
    void addScore(int score) {
        if (score < 0) score = 0;
        if (score > 100) score = 100;
        scores_.push_back(score);
    }

    // Computes arithmetic mean safely
    double computeMean() const {
        if (scores_.empty()) return 0.0;
        long sum = 0;
        for (int s : scores_) sum += s;
        return static_cast<double>(sum) / scores_.size();
    }
};`;

const PRESET_LEGACY = `#include <cstdio>
#include <cstring>
using namespace std;

class helperNode {
public:
    char buf[32];
    void copyUnsafe(const char* src) {
        strcpy(buf, src);
        if (strlen(buf) > 5) {
            if (buf[0] == 'A') {
                if (buf[1] == 'B') {
                    if (buf[2] == 'C') {
                        printf("Deep branch match\\n");
                    }
                }
            }
        }
    }
};`;

const codeInput = document.getElementById("cs-code-input");
const csResults = document.getElementById("cs-results");

function analyzeCodePreview(src) {
  const lines = src.split(/\r?\n/);
  let codeLines = 0;
  let commentLines = 0;
  let blankLines = 0;
  let longLines = 0;
  let maxDepth = 0;
  let depth = 0;
  let branching = 1;
  const findings = [];
  const advice = [];

  const unsafeRe = /\b(gets|strcpy|strcat|sprintf|scanf)\s*\(/;
  const badClassRe = /\bclass\s+([a-z][A-Za-z0-9_]*)/;

  lines.forEach((raw, idx) => {
    const trimmed = raw.trim();
    if (!trimmed) {
      blankLines++;
      return;
    }
    if (trimmed.startsWith("//") || trimmed.startsWith("/*") || trimmed.startsWith("*")) {
      commentLines++;
    } else {
      codeLines++;
    }
    if (raw.length > 120) longLines++;

    for (const ch of raw) {
      if (ch === "{") {
        depth++;
        if (depth > maxDepth) maxDepth = depth;
      } else if (ch === "}") {
        depth = Math.max(0, depth - 1);
      }
    }
    if (/\b(if|else\s+if|for|while|case|catch)\b/.test(trimmed)) branching++;
    if (trimmed.includes("using namespace std;")) {
      findings.push(`Line ${idx + 1}: Avoid global 'using namespace std;' in headers/modules.`);
    }
    const unsafeMatch = trimmed.match(unsafeRe);
    if (unsafeMatch) {
      findings.push(`Line ${idx + 1}: Unsafe C call '${unsafeMatch[1]}()' detected — prefer bounded std::string/snprintf.`);
    }
    const clsMatch = trimmed.match(badClassRe);
    if (clsMatch) {
      findings.push(`Line ${idx + 1}: Class '${clsMatch[1]}' should start with PascalCase uppercase letter.`);
    }
  });

  // 3-line normalized duplication check
  const normalized = lines
    .map((l) => l.replace(/\s+/g, " ").trim())
    .filter((l) => l.length > 4 && !l.startsWith("//"));
  const seenWin = new Set();
  let dupBlocks = 0;
  for (let i = 0; i + 2 < normalized.length; i++) {
    const win = `${normalized[i]}|${normalized[i + 1]}|${normalized[i + 2]}`;
    if (seenWin.has(win)) dupBlocks++;
    seenWin.add(win);
  }

  let structure = 30.0;
  if (maxDepth > 4) structure -= Math.min(10, (maxDepth - 4) * 3);
  if (branching > 10) structure -= Math.min(8, (branching - 10) * 1.5);

  const commentRatio = codeLines > 0 ? (commentLines / codeLines) * 100 : 0;
  let readability = 20.0;
  if (commentRatio < 8) {
    readability -= 6;
    advice.push("Increase inline/doc comment density above 10% to clarify non-obvious intent (SDG 4).");
  }
  if (longLines > 0) {
    readability -= Math.min(6, longLines * 2);
    advice.push("Wrap lines exceeding 120 characters for cleaner code reviews.");
  }

  let standards = 25.0 - Math.min(25, findings.length * 6);
  let maintainability = 25.0 - Math.min(15, dupBlocks * 5);

  if (findings.length > 0) {
    advice.push("Replace unsafe C string calls and avoid 'using namespace std;'.");
  }
  if (maxDepth > 4) {
    advice.push("Flatten deeply nested conditionals using early returns.");
  }
  if (advice.length === 0) {
    advice.push("Clean structure, naming, and safety posture across all checked rules.");
  }

  const total = Math.max(0, Math.min(100, structure + readability + standards + maintainability));
  const grade = total >= 90 ? "A+ (Excellent)" : total >= 80 ? "A (Very Good)" : total >= 70 ? "B (Good)" : "C (Needs Refactoring)";

  return {
    total,
    grade,
    codeLines,
    commentLines,
    blankLines,
    maxDepth,
    branching,
    dupBlocks,
    structure,
    readability,
    standards,
    maintainability,
    findings,
    advice,
  };
}

function renderCodeSentryResult() {
  if (!codeInput || !csResults) return;
  const r = analyzeCodePreview(codeInput.value);
  const badgeCls = r.total >= 85 ? "badge-good" : r.total >= 65 ? "badge-warn" : "badge-bad";

  csResults.innerHTML = `
    <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:0.85rem;gap:0.5rem;flex-wrap:wrap;">
      <strong>Estimated Quality Score</strong>
      <span class="badge-score ${badgeCls}">${r.total.toFixed(1)} / 100 · ${r.grade}</span>
    </div>
    <div class="bar-track" style="margin-bottom:1rem;"><div class="bar-fill" style="width:${r.total.toFixed(1)}%"></div></div>
    <div class="grid-4" style="grid-template-columns:repeat(2,minmax(0,1fr));gap:0.6rem;margin-bottom:0.85rem;">
      <div class="notice"><strong>Structure:</strong> ${r.structure.toFixed(1)} / 30<br><small>Max Depth: ${r.maxDepth}, Branch: ${r.branching}</small></div>
      <div class="notice"><strong>Readability:</strong> ${r.readability.toFixed(1)} / 20<br><small>LOC: ${r.codeLines}, Comments: ${r.commentLines}</small></div>
      <div class="notice"><strong>Standards:</strong> ${r.standards.toFixed(1)} / 25<br><small>Findings: ${r.findings.length}</small></div>
      <div class="notice"><strong>Maintainability:</strong> ${r.maintainability.toFixed(1)} / 25<br><small>Dup 3-line windows: ${r.dupBlocks}</small></div>
    </div>
    <strong style="font-size:0.86rem;">Findings & SDG 4 Advice:</strong>
    <ul class="finding-list">
      ${r.findings.map((f) => `<li style="border-left-color:var(--accent-red);">${escapeHtml(f)}</li>`).join("")}
      ${r.advice.map((a) => `<li>${escapeHtml(a)}</li>`).join("")}
    </ul>
  `;
}

function escapeHtml(s) {
  return s.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
}

if (codeInput) {
  codeInput.value = PRESET_CLEAN;
  renderCodeSentryResult();
  document.getElementById("cs-analyze-btn")?.addEventListener("click", renderCodeSentryResult);
  document.getElementById("cs-preset-clean")?.addEventListener("click", () => {
    codeInput.value = PRESET_CLEAN;
    renderCodeSentryResult();
  });
  document.getElementById("cs-preset-legacy")?.addEventListener("click", () => {
    codeInput.value = PRESET_LEGACY;
    renderCodeSentryResult();
  });
}

// 2. CodeVault LCS Delta Compressor Simulator (matches DeltaCompressor K / D / A logic)
const BASE_DEFAULT = `// DevCollab Sample Service Module - v1
#include <iostream>
#include <vector>
#include <algorithm>

class SubmissionProcessor {
private:
    std::vector<int> scores_;
    std::string moduleName_;
    bool initialized_;
public:
    explicit SubmissionProcessor(const std::string& name)
        : moduleName_(name), initialized_(true) {}

    void addScore(int score) {
        if (score < 0) score = 0;
        if (score > 100) score = 100;
        scores_.push_back(score);
    }

    double computeMean() const {
        if (scores_.empty()) return 0.0;
        long sum = 0;
        for (int s : scores_) sum += s;
        return static_cast<double>(sum) / scores_.size();
    }
};`;

const TARGET_DEFAULT = BASE_DEFAULT.replace(
  "// DevCollab Sample Service Module - v1",
  "// DevCollab Sample Service Module - v2"
).replace(
  "};",
  `    void reset() { scores_.clear(); }\n};`
);

function computeLCSDelta(oldText, newText) {
  const a = oldText.split("\n");
  const b = newText.split("\n");
  const n = a.length;
  const m = b.length;

  let prefix = 0;
  while (prefix < n && prefix < m && a[prefix] === b[prefix]) prefix++;
  let suffix = 0;
  while (suffix < n - prefix && suffix < m - prefix && a[n - 1 - suffix] === b[m - 1 - suffix]) {
    suffix++;
  }

  const aMid = a.slice(prefix, n - suffix);
  const bMid = b.slice(prefix, m - suffix);
  const r = aMid.length;
  const c = bMid.length;
  const dp = Array.from({ length: r + 1 }, () => new Array(c + 1).fill(0));

  for (let i = r - 1; i >= 0; i--) {
    for (let j = c - 1; j >= 0; j--) {
      if (aMid[i] === bMid[j]) dp[i][j] = 1 + dp[i + 1][j + 1];
      else dp[i][j] = Math.max(dp[i + 1][j], dp[i][j + 1]);
    }
  }

  const ops = [];
  if (prefix > 0) ops.push({ type: "K", count: prefix });

  let i = 0;
  let j = 0;
  while (i < r && j < c) {
    if (aMid[i] === bMid[j]) {
      pushOp(ops, "K", 1);
      i++;
      j++;
    } else if (dp[i + 1][j] >= dp[i][j + 1]) {
      pushOp(ops, "D", 1);
      i++;
    } else {
      ops.push({ type: "A", text: bMid[j] });
      j++;
    }
  }
  while (i < r) {
    pushOp(ops, "D", 1);
    i++;
  }
  while (j < c) {
    ops.push({ type: "A", text: bMid[j] });
    j++;
  }
  if (suffix > 0) pushOp(ops, "K", suffix);

  const encodedOps = ops.map((op) => (op.type === "A" ? `A ${op.text}` : `${op.type} ${op.count}`));
  const patchText = `DP1\n${encodedOps.length}\n${encodedOps.join("\n")}\n`;
  const rawBytes = new TextEncoder().encode(newText).length;
  const patchBytes = new TextEncoder().encode(patchText).length;
  const savedPct = rawBytes > 0 ? ((rawBytes - patchBytes) / rawBytes) * 100 : 0;

  return { rawBytes, patchBytes, savedPct, patchText };
}

function pushOp(ops, type, cnt) {
  if (ops.length > 0 && ops[ops.length - 1].type === type) {
    ops[ops.length - 1].count += cnt;
  } else {
    ops.push({ type, count: cnt });
  }
}

const cvBase = document.getElementById("cv-base-input");
const cvTarget = document.getElementById("cv-target-input");
const cvStats = document.getElementById("cv-stats");
const cvPatchOut = document.getElementById("cv-patch-out");

function runDeltaPreview() {
  if (!cvBase || !cvTarget) return;
  const res = computeLCSDelta(cvBase.value, cvTarget.value);
  const badgeCls = res.savedPct >= 60 ? "badge-good" : "badge-warn";
  cvStats.innerHTML = `
    <span class="notice"><strong>Raw v2 Snapshot:</strong> ${res.rawBytes} bytes</span>
    <span class="notice"><strong>Delta Patch Stored:</strong> ${res.patchBytes} bytes</span>
    <span class="badge-score ${badgeCls}">Saved ${res.savedPct.toFixed(1)}%</span>
  `;
  cvPatchOut.textContent = res.patchText;
}

if (cvBase && cvTarget) {
  cvBase.value = BASE_DEFAULT;
  cvTarget.value = TARGET_DEFAULT;
  runDeltaPreview();
  document.getElementById("cv-run-btn")?.addEventListener("click", runDeltaPreview);
}

// 3. Interactive Assessment Weight Calculator (Group SY06 top score raw inputs: 100, 94, 90, 84, 79.2)
const WEIGHT_IDS = [
  { id: "w-code", lbl: "lbl-code", raw: 100.0 },
  { id: "w-algo", lbl: "lbl-algo", raw: 94.0 },
  { id: "w-skill", lbl: "lbl-skill", raw: 90.0 },
  { id: "w-contrib", lbl: "lbl-contrib", raw: 84.0 },
  { id: "w-consist", lbl: "lbl-consist", raw: 79.2 },
];

function updateWeightCalc() {
  let sumWeights = 0;
  let weighted = 0;
  WEIGHT_IDS.forEach((item) => {
    const el = document.getElementById(item.id);
    const out = document.getElementById(item.lbl);
    if (!el || !out) return;
    const w = Number(el.value);
    out.textContent = `${w}%`;
    sumWeights += w;
    weighted += item.raw * (w / 100.0);
  });
  const totalOut = document.getElementById("w-total-out");
  const statusOut = document.getElementById("w-status-out");
  if (!totalOut || !statusOut) return;
  if (Math.abs(sumWeights - 100) < 0.01) {
    statusOut.className = "badge-score badge-good";
    statusOut.textContent = `Weights Sum = ${sumWeights}% (Valid)`;
    totalOut.textContent = `${weighted.toFixed(2)} / 100.00`;
  } else {
    statusOut.className = "badge-score badge-bad";
    statusOut.textContent = `Weights Sum = ${sumWeights}% (Must equal 100%)`;
    totalOut.textContent = `Invalid sum (${weighted.toFixed(2)})`;
  }
}

WEIGHT_IDS.forEach((item) => {
  document.getElementById(item.id)?.addEventListener("input", updateWeightCalc);
});
document.getElementById("w-reset-btn")?.addEventListener("click", () => {
  const defaults = [30, 25, 20, 15, 10];
  WEIGHT_IDS.forEach((item, i) => {
    const el = document.getElementById(item.id);
    if (el) el.value = String(defaults[i]);
  });
  updateWeightCalc();
});
updateWeightCalc();

// 4. OOP Concepts Filter
const OOP_SEARCH = document.getElementById("oop-filter");
const OOP_ROWS = Array.from(document.querySelectorAll("#oop-table tbody tr"));
OOP_SEARCH?.addEventListener("input", (e) => {
  const q = e.target.value.trim().toLowerCase();
  OOP_ROWS.forEach((row) => {
    row.hidden = q && !row.textContent.toLowerCase().includes(q);
  });
});
