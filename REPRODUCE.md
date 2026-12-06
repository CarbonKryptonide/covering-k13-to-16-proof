# Clean-Room Reproduction Guide (`covering-k13-to-16-release`)

## Software Requirements

- **Quick verification (`smoke_test.py`, ~5–10 s):** Python 3.10+ and Node.js 20+ (zero third-party packages).
- **Full computational reproduction (all 4 parameters, ~3–4 minutes on a multi-core CPU):** Python 3.10+, Node.js 20+, and a C++17 compiler (`g++` or `clang++` with `-O3 -std=c++17`) on Linux, macOS, or Windows WSL.

Note: Always pass `-E` (or keep `PYTHONOPTIMIZE` unset) when running scripts that use Python `assert`.

---

## 1. Quick Integrity & Live Smoke Test (~5–10 seconds)

From the repository root:

```bash
python3 -E -B smoke_test.py
```

Expected final line:

```text
ALL 6/6 RELEASE SMOKE TESTS PASSED.
```

---

## 2. Full Live Reproduction by Parameter

### $k = 16$: $C(30, 16, 3) = 13$ (`k16_C30/`, < 1 s)

```bash
cd k16_C30
node verify.js
```

Expected output: `{ triples: 4060, matrices: 187, profiles: 4960, compatible: { '3': 4, '4': 36, '5': 12, '6': 8, '7': 4 } }`.

### $k = 15$: $C(28, 15, 3) = 13$ (`k15_C28/`, ~1 s)

```bash
cd k15_C28
node verify.js
```

Expected output: `{ survivors: { '6': 504, '7': 0, '8': 0 }, matches: { '6': 25200, '7': 0, '8': 0 } }`.
See `k15_C28/PROOF-REPAIR.md` and `audit-reports/C28-C30-AUDIT.md` for the three repaired $m=16, c\in\{6,7\}$ hand exclusions.

### $k = 14$: $C(26, 14, 3) = 13$ (`k14_C26/`, ~20 s)

```bash
cd k14_C26
sh verify26.sh
```

To also run the independent second C++17 nonsaturated solver across all 26 $(L, T)$ cases:

```bash
cd k14_C26/independent-audit
g++ -O3 -std=c++17 verify26-independent.cpp -o /tmp/check26-independent
for row in '14 3 7' '15 3 7' '16 4 8' '17 4 8' '18 6 9' '19 8 9'; do
  set -- $row
  for t in $(seq $2 $3); do /tmp/check26-independent $1 $t || exit 1; done
done
```

Every line must end in `EMPTY` with exit code 0.

### $k = 13$: $C(24, 13, 3) = 13$ (`k13_C24/`, ~2.5 min)

```bash
cd k13_C24
python3 -E replay_new.py
python3 -E tight.py
cd baseline && sha256sum --check SHA256SUMS.txt && sh replay24.sh
```

Expected results:
- `replay_new.py`: `PASS 43 complete jobs` (covers both independent C++17 verifiers on all 23 $q_0 \in \{1, 2\}$ endpoint systems, the 11 closed-kernel roots for $q_0 = 0$, and independent $q_0 \in \{3, 4, 5, 6\}$ verification).
- `tight.py`: 40 cut splits for $q_0 = 1, (4,5)$, zero feasible splits.
- `baseline/replay24.sh`: `33 nonsaturated twin inventories complete` and all `low-L` jobs end in `witness=0 cutoff=0`.
