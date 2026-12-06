# C(24,13,3) = 13

**Computer-assisted theorem.** Thirteen 13-subsets suffice to cover every triple of a 24-set. Twelve do not suffice. Two independently implemented integer searches exclude both previously open branches. The archived baseline replay passed, and the other five branches were also checked by a separate enumeration.

## Evidence at a glance

| Saturated pairs | Case | Primary completion nodes | Independent check |
|---:|---|---:|---|
| 1 | Endpoint degrees 6,6 | 22,220,943 | 28,011,923 nodes |
| 1 | Endpoint degrees 6,7 | 16,579,078 | 22,290,860 nodes, plus a 40-split local proof |
| 2 | Both pairs have degrees 6,6 | 15,904,411 | Included in the independent 21-system enumeration |
| 2 | One pair of each type | 12,017,255 | Included in the same enumeration |
| 2 | Both pairs have degrees 6,7 | 9,983,797 | Included in the same enumeration |

Each two-pair line comprises seven endpoint systems. The independent two-pair check visited 48,742,957 nodes in total. Every enumeration in this table completed with zero witnesses. A node is a call to the corresponding recursive search, and the two implementations use different pruning and ordering.

## Reduction to seven cases

1. Every pair occurs at least twice because a single block contains only 11 of its 22 possible third points. In the link of a point of degree at most five, every one of the 23 other points has degree at least two. Some link point has degree exactly two since five link blocks contain at most 60 incidences. Its two link blocks split the other 22 link points into sides of size 11. Each remaining 12-subset covers at most 36 cross pairs, so at most three such subsets cannot cover all 121. Thus every point has degree at least six, which already rules out 11 blocks.
2. Fix a codegree-two pair p,q. Its supports have intersection exactly this pair and split the other points into X,Y of size 11. Write a,b for the numbers of additional blocks incident to p or q, respectively, and t for the number of saturated pairs crossing the cut. Then a,b are at least four and s=a+b is at most ten. The cross-pair demand is at least 363−t. Its capacity is 420−6s, since endpoint-only blocks have capacity 36 and neither-endpoint blocks have capacity 42.
3. Each crossing saturated pair requires one p-only and one q-only support to cover the triples with p and q. These two supports determine its endpoints by intersection, so t≤ab. The total loss is at most 57−6s+ab≤25. Any other saturated pair sharing a support with p,q forces a second block containing the opposite side of size 11. If it shares an endpoint this loses 25 units of capacity. If both its endpoints lie on the same side it loses 20. Distinct such pairs force distinct blocks, as the one or two remaining side points and the endpoint status determine the pair. Hence every supporting block supports at most two saturated pairs. Now t≤2 min(a,b), and the loss bound for s=8,9,10 becomes 17,11,7 respectively. Each is below 20. No two saturated pairs can share a support. Two sharing an endpoint would share a support covering their three-point union, so the pairs form a matching. Thus their number m is in 0 through 6.
4. Any other saturated pair crosses X,Y, because one lying entirely on one side would share a support. Therefore t=m−1. For m=1 or 2 the loss bound excludes s=10. The two possible endpoint degree pairs, up to exchange, are (6,6) and (6,7). Their cut loss plus nonsaturated cross-codegree excess is exactly 9+t or 3+t respectively.

## Exhausting the two open branches

**Endpoint inventory.** Label blocks by bit positions 0 through 11. For one saturated pair the endpoint masks are determined up to column permutation by a,b. For two pairs, label the four supports in pairs and choose their order so the four endpoints have support portions 7,11,13,14 in decimal. This is possible because each pair crosses the other's cut; the two support swaps are independent. Each free column has nine endpoint types, choosing neither, the first, or the second endpoint of each pair. Sorting the eight types and enforcing the endpoint degrees and the four cross-pair codegree floors leaves seven systems for each unordered choice of the two degree pairs. [rows.cpp](rows.cpp) generates this inventory. Independently, [systems.py](systems.py) fixes the first pair's free positions, enumerates disjoint free-position subsets of the prescribed sizes for the second pair, and sorts the twelve column signatures. Its two single-pair and 21 double-pair systems are in [systems.txt](systems.txt).

