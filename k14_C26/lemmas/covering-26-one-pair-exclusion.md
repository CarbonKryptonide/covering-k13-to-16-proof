# Excluding one codegree-two pair at 26 points

Use the [one-pair structural reduction](covering-26-one-pair-structural-reduction.md). In a hypothetical 12-block (26,14,3) cover with a unique codegree-two pair p,q, its two support blocks divide the other points into 12 degree-six points X and 12 degree-seven points Y. Each of the four p-only and four q-only blocks has six points in X and seven in Y. The other two blocks each contain six points in X, and their traces partition X. Each x in X uses exactly two p-only blocks and two q-only blocks and exactly one of the other two blocks, in addition to its own support.

## Pairing the endpoint-only rows

Look at the four p-only rows as vertices of a multigraph on four vertices. Each x in X supplies the edge given by its two p-only rows. Every vertex has degree six, so the two edges of each of the three complementary edge classes have equal multiplicities. For instance, subtracting the sum of the degree equations for vertices 2,3 from that for vertices 0,1 gives twice the difference of the multiplicities of edges 01 and 23.

Every y in Y uses at least two p-only rows because its codegree with p is at least three and just one support block contains both. The total p-only incidence on Y is 28, so at least one y uses exactly two such rows. The complement of its two rows cannot be the edge of any x. That x and y would have no common p-only row, leaving their triple with p uncovered, since neither supporting block contains both x and y. Therefore the complementary edge class is entirely absent from X's multigraph. The absent edges partition the four rows into two pairs. Every edge of the multigraph chooses one row from each pair. Thus the p-only rows can be paired so that their two pairs of traces each partition X. Apply the same reasoning to the q-only rows. Together with the two blocks containing neither endpoint this gives five pairs of nonsupport rows, each pair partitioning X into two six-sets.

## Balanced diameter three is impossible

For each x in X record its five bits selecting one row from each pair. Each bit is balanced six to six. Any two distinct points x,x' must share at least two nonsupport rows. Their shared support contains no y in Y, while any single nonsupport row has at most eight Y points, so a common row by itself cannot cover all triples {x,x',y}. Therefore the Hamming distance of every two signatures is at most three.

Flip bits to put one signature at 00000. All signatures now have weight at most three, but the total weight, counted with multiplicities, is exactly 5×6=30. Write T for the family of supports of the weight-three signatures. Distinct members of T meet in at least two coordinates since their Hamming distance is at most three.

A family of 3-sets with pairwise intersection of size at least two either has a common pair or is confined to a single four-set. For a direct proof, take two different triples abc and abd if they exist. If some third triple does not contain ab, it must be acd or bcd. Any triple extending ab beyond abcd then meets that third triple in only one element, and all triples omitting ab must stay in abcd as well. The cases of zero or one triple also admit a common pair.

If there is a common pair, at most six points of X have weight three, since every such point uses each common coordinate and only six points use a given coordinate. Then the total weight is at most 3×6+2×5=28 because at least one point has weight zero. If all triples lie in a four-set, at least six points have weight at most two: choose the six points using the fifth coordinate. These are distinct from the zero signature point. The remaining at most five points have weight at most three, so the total is at most 2×6+3×5=27. Both contradict 30.

This excludes the one-pair branch without computation. Together with the previous matching exclusions, a hypothetical 12-block cover must have all codegrees at least three. The exact interval remains 12≤C(26,14,3)≤13. [Previous two-pair exclusion](covering-26-two-pairs-proof.md) · [Remaining nonsaturated degree bounds](covering-26-nonsaturated-degree-reduction.md).
