# Odd-order symmetries and a Steenrod square in type E₈

[English proof](paper/E8-odd-en.pdf) · [中文证明](paper/E8-odd-zh.pdf) · [C++17](odd.cpp) · [Coefficients](odd.bin)

**Mingze Sun**  
School of Biological Engineering, Henan University of Technology, Zhengzhou, China  
河南工业大学生物工程学院，中国郑州

**Supplement B · Preprint v1.1 · 1 January 2027 · Not peer reviewed**

OpenAI Codex assisted with the mathematical argument, implementation, verification, writing and revision. The author’s review of v1.1 is pending.

Supplement B verifies directly that a nonzero degree-four class over the field of two elements has zero second Steenrod square. Its certificate was constructed from the same cochains f and g as in the main proof. The two calculations can be run separately. To pass from this class to all of H⁴, use the dimension calculation in §28. The attaching argument in §31 also uses simple connectivity and integral homology.

附证 B，2027 年 1 月 1 日。预印本 v1.1。OpenAI Codex 参与数学论证、程序实现、核验、写作和修订。本文未经同行评审，待作者本人审读。

附证 B 可单独验出一个非零四次模二上同调类的第二 Steenrod 平方为零。证书从主文的同一对余链 f、g 构造，两套计算可分开运行。要得到整个 H⁴ 上的结论，还需第 28 节的一维性。第 31 节的粘贴论证另用单连通性和整数同调。

## Run the check · 运行

From the unpacked E8-odd directory, use a C++17 compiler with assertions enabled. The following commands work with a typical Unix-like compiler or in a Visual Studio x64 developer shell, respectively. No network, other data or external libraries are needed. The test machine used the Windows commands.

在解压后的 E8-odd 目录中用 C++17 编译，保留断言。第一组用于常见类 Unix 编译器，第二组用于 Visual Studio x64 开发者终端。本机实测 Windows 版。全程离线，运行只需源文件和二进制系数表。

```sh
c++ -O2 -std=c++17 odd.cpp -o odd
./odd odd.bin
```

```powershell
cl /nologo /O2 /std:c++17 /EHsc odd.cpp
.\odd.exe odd.bin
```

Expected output · 预期输出

```text
PASS group 243 facets 1814400 moves 12700800
PASS faces 5140800 and 5387040. Weights g 2568677 f 2681810
PASS delta f = 0, f cup_2 f = delta g. Raw weight 891247
PASS cycle 61882 pairing 1 bits 10680480
```

All counts refer to orbits under the specified group of order 243. A different choice of representative for a cohomology class can change the number of nonzero values before taking cohomology. The value 891,247 counts the nonzero entries of the cochain representing the square. Its cohomology class vanishes.

这些数字按指定的 243 阶群取轨道。余链代表可以更换，非零位置个数随之变化。891,247 是表示平方的余链支撑大小。它是余边界，因此在上同调中为零。

## Data layout · 系数表格式

The proof specifies the roots, group, initial tuple and adjacent moves. Order the facet orbits lexicographically by their least tuples. For positions deleted from a facet, take connected components under just the corresponding moves. Give each component the index of its least facet orbit. Read components in increasing index order. Bits within a byte start at the least significant bit. There is no header or padding.

附证给出根、群、初始分解与换步。每个极大面轨道取字典序最小的代表，按此排序。固定删点模式，只用对应换步求连通分量。每个分量以其最小极大面轨道的编号为准，按编号升序读入。每字节先读最低位，无文件头及填充位。

1. For each j from 0 to 6, read the bits of g for deletion of j. Then for each k from j+1 to 6, read the bits of f for deletion of j and k.
2. Finally read z at the components for deletion of 0 and 1. All other coefficients of z are zero.

1. 对 j 从 0 到 6，先读 g 删去 j 的各位。接着对 k 从 j+1 到 6，依次读 f 删去 j、k 的各位。
2. 最后读 z 删去 0、1 的各位。z 的其余系数均为零。

The 1,335,060 bytes in odd.bin have SHA-256 `3c1c816e5aae0d1e0b0f6d0ad8a150d529a859f28f885eb46716579936e76386`. The checksum inventory covers all package members except itself. Checksums detect file changes. The proof relies on the reconstructed orbits, the two cochain identities, the cycle boundary, the pairing and the mathematical arguments in the paper.

系数表共 1,335,060 字节。清单校验自身以外的文件是否变化。数学复核依靠重建的轨道、两个余链等式、闭链的边界、配对以及文中的论证。证书的发现过程无需重放。

## References · 原始依据

- Baumeister, Gobet, Roberts and Wegener, *On the Hurwitz action in finite Coxeter groups*, [Theorem 1.1, PDF p. 3](https://arxiv.org/pdf/1512.04764v1#page=3) and [Corollary 6.11, PDF p. 16](https://arxiv.org/pdf/1512.04764v1#page=16), for the face components. 用于证明换步分量对应面轨道。
- Medina-Mardones, *New formulas for cup-i products and fast computation of Steenrod squares*, [Definition 7 and Theorem 10, PDF p. 8](https://arxiv.org/pdf/2105.08025v3#page=8), for the square. [Equation (5), PDF p. 6](https://arxiv.org/pdf/2105.08025v3#page=6) also explains the construction. 用于平方公式及构造证书时的交叉项。

The mathematical arguments in this supplement have no accompanying Lean proof. 本补充证明没有 Lean 形式化。
