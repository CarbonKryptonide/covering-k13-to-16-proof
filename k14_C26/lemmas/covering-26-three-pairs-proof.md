# Excluding three codegree-two pairs at 26 points

Assume a 12-block (26,14,3) cover with three codegree-two pairs. Such pairs form a matching, every pair crosses each other pair's support partition, the six supporting blocks are distinct, and each matched endpoint has degree six. The earlier capacity estimate gives maximum cross-pair count 434 at each support partition, with demand at least 430. Thus the sum of the capacity losses and of excess pair occurrences over the individual floors is exactly four. The floor is two for the other two codegree-two pairs and three otherwise. All terms are nonnegative. [Earlier matching and capacity argument](matching-reduction.md) · [Four-pair exclusion](covering-26-four-saturated-pairs.md).

For supports of two distinct pairs, their intersection has size 6 to 9. For the first pair's partition the second block is endpoint-only. An intersection of size at most five or at least ten gives a split at most 4 versus at least 9 among the thirteen points other than the unique endpoint. That loses at least 6 from the possible 42 cross-pairs. With three matched pairs, such an intersection contains two or three matched endpoints. Thus the number of unmatched points in any quadrant is 3 to 7. Every supporting block has four matched endpoints and ten unmatched points. The remaining six blocks are called free blocks in the code.

The first replay module enumerates the six endpoint masks and the numbers of unmatched points of each 3-bit support sign. In each supporting pair, orient the support containing the first endpoint of the smallest-index other pair first. This leaves one binary choice per pair. Both endpoints of a pair lie in both its supporting blocks and in one support of each other pair. Every endpoint has two free blocks. The two free sets of a matched pair are disjoint, so after relabeling the six free blocks the first pair can use {0,1} and {2,3}. The remaining ordered disjoint 2-subsets are enumerated in full. Distinct matched pairs have endpoint codegrees at least three. All endpoint triples must be covered. These tests give 3,780 normalized endpoint layouts.

Let a,b,c be the 00 quadrant sizes for support pairs (0,1), (0,2), and (1,2) among the unmatched points. They are also the corresponding 11 quadrant sizes since every support split is 10 versus 10. The other two quadrants then have complementary size 10-a, 10-b, or 10-c. If x is the count of sign 000, the complete count vector in bit-mask order is [x,c−x,b−x,10−b−c+x,a−x,10−a−c+x,10−a−b+x,a+b+c−10−x]. Search a,b,c in 3 to 7 and x in 0 to 7. Require nonnegative counts, exact supporting intersections in 6 to 9, and each populated type to admit at least one free mask. Every unmatched point needs at least three free blocks by the degree-six bound. Its mask must give at least three common blocks with each matched endpoint and cover every triple containing that point and two endpoints. There are 20,928 sign profiles at this point.

For each partition, charge all four endpoint-only supporting blocks the loss 42−(w−1)(14−w), where w is their intersection with one support of that partition. This leaves 3,328 sign profiles. For each subset of the six free blocks, the sum of minimum incidences for all remaining point types must fit in the capacities of that subset. Each remaining capacity equals 14 minus the number of matched endpoints in the block. Check all 64 subsets. This leaves 960 profiles. The extra minimum-excess check charges the exact matched-matched cross excess and a lower bound for each matched-unmatched cross excess by minimizing over the unmatched point's feasible free masks. It leaves the same 960. Each discarded profile violates a necessary inequality.

The second module assigns a mask to every unmatched point, sorted within each sign class to eliminate indistinguishable permutations. It restricts each block to its remaining capacity. It also checks codegree at least three for every pair of unmatched points, and all triples with two unmatched points and one endpoint or with three unmatched points. For each support partition it charges for the actual cross excess of each placed point with matched endpoints and previously placed unmatched points. The running allowance is four minus supporting block losses and matched-matched excess. Other possible losses from free blocks are nonnegative and may be ignored. All prunes are necessary for a true cover, including requiring a block's unfilled capacity not to exceed the remaining point count. A hypothetical full cover survives them all. The terminal outcome is deliberately permissive. No path reached it.

To replay, copy the JavaScript blocks from the generator and the completion search, in that order, into the same Node.js file, then append the lines below. The two snippets use distinct helper names. No symmetry reduction is needed in the completion search. With the following cutoff each of the 960 searches returns empty, never cutoff. Expected total visits 2,347,120. Maximum reached depth 12. An optional relabeling by pair, endpoint, supporting-row orientation and free columns yields 32 representatives and also excludes every one. The result leaves zero, one and two codegree-two pairs and does not determine the exact value.

- [Profile generator](covering-26-three-pairs-enumerator.md)
- [Completion search](covering-26-three-pairs-search.md)

```js
if (cases.length !== 960) throw Error("Unexpected profile count");
let visits = 0;
let maxDepth = 0;
for (const layout of cases) {
  const outcome = run(layout, 200000);
  if (outcome.result !== "empty") throw Error("Incomplete exclusion: " + outcome.result);
  visits += outcome.nodes;
  maxDepth = Math.max(maxDepth, outcome.maxDepth);
}
if (visits !== 2347120 || maxDepth !== 12) throw Error("Unexpected replay");
console.log({visits, maxDepth});
```
