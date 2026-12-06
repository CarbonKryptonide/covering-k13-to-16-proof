# Proof Repair & Upper Witness Note for $C(28, 15, 3) = 13$

## 1. Required Repair to `证明.md` (`m = 16, L >= 17`)

During the independent mathematical audit (`../audit-reports/C28-C30-AUDIT.md`), the original `m = 16 with L >= 17` paragraph in `证明.md` was found to assume eight closed twin pairs ($c = 8$), omitting three admissible $(L, m, c)$ combinations with $c \in \{6, 7\}$ (containing a closed bipartite component of order 4 or 6). Restrict the original eight-twin argument to $(m, c) = (16, 8)$ and insert the following three exclusions:

- **$L = 17,\ (m, c) = (16, 6)$.** The single outside low row spans the 1-dimensional residual space. At most three of the ten degree-7 points can have positive excess against it. A zero-profile degree-7 residual therefore has squared norm $(-2)^2 / 12 = 1/3$, contradicting the required residual squared norm $9$.
- **$L = 17,\ (m, c) = (16, 7)$.** At least seven of the ten degree-7 points have zero profile against the single outside low row (whose total excess budget is $3$). Their common projection onto that row has squared norm $1/3$. In the 2-dimensional residual space, the complementary line yields at most two vectors of residual squared norm $9$. If both occur, their inner product is $2/3 - 9 = -25/3 < -7$, whereas distinct degree-7 supports have residual inner product at least $4\cdot 3 - 16 - 3 = -7$. Thus all seven share a support, contradicting the multiplicity cap of five.
- **$L = 18,\ (m, c) = (16, 7)$.** The two independent outside low rows span the 2-dimensional residual space. Their combined excess budget is at most $6$, so at least two of the eight degree-7 points have zero profile. Their residual squared norm is bounded above by $2/3$, contradicting $9$.

With these three cases inserted, the lower bound $C(28, 15, 3) \ge 13$ is complete and independently verified (including an independent Python re-implementation of `verify.js` reproducing `504` surviving twin tuples, `25,200` column-balanced matches, and `0` covers).

## 2. Explicit 13-Block Upper Witness (`blocks28.txt`)

`blocks28.txt` provides an explicit self-contained 13-block $(28, 15, 3)$ covering design (13 distinct 15-subsets of $\{1, \dots, 28\}$ covering all $\binom{28}{3} = 3{,}276$ triples), independently verified in `../smoke_test.py`. The historical upper bound $C(28, 15, 3) \le 13$ is also recorded in Gordon–Stinson (*Handbook of Combinatorial Designs*, 2nd ed., Table 1.35) and LJCR (Jan de Heer & Rade Belic, 2001-05-21).
