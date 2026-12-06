# An exact certificate for C(26,14,3) = 13

The upper witness is in `blocks26.txt`. It was obtained by deleting points 1,5,7,21 from the 30-point witness, then padding and relabelling. `verify-upper26.py` directly checks 13 distinct blocks of size 14 and all 2,600 triples, independently of that provenance.

For the lower bound, suppose that 12 blocks of size 14 cover the triples. A smaller cover can be extended to 12 distinct blocks. Every pair has codegree at least two since one block cannot handle all 24 third points. Every point has degree at least six: otherwise its link is a pair cover on 25 points by at most five 13-subsets. Its link points have degree at least two, so some has degree two by 5·13 < 25·3. The two link blocks containing it partition the other 24 points into two 12-sets. Each of the at most three other link blocks covers at most 6·7 cross-pairs, giving fewer than 144.

## Positive number of codegree-two pairs

The [matching reduction](lemmas/matching-reduction.md) implies at most four codegree-two pairs, all disjoint and with distinct supports. Each endpoint has degree six. The remaining branches are documented below. Several of the supporting notes were written as intermediate reductions and refer to the cases still open *at that stage*, not after this complete certificate.

- Exactly four: [proof](lemmas/covering-26-four-saturated-pairs.md) and `verify-saturated-four.js`.
- Exactly three: [proof](lemmas/covering-26-three-pairs-proof.md) and `verify-saturated-three.js`.
- Exactly two: [proof](lemmas/covering-26-two-pairs-proof.md) and `verify-saturated-two.js`.
- Exactly one: [structural reduction](lemmas/covering-26-one-pair-structural-reduction.md) and [balanced-signature obstruction](lemmas/covering-26-one-pair-exclusion.md). No computation needed.

## Zero codegree-two pairs: structural screen

Write μ(x,y) for codegree and r(x) for degree. Now μ≥3. The pair excess spent by x on all its neighbors totals 13r(x)−75. Since the total degree surplus over 6 is 12·14−6·26=12, at least 14 points have degree six. Let L count these. Encode membership by sign row u_x of length 12, with +1 for a block containing x and −1 otherwise. The low rows have coordinate sum zero. Their Gram is 4A, with diagonal 3 and off-diagonal entries w_xy=μ(x,y)−3≥0. Each row of w has sum at most 3. For d_x=3−sum_y w_xy,
~~~
zᵀAz = Σ_x d_x z_x² + Σ_{x<y} w_xy (z_x+z_y)² .
~~~
In the graph of positive w edges, a component gives one kernel dimension exactly when it is bipartite and every d_x in it is zero. Call such components closed. Each closed component has equally large sides by summing the degree 3 on both sides, hence has even order. It has no excess to any external point as the full budget 3 was spent internally. Let c be their number and m their total size. The Gram rank is L−c≤11. A closed component of size two is a *twin pair*: both low memberships coincide, since μ=6. Conversely, two points of degree six with identical memberships exhaust both excess budgets and become a closed twin pair. There cannot be three copies. If T is the number of twin pairs, then m≥2T+4(c−T), i.e. T≥2c−m/2.

For a point of degree 6+e, the sign row has inner product 2e with the ones row and −2e with every closed row. The ones row and the separate component sums are mutually orthogonal, and each sum S of s rows has squared length 24s. The projection onto the span of the ones and closed rows is thus e/6 times the ones row minus e/12 times the sum of all closed rows: it has the required dot products with the spanning rows. Its squared norm is e²(m+2)/6≤12. If L≥15, then c≥4 gives m≥8, so e≤2. If L≥20, then c≥9 gives m≥18, so e≤1, impossible with at most six high points to supply twelve surplus degrees. Thus 14≤L≤19, with L−14 degree-eight and 40−2L degree-seven points. For L≥15 degree eight implies m≤16.

### Rank refinement for L≤16

