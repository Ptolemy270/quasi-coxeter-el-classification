# What the verifiers check

Run the commands in this guide from the E8-EL directory. The [package guide](../README.md) gives commands relative to the top-level directory.

## Independent routes through the proof

The manuscript explains the reduction to the finite problems. The principal as well as the optional checks can run offline. No executable files, precompiled Lean objects, solver states or downloaded tables of the E₈ group are required.

| File | Input | Output and role |
|---|---|---|
| [pair.py](pair.py) | [pair.txt](pair.txt), [gram.py](gram.py) | Verify an explicit integral cycle and cocycle with nonzero pairing |
| [gram.py](gram.py) | none | Build the face orbits by Hurwitz moves, then check the Euler and rational homology obstructions |
| [incidence.cpp](incidence.cpp) | [search/make.cpp](search/make.cpp) | Work directly with the incidence graph and a subgroup of the centralizer to bound the top rational homology |
| [F4.py](F4.py) | [F4.txt](F4.txt) | Enumerate 25 classes, check fifteen labelings and the map to the graph on six frames |
| [H.py](H.py) | none | Enumerate H₃ and H₄ by simple words, inspect all maximal chain graphs, and exchange two classes by an automorphism |
| [small_independent.py](small_independent.py) | [F4.txt](F4.txt) | Use exact ranks and left multiplication to count open components in H₃, H₄, F₄ and recheck the F₄ labels |
| [frames.py](frames.py) | root model in [F4.py](F4.py) | Check the six cube boundaries, 144 elementary collapses and 72 disk boundaries of Section 18 |
| [pieces.py](pieces.py) | root models in [H.py](H.py), [F4.py](F4.py) and [verify.py](verify.py) | Recover each component as an open interval in a reflection subgroup and check its reduced Euler characteristic |
| [ADE.py](ADE.py) | root system in [verify.py](verify.py) | Count ranks, facets and open components of the four simply laced examples |
| [short.py](short.py) | none | Check the explicit generating decomposition, generate 25,920 consequences of just two rules, and reject every order |
| [obstruction.py](obstruction.py) | none | Generate 259,200 rules from integer root configurations. Check another generating decomposition and exclude every order |
| [order.cpp](order.cpp) | none | Reconstruct roots by closure, reduce only the first pair and reject all continuations in the larger system |
| [verify.py](verify.py) | E₈ label tables | Construct exact root permutations and intervals with the directed pairing, checking all upper endpoints by a downward sweep |
| [verify.cpp](verify.cpp) | an E₈ label table | Construct moved spaces by row reduction and check words in a forward sweep. The optional second traversal walks every path |
| [sections.py](sections.py) | root model, optionally the E₇ release | Verify the conjugator and transitivity. Compare the transported interval and recheck the labels |
| [E7/verify_e7.py](E7/verify_e7.py) | E₇ tables | Generate the intervals from the top by exact rank tests. Walk every saturated path in all five intervals |
| [topology/simply.py](topology/simply.py) | the full exceptional graph from [verify.py](verify.py) | Check a spanning tree, fill its 4,201 chords in rank-three cones and check all further cone bases |
| [topology/prepare.py](topology/prepare.py) | [sections.py](sections.py), the E₇ release | Generate the entire exceptional graph and the coordinates of an EL-labeled section |
| [topology/minors.cpp](topology/minors.cpp) | the generated graph and four [topology files](topology/README.md) | Certify integral ranks by unit minors and a nonboundary in degree four |
| [topology/steenrod.cpp](topology/steenrod.cpp) | the generated graph, the frames and both mod-two supports | Check two simplicial cochain identities on every facet of the full complex |
| [lean/AllVerified.lean](lean/AllVerified.lean) | locally regenerated graphs, rules and proof hints | Combine thirteen positive E-type graph statements and two exclusions on the first five ranks of the exceptional graph |
| [lean/Extended.lean](lean/Extended.lean) | the preceding results, [fifteen F₄ graphs](lean/CaseF4.lean) and [the integer witness](lean/CaseOrbits.lean) | Combine all 28 positive graph statements, both local exclusions and the matrix statement |

