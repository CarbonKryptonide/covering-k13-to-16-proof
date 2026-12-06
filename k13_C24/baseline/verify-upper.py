from pathlib import Path
from itertools import combinations
b=[frozenset(map(int,s.split())) for s in Path(__file__).with_name('blocks24.txt').read_text().splitlines()]
assert len(b)==len(set(b))==13 and all(len(s)==13 and s<=set(range(1,25)) for s in b)
assert all(any(set(t)<=s for s in b) for t in combinations(range(1,25),3))
print('13 distinct blocks of size 13; all 2,024 triples covered')
