# No nonsaturated 12-block cover at (24,13,3) with L=12 or 13

Here L is the number of points in six blocks, T the number of identical pairs of such points. This supplements the main proof's cases T≥3. The final inequality here is **conditional on every pair lying in ≥3 blocks**; it does not address a pair of codegree two.

## Sharpen the closed-component count

Relative to a baseline of six incidences per point there are 12 excess incidences, so at L=12 the other twelve points all have degree seven; at L=13 there are ten sevens and one eight. A low point has three units of pair excess (codegree minus three). The low sign Gram is 4(3I+E), with E the symmetric off-diagonal low pair excess. Its nullity c counts the saturated-degree bipartite connected components ("closed"), by the sum-of-squares identity in the main proof. Let m be their combined order and n=L−m. All costs to a point outside such a component are zero. Each component has two equal bipartition sides, with identical sums of sign vectors and hence identical sums of incidence rows. An order-two component is exactly one twin pair.

We need c≥2 for L=12 and c≥3 for L=13. Suppose c=L−11 (the minimum possible). As in the companion proof, the n exterior low rows span the space orthogonal to the all-ones row and all closed rows. If n=0, every seven-row would have nonzero residual squared norm q=12−(m+2)/6 in the zero space. Otherwise choose a degree-seven row for which the sum t of pair excesses f_i to exterior low points is minimal. Then t≤2: n≤10 at L=12 (t≤floor(30/12)) and n≤9 at L=13 (t≤floor(27/10)). Let A=3I+E restricted to the exterior low points. Because these rows form a basis, q=(2f−1)ᵀA⁻¹(2f−1). Put d_i=3−Σ_j E_ij, so d_i≥f_i. In the sum-of-squares representation of A, represent the functional (2f−1)ᵀz by coefficient −1/3 on edges and coefficient −1/3+2f_i/d_i on vertices of positive deficit. Its weighted squared cost is at most n/3+Σ_i(4f_i²/d_i−4f_i/3)≤n/3+8t/3. Cauchy–Schwarz bounds q by that quantity. But 12−(L−n+2)/6>n/3+16/3 for both parameter ranges. Thus the minimum c is impossible.

## Component sizes and exhaustive cases

Even components have order at least two, and those other than twins at least four. T≥3 is already excluded in the companion's nonsaturated-lowL.log. For T≤2 the following suffice.

| L, T | Necessary alternatives covered |
|--|--|
| 12,0 | Order-four component, or two of order six (since c≥2). |
| 12,1 | Order-four component, or a twin pair together with a component of order 6,8 or 10. |
| 12,2 | Direct full inventory with two twin pairs; no further component assumed. |
| 13,0 or 1 | Order-four component (otherwise c≥3 and m≥14). |
| 13,2 | Order-four component, or two twin pairs together with an order-six or order-eight component. |

**Four-point normalization.** Write its sides (A1,A2),(B1,B2). The A rows meet in three columns, as do the B rows; the pointwise equality A1+A2=B1+B2 forces the three doubly occupied columns to be common to all four rows. Another three contain none of the four; each of the remaining six carries one A and one B. The four multiplicities form a 2×2 matrix with all row/column sums equal to 3. Connectedness excludes 0 and 3, so up to permutation the rows are (1,2),(2,1). These are exactly the twelve initialized column types in anchor4.cpp.

**Other components.** components.cpp enumerates a component with two sides of size a by adding a rows of one side, then a of the other. Each row is a six-subset. Codegrees are three within a side, between three and five across sides (duplicates would form an isolated pair), and exactly three to every earlier component. At all times the remaining side-row counts must be able to restore pointwise equality. Every chosen triple is tested. Distinct rows within each side are ordered lexicographically, and columns are sorted by their previously assigned bits. These restrictions preserve a solution, by taking a lexicographically least flattened matrix over the independent side-row and column permutations. External candidates then have codegree three to all selected components and cover all triples with two previously selected rows. A declared singleton half-size produces a repeated physical row, consuming twice its incidence.

**Remaining rows.** All three programs enumerate remaining distinct degree-six masks and multisets of degree-seven/eight masks. Only the T actual twins can be low duplicates. A row of degree d has exact total pair excess 12d−69; each placed neighbor is charged its multiplicity times its excess. Column sums must be 13. At each extension a triple with any previously selected pair must be covered. Duplicated masks automatically satisfy the pair and triple tests involving their copies. Capacity tests only drop nodes that lack enough available rows to meet a column target. The additional symmetry/pruning in doublelex.cpp fixes columns to increasing lexicographic order and sorts physical rows within each residual degree class, again by lexicographically minimizing the row-major matrix under the allowed permutations. It discards a candidate meeting any chosen row above that row's remaining budget. No floating-point tests or external solver are used.

Run `sh replay.sh` with C++17. Every output must end in `witness=0 cutoff=0`. The cap on a search is a guard, not a proof; the driver treats a cutoff as failure. In particular, the L=12,T=2 inventory visits 238,011 nodes and completes. Together with the companion's T≥3 inventories and L≥14 proof this eliminates the entire nonsaturated branch.
