# C(30,16,3) = 13

这是覆盖设计进展导出包的独立补档。13 个块足以覆盖 30 点的全部三元组，12 个块则不可能。原来的 k≥19 阈值不变。下界是计算机辅助证明，尚未做 Lean 形式化；未主张历史首证。

- [证明](proof.md)：先排除恰出现两次的点对，再用中心化关联矩阵把剩余情形降到至多四维。
- [见证](blocks.txt)：13 个大小为 16 的块。
- [复算](verify.js)：运行 `node verify.js`（无需第三方包）。覆盖检查 4,060 个三元组；另外核对容量参数及 Gram 行列式。四维检查遍历 729 个候选矩阵，187 个符合正定与行预算，检查这些矩阵的 4,960 个整数配置，64 个通过等式，无一总超额小于 3。
- 上界 13 已见 [Gordon–Stinson, Table 1.35](https://dmgordon.org/papers/hcd.pdf#page=5)。本见证改编自 Daniel M. Gordon / La Jolla Covering Repository（CC BY 4.0）的 [固定版本基底](https://raw.githubusercontent.com/renidrag/covering/v1.5.0/data/c34183-historical-witness.json)。按该文件块顺序将点 i 映射到 1+((i−1) mod 17)，用依次连续标号的纤维 (4,2,2,1,0,2,3,2,1,1,1,1,0,4,2,2,2) 替换，再用最小的两个未用标号补齐第 4 块。
