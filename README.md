# Shellability of intervals in the absolute order of finite Coxeter groups
# 有限考克斯特群绝对序区间的壳性分类

**Mingze Sun**  
School of Biological Engineering, Henan University of Technology, Zhengzhou, China  
河南工业大学生物工程学院，中国郑州

**First release · Supplement A · 1 January 2027 · Preprint, not peer reviewed**

[English proof](E8-cube/E8-cube-en.pdf) · [中文短证](E8-cube/E8-cube-zh.pdf) · [Python](E8-cube/cube.py) · [Root check](E8-cube/roots.py) · [Lean](E8-cube/Cube.lean) · [Verification guide / 复核说明](E8-cube/README.md)

## A counterexample in type E₈

Let c be a Coxeter element of the Weyl group of type E₈. Then c⁵ is quasi-Coxeter, but the order complex of the open interval (1,c⁵) in absolute order fails to be Cohen–Macaulay over every field. In particular the closed interval [1,c⁵] has no EL-labeling. This gives a negative answer to [Conjecture 1.2 of Cainelli, Paolini and Zaccaria](https://arxiv.org/pdf/2610.11728v1#page=2). The conjecture and the [list of nine open classes](https://arxiv.org/pdf/2610.11728v1#page=25) refer to version 1 of their preprint.

The two-page proof reduces the contradiction to a calculation on the cube. Under the Cohen–Macaulay hypothesis the rational top homology of a quotient chain complex would have dimension 20. Yet 19 coordinates determine all its top cycles. The third page gives the entire enumeration. Run the following from the repository root with Python 3.9 or later and assertions enabled.

~~~sh
python E8-cube/cube.py
python E8-cube/review.py
~~~

The second command also verifies the root computations and compares both printed programs with the source. The optional Lean 4.34.0 check covers the finite argument and relies on native evaluation. The group and homology arguments are given in the text.

## E₈ 型的反例

取 E₈ 型考克斯特元 c。其五次方是拟考克斯特元，但开区间 (1,c⁵) 的序复形在任何域上都不满足 Cohen–Macaulay 条件。因此闭区间 [1,c⁵] 不存在 EL 标号，否定了上述猜想 1.2。短证前两页解释为什么最高维同调应有 20 维，而只需 19 个系数就能确定全部最高维循环。第三页印出完整的有限枚举程序。

## Scope and provenance / 范围和版本

This first release contains the self-contained counterexample. It is Supplement A to the combined classification manuscript. The [earlier E₇ preprint and certificates](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305) remain separately available. The counterexample does not require those files.

本次先公开可独立核验的反例及程序，作为合稿的附证 A。[早期 E₇ 稿及证书](https://github.com/Ptolemy270/e7-quasi-coxeter-el/tree/0a3b77cd9136b5f813c4016e91075e00ec87c305)保留原有版本历史。反例不依赖此前的 E₇ 材料。

OpenAI Codex contributed substantially to the mathematical arguments, code, computational checks and writing. Additional checks are in progress. There has been no external peer review. No priority claim is made.

OpenAI Codex 实质参与了数学论证、程序、计算核验和写作。进一步复核仍在进行，未经外部同行评审，不主张首发优先权。
