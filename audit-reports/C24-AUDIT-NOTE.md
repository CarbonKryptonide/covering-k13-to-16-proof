# Independent Source & Replay Audit Note for $C(24, 13, 3) = 13$

**Verdict: SOUND.**

## 1. Line-by-Line Audit of the Minimal Independent Verifier (`systems.py` + `verify.cpp` + `capacity.hpp`)

The entire independent exclusion of the two previously open branches ($q_0 = 1$ and $q_0 = 2$ saturated codegree-2 pairs) is implemented in **103 lines of zero-dependency code** (`systems.py`: 24 lines; `verify.cpp`: 23 lines; `capacity.hpp`: 56 lines) using exact integer arithmetic only and zero recursion cutoffs:

1. **Endpoint inventory (`systems.py`):**
   - For $q_0 = 1$, partner degrees $(6, 6)$ and $(6, 7)$ with codegree 2 determine the 2 canonical endpoint systems up to block permutation.
   - For $q_0 = 2$, disjoint supporting pairs $\{0,1\}, \{2,3\}$ and mutual crossing normalize the 4-bit support parts to `(7, 11, 13, 14)` by independent block swaps within each pair. Enumerating all disjoint free-column subsets for the second pair with $h \le z \in \{6, 7\}$ and enforcing all four cross-pair codegrees $\ge 3$ produces the exact 21 canonical two-pair systems (23 systems total in `systems.txt`).
2. **Exact capacity & codegree bounds (`capacity.hpp`):**
   - Remaining block capacities $\mathrm{cap}[j] = 13 - \mathrm{used}[j] \in [0, 13]$ are packed into 4 bit-planes (`planes[0..3]`), computing $\mathrm{dot}(x) = \sum_{j \in x} \mathrm{cap}[j]$ exactly via popcounts.
   - Every unmatched point placed at step $n \ge 2q_0$ has codegree $\ge 3$ with every other point (since all matched pairs are already placed in indices $0 \dots 2q_0-1$). Thus $\mathrm{dot}(x) \ge |x| + 3(\text{need}-1)$ and $\mathrm{pop}(x \cap \mathrm{points}[i]) \le \mathrm{dot}(\mathrm{points}[i]) - 3(\text{need}-1)$ are exact necessary conditions.
   - Because `valid` is sorted in ascending order of degree $d$, `d * need > sum` terminates safely.
3. **Symmetry breaking (`capacity.hpp:14, 42, 53`):**
   - `key(x) = (pop[x]*16 + pop[x & points[0]])*4096 + (4095 - x)` depends only on column-permutation-invariant quantities (`pop[x]` and `pop[x & points[0]]`, where `points[0]` is a fixed endpoint) followed by descending integer mask `4095 - x`.
   - `if (x & ~(x >> 1) & ties) continue;` enforces $\mathrm{bit}(x, j) \le \mathrm{bit}(x, j+1)$ on every contiguous tied column class, placing 1s at the high end to maximize $x$ and hence minimize `key(x)`. Any valid completion minimized lexicographically under prefix-preserving column permutations satisfies this condition at every step; `ties & ~(x ^ (x >> 1))` performs exact contiguous class refinement. Identical masks remain permitted (`l = k` in `capacity.hpp:44`).

## 2. Independent Corroboration & Full Branch Coverage

- **Dual independent searches on $q_0 \in \{1, 2\}$ (23 systems):**
  - Primary excess-budget ascending solver (`rows.cpp`): 22.2M + 16.6M ($q_0=1$) and 15.9M + 12.0M + 10.0M ($q_0=2$) nodes, `witness = 0`, no cutoffs.
  - Independent capacity-plane descending solver (`verify.cpp`): 28.0M + 22.3M ($q_0=1$) and 48.7M ($q_0=2$) nodes, `completions = 0`, no cutoffs (`verify.log`, 77.35 s).
  - Independent local cut-split proof for $q_0 = 1, (4, 5)$ (`tight.py`): 40 unordered cut splits, all excluded in 0.21 s (`tight.log`).
- **Baseline branches ($q_0 = 0$ and $q_0 \in \{3, 4, 5, 6\}$):**
  - Full baseline replay (`baseline/replay24.sh`) passed in 77.93 s (`baseline-replay.log`), with `baseline/SHA256SUMS.txt` 19/19 verified (`baseline-manifest.log`).
  - Independent cross-checks: `closed.py` + `rows.cpp` (11 closed-kernel root systems, 27.7M nodes, 0 witnesses) for $q_0 = 0$; `many.cpp` (all $m \in \{3, 4, 5, 6\}$, 0 completions) for $q_0 \in \{3, 4, 5, 6\}$ (`replay-new.log`, 43/43 jobs passed in 86.245 s).
- **Upper witness (`blocks24.txt`):** 13 distinct 13-subsets covering all $\binom{24}{3} = 2{,}024$ triples (`{1:971, 2:527, 3:434, 4:81, 5:2, 6:6, 7:3}`), verified independently in Python (`smoke_test.py`).