For instance, `python verify.py 2 7` checks only E₈(a₂) and E₈(a₇). The default for `verify.py` is 2 through 7. The default for `run.py` includes the two-seed argument and omits the optional `topology/` directory. The classification, homology and order calculations can also be audited separately.

**Generation.** For each of the eight positive E₈ cases (file indices 0–7), [verify.py](verify.py) takes the first outgoing edge at each step and [verify.cpp](verify.cpp) takes the last. Each checks the product and closure on all 120 reflection lines. The default runner invokes the Python verifier twice to cover these eight cases. The C++ option repeats them. For c⁵, §2 and the start function of [gram.py](gram.py) check the eight factors and closure on 240 signed roots. When the runner generates Lean inputs, [emit_local.py](lean/emit_local.py) additionally calls build(8). This case has no positive table.

**生成性**　正例 0–7 中，[verify.py](verify.py) 每步取第一条出边，[verify.cpp](verify.cpp) 取最后一条。两者均核验乘积与 120 条根线的闭包。默认程序分两次运行前者，C++ 选项再核这八类。反例 c⁵ 的八个因子与 240 条有向根的闭包见第 2 节及 [gram.py](gram.py) 的 start 函数。生成 Lean 输入时，[emit_local.py](lean/emit_local.py) 还会调用 build(8)。该类没有正例标号表。

## Fourth homology in the exceptional example

Sections 2–5 of the manuscript concern X, the order complex of (1,c⁵) in E₈. The matrices here are those of the augmented coinvariant chain complex over the rationals with its integral orbit bases. The finite symmetry group preserves all ranks and therefore all face orientations. Each orbit contributes one basis element. Taking the alternating sum of the deletion orbits gives its boundary. There is no weighting by orbit sizes. Transfer to invariant homology uses characteristic zero. The reductions modulo 2 and 7 are rank bounds for integer matrices and do not assume that taking coinvariants is exact in either characteristic.

**Enumeration.** Use the first expansion of h in Section 2. Normalize the ordered Gram matrix by making the entries on a breadth-first spanning tree positive. Root the tree at the first factor, scanning neighbors in increasing position. Close the matrix under forward Hurwitz moves at positions 1 through 7 in this order, normalizing each output. Give the initial matrix ID zero and assign new IDs in order of first encounter in breadth-first traversal. Every transformation has finite order on the resulting set. The script verifies permutations, braid relations and allowed cycle lengths.

A face retains the ranks in a mask m with bit i−1 set for retained rank i. Join matrices by moves at all omitted positions. Represent each component by its least matrix ID. In each dimension index pairs (mask, representative) from zero in increasing lexicographic order. Removing the j-th retained vertex in rank order has sign (−1)ʲ with j starting at zero. The program checks agreement on all matrix identifications and all double deletions.

**Integer witness.** Two blocks separated by a blank line in `pair.txt` are the sparse chain z and cochain u on the 17,037 orbits with five vertices. Each line gives a zero-based index and a nonzero integer. Other entries are zero. The checker computes all coefficients of ∂₄z and u∂₅, requires both to vanish and obtains u(z) = 12. This proves that z is nonzero in rational homology. It makes no assertion of integral torsion. Each vector is also damaged separately in memory to check rejection. Fourth homology of the full complex is nonzero over every field since the ranks of integer boundary matrices over a field cannot exceed their rational ranks.

**Rank checks.** The numbers of face orbits in dimensions −1 through 6 are 1, 18, 219, 1,950, 8,370, 17,037, 16,065 and 5,670. Their reduced Euler characteristic is 20. The last boundary has rank 5,651 modulo two, giving top rational dimension at most 19. Thus lower homology cannot vanish. A separate calculation modulo seven gives the bounds 1, 17, 202, 1,748, 6,622, 10,414 and 5,651 for the seven boundaries. Adjacent bounds saturate the relevant dimensions at one or both ends of each map, so these are the exact rational ranks. The invariant reduced homology has dimensions 1 and 19 in degrees four and six and vanishes otherwise. These dimensions are for the invariant summands only.

