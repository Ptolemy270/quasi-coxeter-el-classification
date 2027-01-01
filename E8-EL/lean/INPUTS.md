# What the Lean input checks establish

This note describes the regenerated inputs of the classification proof. The table describes this particular certificate. The format bounds are independent of the general lemmas on ordered graphs, obstruction rules and integer chains.

## Incidence and labeling

[ReadData.lean](ReadData.lean) requires an exact serialization, positive labels, a rank-zero first vertex, forward edges, a unique last sink and an incoming edge at each later vertex. It keeps the most recent source of each target. A second entry to that target from the same source is rejected even if the label is different. Following predecessors reaches the first vertex, and following successors reaches the last. The grading and rising-path tests apply to that graph. The order of a row is retained.

The negative instance has a different shape. [CaseE8a8.lean](CaseE8a8.lean) checks the exact downward lists for the truncation at rank four. It requires strictly increasing predecessors in the preceding rank and an upper cover for every vertex below rank four. There are many vertices in rank four. The graph-to-group identification still needs the reconstruction in the paper.

## Fixed-width input

[ReadDAG.lean](ReadDAG.lean) checks each file's exact byte count. A digit is a byte in the inclusive range 33 to 96, minus 33. Fields use base 64, least significant digit first. The reader compares each field with its re-encoding at the original offset. Padding must encode zero. An error yields no parsed table. [NoOrder.lean](NoOrder.lean) and [CaseE8a8.lean](CaseE8a8.lean) require nonempty tables of the specified sizes before using a proof. Missing word indices fail even though the word of length zero is itself legal.

| Input | Records | Bytes per record | Contents |
|---|---:|---:|---|
| rules.cert | 259,200 | 23 | Three atom IDs, the number 4, 6 or 8, then eight slots for a strictly increasing side set and padding |
| maps.cert | 4 | 777,840 | 120 atom images and 259,200 rule image indices |
| words.cert | 77,760 | 25 | Length at most 24, generator IDs from 0 to 3, zero padding |
| links.cert | 86,712 | 6 | A node ID and a word ID |
| nodes.cert | 22,578 | 501 | A 120-bit mask, a bit and 120 codes. Zero is unused, 1 through 259,200 are rule codes and the remaining codes refer to links |
| cones.cert | 259,200 | 9 | A vertex of rank three or four and two distinct vertices in the rank two steps lower |

A format check alone cannot establish the mathematical claim. The permutation, rule, child, cone and exclusion checks are still required. The orbit matrices and the integer pairing have their own exact text re-encoding and verification. None of these finite checks formalizes the full classification or the homotopy arguments. Native decisions still rely on the Lean compiler and runtime.

The classification runner includes [ReaderTests.lean](ReaderTests.lean) with its Lean option. Its small positive and negative controls test the readers and the graph audit. They require no edits to the real certificates.

## 中文核验说明

正例须与原文本逐字一致，边指向更晚编号，标签为正。每一行的终点不可重复，出边次序保持不变。首点秩为零，其他每点都有前驱，唯一终点是最后一个顶点。沿前驱和后继即可验证全图位于首末点之间。反例图只取绝对秩 0 至 4，逐行核查前驱属于前一秩且严格递增，秩四以下每点均有上覆盖。

上表六件定宽输入逐项核对总长度、字符范围、字段界限、零填充和按原位置重新编码的字节。无效的词编号不会代入空词。格式合格之后仍须核验置换、规则、子节点、局部图和反证。用主程序的 Lean 选项会同时运行小型正反测试。原有 23 件输入及预期摘要保持不变。Lean 只核编码后的有限命题，仍依赖原生编译判定。群到图和矩阵的对应、一般分类和同伦论证须另行数学审读。
