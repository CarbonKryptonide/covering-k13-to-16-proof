"""Replay the new integer enumerations in WSL/Linux. Run from any directory."""
import concurrent.futures
import itertools
import os
from pathlib import Path
import subprocess
import sys
import time

root = Path(__file__).resolve().parent
os.chdir(root)
(root / 'tmp').mkdir(exist_ok=True)
os.environ['TMPDIR'] = str(root / 'tmp')
start = time.monotonic()

def command(args):
    return subprocess.check_output([str(x) for x in args], text=True).strip()

for program in ('rows', 'verify', 'many'):
    subprocess.run(['g++', '-std=c++17', '-O3', '-march=native',
                    program+'.cpp', '-o', program], check=True)
print(command([sys.executable, 'systems.py']), flush=True)
print(command([sys.executable, 'closed.py']), flush=True)
assert len(Path('systems.txt').read_text().splitlines()) == 23
assert len(Path('closed.txt').read_text().splitlines()) == 11

# Independently count all triple multiplicities using 13-bit point masks.
blocks = [list(map(int, s.split())) for s in Path('baseline/blocks24.txt').read_text().splitlines()]
assert len(blocks) == 13 and len(set(tuple(sorted(b)) for b in blocks)) == 13
assert all(len(b) == len(set(b)) == 13 and min(b) >= 1 and max(b) <= 24 for b in blocks)
inc = [sum(1 << j for j, b in enumerate(blocks) if x in b) for x in range(1,25)]
from collections import Counter
hist = Counter(bin(x & y & z).count('1') for x,y,z in itertools.combinations(inc,3))
assert sum(hist.values()) == 2024 and 0 not in hist
print('Upper triple multiplicities', dict(sorted(hist.items())), flush=True)

jobs = [('./verify',i) for i in range(1,24)]
jobs += [('./rows',1,b) for b in (4,5)]
jobs += [('./rows',2,b,c) for b,c in [(4,4),(4,5),(5,5)]]
jobs += [('./rows',0,i) for i in range(1,12)]
jobs += [('./many',q) for q in range(3,7)]
def check(job):
    t = time.monotonic()
    out = command(job)
    if job[0] == './rows':
        assert out.endswith('witness 0') and 'WITNESS' not in out
        assert ('systems 7 ' if job[1]==2 else 'systems 1 ') in out
    else:
        assert out.endswith('completions 0')
    return str(job)+' '+out+' seconds '+format(time.monotonic()-t,'.3f')
with concurrent.futures.ThreadPoolExecutor(16) as pool:
    for line in pool.map(check,jobs):
        print(line, flush=True)
print('PASS',len(jobs),'complete jobs; total wall seconds',round(time.monotonic()-start,3),flush=True)
