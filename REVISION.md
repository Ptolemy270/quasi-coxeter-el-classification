# v1.1 · Revision notes / 修订说明

Mingze Sun · 1 January 2027 · Preprint · Not peer reviewed · 未经同行评审

[Earlier preprint](https://doi.org/10.5281/zenodo.25864467) · [Base commit](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/e88979ffdc223821cb1efcc0dc5900b957b2cc7a) · [Earlier E₇ paper](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305) · [Original cube note](https://github.com/Ptolemy270/quasi-coxeter-el-classification/tree/2656a4a60080c47e029d50f4292e9e6eb5c4595b)

The original E₇ release and the cube note retain their own scope. The combined classification appeared separately. The early date of the cube note applies only to the obstruction. v1.1 is a single revision of the combined preprint, with two supplements.

E₇ 前稿和立方体短证保留各自的历史范围。短证的首次公开时间只适用于反例。v1.1 修订的是一篇完整分类论文，附两份补证。

## Changes in the paper / 论文修订

| Location | What changed | 修订要点 |
|---|---|---|
| §§1–2, 8–9 | Distinguish the open EL cases from negative results on natural labels. Credit the earlier E₇ tables. State the separate generation checks. | 区分自然标号与逐边标号，交代 E₇ 前稿、六个 E₈ 正例及反例的不同来源和核验方式。 |
| §§10, 20 | State the singleton convention for recursive atom orders and the dimension of the complex with only the empty face. | 补明单点的空原子序与仅含空面的复形维数约定。 |
| §18 | Remove the interiors of the mixed disks before collapsing. Restore them with transported attaching maps. | 先移去混合盘的内部，再做塌缩，沿复合映射恢复附着并说明同伦依据。 |
| §§23, 28 | Record the scope of the finite checks. Identify the pivot rows of the d₄ minor on which restriction is injective on the image. | 限定有限核验范围。单位子式达到总秩，限制到 d₄ 的主元行在其像上单射。 |
| §§28–31, B | Distinguish a direct check of one class from the dimension and attaching arguments. Explain how the two witnesses are related. | 说明两套平方检验的共同起点和独立运行方式，以及从单个类到整个空间还需要的维数结论。 |
| Historical notes | Credit earlier work on D₄ and H₃. Separate the previously tabulated number from the homotopy calculation. | 补足 D₄、H₃ 的早期来源，区分旧表数值和同伦结论。Zaccaria 注 5.19 未指明具体类号。 |

## Verification / 核验

The [input notes](E8-EL/lean/INPUTS.md) and [reader controls](E8-EL/lean/ReaderTests.lean) accompany the revised [runner](E8-EL/run.py). The underlying labels, coefficients and expected hashes of the 23 regenerated inputs are unchanged. Lean uses native evaluation for selected finite checks. Graph identification and the homotopy proof require separate mathematical arguments.

修订收紧图与定长输入的读取规则，并将 37 项小型正反测试纳入带 Lean 的重放。标号、余链数据和 23 个重建输入的预期摘要保持不变。读取成功后，仍须做原有数学检查。输入散列不代替这些检查。Lean 的编译判定仍依赖编译器和运行时，群和图的对应以及同伦论证仍须审读。

## Reading and rebuilding / 阅读与编译

Use the [English](combined/Sun-Shellability-v1.1-en.pdf) or [Chinese](combined/Sun-Shellability-v1.1-zh.pdf) combined PDF for continuous pagination. The two combined TeX files contain the full text and both supplements. Each standalone TeX source also builds separately. Run XeLaTeX on the desired file until references stabilize, or use Tectonic with its required packages available. The Chinese sources use xeCJK, SimSun, SimHei, KaiTi and FangSong. Substituting fonts can change line breaks. No font files are distributed.

合订本连续编页，分册独立编页。两种合订本的 TeX 均已内含两份附证。每份 TeX 可以单独用 XeLaTeX 编译到引用稳定，也可以用具备所需宏包的 Tectonic。中文依赖上述字体，换字体后需另查分页。包内没有字体文件。

**Author contributions and use of AI.** Mingze Sun selected the problem, provided its statement and wrote parts of the manuscript. OpenAI Codex helped develop parts of the proofs, formalize selected statements, search for and check certificates, write verification code and draft parts of the text. Codex also assisted with the review, revisions and tests of the input readers. Lean covers selected finite statements only. This version awaits the author’s review. It has not been peer reviewed. No priority claim is made.

**作者贡献与人工智能使用说明**　Mingze Sun 选定课题、给出问题陈述并撰写了部分稿件。OpenAI Codex 参与了部分证明的构造、部分命题的形式化、证书的搜索与核验、核验程序的编写和部分文稿的起草。本次复核、修订及读取器测试也有 Codex 参与。Lean 仅核验部分有限命题。本版待作者本人审读，未经同行评审，不主张首发。
