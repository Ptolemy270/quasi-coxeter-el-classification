# Shellability of intervals in the absolute order of finite Coxeter groups

**有限考克斯特群绝对序区间的壳性分类**

**Mingze Sun**  
School of Biological Engineering, Henan University of Technology, Zhengzhou, China  
河南工业大学生物工程学院，中国郑州

**Combined preprint · 1 January 2027 · Not peer reviewed**  
**合并预印本 · 2027 年 1 月 1 日 · 未经同行评审**

| Paper / 论文 | English | 中文 | Verification / 核验 |
|---|---|---|---|
| Main paper · 完整分类 | [PDF](E8-EL/paper/E8-EL-en.pdf) · [TeX](E8-EL/paper/E8-EL-en.tex) | [PDF](E8-EL/paper/E8-EL-zh.pdf) · [TeX](E8-EL/paper/E8-EL-zh.tex) | [Instructions / 说明](E8-EL/README.md) · [Data formats / 数据格式](E8-EL/VERIFICATION.md) |
| A · Cube obstruction · 立方体短证 | [PDF](E8-cube/E8-cube-en.pdf) · [TeX](E8-cube/E8-cube-en.tex) | [PDF](E8-cube/E8-cube-zh.pdf) · [TeX](E8-cube/E8-cube-zh.tex) | [Python and Lean](E8-cube/README.md) |
| B · Odd-order symmetries · 奇阶群补证 | [PDF](E8-odd/paper/E8-odd-en.pdf) · [TeX](E8-odd/paper/E8-odd-en.tex) | [PDF](E8-odd/paper/E8-odd-zh.pdf) · [TeX](E8-odd/paper/E8-odd-zh.tex) | [C++17 and coefficients](E8-odd/README.md) |

[Download the current repository / 下载当前完整材料](https://github.com/Ptolemy270/quasi-coxeter-el-classification/archive/refs/heads/main.zip) · [SHA-256](SHA256SUMS) · [Topology / 拓扑核验](E8-EL/topology/README.md)

## Results

A closed interval in absolute order in a finite Coxeter group admits an EL-labeling exactly when it avoids eleven closed subintervals up to isomorphism (Theorem 10.1). The same list decides CL-shellability, shellability and Cohen–Macaulayness over any field. The paper determines the homotopy types of the order complexes of the proper parts of all eleven obstructions.

For quasi-Coxeter elements in finite irreducible type the only exception is **E₈(a₈)** (Theorem 1.1). For a Coxeter element c in E₈ the order complex of (1,c⁵) is homotopy equivalent to a wedge of one 4-sphere and 591,250 6-spheres (Theorem 24.1). This disproves [Conjecture 1.2 of Cainelli, Paolini and Zaccaria](https://arxiv.org/pdf/2610.11728v1#page=2). Supplement A proves the obstruction independently. Supplement B gives a shorter computation of the Steenrod square used in the homotopy calculation.

### Relation to the earlier E₇ paper

Of the [nine cases left open in the cited preprint](https://arxiv.org/pdf/2610.11728v1#page=25), the two positive E₇ cases were treated in [M. Sun, *EL-labelings of quasi-Coxeter intervals in type E₇*](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305). All five E₇ tables and their verifier are [included here](E8-EL/E7). Proposition 4.1 of that paper gives a local criterion for prescribed rising two-step paths. It requires connected flip graphs in every interval, acyclic edge inequalities and at most one admissible maximal chain per rank-three interval. The two exceptional positive E₇ tables change the initial winner in 1,719 of 101,020 and 809 of 133,920 rank-two intervals, respectively. Section 8 of the combined paper describes the approach to constructing the E₈ tables.

The combined paper treats the remaining seven E₈ cases, with six positive tables and one counterexample, and extends the classification to arbitrary intervals. The six tables cover 2,713,270 edges and 23,495,903 nonsingleton intervals. The [first commit of this repository](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/2656a4a60080c47e029d50f4292e9e6eb5c4595b) contains the cube obstruction alone, with its two language versions and checks.

## 主要结果与前稿关系

一个有限考克斯特群的绝对序闭区间有 EL 标号，当且仅当它不包含与表列十一个障碍之一同构的闭子区间（定理 10.1）。这同一张表也判定 CL 可壳性、普通可壳性和任一域上的 Cohen–Macaulay 性质。主文确定了这十一个极小障碍去掉两端后序复形的同伦型。

在有限不可约型中，拟考克斯特元只有 **E₈(a₈)** 一个例外。设 c 是 E₈ 的考克斯特元，开区间 (1,c⁵) 的序复形同伦等价于一个四维球面与 591,250 个六维球面的楔和。这否定了 [Cainelli、Paolini 和 Zaccaria 的猜想 1.2](https://arxiv.org/pdf/2610.11728v1#page=2)。[附证 A 的首次公开记录](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/2656a4a60080c47e029d50f4292e9e6eb5c4595b)仅含反例和相应程序。附证 B 用奇阶群独立核验主文同伦型论证所用的 Steenrod 平方。

[原文留下九类](https://arxiv.org/pdf/2610.11728v1#page=25)。其中两个 E₇ 正例来自[先前公开的 E₇ 论文](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305)。该文命题 4.1 给出指定两步上升链的局部判据，具体构造只改变了两类中 101,020 个二步区间的 1,719 项和 133,920 个的 809 项。合稿收录并复核 E₇ 五份标号表，处理剩下的七个 E₈ 类，并给出一般区间分类。E₈ 的六张新表共有 2,713,270 条边，核验 23,495,903 个非单点区间。

## Reproduction / 复核

Run these commands from the repository root with Python 3.9 or newer and assertions enabled. The first two give short checks of the counterexample. The last command starts the full default Python suite.

在仓库根目录用 Python 3.9 或以上版本运行，保持断言开启。前两条分别验证立方体反证和整数配对，第三条运行默认 Python 套件。

~~~sh
python E8-cube/review.py
python E8-EL/pair.py
python E8-EL/run.py
~~~

The optional Lean checks use Lean 4.34.0 and native evaluation. They cover specific finite statements, including encoded graphs and a pair of boundary matrices. The group identifications, topological arguments and general classification require the arguments in the paper. See the [scope and commands](E8-EL/README.md) for the C++ and Lean checks.

可选的 Lean 4.34.0 核验使用本地编译求值，覆盖特定有限命题，包括编码图和两张指定的边界矩阵。群与图的对应、拓扑论证和一般分类仍须审读论文。C++ 及 Lean 的调用方式和核验边界见[详细说明](E8-EL/README.md)。

**Author contributions and use of AI.** Mingze Sun selected the problem, provided its statement and wrote parts of the manuscript. OpenAI Codex contributed to developing parts of the proofs, formalizing selected statements, searching for and checking certificates, writing verification code and drafting parts of the text. The Lean checks cover selected finite statements only. Further checks are in progress. The work has not been peer reviewed. No priority claim is made.

**作者贡献与人工智能使用说明**　Mingze Sun 选定课题、给出问题陈述并撰写了部分稿件。OpenAI Codex 参与了部分证明的构造、部分命题的形式化、证书的搜索与核验、核验程序的编写和部分文稿的起草。Lean 仅核验部分有限命题。进一步复核仍在进行。本文未经同行评审，不主张首发优先权。
