"""Eliminate a single saturated pair with exclusive block counts 4 and 5."""
from itertools import combinations_with_replacement, product
from collections import Counter

def patterns(size, width):
    good = []
    for a in combinations_with_replacement(range(size-11,12),width):
        loss = sum(size**2//4 - x*(size-x) for x in a)
        if loss <= 3:
            good.append((a,loss))
    return good

count = Counter()
for parts in product(patterns(12,4),patterns(12,5),patterns(13,1)):
    if sum(loss for _,loss in parts)>3:
        continue
    X = sum((part for part,_ in parts),())
    Y = tuple(s-x for s,x in zip((12,)*9+(13,),X))
    opposite = tuple(sorted(Y[:4])+sorted(Y[4:9])+[Y[9]])
    if X > opposite:
        continue
    count['splits'] += 1
    excess = sum(a*b for a,b in zip(X,Y))-363
    for this,other in ((X,Y),(Y,X)):
        possible = []
        for i in range(1024):
            bits = [(i>>j)&1 for j in range(10)]
            w = sum(bits)
            if w<5 or sum(bits[:4])<2 or sum(bits[4:9])<2:
                continue
            cross = sum(x*y for x,y in zip(bits,other))
            same = sum(x*y for x,y in zip(bits,this))-w
            if 33<=cross<=33+excess and same>=20:
                possible.append(bits)
        if not possible:
            count['side has no mask'] += 1
            break
        values = [sum(x*y for x,y in zip(bits,other))-33 for bits in possible]
        if 11*min(values)>excess or 11*max(values)<excess:
            count['side excess impossible'] += 1
            break
        if any(not 11*min(z[j] for z in possible)<=this[j]<=11*max(z[j] for z in possible) for j in range(10)):
            count['column load impossible'] += 1
            break
    else:
        raise AssertionError(X)
assert count['splits']==40
print(dict(count))
