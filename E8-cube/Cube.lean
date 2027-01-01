import Std.Data.HashMap.Basic

/- Independent finite verification for the cube argument.
   Only Lean 4.34.0 with its standard library is required.
   State numbers and positions start at zero. No files are imported as data. -/
namespace Cube

abbrev Graph := Array Nat
abbrev Table := Array (Array Nat)
def idx (a : Array Nat) (j : Nat) := a.getD j 0
def N : Nat := 5670
def all : List Nat := List.range N
def moves : List Nat := List.range 7

-- Each row is one byte of the adjacency matrix.
def link (A : Graph) (i j : Nat) : Bool := (idx A i).testBit j
def make (e : Nat → Nat → Bool) : Graph := Id.run do
  let mut A := #[]
  for i in [0:8] do
    let mut u := 0
    for j in [0:8] do
      if e i j then u := u + 2^j
    A := A.push u
  return A
def start : Graph := make fun i j => i/4 != j/4 && i%4 != j%4

-- First replace row and column i by the pairing with
-- root i plus its pairing with root i+1 times root i+1, then swap.
def change (A : Graph) (i : Nat) : Graph :=
  let j := i+1
  let a := link A i j
  let p := fun k => if k == i then j else if k == j then i else k
  make fun h k =>
    let u := p h
    let v := p k
    let e := link A u v
    let d := u == i && a && link A j v
    let f := v == i && a && link A u j
    (e != d) != f

structure Atlas where
  graphs : Array Graph
  ids : Std.HashMap Graph Nat
  table : Table
  parent : Array (Nat × Nat)

def build : Atlas := Id.run do
  let mut L := #[start]
  let mut seen : Std.HashMap Graph Nat := (∅ : Std.HashMap Graph Nat).insert start 0
  let mut T : Table := #[]
  let mut parent := #[(0,0)]
  for v in [0:N] do
    let A := L.getD v #[]
    let mut row := #[]
    for i in moves do
      let B := change A i
      if !seen.contains B then
        seen := seen.insert B L.size
        L := L.push B
        parent := parent.push (v,i)
      row := row.push (seen.getD B N)
    T := T.push row
  return ⟨L, seen, T, parent⟩

