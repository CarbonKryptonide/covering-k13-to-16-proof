"""Check the complete terminal inventory; use Python without -O."""
import re
import subprocess
import sys
from pathlib import Path

def inventory():
    return [(l,t) for l,a,b in [(14,3,7),(15,3,7),(16,4,8),(17,4,8),(18,6,9),(19,8,9)] for t in range(a,b+1)]

exe=sys.argv[1]
reference=Path(__file__).with_name("nonsaturated.log").read_text().splitlines()
assert len(reference)==len(inventory())==26
total=0
for (l,t), expected in zip(inventory(), reference):
    got=subprocess.check_output([exe, str(l), str(t), "2000000"], text=True).strip()
    prefix=f"L={l} T={t} "
    assert got==expected and got.startswith(prefix) and got.endswith("witness=0 cutoff=0"), (expected, got)
    total+=int(re.search(r"\bnodes=(\d+)",got).group(1))
print(f"nonsaturated replay: {len(reference)} completed cases, {total:,} visits, no witness/cutoff")
