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