**Independent incidence calculation.** The C++17 check in `--cpp` or `--walk` uses a root closure and the projection onto the fixed space by orbit sums. It reconstructs 102,014 vertices and 983,040 covers from the top. The subgroup on root lines generated by sₓs_{wx} has 77,760 permutations. Taking stabilizers of successive chains yields the face orbits and their deletion maps without the Gram enumeration or Hurwitz transitivity. The transpose of its last boundary gives the same rank 5,651 modulo two. Either Euler argument alone rules out ordinary shellability.

**Comparison.** After the incidence proof is complete, enumerate its facet orbits by the same breadth-first convention, using right-reflection IDs 112, 106, 107, 26, 36, 23, 100, 53 for the first tuple. Apply the adjacent moves on actual roots, reducing flags by the group action. Require all facet orbits to be reached. For each mask, delete unwanted vertices from highest to lowest rank and assign new indices at first occurrence. This labels the already computed orbits without using equality of Gram matrices. Independently check the pairing in C++ and compare the entire ordered deletion file with [emit_extra.py](lean/emit_extra.py). Each line contains the number d of vertices and the d indices obtained by successively omitting each single vertex of the original face. Indices are local to their dimension. The file includes the empty face and has 49,330 lines and 261,051 deletion entries.

## Full homotopy type of the exceptional example

Run `python run.py --topology-only` with a C++17 compiler from the E8-EL directory inside the extracted package. To preserve the generated graph and the two binaries, add `--keep fresh-directory`. To combine these checks with the general ones use `--topology` instead. The [topology guide](topology/README.md) gives the file specifications, formulas, index order and output counts. This proof is separate from the rational transfer argument above. It computes reduced **integral** homology on X itself, free of rank 1 in degree four and 591,250 in degree six and zero elsewhere. The final equality on simplicial cochains tests the actual homotopy obstruction. The passage from that equality to a wedge of spheres uses the topological argument of Section 31. The Lean theorem does not include these steps.

## All absolute intervals

Theorem 10.1 contains the irredundant list of eleven forbidden **closed subintervals**. The figures in its final column count vertices of connected components after removing the endpoints. The graph on maximal chains is a different graph. In particular, the ten disconnected maximal-chain cases in H₄ include four cases with a bad coatom even though their open intervals are connected.

- In `H.py`, exact integer pairs represent elements of the quadratic ring with φ² = 1 + φ. Two rank-four classes giving 284 vertices are exchanged by substituting a reflection for the first generator. The map is verified on the entire group including each right generator edge and the reflection set. Only a single poset type remains.
- In `F4.py`, multiply the roots of Section 16 by two. Sort the lexicographically larger members of opposite pairs and append their negatives in corresponding order. Index elements by rank and then their full permutation on the 48 roots. Order edges by source then the right reflection ID. Each line in `F4.txt` starts with a word in simple reflections indexed from one. The remaining entries are the edge labels in this order. The two independent traversals check 3,120 edges, 5,711 distinct nonsingleton intervals counted across the fifteen representatives, and 20,484 nontrivial paths. The last two classes in the paper have no positive tables. Their obstructions are disconnectedness and a surjection on first homology to that of the complete bipartite graph on three plus three vertices.
- For types A, D and E, the lattice argument in Sections 12–14 handles unbounded rank. The numerical checks in `ADE.py` concern the four listed examples only. They include the prime-index examples with 44, 494 and 10,574 vertices as well as the 102,014-vertex quasi-Coxeter example. No exhaustive enumeration of W(E₈) is needed.