If L≤16 and c=L−11, the outside low rows are a basis of the residual space after removing the ones and closed row span. Put n=L−m≤8; if n=0 this contradicts the positive residual norm of each degree-seven row. Otherwise some degree-seven point has sum t≤2 of excesses f_i against outside low rows: they have total budget 3n, and for L=14,15,16, the ratios 3n/(40−2L) are at most 24/12, 21/10 and 18/8 respectively. The Gram of the outside low rows is again 4A of the above form with deficits d_i≥f_i. Let its representation of the high residual be (1/2)Σ_i z_i u_i. Then Az=s with s_i=2f_i−1 and its squared norm q equals sᵀz=zᵀAz.

Let W=Σ_{i<j}w_ij. Rewrite 3Σ z_i as Σ d_i z_i+Σ w_ij(z_i+z_j), and apply weighted Cauchy–Schwarz to −Σ z_i+2Σ f_i z_i. The base contribution to the resulting bound on q is (3n−W)/9, and at a vertex with f_i>0 the additional contribution is 4f_i²/d_i−4f_i/3≤8f_i/3. Hence q≤n/3+8t/3≤8. The projection formula gives q=12−(m+2)/6≥9 (as m≤16). Contradiction. Thus c≥L−10 for L≤16.

### Two small cases at L=14

If m=14,c≤5, the residual dimension is 11−m+c≤2. Every degree-seven point can have at most 5 identical copies including itself, since each other copy spends 4 of its total 16 excess. There are at least three distinct high rows (all with the same removed projection). For any three distinct high residuals, multiplying their Gram by 3/4 gives diagonal 7 and off diagonals from {−5,−2,1,4}. The determinant modulo 7 is twice the product of the three off-diagonal entries, nonzero. This conflicts with dimension at most two.

If m=12,c=4, the residual dimension is three. Two independent outside low rows span two dimensions there. At least six high points have zero excess to both outside lows, whose total excess budget is six. These high points all have the same projection onto those two rows, of squared norm 8/(12+a)≤2/3 for their mutual inner product a≥0. The high residual before the latter projection has squared norm 29/3, while the pair floor gives mutual inner product at least −19/3. The final residual space has at most one dimension, and opposite final residuals would give mutual inner product at most 2·(2/3)−29/3<−19/3 before that latter projection. Hence all six have identical full rows, impossible by the five-copy cap.

### Exhaustive inventory

Using m≤L, m≤16 for L≥15, T≥2c−m/2, and the preceding restrictions gives the following inclusive intervals (some relaxations can overcount harmlessly):

| L | c lower bound | T interval |
| --- | --- | --- |
| 14 | 4, plus the two small-case exclusions | 3–7 |
| 15 | 5 | 3–7 |
| 16 | 6 | 4–8 |
| 17 | 6 | 4–8 |
| 18 | 7 | 6–9 |
| 19 | 8 | 8–9 |

For L=14, checking even m from 2c to 14 gives min T=3: m=8,10 imply T≥4,3; m=12 implies c≥5 and T≥4; m=14 implies c≥6 and T≥5. All other lower bounds in the table follow by direct substitution; the upper bound floor(L/2) is immediate.

## Exact terminal search

`exact26.cpp` checks the nonsaturated inventory, choosing T required twin types first. Each has degree six. Its codegree with any outside type and every other twin type is exactly 3 because the other copy used all its excess. At each twin choice, columns carrying identical prefixes remain freely permutable, so imposing ordered new bits within each prefix class loses no candidate. The search branches on any candidate under these normalized column bits and does not require an arbitrary ordering on the twin rows.

After this prefix, each remaining low type occurs just once by the equivalence between twins and repeated low types. High types are selected in any fixed mask order by degree class; a type is chosen once with an integer multiplicity. The cap 1+floor((13r−75)/(r−3)) follows from excess against its other copies. The search checks every selected pair for codegree ≥3, every three distinct selected types for nonempty intersection, each point's incident excess budget as other types are added, and each column's load. For triples involving two or more identical types, pair intersection suffices. Interim feasibility bounds only relax the remaining constraints, e.g. the column bounds sum capacities of candidate types while ignoring their incompatibilities. No cutoff is accepted as an empty case. All tests and certificates here use integers.

Run `sh verify26.sh` for the witness, the three saturated replays, and the checked nonsaturated inventory.
