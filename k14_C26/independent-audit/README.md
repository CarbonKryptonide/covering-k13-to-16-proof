# Independent audit: C(26,14,3) and the restricted (32,17,3) anchor obstruction

## 26 points

The supplied upper certificate has 13 different 14-subsets; independently counting all 2,600 triples by multiplicity gives {1:1377, 2:487, 3:604, 4:112, 5:9, 6:1, 7:10}. Every multiplicity is positive.

I checked the degree-six floor via the 25-point link. For a saturated pair, every additional crossing saturated pair determines a unique ordered pair of endpoint-only supports (their intersection is exactly that pair), proving the matching reduction's injection without an external citation. A saturated pair sharing an endpoint forces cross capacity loss at least 30, and one entirely within a side costs at least 25, both larger than 18. This justifies the matching, distinct supports, and eventual bound of five. In the five-pair parity proof, the difference equations use all five matched pairs; choosing a pair inside and outside a nontrivial proper difference set yields opposite parity, so only identical or opposite unmatched patterns remain. The one-pair balanced-diameter obstruction and reductions for 2,3,4 pairs were checked against the unpacked scripts. On a fresh run of the original saturated programs, all three completed; the two-pair and three-pair counts are in `saturated-upper-replay.log`. This is a source-level review and rerun, not a second independent implementation of their terminal steps.

For the nonsaturated case I checked the sign Gram, the kernel contribution of closed bipartite components, low-rank inequality and exceptional L=14 cases. In particular, a low point's three units of excess make a repeated degree-six membership a closed twin pair (and conversely); its intersection with every other membership must have size exactly three. The number of twin components satisfies T>=2c-m/2, because each other closed component has even size at least four. In the full-low-span argument the values 3n/(40-2L) may exceed 2, but are strictly less than 3; integer profiles guarantee t<=2. Weighted Cauchy-Schwarz bounds q by n/3+8t/3<=8, against q>=9. For the all-14-closed case the 3x3 determinant after scaling the Gram modulo 7 is nonzero. For m=12,c=4 the two outside rows leave at most one dimension, the sign opposition bound rules out different high vectors with zero profile, and six copies violate the five-copy cap. These give precisely the inclusive inventory used by the verifier. No exclusion uses the old longer large-L sublemmas.

I wrote a separate C++ verifier (point by point, not branching on multiplicities). It builds each next twin from numbers of ones within same-prefix column cells, with only pair/triple intersection filtering and an optional sound high-row feasibility test. The remaining points have degree 6,7,8 with counts L-2T,40-2L,L-14. Distinct low masks are strictly ordered, higher masks nondecreasing and repetitions are assigned separately. An added point charges each placed point its actual pair excess, retains enough free column slots and tests each triple with existing points; twins have no excess outside their duplicate, and all profiles are filtered against their exact degree-three intersections. No node cutoff or randomized step. All 26 cases are EMPTY: 90,534 normalized twin prefixes, 1,051,823 post-prefix visits. These counts differ from the original because both the normalization and pruning differ.

Replay (shell in this directory):
```sh
g++ -O3 -std=c++17 verify26-independent.cpp -o /tmp/check26-independent
for row in '14 3 7' '15 3 7' '16 4 8' '17 4 8' '18 6 9' '19 8 9'; do
  set -- $row
  for t in $(seq $2 $3); do /tmp/check26-independent $1 $t || exit 1; done
done
```

**Conclusion:** the computer-assisted exact value C(26,14,3)=13 is supported. The entire result is not Lean-formalized. No assertion of historical priority is made.

