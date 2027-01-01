# A cube obstruction to shellability in type E₈
# 从立方体得到 E₈ 型绝对序区间的反例

[English proof](E8-cube-en.pdf) · [中文短证](E8-cube-zh.pdf) · [English TeX](E8-cube-en.tex) · [中文 TeX](E8-cube-zh.tex) · [Python](cube.py) · [Lean](Cube.lean)

**Mingze Sun**  
School of Biological Engineering, Henan University of Technology, Zhengzhou, China  
河南工业大学生物工程学院，中国郑州

Supplement A · Preprint v1.1 · 1 January 2027 · Not peer reviewed. This proof can be checked independently of the classification paper. OpenAI Codex assisted with the mathematical arguments, program design and implementation, computational checks and writing. The author’s review of v1.1 is pending.

附证 A 为预印本 v1.1，可独立核验。OpenAI Codex 参与数学论证、程序设计和实现、计算核验及写作。v1.1 待作者本人审读。本预印本未经同行评审。

## 中文

取 E₈ 型考克斯特元 c。元素 c⁵ 有生成全群的八反射既约分解，但开区间 (1,c⁵) 的序复形在每个域上都不满足 Cohen–Macaulay 条件。因此不存在 EL 标号。这否定了 [Cainelli、Paolini 和 Zaccaria 的猜想 1.2](https://arxiv.org/pdf/2610.11728v1#page=2)。原文[第 25 页](https://arxiv.org/pdf/2610.11728v1#page=25)仍将此类列为未决。

**先读两页，再跑一条命令。** 请在 E8-cube 目录下使用 Python 3.9 或更高版本，保留断言。首条命令只需一个文件，完整程序印在短证第 3 页。

```sh
python cube.py
python roots.py
python review.py
python review.py --lean
```

1. 第一条从立方体出发，只记录各对根是否正交，输出 5,670 个编号图及其他各维面轨道的数量。约化欧拉数为 20。删除一个秩产生系数和为零的等式。指定 19 个位置，反复求每条等式中仅剩的一个未知数，31 轮后能确定所有位置。每轮只允许使用前几轮已知的位置。
2. 第二条另外检查第 1 页的八条根、矩阵、所有 240 条根上的乘积与二次恒等式，以及生成性。
3. 第三条核对 SHA-256、两版 TeX 内程序与独立脚本的一致性，再执行两项 Python 检查。
4. 最后一条加入 Lean 4.34.0 全新编译和 leanchecker 重放。可用 `--lean-bin` 指定工具链的 bin 目录。无须 Mathlib 或 Python 生成的图数据。所需的判定输入都写在 Lean 源文件内。

[Cube.lean](Cube.lean) 从根坐标与立方体出发，核对编号与变换表、各个秩集的连通分支，以及由 19 个系数决定全部整数循环的命题。它证明任何 20 个满足面方程的整数循环都有非平凡整数线性关系，而低维正合性要求最高维有 20 个独立循环。合并定理 `Cube.result` 与矛盾命题 `Cube.obstruction` 使用一次 `native_decide`。它们不包括第 1、2 页中从群到面轨道、从 Cohen–Macaulay 条件到连通性和同调消失、取平均及清分母的数学论证。

## English

For a Coxeter element c of E₈, the element c⁵ is quasi-Coxeter, but the order complex of (1,c⁵) is Cohen–Macaulay over no field. This rules out **all** EL-labelings of this interval and disproves [Conjecture 1.2](https://arxiv.org/pdf/2610.11728v1#page=2). It suffices to check the two pages of argument and run the standalone program on page 3 with Python 3.9+ and assertions enabled.

The initial graph is the ordered bipartite graph with parts of size four and all edges except the matching of equal positions. The seven moves act at successive positions. The graph numbers come from a breadth-first search starting at 0, in order of the seven moves. Each mask records the omitted ranks. The output is

```text
[5670, 16065, 17037, 8370, 1950, 219, 18, 1]
31 rounds, 19 coordinates determine all 5670
```

The first line is in decreasing dimension, including the empty face. The alternating sum is 20. Each single-rank deletion gives an equation with two or three terms, all with the same sign. Duplicate equations may be used once. Only 19 coefficient positions are needed to determine any top cycle. The two numbers contradict the homology vanishing that would follow from Cohen–Macaulayness. The note uses connectivity under that hypothesis, so the proof needs no classification of quasi-Coxeter classes or general Hurwitz transitivity theorem. No E₇ label file is needed.

The 19 positions are a witness. They can be verified without repeating their discovery. The search first joined coefficients related by two-term equations into 854 groups. Each triple then relates three such groups. Removing identical triples leaves 2,205 triples. A greedy search tried marking one more group, closing under triples with two marked groups and favoring moves that marked many groups. Redundant choices were then discarded. Verification on the original graph ignores this compression.

### Optional checks

- [roots.py](roots.py) verifies page 1 in doubled coordinates. [review.py](review.py) checks the manifest and printed source, then runs both programs.
- `python review.py --lean` adds a separate build in a new temporary directory, with Lean 4.34.0 and its standard library. Pass `--lean-bin` to specify the directory containing lean and leanchecker. Run without Python optimization flags.
- [Cube.lean](Cube.lean) generates the graph table anew. `Cube.atlas_sound` checks reachability, and `Cube.uniqueGraph` gives uniqueness. `Cube.forest_sound` verifies exactly one representative per connected component. The generation procedure checks all labels along edges and requires strictly decreasing distance to some root from every non-root. Two applications of a move are included in the adjacency lists as well, to allow reverse traversal of triples.
- `Cube.injection` proves determination by the 19 positions. `Cube.dependent` proves a nontrivial integral dependence for **any** twenty integer cycles, via elementary elimination proved for arbitrary lists. `Cube.Possible` expresses the simultaneous existence of the lower exactness ranks and an independent family of the necessary size in top degree. `Cube.obstruction` rules out this conjunction.
- `Cube.sound` uses only propext, Classical.choice and Quot.sound. The concrete results `Cube.result` and `Cube.obstruction` additionally trust one compiled decision via `native_decide`. A fresh replay retains that dependency. The mathematical identification with the Coxeter interval, the consequences of Cohen–Macaulayness, averaging over the group and clearing denominators are justified in ordinary mathematics. The Lean code covers the finite argument.

This short note concerns the counterexample only. The full classification and the calculation of the homotopy type use separate proofs. The note and code were developed with Codex. No claim of priority is made.