**First completion proof.** Represent each unassigned point by its 12-bit incidence mask. For a point of degree d, summing its codegrees with the other 23 points gives 12d. Its total excess over three per neighbor is therefore 12d−69. Matched partners contribute −1, already charged in the fixed prefix. All subsequent charges are nonnegative. The recursion in [rows.cpp](rows.cpp) enumerates masks of degrees 6 through 12, permits repetitions, charges both rows of every new pair, and requires a common bit with every two previously selected points. The remaining column capacity must lie between zero and the number of unplaced points.

The total degree surplus over six is 12. With l positions and surplus S left, at least l−S masks must have weight six. A particular available six-mask with remaining excess r can occur at most 1+floor(r/3) times because a second copy costs three. These give necessary bounds. Sorting the remaining masks by degree and then numerical value makes d−6≤S/l necessary for the next degree d. At the last position each column is forced to its final load of 13.

**Second completion proof.** [verify.cpp](verify.cpp) and [capacity.hpp](capacity.hpp) use remaining column loads directly. If c_j slots remain in column j and there are l points left, a candidate mask y requires

    sum(c_j for j in y) ≥ |y| + 3(l−1).

The left side counts all remaining incidences against y, including its own. For each previously placed mask x, selecting y also requires

    sum(c_j for j in x) − |x ∩ y| ≥ 3(l−1).

All pairs incident to a remaining point are nonsaturated in these searches. The verifier checks intersections with every previously formed pair and the final 12 column loads. It orders rows by degree, intersection size with the first endpoint, and descending numerical mask. It carries no first-search excess or low-point multiplicity data.

**Symmetry and exhaustiveness.** For the first search choose the lexicographically least sorted row list over all column permutations that preserve the fixed endpoint rows. At each prefix, columns with identical incidence histories may be swapped. An occupied higher bit and vacant lower bit in such a class could be exchanged to improve the first differing row, contradicting minimality (resorting the remaining rows can only improve it further). This justifies placing ones at the low end of each class. The verifier uses the opposite numerical order, so it places ones at the high end. Its first two sort keys are invariant under those column swaps. Both programs retain the current mask for reuse. Neither uses a recursion cutoff.

**Local proof of the tight (4,5) case.** [tight.py](tight.py) checks just 40 unordered cut splits. For each ordinary point, let u be its membership vector in the ten nonsupport blocks, K the loads of its own side and H the opposite loads. Then u has weight at least five and selects at least two columns from each endpoint-only class. Its opposite-side codegree sum u·H lies between 33 and 33+E where E=K·H−363. Its ten same-side neighbors require u·K−|u|≥20, since each receives one common support. The eleven admissible vectors on this side must realize the column loads K and their individual cross excesses must sum to E. Enumerating all splits of loss at most three, sorted within the 4,5,1 column classes and up to side exchange, gives 21 cases with an empty side domain, four with impossible total excess and 15 with an impossible column load. [tight.log](tight.log)

## Cross-check of the baseline branches

**No saturated pairs.** At least L=12 points have degree six (more precisely L≥12). Give these rows signs +1 in occupied columns and −1 elsewhere. They lie in the eleven-dimensional zero-sum subspace, so their Gram matrix is singular. Dividing it by four gives 3I+F, where F has zero diagonal and off-diagonal entry codegree minus three. Each low row's total excess over all neighbors is three. Thus its low-neighbor deficit δ_i=3−Σ_j F_ij is nonnegative and

    zᵀ(3I+F)z = Σ_i δ_i z_i² + Σ_{i<j} F_ij(z_i+z_j)².

