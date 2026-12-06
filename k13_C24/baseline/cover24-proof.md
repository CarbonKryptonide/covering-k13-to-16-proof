# C(24,13,3): exact upper witness and partial 12-block exclusions

This note does **not** yet decide whether the covering number is 12 or 13. The local search did not find a 12-block witness, which is not a lower-bound proof. Only the completed finite branches below count as exclusions.

## Degree floor and bounds

Every pair is in at least two blocks. A point of degree at most five would yield a pair cover of 23 points by at most five 12-subsets. Every point of that link has degree at least two; total link incidence is at most 60, below 69, so some link point has degree two. Its two blocks partition the other 22 points into two 11-sets. Any other link block covers at most 36 cross pairs; three cannot cover the 121 needed. Thus every point has degree at least six and the total incidence bound gives at least 12 blocks. The 13-block witness is checked on all 2,024 triples by `verify-upper.py`.

## Saturated pairs are a matching with separate supporting blocks

Call a pair with codegree two saturated. Its two blocks contain the pair p,q and partition the other points into two 11-sets X,Y. Let a,b be numbers of other blocks containing only p or only q, respectively, and let s=a+b. Then a,b≥4, s≤10. A crossing saturated pair (one point in each of X,Y) has two supports, one in each endpoint-only class. For a given choice of the two supports, their union is the ground set and their intersection has size two, so they determine at most one such pair. If t is the number of crossings, t≤ab.

The maximum cross-incidence capacity is 420−6s (36 for an endpoint-only block; 42 for a neither block). Demand is at least 363−t. Hence loss from capacity is at most 57−6s+t≤25. A saturated pair sharing a supporting block with p,q has a forced second support outside the p,q blocks. If it shares one endpoint with p,q, that second block contains the shared endpoint, its partner and all 11 points of the opposite side; it contributes 11 cross incidences instead of 36, a loss of 25. If its two endpoints are both in X or both in Y, its second block consists of those endpoints and the 11 opposite points, a loss of 20. Different shared pairs force different second blocks: when the two forced supports are in the same class and contain the same opposite side, their remaining point(s) determine their pairs; supports with opposite sides cannot coincide. Thus each saturated pair shares a support with at most one other, and every block supports at most two saturated pairs.

Consequently t≤2 min(a,b)≤10. For s=8, actually t≤8 and loss≤17; for s=9, t≤8 and loss≤11; for s=10 loss≤7. Each is below 20. Therefore no shared support is possible. Saturated pairs form a matching, their supports are distinct, and there are at most six.

## Five and six saturated pairs: excluded

Normalize the endpoint orientation matrix by flipping the endpoints of an individual pair and swapping the two support blocks of a pair. These flips act as row and column sign changes on the off-diagonal array. This bipartite graph is connected for m≥3, so its spanning-tree signs can be set to zero; the remaining entries are enumerated. An endpoint pair occurs in both its own supports; every other point occurs in exactly one of them. A free block may contain zero or one of the endpoints of each pair.

For six pairs every block is a supporting block, and all twelve unmatched points choose one block from each of six support pairs. `node six-pairs.js` enumerates 524,288 normalized orientation matrices. 9,986 pass the endpoint triples. Filter the unmatched types by every triple involving two endpoints. The remaining depth-first check enumerates nondecreasing multisets of twelve types, with the exact six unmatched positions per block and all remaining pair-plus-endpoint and unmatched triples. It visits 52,466 nodes and finds no witness.

For five pairs, two blocks are free. `five-pairs.cpp` enumerates the endpoint portions of both free blocks up to their interchange and all 2,048 normalized orientation matrices. All endpoint triples and nonsaturated pair floors are tested. Fourteen unmatched positions each choose one support from each pair and their two free memberships. After the same endpoint-triple filtering, exhaust multisets of fourteen types, with prescribed loads and all remaining triple constraints. 1,817,120 endpoint systems pass; 1,284,336 reach type search. The replay visits 10,495,285 nodes; the largest single search had 11,800 visits, below the explicit 1,000,000 limit. No witnesses.

