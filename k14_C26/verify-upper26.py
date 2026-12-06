from itertools import combinations
from pathlib import Path
V = set(range(1,27))
B = [frozenset(map(int,s.split())) for s in Path(__file__).with_name('blocks26.txt').read_text().splitlines()]
assert len(B) == len(set(B)) == 13
assert all(len(s) == 14 and s <= V for s in B)
triples = list(combinations(sorted(V),3))
assert len(triples) == 2600
assert all(any(set(t) <= b for b in B) for t in triples)
print("13 distinct blocks, all 2,600 triples covered")
