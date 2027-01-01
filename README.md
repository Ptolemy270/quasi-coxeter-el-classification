# Shellability of intervals in the absolute order of finite Coxeter groups

**有限考克斯特群绝对序区间的壳性分类**

**Mingze Sun**  
School of Biological Engineering, Henan University of Technology, Zhengzhou, China  
河南工业大学生物工程学院，中国郑州

**v1.1 · Preprint · 1 January 2027 · Not peer reviewed**  
**v1.1 · 预印本 · 2027 年 1 月 1 日 · 未经同行评审**

This package revises [Zenodo v1.0](https://doi.org/10.5281/zenodo.25864467) and the [archived source](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/e88979ffdc223821cb1efcc0dc5900b957b2cc7a). See the [version history on Zenodo](https://doi.org/10.5281/zenodo.25864466) for the archived editions. The mathematical conclusions and the certificate data are unchanged.

本包修订自 [Zenodo 旧版](https://doi.org/10.5281/zenodo.25864467)及其[固定源码](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/e88979ffdc223821cb1efcc0dc5900b957b2cc7a)。各版记录见 [Zenodo](https://doi.org/10.5281/zenodo.25864466)。本次修订不改变数学结论和证书数据。

| Paper / 论文 | English | 中文 | Verification / 核验 |
|---|---|---|---|
| Main paper with A and B · 合订本 | [PDF](combined/Sun-Shellability-v1.1-en.pdf) · [TeX](combined/Sun-Shellability-v1.1-en.tex) | [PDF](combined/Sun-Shellability-v1.1-zh.pdf) · [TeX](combined/Sun-Shellability-v1.1-zh.tex) | [Revision notes / 修订说明](REVISION.md) |
| Main paper · 完整分类 | [PDF](E8-EL/paper/E8-EL-en.pdf) · [TeX](E8-EL/paper/E8-EL-en.tex) | [PDF](E8-EL/paper/E8-EL-zh.pdf) · [TeX](E8-EL/paper/E8-EL-zh.tex) | [Instructions / 说明](E8-EL/README.md) · [Data formats / 数据格式](E8-EL/VERIFICATION.md) |
| A · Cube obstruction · 立方体短证 | [PDF](E8-cube/E8-cube-en.pdf) · [TeX](E8-cube/E8-cube-en.tex) | [PDF](E8-cube/E8-cube-zh.pdf) · [TeX](E8-cube/E8-cube-zh.tex) | [Python and Lean](E8-cube/README.md) |
| B · Odd-order symmetries · 奇阶群补证 | [PDF](E8-odd/paper/E8-odd-en.pdf) · [TeX](E8-odd/paper/E8-odd-en.tex) | [PDF](E8-odd/paper/E8-odd-zh.pdf) · [TeX](E8-odd/paper/E8-odd-zh.tex) | [C++17 and coefficients](E8-odd/README.md) |

[SHA-256](SHA256SUMS) · [Topology / 拓扑核验](E8-EL/topology/README.md) · [Lean readers / 读取规则](E8-EL/lean/INPUTS.md)

## Results

A closed interval in absolute order in a finite Coxeter group admits an EL-labeling exactly when it avoids eleven closed subintervals up to isomorphism (Theorem 10.1). The same list decides CL-shellability, shellability and Cohen–Macaulayness over any field. The paper determines the homotopy types of the order complexes of the proper parts of all eleven obstructions. The length bound of eight in the resulting test is sharp.

For quasi-Coxeter elements in finite irreducible type the only exception is **E₈(a₈)** (Theorem 1.1). For a Coxeter element c in E₈ the order complex of (1,c⁵) is homotopy equivalent to a wedge of one 4-sphere and 591,250 6-spheres (Theorem 24.1). This disproves [Conjecture 1.2 of Cainelli, Paolini and Zaccaria](https://arxiv.org/pdf/2610.11728v1#page=2). All 240 maximal proper subintervals are isomorphic to the interval of type E₇(a₄). [Table 2](https://arxiv.org/pdf/2610.11728v1#page=24) gives the absolute Möbius number 591,251. Evaluating the zeta polynomial in [Table 3](https://arxiv.org/pdf/2610.11728v1#page=26) at −1 gives the signed value 591,251. The sphere dimensions and multiplicities require the homotopy calculation.

Supplement A gives a separate obstruction to shellability. Supplement B verifies directly that a nonzero degree-four class over the field of two elements has zero second Steenrod square. Its certificate was constructed from the same cochains f and g as in the main proof. The two calculations can be run separately. To pass from this class to all of H⁴, use the dimension calculation in §28. The attaching argument in §31 also uses simple connectivity and integral homology.

### Relation to the earlier E₇ paper

[Table 2 on page 24](https://arxiv.org/pdf/2610.11728v1#page=24) distinguishes orders of the natural reflection labels from arbitrary edge labelings. See also [Corollary 5.4 on page 25](https://arxiv.org/pdf/2610.11728v1#page=25). Of the nine cases marked open for EL-shellability, the two positive E₇ cases were treated in [M. Sun, *EL-labelings of quasi-Coxeter intervals in type E₇*](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305). All five E₇ tables and their verifier are [included here](E8-EL/E7). Proposition 4.1 of that paper gives a local criterion for prescribed rising two-step paths. It requires connected flip graphs in every interval, acyclic edge inequalities and at most one admissible maximal chain per rank-three interval. The two exceptional positive E₇ tables change the initial winner in 1,719 of 101,020 and 809 of 133,920 rank-two intervals, respectively. Section 8 of the combined paper describes the approach to constructing the E₈ tables.

The combined paper treats the remaining seven E₈ cases, with six positive tables and one counterexample, and extends the classification to arbitrary intervals. The six tables cover 2,713,270 edges and 23,495,903 nonsingleton intervals. The [first commit of this repository](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/2656a4a60080c47e029d50f4292e9e6eb5c4595b) contains the cube obstruction alone, with its two language versions and checks.

## 主要结果与前稿关系

一个有限考克斯特群的绝对序闭区间有 EL 标号，当且仅当它不包含与表列十一个障碍之一同构的闭子区间（定理 10.1）。这同一张表也判定 CL 可壳性、普通可壳性和任一域上的 Cohen–Macaulay 性质。只需查长度至多八的子区间，且八不能降低。主文还确定了这十一个极小障碍去掉两端后序复形的同伦型。

在有限不可约型中，拟考克斯特元只有 **E₈(a₈)** 一个例外。设 c 是 E₈ 的考克斯特元，开区间 (1,c⁵) 的序复形同伦等价于一个四维球面与 591,250 个六维球面的楔和。这否定了 [Cainelli、Paolini 和 Zaccaria 的猜想 1.2](https://arxiv.org/pdf/2610.11728v1#page=2)。[附证 A 的首次公开记录](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/2656a4a60080c47e029d50f4292e9e6eb5c4595b)仅含反例和相应程序。反例的 240 个极大真子区间均同构于 E₇(a₄) 区间。[表 2](https://arxiv.org/pdf/2610.11728v1#page=24) 已给出 Möbius 数的绝对值 591,251。[表 3](https://arxiv.org/pdf/2610.11728v1#page=26) 的 ζ 多项式在 −1 处取值为 591,251。球面的维数和重数还需同伦论证。

附证 B 可单独验出一个非零四次模二上同调类的第二 Steenrod 平方为零。证书从主文的同一对余链 f、g 构造，两套计算可分开运行。要得到整个 H⁴ 上的结论，还需第 28 节的一维性。第 31 节的粘贴论证另用单连通性和整数同调。

原文[第 24 页表 2](https://arxiv.org/pdf/2610.11728v1#page=24) 区分反射自然标号的排序和任意逐边标号，另见[第 25 页推论 5.4](https://arxiv.org/pdf/2610.11728v1#page=25)。表中 EL 可壳性有九类待定。其中两个 E₇ 正例来自[先前公开的 E₇ 论文](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305)。该文命题 4.1 给出指定两步上升链的局部判据，具体构造只改变了两类中 101,020 个二步区间的 1,719 项和 133,920 个的 809 项。合稿收录并复核 E₇ 五份标号表，处理剩下的七个 E₈ 类，并给出一般区间分类。E₈ 的六张新表共有 2,713,270 条边，核验 23,495,903 个非单点区间。

## Reproduction / 复核

Run these commands from the extracted package root with Python 3.9 or newer and assertions enabled. The first two give short checks of the counterexample. The last command starts the full default Python suite.

在解压后的包根目录用 Python 3.9 或以上版本运行，保持断言开启。前两条分别验证立方体反证和整数配对，第三条运行默认 Python 套件。

~~~sh
python E8-cube/review.py
python E8-EL/pair.py
python E8-EL/run.py
~~~

Supplement A tests whether 19 coordinates determine all top cycles in a quotient where the shellability hypothesis would require dimension 20. The integer witness in the second check gives a pairing of 12 in degree four. To rebuild the 23 Lean inputs without invoking Lean, run `python E8-EL/run.py --inputs`. To run the separate homotopy computation with a C++17 compiler, use `python E8-EL/run.py --topology-only`.

附证 A 检查商复形中最高维循环由 19 个坐标确定，而可壳性会要求其维数为 20。第二条命令核验四维整数配对为 12。若只想在默认检查的基础上重建 23 个输入而不运行 Lean，可用 `python E8-EL/run.py --inputs`。单独复算同伦论证中的计算用 `python E8-EL/run.py --topology-only`，需 C++17 编译器。

The optional Lean checks use Lean 4.34.0 and native evaluation. They cover specific finite statements, including encoded graphs and a pair of boundary matrices. The group identifications, topological arguments and general classification require the arguments in the paper. See the [scope and commands](E8-EL/README.md) for the C++ and Lean checks.

可选的 Lean 4.34.0 核验使用本地编译求值，覆盖特定有限命题，包括编码图和两张指定的边界矩阵。群与图的对应、拓扑论证和一般分类仍须审读论文。C++ 及 Lean 的调用方式和核验边界见[详细说明](E8-EL/README.md)。

**Author contributions and use of AI.** Mingze Sun selected the problem, provided its statement and wrote parts of the manuscript. OpenAI Codex helped develop parts of the proofs, formalize selected statements, search for and check certificates, write verification code and draft parts of the text. Codex also assisted with the review, revisions and tests of the input readers. Lean covers selected finite statements only. This version awaits the author’s review. It has not been peer reviewed. No priority claim is made.

**作者贡献与人工智能使用说明**　Mingze Sun 选定课题、给出问题陈述并撰写了部分稿件。OpenAI Codex 参与了部分证明的构造、部分命题的形式化、证书的搜索与核验、核验程序的编写和部分文稿的起草。本次复核、修订及读取器测试也有 Codex 参与。Lean 仅核验部分有限命题。本版待作者本人审读，未经同行评审，不主张首发。