def atGraph (a : Atlas) (x : Nat) := a.graphs.getD x #[]
def next (T : Table) (x i : Nat) := idx (T.getD x #[]) i
def seenFrom (a : Atlas) (x : Nat) : Bool :=
  if x == 0 then atGraph a x == start
  else
    let h := a.parent.getD x (0,0)
    decide (h.1 < x) && moves.contains h.2 && next a.table h.1 h.2 == x
def transition (a : Atlas) (x i : Nat) : Bool :=
  let y := next a.table x i
  let z := next a.table y i
  decide (y < N) && change (atGraph a x) i == atGraph a y &&
    x != y && (z == x || next a.table z i == x)
def vertexTest (a : Atlas) (x : Nat) : Bool :=
  let A := atGraph a x
  (A.size == 8 && a.ids.get? A == some x) && seenFrom a x &&
    moves.all (transition a x)
def atlasTest (a : Atlas) : Bool :=
  (a.graphs.size == N && a.table.size == N) && all.all (vertexTest a)

-- A label and a nonnegative integer distance for every vertex.
structure Forest where
  rep : Array Nat
  depth : Array Nat
def steps (T : Table) (m x : Nat) : List Nat :=
  (moves.filter fun i => m.testBit i).flatMap fun i =>
    let y := next T x i
    [y,next T y i]

def flood (T : Table) (m : Nat) : Forest := Id.run do
  let mut labels := Array.replicate N N
  let mut levels := Array.replicate N 0
  for x in all do
    if idx labels x == N then
      labels := labels.setIfInBounds x x
      let mut q := #[x]
      for k in [0:N] do
        if k >= q.size then break
        let u := idx q k
        let h := idx levels u + 1
        for v in steps T m u do
          if idx labels v == N then
            q := q.push v
            labels := labels.setIfInBounds v x
            levels := levels.setIfInBounds v h
  return ⟨labels,levels⟩

def roots (F : Forest) := all.filter fun x => idx F.rep x == x

-- An independently checked certificate: labels agree across every edge
-- and every non-root has a neighbor nearer to a root.
def localTest (T : Table) (m : Nat) (F : Forest) (x : Nat) : Bool :=
  let adj := steps T m x
  adj.all (fun y => decide (y < N) && idx F.rep y == idx F.rep x) &&
    (idx F.rep x == x || adj.any fun y => decide (idx F.depth y < idx F.depth x))

def forestTest (T : Table) (m : Nat) (F : Forest) : Bool :=
  (all.all (localTest T m F))

def masks := List.range 128
def faces (T : Table) (m : Nat) := roots (flood T m)
def allTests (T : Table) : Bool :=
  masks.all fun m => forestTest T m (flood T m)

def computeCounts (T : Table) : Array Nat :=
  ((List.range 8).map fun k =>
    ((masks.filter fun m => (moves.filter fun i => m.testBit i).length == k).map
      fun m => (faces T m).length).sum).toArray

def seeds : List Nat :=
  [13, 14, 15, 37, 75, 92, 94, 182, 209, 245, 373,
   414, 766, 769, 908, 1125, 1442, 2250, 3048]
abbrev Mark := Array Bool
def known (a : Mark) (i : Nat) := a.getD i false
def initial : Mark := (all.map fun i => seeds.contains i).toArray

def forced (T : Table) (a : Mark) (x : Nat) : Bool :=
  moves.any fun i =>
    let y := next T x i
    let z := next T y i
    known a y && (z == x || known a z)

def sweep (T : Table) (a : Mark) : Mark :=
  (all.map fun x => known a x || forced T a x).toArray

def marks (T : Table) : Nat → Mark
  | 0 => initial
  | n+1 => sweep T (marks T n)

def done (T : Table) : Bool := all.all (known (marks T 31))
def sizes : Array Nat := #[5670,16065,17037,8370,1950,219,18,1]
def check (a : Atlas) : Bool :=
  ((atlasTest a && allTests a.table) && computeCounts a.table == sizes) && done a.table

end Cube

namespace Cube

-- The table indexes exactly the closure of the initial ordered graph.
inductive FromCube : Graph → Prop where
  | base : FromCube start
  | step {A : Graph} {i : Nat} : FromCube A → i ∈ moves → FromCube (change A i)

theorem vt {a} (ha : atlasTest a = true) {x} (hx : x < N) :
    vertexTest a x = true :=
  List.all_eq_true.mp ((Bool.and_eq_true _ _).mp ha).2 _ (List.mem_range.mpr hx)

theorem stepRule {a} (ha : atlasTest a = true) {x} (hx : x < N)
    {i : Nat} (hi : i ∈ moves) :
    let y := next a.table x i
    let z := next a.table y i
    y < N ∧ change (atGraph a x) i = atGraph a y ∧ x ≠ y ∧
      (z = x ∨ next a.table z i = x) := by
  have h := vt ha hx
  simp only [vertexTest, Bool.and_eq_true, List.all_eq_true] at h
  have r := h.2 i hi
  simp only [transition, Bool.and_eq_true, Bool.or_eq_true, decide_eq_true_eq,
    bne_iff_ne, beq_iff_eq] at r
  exact ⟨r.1.1.1,r.1.1.2,r.1.2,r.2⟩

theorem uniqueGraph {a} (ha : atlasTest a = true) {x y}
    (hx : x < N) (hy : y < N) (h : atGraph a x = atGraph a y) : x = y := by
  have h1 := vt ha hx
  have h2 := vt ha hy
  simp only [vertexTest, Bool.and_eq_true, beq_iff_eq] at h1 h2
  have p := h1.1.1.2
  rw [h, h2.1.1.2] at p
  exact (Option.some.inj p).symm

theorem startAt {a} (ha : atlasTest a = true) : atGraph a 0 = start := by
  have h := vt ha (show 0 < N by decide)
  simp only [vertexTest, Bool.and_eq_true] at h
  simpa [seenFrom] using h.1.2

theorem graphReach {a} (ha : atlasTest a = true) (x : Nat) (hx : x < N) :
    FromCube (atGraph a x) := by
  induction x using Nat.strongRecOn with
  | ind x ih =>
    by_cases h : x = 0
    · rw [h,startAt ha]
      exact .base
    have h1 := vt ha hx
    simp only [vertexTest, Bool.and_eq_true] at h1
    have hp := h1.1.2
    simp only [seenFrom, beq_iff_eq, h, ite_false, Bool.and_eq_true, decide_eq_true_eq,
      List.contains_iff_mem] at hp
    have hy := Nat.lt_trans hp.1.1 hx
    have hc := (stepRule ha hy hp.1.2).2.1
    rw [hp.2] at hc
    rw [←hc]
    exact .step (ih _ hp.1.1 hy) hp.1.2

theorem atlas_sound {a} (ha : atlasTest a = true) (G : Graph) :
    FromCube G ↔ ∃ x, x < N ∧ atGraph a x = G := by
  constructor
  · intro h
    induction h with
    | base => exact ⟨0,by decide,startAt ha⟩
    | step _ hi ih =>
      obtain ⟨x,hx,rfl⟩ := ih
      have h := stepRule ha hx hi
      exact ⟨_,h.1,h.2.1.symm⟩
  · rintro ⟨x,hx,rfl⟩
    exact graphReach ha x hx
end Cube

namespace Cube

-- Reachability in the graph for an omitted set of ranks.
inductive Path (T : Table) (m : Nat) : Nat → Nat → Prop where
  | refl (x) : Path T m x x
  | edge {x y} : x < N → y ∈ steps T m x → Path T m x y
  | symm {x y} : Path T m x y → Path T m y x
  | trans {x y z} : Path T m x y → Path T m y z → Path T m x z

theorem forestSpec {T m F} (good : forestTest T m F = true) {x} (hx : x < N) :
    (∀ y ∈ steps T m x, y < N ∧ idx F.rep y = idx F.rep x) ∧
    (idx F.rep x = x ∨ ∃ y ∈ steps T m x, idx F.depth y < idx F.depth x) := by
  have h := List.all_eq_true.mp good x (List.mem_range.mpr hx)
  simp only [localTest, Bool.and_eq_true, Bool.or_eq_true, List.all_eq_true,
    List.any_eq_true, beq_iff_eq, decide_eq_true_eq] at h
  exact h

theorem constantRep {T m F} (good : forestTest T m F = true)
    {x y} (h : Path T m x y) : idx F.rep x = idx F.rep y := by
  induction h with
  | refl => rfl
  | edge hx e => exact ((forestSpec good hx).1 _ e).2.symm
  | symm _ ih => exact ih.symm
  | trans _ _ a b => exact a.trans b

theorem toRoot {T m F} (good : forestTest T m F = true)
    (d : Nat) (x : Nat) (hx : x < N) (hd : idx F.depth x < d) :
    ∃ y ∈ roots F, Path T m x y := by
  induction d generalizing x with
  | zero => omega
  | succ d ih =>
    obtain ⟨hStep, h⟩ := forestSpec good hx
    rcases h with h | ⟨z,he,hz⟩
    · exact ⟨x,List.mem_filter.mpr ⟨List.mem_range.mpr hx, beq_iff_eq.mpr h⟩,
              Path.refl x⟩
    · obtain ⟨y,hy,hp⟩ := ih z (hStep z he).1 (by omega)
      exact ⟨y,hy,Path.trans (Path.edge hx he) hp⟩

def Representatives (T : Table) (m : Nat) (s : List Nat) : Prop :=
  s.Nodup ∧ (∀ r ∈ s, r < N) ∧
  ∀ x, x < N → ∃ y ∈ s, Path T m x y ∧ ∀ z ∈ s, Path T m x z → z = y

theorem forest_sound {T m F} (good : forestTest T m F = true) :
    Representatives T m (roots F) := by
  refine ⟨List.nodup_range.sublist List.filter_sublist,?_,?_⟩
  · exact fun _ hr => List.mem_range.mp (List.mem_filter.mp hr).1
  intro x hx
  obtain ⟨y,hy,p⟩ := toRoot good (idx F.depth x + 1) x hx (by omega)
  refine ⟨y,hy,p,?_⟩
  intro z hz q
  have he := constantRep good (Path.trans (Path.symm q) p)
  rw [beq_iff_eq.mp (List.mem_filter.mp hz).2,
      beq_iff_eq.mp (List.mem_filter.mp hy).2] at he
  exact he

-- Top cycles in the orbit basis. All contributions to a given row
-- have the same sign. Their orbit has either two or three members.
def Cycle (T : Table) (u : Nat → Int) : Prop :=
  ∀ x, x < N → ∀ i ∈ moves,
    let y := next T x i
    let z := next T y i
    if z = x then u x + u y = 0 else u x + u y + u z = 0

theorem mapped (f : Nat → Bool) (i : Nat) :
    known (all.map f).toArray i = true ↔ i < N ∧ f i = true := by
  by_cases hi : i < N <;> simp [known, Array.getD, all, hi]

theorem determines {T u v} (hu : Cycle T u) (hv : Cycle T v)
    (agree : ∀ i ∈ seeds, u i = v i) (n : Nat) (x : Nat)
    (h : known (marks T n) x = true) : u x = v x := by
  induction n generalizing x with
  | zero =>
    exact agree _ (List.contains_iff_mem.mp ((mapped _ _).mp h).2)
  | succ n ih =>
    rw [marks, sweep, mapped] at h
    obtain ⟨hx,h⟩ := h
    simp only [forced, Bool.or_eq_true, List.any_eq_true, Bool.and_eq_true,
      beq_iff_eq] at h
    rcases h with k | ⟨i,hi,hy,hz⟩
    · exact ih _ k
    have eqy := ih _ hy
    have H := hu x hx i hi
    have K := hv x hx i hi
    dsimp only at H K
    by_cases e : next T (next T x i) i = x
    · rw [ite_eq_left e] at H K
      omega
    · have eqz := ih _ (hz.resolve_left e)
      rw [ite_eq_right e] at H K
      omega

theorem injection {T} (finished : done T = true) :
    ∀ u v, Cycle T u → Cycle T v → (∀ i ∈ seeds, u i = v i) →
    ∀ x, x < N → u x = v x := by
  intro u v hu hv h x hx
  exact determines hu hv h 31 x (List.all_eq_true.mp finished x (List.mem_range.mpr hx))

end Cube

namespace Cube

-- A dimension bound over the integers, without an external algebra library:
-- on any list of k coordinates, k+1 columns have an integral relation.
abbrev Family := Nat → Nat → Int
def combine (v : Family) (c : Nat → Int) (S : List Nat) (p : Nat) : Int :=
  (S.map fun i => c i * v i p).sum

theorem perm_sum {S T : List Nat} (h : S.Perm T) (f : Nat → Int) :
    (S.map f).sum = (T.map f).sum := by
  induction h with
  | nil => rfl
  | cons _ _ ih => simp only [List.map_cons, List.sum_cons, ih]
  | swap _ _ _ => simp only [List.map_cons, List.sum_cons]; omega
  | trans _ _ ih jh => exact ih.trans jh

theorem pivot_sum (v : Family) (k j : Nat) (c : Nat → Int) (S : List Nat) (p : Nat) :
    combine v (fun i => c i * v k j) S p - combine v c S j * v k p =
    combine (fun i x => v k j * v i x - v i j * v k x) c S p := by
  induction S with
  | nil => simp [combine]
  | cons a S ih =>
    simp only [combine, List.map_cons, List.sum_cons, Int.add_mul, Int.mul_sub,
      Int.mul_assoc] at ih ⊢
    omega

theorem combine_zero {v : Family} (c : Nat → Int) {S : List Nat} {p : Nat}
    (h : ∀ i ∈ S, v i p = 0) : combine v c S p = 0 := by
  induction S with
  | nil => rfl
  | cons a S ih =>
    change c a * v a p + combine v c S p = 0
    rw [h a (by simp), ih (fun i hi => h i (by simp [hi]))]
    simp

theorem relation (S J : List Nat) (v : Family) (hs : S.Nodup) (lt : J.length < S.length) :
    ∃ c : Nat → Int, (∃ i ∈ S, c i ≠ 0) ∧ ∀ p ∈ J, combine v c S p = 0 := by
  induction J generalizing S v with
  | nil =>
    cases S with
    | nil => exact False.elim ((Nat.lt_irrefl 0) lt)
    | cons a S => exact ⟨fun _ => 1, ⟨a,by simp,by simp⟩, by simp⟩
  | cons j J ih =>
    simp only [List.length_cons] at lt
    by_cases h : ∃ k ∈ S, v k j ≠ 0
    · obtain ⟨k,hk,hv⟩ := h
      let R := S.erase k
      have small : J.length < R.length := by
        rw [show R.length = S.length - 1 from List.length_erase_of_mem hk]
        omega
      let M : Family := fun i x => v k j * v i x - v i j * v k x
      obtain ⟨c,⟨l,hl,nz⟩,hc⟩ := ih R M (hs.erase k) small
      let d := fun i => if i = k then -combine v c R j else c i * v k j
      have away : ∀ i ∈ R, i ≠ k := by
        intro i hi hik
        subst i
        exact hs.not_mem_erase hi
      refine ⟨d,⟨l,List.mem_of_mem_erase hl,?_⟩,?_⟩
      · simp only [d, ite_eq_right (away l hl)]
        exact Int.mul_ne_zero nz hv
      intro p hp
      have eq : combine v d S p = combine M c R p := by
        unfold combine
        rw [perm_sum (List.perm_cons_erase hk), List.map_cons, List.sum_cons]
        have rest : ((S.erase k).map fun i => d i * v i p) =
            R.map (fun i => c i * v k j * v i p) := by
          apply List.map_congr_left
          intro i hi
          simp only [d, ite_eq_right (away i hi)]
        rw [rest, show d k = -combine v c R j by simp [d], Int.neg_mul]
        rw [Int.add_comm, ←Int.sub_eq_add_neg]
        exact pivot_sum v k j c R p
      rw [eq]
      rcases List.mem_cons.mp hp with rfl | hJ
      · apply combine_zero
        intro i _
        simp only [M, Int.mul_comm (v k p) (v i p), Int.sub_self]
      · exact hc p hJ
    · obtain ⟨c,nz,hc⟩ := ih S v hs (by omega)
      refine ⟨c,nz,?_⟩
      intro p hp
      rcases List.mem_cons.mp hp with rfl | hJ
      · exact combine_zero c fun i hi => Classical.byContradiction fun h' => h ⟨i,hi,h'⟩
      · exact hc p hJ

theorem combine_cycle {T : Table} {v : Family} {S : List Nat} (c : Nat → Int)
    (h : ∀ i ∈ S, Cycle T (v i)) : Cycle T (combine v c S) := by
  intro x hx i hi
  dsimp only
  induction S with
  | nil => simp [combine]
  | cons a S ih =>
    have h0 := h a (by simp) x hx i hi
    have h1 := ih (fun l hl => h l (by simp [hl]))
    dsimp only at h0
    by_cases e : next T (next T x i) i = x
    · rw [ite_eq_left e] at h0 h1 ⊢
      have r := congrArg (fun z => c a * z) h0
      simp only [combine,List.map_cons,List.sum_cons,Int.mul_add,Int.mul_zero] at h1 r ⊢
      omega
    · rw [ite_eq_right e] at h0 h1 ⊢
      have r := congrArg (fun z => c a * z) h0
      simp only [combine,List.map_cons,List.sum_cons,Int.mul_add,Int.mul_zero] at h1 r ⊢
      omega

def NoTwenty (T : Table) : Prop :=
  ∀ v : Family, (∀ i, i < 20 → Cycle T (v i)) →
    ∃ c : Nat → Int, (∃ i, i < 20 ∧ c i ≠ 0) ∧
      ∀ x, x < N → combine v c (List.range 20) x = 0

theorem dependent {T} (d : done T = true) : NoTwenty T := by
  intro v hv
  obtain ⟨c,⟨i,hi,nz⟩,hc⟩ :=
    relation (List.range 20) seeds v List.nodup_range (by decide)
  have zero : Cycle T (fun _ => 0) := by
    intro x hx i' hi'
    simp
  exact ⟨c,⟨i,List.mem_range.mp hi,nz⟩,injection d _ _
    (combine_cycle c fun j hj => hv j (List.mem_range.mp hj)) zero hc⟩

end Cube

namespace Cube.Roots

-- Doubled Euclidean coordinates for the eight columns of page 1.
abbrev Vec := List Int
def b : List Vec := [
  [0,0,0,0,0,0,2,-2], [0,0,0,2,-2,0,0,0],
  [0,2,-2,0,0,0,0,0], [0,2,2,0,0,0,0,0],
  [0,0,2,0,-2,0,0,0], [0,2,0,0,0,0,-2,0],
  [1,1,1,-1,1,1,1,-1], [1,-1,1,-1,1,-1,-1,1]]
def simple : List Vec := [
  [1,-1,-1,-1,-1,-1,-1,1], [2,2,0,0,0,0,0,0],
  [-2,2,0,0,0,0,0,0], [0,-2,2,0,0,0,0,0],
  [0,0,-2,2,0,0,0,0], [0,0,0,-2,2,0,0,0],
  [0,0,0,0,-2,2,0,0], [0,0,0,0,0,-2,2,0]]
def C : List Vec := [[0,-1,1,-1], [1,0,-1,-1], [-1,1,0,-1], [1,1,1,0]]
def R8 := List.range 8
def R4 := List.range 4
def ent (M : List Vec) (i j : Nat) := (M[i]?.getD [])[j]?.getD 0
def val (i : Nat) := b[i]?.getD []
def dot (u v : Vec) : Int := (List.zipWith (· * ·) u v).sum
def step (a x : Vec) : Option Vec :=
  if dot a x % 4 != 0 || a.length != 8 || x.length != 8 then none
  else some (List.zipWith (fun r s => s - (dot a x / 4) * r) a x)
def product (z : List Vec) (x : Vec) : Option Vec :=
  z.foldr (fun a t => t.bind (step a)) (some x)
def entryB (i j : Nat) : Int :=
  if i < 4 ∧ j ≥ 4 then ent C i (j-4)
  else if i ≥ 4 ∧ j < 4 then ent C j (i-4)
  else if i = j then 2 else 0
def entryW (i j : Nat) : Int :=
  if i < 4 ∧ j ≥ 4 then ent C i (j-4)
  else if i ≥ 4 ∧ j < 4 then -(ent C j (i-4))
  else if i = j then (if i < 4 then 2 else -1) else 0
def target (j : Nat) : Vec :=
  R8.map fun k => (R8.map fun i => entryW i j * ent b i k).sum
def valid (v : Vec) : Bool :=
  v.length == 8 && dot v v == 8 &&
  ((v.all fun z => z == 0 || z == 2 || z == -2) ||
   ((v.all fun z => z == 1 || z == -1) && (v.filter (· == -1)).length % 2 == 0))
def verify : Bool :=
  b.all valid && simple.all valid &&
  (R4.all fun i => R4.all fun j =>
     dot (C[i]?.getD []) (C[j]?.getD []) == (if i == j then 3 else 0)) &&
  (R8.all fun i => R8.all fun j =>
     dot (val i) (val j) == 4 * entryB i j &&
     link start i j == (entryB i j % 2 == 1)) &&
  (R8.all fun j =>
    product b (val j) == some (target j) &&
    product ((List.replicate 5 simple).flatten) (val j) == some (target j) &&
    product b (target j) == some (List.zipWith (· - ·) (target j) (val j)))

end Cube.Roots

namespace Cube

-- Seven lower vanishing equations for the augmented complex, written
-- from the bottom up. b j denotes the rank of boundary j.
def ExactBelow (n : Array Nat) (b : Nat → Nat) : Prop :=
  b 0 = idx n 7 ∧ b 0 + b 1 = idx n 6 ∧ b 1 + b 2 = idx n 5 ∧
  b 2 + b 3 = idx n 4 ∧ b 3 + b 4 = idx n 3 ∧
  b 4 + b 5 = idx n 2 ∧ b 5 + b 6 = idx n 1

theorem required_dimension (n : Array Nat) (hn : n = sizes)
    (b : Nat → Nat) (he : ExactBelow n b) : idx n 0 = b 6 + 20 := by
  subst n
  change b 0 = 1 ∧ b 0 + b 1 = 18 ∧ b 1 + b 2 = 219 ∧
    b 2 + b 3 = 1950 ∧ b 3 + b 4 = 8370 ∧ b 4 + b 5 = 17037 ∧
    b 5 + b 6 = 16065 at he
  change 5670 = b 6 + 20
  omega

-- The following condition is necessary if these numbers are the chain
-- dimensions of an augmented rational complex exact below the top, with
-- top cycles given by the panel equations. One could take a rational
-- basis in top degree and clear denominators to produce this family.
def IndependentCycles (T : Table) (k : Nat) (v : Family) : Prop :=
  (∀ i, i < k → Cycle T (v i)) ∧
  ∀ c : Nat → Int, (∀ x, x < N → combine v c (List.range k) x = 0) →
    ∀ i, i < k → c i = 0

def Possible (a : Atlas) : Prop :=
  ∃ b : Nat → Nat, ExactBelow (computeCounts a.table) b ∧
    ∃ v, IndependentCycles a.table (idx (computeCounts a.table) 0 - b 6) v

theorem impossible {a} (hc : computeCounts a.table = sizes)
    (hd : done a.table = true) : ¬Possible a := by
  rintro ⟨b,he,v,hv⟩
  have eq := required_dimension _ hc b he
  have nk : idx (computeCounts a.table) 0 - b 6 = 20 := by omega
  rw [nk] at hv
  obtain ⟨c,⟨i,hi,nz⟩,zero⟩ := dependent hd v hv.1
  exact nz (hv.2 c zero i hi)

def Verified (a : Atlas) : Prop :=
  Roots.verify = true ∧
  (∀ G, FromCube G ↔ ∃ x, x < N ∧ atGraph a x = G) ∧
  (∀ x y, x < N → y < N → atGraph a x = atGraph a y → x = y) ∧
  (∀ x, x < N → ∀ i ∈ moves,
    let y := next a.table x i
    let z := next a.table y i
    y < N ∧ change (atGraph a x) i = atGraph a y ∧ x ≠ y ∧
      (z = x ∨ next a.table z i = x)) ∧
  (∀ m, m < 128 → Representatives a.table m (faces a.table m)) ∧
  computeCounts a.table = sizes ∧
  (∀ b, ExactBelow (computeCounts a.table) b → idx (computeCounts a.table) 0 = b 6 + 20) ∧
  seeds.length = 19 ∧ NoTwenty a.table ∧ ¬Possible a ∧
  (∀ u v, Cycle a.table u → Cycle a.table v → (∀ i ∈ seeds, u i = v i) →
    ∀ x, x < N → u x = v x)

theorem sound {a : Atlas} (p : (Roots.verify && check a) = true) : Verified a := by
  simp only [check, Bool.and_eq_true, beq_iff_eq] at p
  obtain ⟨r,⟨⟨⟨g,f⟩,c⟩,d⟩⟩ := p
  exact ⟨r, atlas_sound g, fun _ _ hx hy h => uniqueGraph g hx hy h,
    fun _ hx _ hi => stepRule g hx hi,
    fun m hm => forest_sound (List.all_eq_true.mp f m (List.mem_range.mpr hm)),
    c, required_dimension _ c, rfl, dependent d, impossible c d, injection d⟩

end Cube

namespace Cube

theorem finite_check : (Roots.verify && check build) = true := by native_decide
theorem result : Verified build := sound finite_check

theorem obstruction : ¬Possible build := by
  obtain ⟨_,_,_,_,_,_,_,_,_,h,_⟩ := result
  exact h

#print axioms Cube.sound
#print axioms Cube.result
#print axioms Cube.obstruction

end Cube
