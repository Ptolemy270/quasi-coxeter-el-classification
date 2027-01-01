# The exceptional open interval in type E₈

[English manuscript, §§24–31](../paper/E8-EL-en.pdf#page=26) · [中文稿，第 24 至 31 节](../paper/E8-EL-zh.pdf#page=26) · [Overview](../README.md)

Run the following command **in the parent E8-EL directory**. Use Python 3.9+ and a C++17 compiler with assertions enabled. On Windows use a Visual Studio x64 developer shell, on other systems use a C++ compiler via `--cxx` or `CXX`. To keep the temporary files add `--keep generated` with a name that does not exist. The inputs are checked against the package manifest. No network access or search is needed.

```sh
python run.py --topology-only
```

在上一级 E8-EL 目录运行同一命令。前两个脚本分别核查单连通的有限步骤、生成完整覆盖图并验证 E₇(a₄) 截面。第一个 C++ 程序用行列式为 ±1 的子式证明整数同调无挠并确定秩。第二个 C++ 程序在实际单形上检查模二上链恒等式，判定四维生成元的第二 Steenrod 平方为零。最后一步从这些信息推出球面楔和，见中文稿第 33 页。全程不用轨道均摊、浮点秩计算或已知的特征标表。只想核验反例可以在上一级单独运行 `python pair.py`。

## From the group to flags

1. [simply.py](simply.py) rebuilds the graph via [verify.py](../verify.py). Ranks one and two give a connected graph with 3,360 vertices. Start with the 3,359 edges of a breadth-first tree. At each pass certify any edge whose ends are joined by previously certified edges within the strict lower part of a rank-three vertex. The numbers of newly certified edges are 2,536, 1,360 and 305. Separately check the connectivity of the bases of the cones added at ranks three through seven. Section 24 explains why these tests kill the fundamental group.
2. [prepare.py](prepare.py) rebuilds the exception, verifies one section using [sections.py](../sections.py), compares all 59,904 signed-permutation edge records after conversion to the E₇ coordinates, and checks the [E₇(a₄) labels](../E7/E7a4.el) by full path enumeration. It writes `poset.in` to a fresh directory. This is the only generated input needed below.
3. [interval8.hpp](interval8.hpp) reads this graph, creates 120 copies of the section and **checks every cover list** against the full graph. It counts 7,188,480 cover images with multiplicity. A vertex other than the bottom belongs to the first section containing it for purposes of indexing. A section permutation is used only to propose vertex images. The resulting graph isomorphisms are what matter.

The graph begins with the vertex count 102014. For each vertex in order there is one row giving the number of upper covers followed by their IDs. Only at the bottom is each such ID immediately followed by a root-line ID. The next two numbers are the section size 8192 and the edge count 59904. Then come the 8192 images of the seed section and one local triple (source, target, label) per edge. The top has local ID 8191. IDs start at zero.

## Reading the five supplied data files

Each file is plain ASCII with whitespace-separated decimal integers. Vertex and flag IDs, root lines and section indices start at zero. All flag IDs are local to one section. At each vertex list its outgoing edges by decreasing label with ties in **increasing input order**. List falling flags first by starting vertex, then recursively by this edge order, keeping each suffix with weakly decreasing labels. Include the empty flag at the top. Each section gives 164,072 IDs from 0 to 164,071. Only a flag whose starting vertex belongs to that section in the indexing rule above contributes a basis coordinate.

| File | Content |
|---|---|
| [frames120.txt](frames120.txt) | 120 rows in section order. Each row gives an atom ID, then the 120 images of the root lines. Line 114 of the seed system maps to that atom. Root-line IDs follow [verify.py](../verify.py). |
| [pivots.txt](pivots.txt) | First 82036 then that many pairs (row flag, column flag). In each section use a pair if its column belongs to the section, checking that its row does too. Then for each section read its index, number of additional pairs, number of extra columns, those pairs and those column IDs. Within a given map keep the resulting order. |
| [cross.txt](cross.txt) | 2,049 quadruples (current section, pivot row, earlier section, extra column). The last two IDs name a pending column of the second differential. Use the file order within each current section. |
| [fourth.mod2](fourth.mod2) | 231,005 pairs (section, flag) at rank three. These are precisely the nonzero initial values on faces with vertices of ranks 3 through 7. |
| [fifth.mod2](fifth.mod2) | 505,122 pairs at rank two in the same convention. These are the initial nonzero values on faces of ranks 2 through 7. |

## Unit minors

[minor verification](minors.cpp) uses [integral.hpp](integral.hpp). The row and column choices give no coefficients. The program reconstructs the prepending maps by the relations in §26, checking the falling cases and every length-two sum. In particular it finds 1,445,760 nonzero terms with signs ±1 in one full section. The flag counts after assigning vertices, in order of increasing rank from one to eight, are

```text
1875000 2295000 1369440 416628 62640 4320 120 1
```

The first step is column elimination on each proposed diagonal minor. The second step of §27 is needed only for the map from rank two to rank one. The program retains every complementary row at rank one and rechecks the linear combinations against the original diagonal columns. It translates off-diagonal flags using actual vertex IDs. Each pending vector carries its coefficients on the original columns still needed at later blocks. When a pivot is used to clear another vector, the same integer operation is applied to that history. All surviving vectors must be zero on the whole current block. At the end all 2,049 extra columns must have supplied pivots. Coefficients are bounded at every stored integer update in the elimination, with products formed in 64-bit signed arithmetic. A bound violation rejects the data.

Expected unit minor sizes for maps indexed by 2 through 8 are

```text
1283750 1011250 358189 58439 4201 119 1
```

Every map borders a term at which these lower bounds sum to the entire dimension. Section 28 deduces equality of ranks, integral freeness and the full reduced Betti numbers. At rank three the program also checks that the fourth support misses all selected rows of the fourth differential, including one coordinate missed by the columns of the third differential as well. The d₄ minor attains the total rank over the field of two elements. Its pivot columns span the image, and the minor is invertible on its pivot rows. Restriction to these rows is injective on the image. The nonzero fourth vector vanishes on all these rows, so it cannot be a boundary. The cocycle condition is checked in the next step.

## Ordinary cochains

[steenrod.cpp](steenrod.cpp) uses the graph and both mod-two supports. It does not use the unit minors or projected coboundary matrices. Flag traversal uses the **reverse** of the outgoing edge order used to enumerate falling flags. The first complete refinement of a face is determined by the face itself. Equivalently, sum the depth-first offsets of its edges after replacing each missing run by a path of minimum offset. Two adjacent omitted positions need paths of length three. Two separated positions use two disjoint paths of length two. Sections 29–30 give the choices when a new face value must be set. Later flags always read the stored value at the first refinement.

- Store coordinates for suffixes by their actual first vertex and actual path, so values on faces omitting the atom agree between sections. Check 178,459,200 such suffixes and set 8,871,914 additional values of the four-cochain.
- Visit all 120 × 3,674,160 = 440,899,200 full flags. On each flag pack the values on its 21 four-faces into a bit mask. A lookup table encodes the seven coboundary equations and the nine-term cup-two formula in equation (5). The table is built from the formula at runtime.
- Require that every coboundary equation holds and that the cup-two value is the coboundary of the five-cochain on that flag. There are 11,973,444 nonzero cup-two values and 46,175,835 further nonzero five-cochain values. The computation checks the identities even when the square is zero on the current flag.

Section 31 uses the vanishing of this square to detect the attaching maps. Together the checks and the mathematical arguments give a wedge of one 4-sphere and 591,250 6-spheres. None of the computations in this directory is part of the Lean statement. The absolute times and memory use vary by compiler. In a local optimized 64-bit Windows test the two C++ stages took about 11 and 26 seconds respectively, each using less than 500 MiB of working memory. These figures exclude compilation and the two Python stages.

## Relation to [Supplement B](../../E8-odd/README.md) · 附证 B

Supplement B verifies directly that a nonzero degree-four class over the field of two elements has zero second Steenrod square. Its certificate was constructed from the same cochains f and g as in the main proof. The two calculations can be run separately. To pass from this class to all of H⁴, use the dimension calculation in §28. The attaching argument in §31 also uses simple connectivity and integral homology.

附证 B 可单独验出一个非零四次模二上同调类的第二 Steenrod 平方为零。证书从主文的同一对余链 f、g 构造，两套计算可分开运行。要得到整个 H⁴ 上的结论，还需第 28 节的一维性。第 31 节的粘贴论证另用单连通性和整数同调。