Replay using Node.js and a C++17 compiler:
```sh
node six-pairs.js
c++ -std=c++17 -O3 five-pairs.cpp -o /tmp/c24-five
/tmp/c24-five
python3 verify-upper.py
```

## Four saturated pairs: excluded

`four-budget.cpp` uses exactly the same orientation inventory with five unconstrained signs (32 matrices). It sorts the four free endpoint portions, each meeting each pair in at most one point, so it loses no labeled solution. Each endpoint must occur at least once in the four free blocks. Their endpoint triples must cover every missing endpoint triple, at most four per free block. Every unmatched point chooses one block in each of the four support pairs and independently chooses its memberships in the four free blocks. Its full degree is at least six, and its codegrees with the eight endpoints must all be at least three. Endpoint and unmatched rows are charged their exact pair excess, whose total for a row of degree d is 12d−69. This is a nonnegative budget for yet unplaced neighbors, because all pairs other than the specified saturated four have codegree ≥3. The negative contribution of −1 against the matched partner is included at the start for each endpoint. Existing endpoint triples, pair floors, and capacity bounds are necessary; at any complete leaf all triples and row/column requirements would be met.

The exact run covered 553,381 endpoint systems, 522,017 with at least one unmatched row type after filtering, and 14,262,036 search nodes. Zero witnesses and zero cutoffs.

```sh
c++ -std=c++17 -O3 four-budget.cpp -o /tmp/c24-four
/tmp/c24-four 100000
```

## No saturated pairs and at least fourteen degree-six points: excluded

Let L be the number of degree-six points. In the nonsaturated case, pair excess is codegree minus 3. There are twelve degree units above six across all rows, so L≥12. A degree-six point has exactly three excess units. For its sign rows (with +1 in incident blocks), the Gram is 4(3I+E), with pair excess E off-diagonal. The sum-of-squares identity
`zᵀ(3I+E)z=Σ_i (3−Σ_j E_ij)z_i²+Σ_{i<j} E_ij(z_i+z_j)²`
gives one kernel dimension for each bipartite connected component with zero row deficits throughout. Call these closed, let c be their count and m their total size, and let T count their two-point components. Their two parts have equal size by summing the weighted degree 3, hence their orders are even. A two-point component consists precisely of two identical degree-six point masks (twins). Low rows are orthogonal to the all-ones row, so c≥L−11, and T≥2c−m/2. Every point outside the closed set has codegree 3 with every closed point.

For a high row of degree 6+e, its projection onto the span of the ones row and the closed rows is `(e/6)·ones − (e/12)·Σ_closed u_i`, with norm squared `e²(m+2)/6 ≤ 12`. Orthogonality of the separate component sums follows from zero excess between components, and their norms are `24·(component size)`. Degree at least ten is impossible whenever a closed row exists, since a 10-mask and 6-mask in 12 columns meet at least four times. Degree nine requires m≤6. If L≥15, then m≥8. At L=14, degree nine forces m=6. Its three missing columns must belong to every closed row, and each of the other nine columns has exactly two of the six closed memberships by the projection equality. An outside low row choosing b of the three columns can meet all six closed rows three times only if `6b+2(6−b)=18`, which has no integer b. Thus for L≥14 all high degrees are 7 or 8; L≤18 by the total surplus 12, and `#7=36−2L`, `#8=L−12`. The presence of degree eight forces m≤16.

When c=L−11, the n=L−m outside low rows form a basis of the residual space after the ones row and closed rows are removed. For a degree-seven row with excesses f_i to those n rows, let t=Σ f_i. Some such row has `t≤floor(3n/(36−2L))` when any degree-seven rows exist. Write its residual as `Σ_i z_i u_i/2`, and let A=3I+E on the n outside low rows. Then `Az=2f−ones` and the residual norm squared is `q=(2f−ones)ᵀz=zᵀAz=12−(m+2)/6`. Apply weighted Cauchy–Schwarz to this Gram identity: the vertex deficit d_i is at least f_i, and the baseline expression for −Σ z_i uses coefficient −1/3 on both vertex and edge terms. Changing a vertex coefficient by 2f_i/d_i adds `4f_i²/d_i−4f_i/3≤8f_i/3` to its squared cost. This gives `q≤n/3+8t/3`. When n=0 there is instead an immediate contradiction with q>0.