**The additional homotopy results.** Below −I in F₄, the incidences in `frames.py` verify exactly two shared centers and eight mixed disks for each pair of opposite frames. Each of the 144 cross edges has one incident triangle before the mixed disks are attached. Both shared centers occur on every transported disk boundary, as required by the topological proof in §18. A separate Euler count gives 66. For the nine disconnected examples, `pieces.py` chooses a maximal chain in each component, closes the subgroup generated by its right factors, and checks that intersecting this subgroup with the interval gives exactly that component plus the endpoints. It also checks facet counts and computes the reduced Euler characteristic in each component, including both classes with 284 vertices.

## The small obstruction

The signed coordinates in the code are twice the Euclidean ones in the manuscript. In the following notation a negative index contributes a negative unit vector. The simple roots have diagram edges 13, 24, 34, 45, 56, 67, 78. Products act rightmost first. For the obstruction only, sort the lexicographically larger representative of each pair of opposite roots by its ambient coordinates. Root line IDs start at zero. The rule (i,j,t,M) requires an element of M before t if both i and j precede t. Trigger repetitions are intentional.

```text
(  0,   0, 115, {2,3,113,114})
(111, 115, 112, {1,2,3,110,113,114})
```

Close the four permutations under composition. Their orbit on a single line has size 120. The orbit of each rule has size 12,960. Deduplication is safe because no future rule evaluation depends on the order internal to the placed set. Every set replacement uses an actual symmetry. No symmetry of a putative labeling is assumed. The decreasing sequence of blocked sets gives a certificate of noncompletion when it stabilizes at a nonempty set. An empty final set permits branching only outside the **initial** blocked set. The number of surviving sets is a count of representatives reached by that algorithm.

## The larger obstruction and its proof data

The root model uses F(a,b) = (wa,b) for w = c⁵. In doubled coordinates the inner product is the dot product divided by four. It loops over signed roots a,b,d, with a the larger representative of its line. The conditions are

```text
(a,b) = 0                 (a,d) = (b,d) = -1
F(a,b) = 1                F(a,d) = -1             F(b,d) = 0
```

The same square as in Section 21 gives 6,480 configurations at the bottom. For each line r left orthogonal under F to the span of the three roots, prepend its reflection. This gives 129,600 lifted configurations. Each bottom configuration contributes two rules. For a lifted square put A(q) = {q, s_r q} on lines and take all pairs of triggers in A(a) × A(b), with the union of the four side sets as M. The graph verifier checks every rule from the order of covers. No completeness of the root pattern list is needed for an impossibility proof.

1. [emit_dag.py](lean/emit_dag.py) writes sorted rules, four permutation tables with rule witnesses, words in the four generators, references to earlier nodes and exclusion witnesses. [ReadDAG.lean](lean/ReadDAG.lean) specifies the decoding. The digit value is the ASCII byte minus 33. Digits are base 64, least significant first.
2. [Refute.lean](lean/Refute.lean) checks the permutations on atoms, their effect on every rule, and all branch certificates. A node proves that a specified atom set cannot be the initial set of a legal order. A nonempty subset of remaining atoms may be excluded by considering its earliest element. Otherwise every possible next atom is covered by a rule or a previously checked child up to a verified permutation.
3. [emit_local.py](lean/emit_local.py) builds the downward incidence lists for ranks 0 through 4. The rank-one vertices are renumbered by ambient line ID plus one. It recovers rules from these lists without using the algebraic pattern conditions. It checks equality with the sorted rulebook and records a length-three interval and two atom IDs per rule.
4. [Bridge.lean](lean/Bridge.lean) and [CaseE8a8.lean](lean/CaseE8a8.lean) turn any local EL or two-level order witness into an injective legal ranking on the first 120 indices. This contradicts [NoOrder.lean](lean/NoOrder.lean). Natural numbers suffice for edge comparisons since the graph is finite. Neither strict separation of all edge labels nor a cap on them is imposed.

The larger proof visits 22,578 nodes and has 86,712 child transitions. With symmetry only on the initial unordered pair, `order.cpp` checks 302,268 surviving sets of size 11. The compact two-rule proof uses a smaller rulebook and reaches size 12. These layer counts need not coincide.

## Positive witnesses and reproducible search

