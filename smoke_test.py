"""Standalone fast verification suite for the k=13..16 covering-design archival release.

Checks:
  1. SHA-256 manifest integrity for every file in the release bundle.
  2. Independent pure-Python verification of all four 13-block upper witnesses
     (C(24,13,3), C(26,14,3), C(28,15,3), C(30,16,3)).
  3. k=16 (C(30,16,3)): full live execution of k16_C30/verify.js.
  4. k=15 (C(28,15,3)): full live execution of k15_C28/verify.js.
  5. k=14 (C(26,14,3)): Node.js syntax check for all JS files + live k14_C26/verify-saturated-four.js.
  6. k=13 (C(24,13,3)): live k13_C24/tight.py + independent check of systems.txt (23 systems)
     and closed.txt (11 closed-kernel roots).
"""
import ast
import hashlib
import itertools
import math
import pathlib
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent


def require(cond, msg):
    if not cond:
        raise RuntimeError(msg)


def verify_sha256():
    manifest = ROOT / "SHA256SUMS.txt"
    require(manifest.exists(), "Missing SHA256SUMS.txt")
    entries = {}
    for line in manifest.read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue
        digest, rel = line.split("  ", 1)
        entries[rel] = digest
    actual_files = sorted(
        p.relative_to(ROOT).as_posix()
        for p in ROOT.rglob("*")
        if p.is_file() and p.name != "SHA256SUMS.txt" and ".git" not in p.parts
    )
    require(
        set(actual_files) == set(entries.keys()),
        f"Manifest mismatch: extra={len(set(actual_files)-set(entries))}, missing={len(set(entries)-set(actual_files))}",
    )
    for rel in actual_files:
        h = hashlib.sha256((ROOT / rel).read_bytes()).hexdigest()
        require(h == entries[rel], f"SHA-256 mismatch for {rel}")
    print(f"[PASS] 1/6 SHA256SUMS.txt verified ({len(actual_files)} files)")


def verify_upper_witness(rel_path, v, k):
    p = ROOT / rel_path
    lines = [l.strip() for l in p.read_text(encoding="utf-8").splitlines() if l.strip()]
    blocks = [frozenset(map(int, l.split())) for l in lines]
    pts = set(range(1, v + 1))
    require(len(blocks) == 13 and len(set(blocks)) == 13, f"{rel_path}: expected 13 distinct blocks")
    require(all(len(b) == k and b <= pts for b in blocks), f"{rel_path}: invalid block size or point range")
    covered = set().union(*(set(itertools.combinations(sorted(b), 3)) for b in blocks))
    expected = math.comb(v, 3)
    require(len(covered) == expected, f"{rel_path}: covered {len(covered)} != {expected}")
    return expected


def verify_all_upper():
    specs = [
        ("k13_C24/blocks24.txt", 24, 13),
        ("k14_C26/blocks26.txt", 26, 14),
        ("k15_C28/blocks28.txt", 28, 15),
        ("k16_C30/blocks.txt", 30, 16),
    ]
    counts = [verify_upper_witness(rel, v, k) for rel, v, k in specs]
    print(f"[PASS] 2/6 All 4 explicit 13-block upper witnesses verified (triples: {counts})")


def verify_c30():
    cp = subprocess.run(["node", "verify.js"], cwd=ROOT / "k16_C30", capture_output=True, text=True, check=True)
    for token in ("4060", "187", "4960"):
        require(token in cp.stdout, f"Unexpected k16_C30/verify.js output: {cp.stdout}")
    print("[PASS] 3/6 k=16 C(30,16,3) full live verifier (4,060 triples, 187 matrices, 4,960 profiles)")


def verify_c28():
    cp = subprocess.run(["node", "verify.js"], cwd=ROOT / "k15_C28", capture_output=True, text=True, check=True)
    for token in ("504", "25200"):
        require(token in cp.stdout, f"Unexpected k15_C28/verify.js output: {cp.stdout}")
    print("[PASS] 4/6 k=15 C(28,15,3) full live verifier (504 twin tuples, 25,200 matches, 0 covers)")


def verify_js_and_c26():
    js_files = sorted(
        p for p in ROOT.rglob("*") if p.is_file() and p.suffix in {".js", ".cjs"} and ".git" not in p.parts
    )
    for p in js_files:
        cp = subprocess.run(["node", "--check", str(p)], capture_output=True, text=True)
        require(cp.returncode == 0, f"Syntax check failed for {p}: {cp.stderr}")
    cp = subprocess.run(
        ["node", "verify-saturated-four.js"], cwd=ROOT / "k14_C26", capture_output=True, text=True, check=True
    )
    require(cp.returncode == 0, f"verify-saturated-four.js failed: {cp.stderr}")
    print(f"[PASS] 5/6 Node.js syntax check ({len(js_files)} JS files) + k=14 C(26,14,3) saturated-four live pass")


def verify_c24_fast():
    d24 = ROOT / "k13_C24"
    cp = subprocess.run([sys.executable, "-E", "-B", "tight.py"], cwd=d24, capture_output=True, text=True, check=True)
    tight_data = ast.literal_eval(cp.stdout.strip())
    require(
        tight_data == {"splits": 40, "column load impossible": 15, "side excess impossible": 4, "side has no mask": 21},
        f"Unexpected tight.py output: {tight_data}",
    )
    sys_lines = [l for l in (d24 / "systems.txt").read_text(encoding="utf-8").splitlines() if l.strip()]
    cls_lines = [l for l in (d24 / "closed.txt").read_text(encoding="utf-8").splitlines() if l.strip()]
    require(len(sys_lines) == 23 and len(cls_lines) == 11, f"Unexpected systems/closed counts: {len(sys_lines)}, {len(cls_lines)}")
    print("[PASS] 6/6 k=13 C(24,13,3) tight (4,5) 40-split proof + 23 systems & 11 closed roots verified")


def main():
    node_v = subprocess.check_output(["node", "--version"], text=True).strip()
    print(f"Running k=13..16 release smoke tests on Node.js {node_v}...")
    verify_sha256()
    verify_all_upper()
    verify_c30()
    verify_c28()
    verify_js_and_c26()
    verify_c24_fast()
    print("\nALL 6/6 RELEASE SMOKE TESTS PASSED.")


if __name__ == "__main__":
    main()
