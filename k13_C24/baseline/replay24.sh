#!/bin/sh
set -eu
cd "$(dirname "$0")"
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT HUP INT TERM
cc=${CXX:-c++}
python3 verify-upper.py
node six-pairs.js > "$T/six"
grep -Fq 'matrices: 524288, passes: 9986' "$T/six"
grep -Fq 'leaves: 52466' "$T/six"
cat "$T/six"
for f in five-pairs four-budget three-select nonsaturated two-quads; do "$cc" -O3 -std=c++17 "$f.cpp" -o "$T/$f"; done
"$T/five-pairs" | grep -Fx 'systems 1817120 feasible-types 1284336 nodes 10495285 max 11800 witnesses 0'
"$T/four-budget" 100000 2>"$T/progress4" | grep -Fx 'switching classes 32 endpoint systems 553381 eligible 522017 nodes 14262036 cutoffs 0 witness 0'
"$T/three-select" 100000 2>"$T/progress3" | grep -Fx 'switching classes 2 endpoint systems 4035 eligible 4035 nodes 5019205 cutoffs 0 witness 0'
"$T/two-quads" 2>"$T/quad" | grep -Fx 'catalog 12960 reps 28 compatible mixed prefixes 96 searches 0 nodes 0 no witness'
python3 - "$T/nonsaturated" <<'PY'
import subprocess,sys,re
from pathlib import Path
rows=(Path('nonsaturated.log').read_text()+Path('nonsaturated-lowL.log').read_text()).splitlines()
seen=set()
for line in rows:
 a=re.match(r'L=(\d+) T=(\d+) ',line)
 assert a and tuple(a.groups()) not in seen
 seen.add(tuple(a.groups()))
 result=subprocess.check_output([sys.argv[1],*a.groups(),'3000000'],text=True).strip()
 assert result==line and result.endswith('witness=0 cutoff=0'),(line,result)
assert len(seen)==33,len(seen)
print('33 nonsaturated twin inventories complete')
PY
sh low-L/replay.sh