In E₈, order the 120 positive roots by their simple-root coefficient tuples and append their negatives in corresponding order. Vertices are sorted by rank and then by the eight root images of the simple roots. Outgoing edges are sorted by the positive-root ID of the right reflection. The E₇ convention instead sorts edges by the pair of endpoint IDs. All graph rows consist of a rank followed by pairs of target IDs and labels.

The module [ELCheck.lean](lean/ELCheck.lean) gives the graph definition. [RisingPrefix.lean](lean/RisingPrefix.lean) proves the sufficiency of checking rising prefixes and their one-edge extensions. [ReadData.lean](lean/ReadData.lean) combines this with exact re-encoding. Each of the 13 E-type case modules supplies one concrete graph and its size. [CaseF4.lean](lean/CaseF4.lean) checks the same predicate for a list of fifteen graphs, including the exact sequence of graph sizes and edge counts.

The search code is optional. [seeds.txt](search/seeds.txt) has six rows, each giving the class index, expected number of changed winners, then a list of 120 right reflection IDs in priority order. Only the last 120 entries affect the initial order. [make.cpp](search/make.cpp) enumerates the graph in descending rank. [guided.cpp](search/guided.cpp) changes winning paths of length two, with [choices.hpp](search/choices.hpp) building weighted inequalities and extracting cycle constraints. The seeds, priorities and search parameters were selected during exploration. The reproduction script verifies the resulting edge files independently of this selection.

## What the matrix theorem proves

[OrbitProof.lean](lean/OrbitProof.lean) uses sparse integer chains. An ordered deletion list gives a column with alternating coefficients. Two chains represent the same vector when all integer test functions evaluate to the same value, including the test functions supported on a single index. A recursive cancellation check groups terms by index, with a generic proof that success implies zero evaluation for every test. The transpose identity then permits a single cochain to separate a cycle from all boundaries.

[CaseOrbits.lean](lean/CaseOrbits.lean) reads the orbit file and the two sparse vectors, verifies their dimensions and exact re-encoding, and specializes the generic proof. For the two specified matrices D₄, D₅, it proves D₄D₅ = 0 on every chain, D₄z = 0, uD₅ = 0, u(z) = 12, and that no nonzero integer multiple of z is D₅y for any integer chain y. Clearing denominators rules out a rational filling. The passage from the actual open interval to these matrices and the transfer from coinvariants are mathematical arguments in the paper.

## Input validation in v1.1

See [the exact formats](lean/INPUTS.md) and [the 37 small controls](lean/ReaderTests.lean). Re-encoding is checked against the original input. Fixed-width records must have exact length, valid digits, valid indices and canonical padding. The positive graph audit checks duplicate targets, forward edges, positive labels, reachability and the last sink. The negative graph has many rank-four vertices and uses a different test. The subsequent mathematical predicates still have to hold.

## Trust and environment

The previous release was tested with CPython 3.12 on Windows. The optional compiler checks used MSVC, and the theorem replay used Lean 4.34.0 with two workers and no Mathlib. Include files must be regenerated with their exact line endings. The runner creates all inputs and copies the Lean sources beside them in a fresh directory before invoking Lean. [inputs.sha256](lean/inputs.sha256) covers thirteen E-type positive graphs, the lower graph, six auxiliary files, one file containing fifteen F₄ graphs, the orbit data and a copy of the original integer witness. The script checks the final axiom list, including seventeen uses of compiled evaluation, and calls `leanchecker --fresh -v Extended`. The imported standard axioms are propext, Classical.choice and Quot.sound. The Lean files do not cover the passage from group elements to graphs, the geometric identification of the chain complexes, the rank computations or the general classification.

The English and Chinese versions can be compiled with XeLaTeX and standard AMS packages, xcolor, geometry, hyperref and booktabs. The Chinese source uses xeCJK and the fonts SimSun, SimHei, KaiTi and FangSong. Changing the font declarations may require reflow. These PDFs are version 1.1 of the preprint.
