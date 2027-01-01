# Shellability of intervals in the absolute order of finite Coxeter groups
# 有限考克斯特群绝对序区间的壳性分类

**Mingze Sun**  
School of Biological Engineering, Henan University of Technology, Zhengzhou, China  
河南工业大学生物工程学院，中国郑州

**Preprint v1.1 · 预印本 · 1 January 2027 · Not peer reviewed · 未经同行评审**

[English manuscript](paper/E8-EL-en.pdf) · [中文稿](paper/E8-EL-zh.pdf) · [English TeX](paper/E8-EL-en.tex) · [中文 TeX](paper/E8-EL-zh.tex) · [Verification details](VERIFICATION.md) · [Topology data](topology/README.md) · [Lean inputs / 输入与回归](lean/INPUTS.md)

## 中文

**拟考克斯特元。** 在有限不可约群中，唯一例外为 **E₈(a₈)**。取 E₈ 的考克斯特元 c，开区间 (1,c⁵) 的序复形是六维的，但四维有理同调非零。因此 [1,c⁵] 连一般壳性都不具备，尽管它的每个真子区间都有 EL 标号。这否定了 [Cainelli、Paolini 和 Zaccaria 的猜想 1.2](https://arxiv.org/pdf/2610.11728v1#page=2)。

**任意区间。** [中文稿](paper/E8-EL-zh.pdf)定理 10.1 给出恰好十一个极小禁用区间。一个有限考克斯特群的绝对序闭区间有 EL 标号，当且仅当它的闭子区间中没有一个与表中某项同构。CL 可壳性、普通可壳性和在任一域上的 Cohen–Macaulay 性质给出相同的判定。拓扑性质均针对删除两端后的序复形。

| 对象 | 判定与证据 |
|---|---|
| E₇ 的五类 | 全部有 EL 标号。用[前作公开证书](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305/anc/E7)逐链重验 |
| E₈ 普通类及 a₁ | 已知正例。附两个反射全序和全部边标签 |
| E₈(a₂) 至 E₈(a₇) | 六份新表共 2,713,270 条边，核验 23,495,903 个非单点区间 |
| E₈(a₈) | 可用整数配对、边界秩或局部原子序分别反证。第 24 至 31 节进一步确定开区间序复形的同伦型 |
| 其他不可约群的拟考克斯特元 | 引用[原文定理 1.1](https://arxiv.org/pdf/2610.11728v1#page=1) |
| 任意区间 | 第 10 至 17 节给出判别，第 18 至 19 节确定十例的同伦型。随附 F₄ 的十五张正例标号，H₃、H₄、F₄ 的遍历程序及 A、D、E 型代表的规模核验 |

**十一个例外的同伦型。** 定理 24.1 补齐最后一例。E₈ 中 (1,c⁵) 的序复形同伦等价于一个四维球面与 591,250 个六维球面的楔和。证明依次检查单连通、整数子式和模二上链恒等式。详见[文件格式与核验步骤](topology/README.md)。这部分独立于第 5 页的轨道同调证书。

**生成性**　正例 0–7 中，[verify.py](verify.py) 每步取第一条出边，[verify.cpp](verify.cpp) 取最后一条。两者均核验乘积与 120 条根线的闭包。默认程序分两次运行前者，C++ 选项再核这八类。反例 c⁵ 的八个因子与 240 条有向根的闭包见第 2 节及 [gram.py](gram.py) 的 start 函数。生成 Lean 输入时，[emit_local.py](lean/emit_local.py) 还会调用 build(8)。该类没有正例标号表。

附证 B 可单独验出一个非零四次模二上同调类的第二 Steenrod 平方为零。证书从主文的同一对余链 f、g 构造，两套计算可分开运行。要得到整个 H⁴ 上的结论，还需第 28 节的一维性。第 31 节的粘贴论证另用单连通性和整数同调。

### 快速复核反例

在解压后的 E8-EL 目录中使用 Python 3.9 或更高版本，保持断言开启。下面三条命令可分别运行。前两条对应稿件第 2 至 5 页，第三条对应第 2 页及第 20 至 22 页。

```sh
python pair.py
python gram.py
python short.py
```

- **整数配对** 直接验证两组稀疏整数满足边界、余边界均为零，且配对为 12。这一步不需要消元。
- **有理同调** 无须读取表格。计算 5,670 个极大面轨道及边界秩，得到四维和六维不变同调的维数 1 和 19。整个复形的四维同调在任何域上都非零。整个复形的 Betti 数由下方的 `--topology-only` 另行求出。
- **顺序障碍** 无须读取表格。由两条规则生成 25,920 条限制。长度为十二的八个代表都无法完成，最终输出 `NO ORDER`。

### 完整复核

第一行涵盖以上三项、全部正例和分类脚本。默认只需 Python 标准库，无须联网、计算代数系统或求解器。按需组合附加选项。

```sh
python run.py
python run.py --inputs
python run.py --walk --order-cpp
python run.py --search
python run.py --lean
python run.py --topology-only
python run.py --walk --order-cpp --search --topology --lean
```

- `--inputs` 生成二十二个文件、复制原整数证书并核对全部二十三个 Lean 输入的 SHA-256。
- `--cpp` 用 C++17 从实际覆盖图独立核验整数配对和同调障碍，比对 261,051 项删除关系，另行重建八个 E₈ 正例图，比较字节并检出八份人为改坏的标号。`--walk` 再逐条走遍这八张图的饱和链。`--order-cpp` 只对最前两个原子利用对称性，另行排除全部原子序。
- `--search` 用 C++20 从六份选定的初始优先表重新搜索，逐字节比较最终标号。搜索失败本身不能排除标号。
- `--topology-only` 单独核验 第 24 至 31 节的计算步骤，含 E₇(a₄) 截面、整数同调及全部 440,899,200 条极大链上的模二恒等式。需要 C++17。与其他核验一起运行时改用 `--topology`。
- `--lean` 使用 Lean 4.34.0 并自动包含 `--inputs`。可用 `--lean-bin` 指定工具链的 bin 目录。Windows 的 C++ 选项使用 Visual Studio x64 开发人员命令行，或用 `--cxx` 指定编译器。默认使用临时目录，`--keep` 接一个尚不存在的目录保存中间结果。

合并定理 `Extended.all_checks` 覆盖二十八张正例图、E₈ 例外图的秩零至四上的两项排除，以及给定两张相邻边界矩阵中的整数证书。它使用十七次本地编译判定。群到图、面轨道到矩阵、同调转移、F₄ 和 H 型的共轭类穷尽、一般分类和同伦型证明均在该形式化范围之外。

**作者贡献与人工智能使用说明**　Mingze Sun 选定课题、给出问题陈述并撰写了部分稿件。OpenAI Codex 参与了部分证明的构造、部分命题的形式化、证书的搜索与核验、核验程序的编写和部分文稿的起草。本次复核、修订及读取器测试也有 Codex 参与。Lean 仅核验部分有限命题。本版待作者本人审读，未经同行评审，不主张首发。

## English

**Quasi-Coxeter elements.** In finite irreducible type there is a single exception to EL-shellability, **E₈(a₈)**. For a Coxeter element c of type E₈, the six-dimensional order complex of (1,c⁵) has nonzero fourth rational homology. Thus [1,c⁵] fails even ordinary shellability, while each proper subinterval admits an EL-labeling. This disproves [Conjecture 1.2](https://arxiv.org/pdf/2610.11728v1#page=2) of Cainelli, Paolini and Zaccaria. Six new positive tables for E₈(a₂) through E₈(a₇) have 2,713,270 edge labels and pass all 23,495,903 nonsingleton interval tests.

**Arbitrary intervals.** Theorem 10.1 of the [English manuscript](paper/E8-EL-en.pdf) characterizes the intervals admitting an EL-labeling by avoidance of eleven isomorphism types of closed subintervals. The same criterion decides CL-shellability, ordinary shellability and Cohen–Macaulayness over any field. The topological conditions refer to the order complex with both endpoints removed. The length bound of eight in the resulting local test is sharp. Sections 18 and 19 give the homotopy types of ten minimal obstructions, including the wedge of four circles and 69 two-spheres below −I in F₄.

**The eleventh homotopy type.** Theorem 24.1 identifies the order complex of (1,c⁵) in E₈ as a wedge of one 4-sphere and 591,250 6-spheres up to homotopy. Sections 24–31 check simple connectivity, full integral homology and the vanishing of the second Steenrod square on the degree-four generator. This proof does not use the orbit computation of Section 5. See the [topology guide](topology/README.md).

**Generation.** For each of the eight positive E₈ cases (file indices 0–7), [verify.py](verify.py) takes the first outgoing edge at each step and [verify.cpp](verify.cpp) takes the last. Each checks the product and closure on all 120 reflection lines. The default runner invokes the Python verifier twice to cover these eight cases. The C++ option repeats them. For c⁵, §2 and the start function of [gram.py](gram.py) check the eight factors and closure on 240 signed roots. When the runner generates Lean inputs, [emit_local.py](lean/emit_local.py) additionally calls build(8). This case has no positive table.

Supplement B verifies directly that a nonzero degree-four class over the field of two elements has zero second Steenrod square. Its certificate was constructed from the same cochains f and g as in the main proof. The two calculations can be run separately. To pass from this class to all of H⁴, use the dimension calculation in §28. The attaching argument in §31 also uses simple connectivity and integral homology.

See the command blocks above. Use Python 3.9 or later with assertions enabled in the extracted E8-EL directory. The checks are offline. No solver or computer algebra system is needed.

- `python pair.py` directly verifies an integral cycle and cocycle with pairing 12. No elimination is needed.
- `python gram.py` runs without input files. It computes the dimensions of the invariant parts of reduced rational homology, 1 in degree four and 19 in degree six, using 5,670 facet orbits. The full fourth homology is nonzero over every field. See §§2–5. To get the full Betti numbers use `--topology-only` below.
- `python short.py` checks a separate order obstruction from two rules and a four-root configuration. Its last nonempty layer has eight sets of size twelve and no continuation. The final line is `NO ORDER`. See §§2 and 20–22.

Run `python run.py` for all the default checks. All options other than `--topology-only` include the default checks. The terminal success message is `ALL REQUESTED CHECKS PASSED`.

| Option | Additional work |
|---|---|
| none | Check the manifest, both order systems, both Python topology proofs, the positive tables, the section isomorphism and the classification scripts |
| `--inputs` | Generate 22 files, copy the integer witness, and hash all 23 inputs to Lean |
| `--cpp` | Recompute the topological obstruction by incidence, compare 261,051 deletions, and reconstruct all eight positive E₈ graphs in C++17, compare bytes and reject eight damaged tables |
| `--walk` | Also visit each saturated path in all eight positive E₈ graphs |
| `--order-cpp` | Run an independent C++17 refutation using symmetry only on the initial unordered pair |
| `--search` | Recover the six new E₈ tables from fixed priority orders with C++20 and compare bytes |
| `--topology-only` | Run just the homotopy checks for (1,c⁵), including the E₇(a₄) section, with C++17 |
| `--topology` | Add the same steps to the default checks and any other selected checks |
| `--lean` | Regenerate inputs, compile with Lean 4.34.0, check axiom reports and replay `Extended` from a fresh environment |

Use `--lean-bin` for a toolchain bin directory, `--cxx` for a compiler executable, and `--keep` with a new directory to retain generated files. On Windows use an x64 Visual Studio developer shell for the C++ options. The letters a0 in E8a0 denote the ordinary Coxeter class for file naming only. The five E₇ tables and their verifier come from the [public E₇ release](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305/anc/E7). The remaining irreducible quasi-Coxeter cases use [Theorem 1.1 of the original paper](https://arxiv.org/pdf/2610.11728v1#page=1).

The theorem `Extended.all_checks` covers 28 positive graphs, two exclusions on ranks zero through four of the exceptional graph, and the integer witness for the specified pair of boundary matrices. Its seventeen native decisions rely on compiled evaluation. The group-to-graph and orbit-to-matrix correspondences, homology transfer, exhaustion of conjugacy classes, the general classification and the homotopy proofs lie outside that formalization.

**Author contributions and use of AI.** Mingze Sun selected the problem, provided its statement and wrote parts of the manuscript. OpenAI Codex helped develop parts of the proofs, formalize selected statements, search for and check certificates, write verification code and draft parts of the text. Codex also assisted with the review, revisions and tests of the input readers. Lean covers selected finite statements only. This version awaits the author’s review. It has not been peer reviewed. No priority claim is made.
