# Computational Verification Archive: $C(24,13,3) = C(26,14,3) = C(28,15,3) = C(30,16,3) = 13$

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24888077.svg)](https://doi.org/10.5281/zenodo.24888077)

This self-contained archival release supplies the complete, independently audited, and live-replayed computational proofs establishing the four previously open La Jolla Covering Repository (LJCR) `12–13` exact values in the even-point triple-covering family $C(2k-2, k, 3)$:

$$
C(24, 13, 3) = C(26, 14, 3) = C(28, 15, 3) = C(30, 16, 3) = 13 \qquad (k = 13, 14, 15, 16).
$$

Combined with:
- classical exact values for $3 \le k \le 9$ and $k = 12$, plus Rob Gardiner's Lean-verified exact values $C(18,10,3)=12$ (`10.5281/zenodo.23546184`), $C(20,11,3)=12$ (`10.5281/zenodo.23511136`), $C(34,18,3)=13$ (`10.5281/zenodo.23616283`), and $C(2k-2,k,3)=14$ for $k \ge 31$ (`10.5281/zenodo.23512290`), and
- our companion archives establishing $C(2k-2, k, 3) = 14$ for $19 \le k \le 30$ (and the sharp odd-point corollary $C(2k-1, k, 3) = 14 \iff k \ge 10$):
  - `covering-k19-to-27-proof` `v1.1.0` (Zenodo DOI `10.5281/zenodo.24812655`; concept DOI `10.5281/zenodo.24788207`),
  - `cover54-lean4` ($k = 28$, Lean 4.19.0, DOI `10.5281/zenodo.24638094`),
  - `cover56-lean4` ($k = 29$, Lean 4.19.0, DOI `10.5281/zenodo.24588167`; concept DOI `10.5281/zenodo.24588166`),
  - `cover58-lean4` ($k = 30$, Lean 4.19.0, DOI `10.5281/zenodo.24578611`),

this resolves **every parameter $k \ge 3$ of $C(2k-2, k, 3)$ except the single remaining isolated open case $k = 17$, where $13 \le C(32, 17, 3) \le 14$**.

All lower bounds in this archive are **computer-assisted exact integer proofs** (not Lean-formalized), with zero floating-point acceptance steps and zero search cutoffs.

---

## Verification Summary

| $k$ | $(v, k, t)$ | Directory | Upper Witness (13 blocks) | Lower Bound ($b = 12$ excluded) | Independent Audit |
|---:|---|---|---|---|---|
| 13 | $(24, 13, 3)$ | `k13_C24/` | `blocks24.txt` (2,024 triples) | Dual independent C++17 zero-cutoff searches for $q_0 \in \{1, 2\}$ (23 systems) + full baseline & independent cross-checks for $q_0 \in \{0, 3, 4, 5, 6\}$ (86.2 s + 77.9 s) | `audit-reports/C24-AUDIT-NOTE.md` |
| 14 | $(26, 14, 3)$ | `k14_C26/` | `blocks26.txt` (2,600 triples) | Hand proof ($q_0 = 1, 5$) + 3 exact JS replays ($q_0 = 2, 3, 4$) + dual independent C++17 solvers on all 26 nonsaturated $(L, T)$ cases (16.4 s end-to-end) | `audit-reports/C26-AUDIT.md` |
| 15 | $(28, 15, 3)$ | `k15_C28/` | `blocks28.txt` (3,276 triples) | Hand proof (with 3 repaired $m=16, c\in\{6,7\}$ cases in `PROOF-REPAIR.md`) + exact integer replay (`504` twin tuples, `25,200` column-balanced matches, `0` covers; independent Python verified) | `audit-reports/C28-C30-AUDIT.md` |
| 16 | $(30, 16, 3)$ | `k16_C30/` | `blocks.txt` (4,060 triples) | Hand reduction + exact BigInt Gram determinant replay (`729` matrices, `187` PD, `4,960` profiles, `64` exact solutions all with $h \ge 3$; independent Python `Fraction` verified) | `audit-reports/C28-C30-AUDIT.md` |

---

## Quick Verification (< 10 seconds)

Requirements: **Python 3.10+** and **Node.js 20+** (for fast checks); a **C++17 compiler** (`g++` / `c++`) for full reproduction of `k13_C24/` and `k14_C26/`.

```bash
python -E -B smoke_test.py
```

`smoke_test.py` runs 6 checks:
1. Byte-for-byte `SHA256SUMS.txt` verification of every file in this archive.
2. Independent Python triple-coverage verification of all four 13-block upper witnesses (`2,024`, `2,600`, `3,276`, and `4,060` triples).
3. Full live execution of `k16_C30/verify.js` ($C(30,16,3)=13$).
4. Full live execution of `k15_C28/verify.js` ($C(28,15,3)=13$).
5. Syntax check of all JavaScript files + live execution of `k14_C26/verify-saturated-four.js`.
6. Live execution of `k13_C24/tight.py` (40 cut splits for $(4,5)$), plus exact check of `systems.py` (23 systems) and `closed.py` (11 closed-kernel roots).

See [`REPRODUCE.md`](REPRODUCE.md) for full end-to-end C++17/Node.js/Python reproduction commands for all four parameters.
