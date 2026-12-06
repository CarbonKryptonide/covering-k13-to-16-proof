from itertools import combinations
from pathlib import Path
six=[sum(1<<j for j in s) for s in combinations(range(12),6)]
A=63
def canon(rows):
 return tuple(sorted(sum(((r>>j)&1)<<i for i,r in enumerate(rows)) for j in range(12)))
profiles=set()
for steps in [(6,), (5,4), (4,4,4)]:
 # Relabel columns of each partial matrix before growing it.
 colsets={canon([A])}
 for expect in steps:
  nxt=set()
  for cols in colsets:
   rows=[sum(((s>>i)&1)<<j for j,s in enumerate(cols)) for i in range(max(cols).bit_length())]
   for x in six:
    if (x&rows[0]).bit_count()!=expect or any((x&y).bit_count()!=3 for y in rows[1:]):continue
    if any(not(x&y&z) for y,z in combinations(rows,2)):continue
    nxt.add(canon(rows+[x]))
  colsets=nxt
 profiles.update((1+len(steps),c) for c in colsets)
with open('closed.txt','w') as f:
 for k,c in sorted(profiles): print(k,*c,file=f)
print('closed roots',len(profiles))