- L=14, c=3: if m=6, T=3. Otherwise n≤6 and t≤2, contradicting the preceding norm bound. If c≥4, T≥3 except possibly c=4 and m=12 or 14. At m=14, c=4 the residual space has dimension one. Degree-seven residuals all have squared norm 28/3, and two cannot be opposites because their dot product is ≥−20/3 by the pair floor. Thus eight high rows would coincide, above the four-copy excess limit. At m=12, only T=2 needs special handling; the other two closed components have size four each.
- L=15, c=4: m=8 gives four twins; otherwise n≤5 and t≤2, contradiction. For c≥5, T≥3.
- L=16, c=5: m=10 gives five twins; otherwise n≤4 and t≤3 (if n=4 then m=12 and the upper bound 28/3 is below q=29/3; if n≤2 it is smaller), contradiction. For c≥6, T≥4.
- L=17 or 18: T≥4 or 6, respectively, from c≥L−11 and m≤16.

`nonsaturated.cpp` covers all these T≥3 inventories (and uses a harmless extra T=3 case at L=16). Every run in `nonsaturated.log` with L≥14 completed. The two-quad case `two-quads.cpp` fixes the two twin masks so their four pair-membership column classes each have size three. In each four-point component the two masks on one side meet in exactly three columns; on the other side, both masks contain those same three, and partition the six remaining columns into two parts of size three. Connectedness means the cross intersections have positive excess. Enumerate the two four-mask sets, quotient the first by permutations within each of the four three-column classes, and check their compatibility with the twins. There are 12,960 options for a four-mask set, 28 representatives, and 96 compatible two-component prefixes. None has sufficiently many allowable outside rows to enter a terminal search. Thus the special T=2 branch is excluded.

The companion `low-L/README.md` and terminal T≥3 replay eliminate L=12 and L=13. Thus the entire nonsaturated case is excluded.

## Three saturated pairs: excluded

The paired orientation graph has one unconstrained sign, hence two normalized matrices. There are six free blocks. Each endpoint begins with degree four from the six paired blocks, and therefore needs at least two free memberships. For each saturated pair p,q the capacity bound with t=2 forbids s=10, since 57−60+2<0; its endpoints together have degree at most 13. Each free block contains at most three endpoints and can cover at most one missing endpoint triple. The same exact excess and column-load constraints as in the four-pair case then apply to 18 remaining positions.

The branching rule picks a column and a bit which some remaining row must realize. Branch on the least-indexed chosen row type with that bit, allowing repetitions and never removing a type with the opposite bit on account of this ordering. This preserves every feasible multiset. For each already placed row, its remaining excess must lie between the sum of minima and the sum of maxima possible for the remaining positions; these are necessary bounds. In `three-select.cpp` all 4,035 endpoint systems finish, with 5,019,205 visits, no witnesses and no cutoffs.

## Scope after this batch

A putative 12-block cover has **exactly one or exactly two saturated pairs**. The two-pair bounded search reached its cap and is not used as a proof. The overall bounds remain **12 ≤ C(24,13,3) ≤ 13**. No claim of a new exact covering value or of Lean verification.

For a complete replay of the proved branches, use `sh replay24.sh` with Node.js, Python 3 and a C++17 compiler. Each module's original counts are kept as checks; a bounded search that stops is not counted as an exclusion.

For either remaining case, every other saturated pair crosses X,Y, so t is 0 or 1. Therefore s=10 would yield a negative loss budget 57−60+t. Up to interchanging p,q, only (a,b)=(4,4) and (4,5) are left at each saturated pair. In those patterns the aggregate cross-incidence loss at the corresponding cut is at most 9+t and 3+t, respectively. These are restrictions for a possible next proof, not completed exclusions.
