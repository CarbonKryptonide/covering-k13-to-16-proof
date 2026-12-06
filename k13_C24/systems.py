from itertools import combinations
from pathlib import Path
def masks(n,k):
 return [sum(1<<x for x in v) for v in combinations(range(n),k)]
def canonical(rows):
 return tuple(sorted(sum(((r>>j)&1)<<i for i,r in enumerate(rows)) for j in range(12)))
out=set()
for q in [1,2]:
 for h in [6,7]:
  if q==1:
   out.add((q,canonical([63,3+(2**(h-2)-1)*64])))
   continue
  for z in range(h,8):
   # First pair low/high, second low/high. Reordering the two pairs permits h<=z.
   for u in masks(8,3):
    for v in masks(8,z-3):
     if u&v: continue
     r=[7+(7<<4),11+(((1<<(h-3))-1)<<7),13+(u<<4),14+(v<<4)]
     if any((x&y).bit_count()<3 for x in r[:2] for y in r[2:]):continue
     out.add((q,canonical(r)))
with open('systems.txt','w') as f:
 for q,cols in sorted(out):
  print(q,*cols,file=f)
print('systems',len(out))