Take a nonzero coordinate z_i in a kernel vector. Its deficit is zero, and every positive-excess neighbor has coordinate −z_i. Two such neighbors cannot themselves have positive excess. All three excess units of the anchor therefore go to low neighbors, in one of the partitions 3, 2+1 or 1+1+1, with mutual neighbor codegrees exactly three. [closed.py](closed.py) fixes the anchor row, enumerates these six-bit neighbors, tests triples, and canonicalizes columns after each extension. There are respectively 1, 1 and 9 initial systems in [closed.txt](closed.txt). Completing them with the first search takes 27,681,965 nodes and gives zero witnesses. This cross-check needs only singularity and the displayed sum of squares from the baseline Gram argument.

**Three through six saturated pairs.** [many.cpp](many.cpp) constructs each matched pair's two rows in turn. The supports of every other pair split its endpoints. Their orientations form an off-diagonal binary m-by-m array. Flipping an endpoint pair or exchanging the two blocks of a support pair toggles a row or column of this array. For m≥3 the entries in row 0 or column 0 together with entry (1,2) form a spanning tree of the bipartite orientation graph. These signs can all be fixed to zero. The remaining (m−1)(m−2)−1 bits run freely. On the 12−2m free columns the two endpoints choose disjoint subsets. The generator allows all such choices meeting the degree floor, orders interchangeable free columns by their prefix, and checks fixed triples and cross-pair codegrees. Unmatched rows choose exactly one support per pair and arbitrary free memberships. The remaining-load verifier exhausts their completions.

| m | Orientations | Endpoint systems | Systems with an eligible unmatched type | Completion nodes | Completions |
|---:|---:|---:|---:|---:|---:|
| 3 | 2 | 11,836 | 11,836 | 2,726,746 | 0 |
| 4 | 32 | 553,381 | 522,017 | 2,529,593 | 0 |
| 5 | 2,048 | 1,817,120 | 1,284,336 | 1,698,600 | 0 |
| 6 | 524,288 | 7,610 | 120 | 120 | 0 |

For m=3 this generator also searches endpoint degree patterns excluded in the baseline by the cut budget. For m=6 it applies the nonsaturated codegree floor between endpoints before counting systems. These choices explain the respective differences in intermediate counts.

**Upper bound.** [blocks24.txt](baseline/blocks24.txt) contains 13 distinct blocks of size 13. Direct containment and a separate point-mask calculation both covered all 2,024 triples. The numbers of triples covered exactly one through seven times are 971, 527, 434, 81, 2, 6 and 3 respectively. Combined with the seven exhaustive lower-bound branches, this proves the stated equality.

## Reproduction

The working directory for these commands is the directory containing this report. All new proof programs use standard-library Python or C++17, with WSL g++ for the recorded runs. The finite searches use integer arithmetic. The baseline uses Node.js as well; launchbase.sh supplies this machine's Windows Node through a small WSL wrapper.

    python3 replay_new.py > replay-new.log
    python3 tight.py
    bash launchbase.sh
    (cd baseline && sha256sum --check SHA256SUMS.txt)

The clean rebuild and all 43 new replay jobs completed in 86.245 s. [replay-new.log](replay-new.log) gives each invocation, search size, result and elapsed time. [verify.log](verify.log) records the independent 23-system run in 77.35 s. The first single-pair runs took 58.54 and 44.46 s respectively. The longest first-search job for any individual two-pair system took 8.84 s in its parallel run. The tight local enumeration took 0.21 s. The full [baseline replay](baseline-replay.log) passed in 77.93 s, including all 33 archived twin inventories, all low-L subcases, and the separate high-multiplicity branches. All 19 entries passed the [baseline integrity check](baseline-manifest.log). The archived [proof](baseline/cover24-proof.md) and [low-L analysis](baseline/low-L/README.md) are preserved under baseline/.

The verification is an exhaustive computational proof with reviewed combinatorial reductions. It has not undergone formal proof-assistant verification.
