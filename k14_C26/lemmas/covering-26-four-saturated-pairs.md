# Excluding four codegree-two pairs at 26 points

Assume a 12-block (26,14,3) covering with exactly four pairs of codegree two. The earlier capacity argument shows that these pairs form a matching, have eight distinct supporting blocks, and have degree-six endpoints. It also shows that the other three pairs each cross the partition induced by a fixed pair's two supporting blocks. [Previous reduction](matching-reduction.md) · [Gardiner’s corresponding partition argument](https://github.com/renidrag/covering/blob/d9886e4709b3987974e6920d98cb4df5345ef922/coverings/2k-minus-c-k-3/proof.md#78-saturated-matching-compatibility-at-k31).

For a fixed matched pair, its two supporting blocks partition the remaining 24 points into X and Y of size 12. There are eight blocks with one endpoint of the pair and two with neither. Their total cross-pair capacity is 8×42+2×49=434. The demand is at least 3×144−3=429, because only the other three matched pairs have codegree two. Thus the loss sum is at most five. In every block with just one of these endpoints, at least five of the remaining thirteen points must come from each side. A split with one side at most four gives at most 4×9=36 cross incidences, losing at least six. As a result any two supporting blocks of distinct matched pairs intersect in at least six points. At most four endpoints can occur in their intersection: one from each of their own pairs and at most one from each of the two remaining pairs. Hence all four sign quadrants of each two support partitions contain unmatched points.

Each matched endpoint is in both supports of its pair, in one support of each other pair, and in one of the four other blocks. Its partner must use a different other block. Label the other blocks so the two endpoints of the first pair use labels 0 and 1. Orient each supporting pair so its first block contains endpoint zero of the first other matched pair in index order. The two remaining choices per orientation give 2^8 supporting configurations. The three remaining ordered pairs of other-block labels have 12 choices each. Any cover therefore induces an enumerated configuration of the eight endpoints. Retain those with codegree at least three between endpoints from different matched pairs.

An unmatched point selects one support side of each pair. To test whether the resulting sign pattern could occur, give it membership in all four other blocks. This only relaxes the necessary conditions. The relaxed point must have codegree at least three with every endpoint and must cover all triples with two distinct endpoints. In all 15,264 retained endpoint cases, the possible sign patterns miss an entire quadrant for some two support partitions. There are 13,824 cases with no possible sign pattern and 1,440 cases with four. The lower bound on the quadrant sizes gives the contradiction.

The first replay checked matched triples as well and explicitly enumerated the four-bit membership of the unmatched point in the other blocks. It reached the same case counts. The replay below uses the monotone relaxation directly and a separate set-based check also agreed. All loops use small exact integers. The original overall interval stays 12≤C(26,14,3)≤13. The three smaller positive matching sizes and the case with no codegree-two pair remain.

```js
const assert = (condition, message) => {
  if (!condition) throw Error(message);
};
function countBits(mask) {
  let count = 0;
  for (; mask; mask &= mask - 1) count++;
  return count;
}
const pairs = [0, 1, 2, 3];
const endpoints = [0, 1, 2, 3, 4, 5, 6, 7];
const signatures = pairs.flatMap(a => pairs.filter(b => b !== a).map(b => [a, b]));
const profileCounts = Array(17).fill(0);
let endpointCases = 0;

for (let choices = 0; choices < 256; choices++) {
  const support = Array(8).fill(0);
  for (const pair of pairs) {
    const others = pairs.filter(other => other !== pair);
    for (const side of [0, 1]) {
      const block = 2 * pair + side;
      support[2 * pair] |= 1 << block;
      support[2 * pair + 1] |= 1 << block;
      others.forEach((other, index) => {
        const flip = index === 0 ? 0 : (choices >> (2 * pair + index - 1)) & 1;
        support[2 * other + (side ^ flip)] |= 1 << block;
      });
    }
  }
  for (const second of signatures) for (const third of signatures) for (const fourth of signatures) {
    const free = [0, 1, ...second, ...third, ...fourth];
    const member = support.map((mask, p) => mask | (1 << (8 + free[p])));
    const endpointPairs = endpoints.flatMap(p => endpoints.filter(q => p < q).map(q => [p, q]));
    if (endpointPairs.some(([p, q]) =>
      (p >> 1) !== (q >> 1) && countBits(member[p] & member[q]) < 3)) continue;
    endpointCases++;
    const possible = [];
    for (let sign = 0; sign < 16; sign++) {
      const allFree = 15 << 8;
      const memberX = pairs.reduce((mask, p) => mask | (1 << (2 * p + ((sign >> p) & 1))), allFree);
      if (member.some(mask => countBits(mask & memberX) < 3)) continue;
      if (endpointPairs.some(([p, q]) => (member[p] & member[q] & memberX) === 0)) continue;
      possible.push(sign);
    }
    profileCounts[possible.length]++;
    const hasEmptyQuadrant = pairs.some(p => pairs.some(q => {
      if (p >= q) return false;
      const quadrants = new Set(possible.map(sign => 2 * ((sign >> p) & 1) + ((sign >> q) & 1)));
      return quadrants.size < 4;
    }));
    assert(hasEmptyQuadrant, "Every quadrant is represented");
  }
}
assert(endpointCases === 15264, "Unexpected endpoint case count");
assert(profileCounts[0] === 13824 && profileCounts[4] === 1440, "Unexpected profile counts");
```
