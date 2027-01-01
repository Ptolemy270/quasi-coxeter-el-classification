/- A checked refutation of the existence of a linear order satisfying a finite list
of disjunctive precedence constraints. The checker does not generate any rules.
A reindexing may only be used after its action on every rule has been checked. -/
namespace Refute

structure Rule where
  a : Nat
  b : Nat
  t : Nat
  need : List Nat
  deriving Inhabited

abbrev Ranks := Nat → Nat
abbrev Rules := Array Rule
def rule (R : Rules) (i : Nat) := R.getD i default

def Obeys (r : Ranks) (q : Rule) :=
  r q.a < r q.t → r q.b < r q.t → ∃ m ∈ q.need, r m < r q.t

def Legal (n : Nat) (R : Rules) (r : Ranks) : Prop :=
  (∀ i < n, ∀ j < n, r i = r j → i = j) ∧
  ∀ i < R.size, Obeys r (rule R i)

structure MapInfo where
  perm : Array Nat
  target : Array Nat
  deriving Inhabited

def applyMap (g : MapInfo) (i : Nat) := g.perm.getD i 0

def checkRule (f : Ranks) (z q : Rule) :=
  f z.t == q.t &&
  ((f z.a == q.a && f z.b == q.b) || (f z.a == q.b && f z.b == q.a)) &&
  q.need.all fun j => z.need.any fun i => f i == j

theorem liftRule {f r : Ranks} {z q : Rule} (h : checkRule f z q = true)
    (hv : Obeys r q) : Obeys (r ∘ f) z := by
  simp only [checkRule,Bool.and_eq_true,Bool.or_eq_true,beq_iff_eq,
    List.all_eq_true,List.any_eq_true] at h
  rcases h with ⟨⟨ht,hab⟩,hm⟩
  unfold Obeys at *
  simp only [Function.comp_apply,ht]
  intro ha hb
  have ex : ∃ m ∈ q.need, r m < r q.t := by
    rcases hab with ⟨aa,bb⟩ | ⟨ab,ba⟩
    · rw [aa] at ha
      rw [bb] at hb
      exact hv ha hb
    · rw [ab] at ha
      rw [ba] at hb
      exact hv hb ha
  obtain ⟨m,mem,lt⟩ := ex
  obtain ⟨i,mi,ei⟩ := hm m mem
  exact ⟨i,mi,ei.symm ▸ lt⟩

def checkMap (n : Nat) (R : Rules) (g : MapInfo) : Bool :=
  let f := applyMap g
  ((List.range n).all fun i => decide (f i < n) &&
    (List.range n).all fun j => !(f i == f j) || i == j) &&
  (List.range R.size).all fun k =>
    let j := g.target.getD k R.size
    decide (j < R.size) && checkRule f (rule R k) (rule R j)

def Preserves (n : Nat) (R : Rules) (f : Ranks) : Prop :=
  (∀ i < n, f i < n) ∧ (∀ r, Legal n R r → Legal n R (r ∘ f))

theorem map_sound {n : Nat} {R : Rules} {g : MapInfo}
    (h : checkMap n R g = true) : Preserves n R (applyMap g) := by
  simp only [checkMap,Bool.and_eq_true,List.all_eq_true,List.mem_range,
    decide_eq_true_eq] at h
  refine ⟨fun i hi => (h.1 i hi).1, ?_⟩
  intro r hr
  constructor
  · intro a ha b hb he
    have hab := hr.1 _ (h.1 a ha).1 _ (h.1 b hb).1 he
    simpa [hab] using (h.1 a ha).2 b hb
  · intro k hk
    exact liftRule (h.2 k hk).2 (hr.2 _ (h.2 k hk).1)

abbrev Maps := Array MapInfo
def generator (G : Maps) (i : Nat) := applyMap (G.getD i default)
def move (G : Maps) (w : List Nat) (x : Nat) :=
  w.foldl (fun i j => generator G j i) x

theorem word_sound {n : Nat} {R : Rules} {G : Maps}
    (hg : ∀ j < G.size, checkMap n R (G.getD j default) = true)
    {w : List Nat} (hw : ∀ j ∈ w, j < G.size) : Preserves n R (move G w) := by
  induction w with
  | nil => exact ⟨fun _ h => h,fun _ h => h⟩
  | cons j w ih =>
    have hj : Preserves n R (generator G j) := map_sound (hg j (hw j (.head _)))
    have hh := ih (fun k hk => hw k (.tail _ hk))
    exact ⟨fun i hi => hh.1 _ (hj.1 i hi),fun r hr => hj.2 _ (hh.2 r hr)⟩

theorem min_rank (r : Ranks) (s : List Nat) (h : s ≠ []) :
    ∃ i ∈ s, ∀ j ∈ s, r i ≤ r j := by
  induction s with
  | nil => exact False.elim (h rfl)
  | cons x xs ih =>
    by_cases hs : xs = []
    · subst xs
      exact ⟨x,by simp,by simp⟩
    obtain ⟨i,hi,hle⟩ := ih hs
    by_cases hm : r x ≤ r i
    · refine ⟨x,.head _,?_⟩
      intro j hj
      rcases List.mem_cons.mp hj with rfl | hj
      · exact Nat.le_refl _
      · exact Nat.le_trans hm (hle j hj)
    · refine ⟨i,.tail _ hi,?_⟩
      intro j hj
      rcases List.mem_cons.mp hj with rfl | hj
      · omega
      · exact hle j hj


/- Each node excludes a prefix SET. Its nonzero codes specify a set C outside the
prefix. In a closed obstruction each such code is a rule requiring an earlier
member of C. In a branching node C contains every unused point, and we may
instead exclude t by referring to a previously checked node for prefix + t. -/
structure Node where
  mask : Nat
  branch : Bool
  codes : Array Nat
  deriving Inhabited
def inside (s : Node) (i : Nat) := s.mask.testBit i
def code (s : Node) (i : Nat) := s.codes.getD i 0
def chosen (s : Node) (i : Nat) := !(code s i == 0)
def domain (s : Node) (n : Nat) := (List.range n).filter (chosen s)
def Initial (n : Nat) (s : Node) (r : Ranks) : Prop :=
  ∀ i < n, inside s i = true → ∀ j < n, inside s j = false → r i < r j

theorem mem_domain {s : Node} {i n : Nat} :
    i ∈ domain s n ↔ i < n ∧ chosen s i = true := by
  simp only [domain,List.mem_filter,List.mem_range]

def needs (n : Nat) (s : Node) (t : Nat) (q : Rule) : Bool :=
  (q.t == t) && decide (q.a < n) && inside s q.a && decide (q.b < n) &&
    inside s q.b && q.need.all fun j => decide (j < n) && chosen s j

theorem cannot_need {n t : Nat} {s : Node} {r : Ranks} {q : Rule}
    (hp : Initial n s r) (ht : t < n) (hout : inside s t = false)
    (hm : ∀ j ∈ domain s n, r t ≤ r j)
    (hq : Obeys r q) (h : needs n s t q = true) : False := by
  simp only [needs,Bool.and_eq_true,beq_iff_eq,decide_eq_true_eq,List.all_eq_true] at h
  rcases h with ⟨⟨⟨⟨⟨eq,ha⟩,ia⟩,hb⟩,ib⟩,he⟩
  subst t
  obtain ⟨m,hmem,hlt⟩ := hq (hp _ ha ia _ ht hout) (hp _ hb ib _ ht hout)
  exact Nat.not_lt_of_ge (hm _ (mem_domain.mpr (he m hmem))) hlt

def imageOK (n : Nat) (s z : Node) (t : Nat) (p : Ranks) :=
  (List.range n).all fun j =>
    let i := p j
    inside z j == (inside s i || i == t)

theorem transfer {n t : Nat} {s z : Node} {p r : Ranks} {R : Rules}
    (hp : Initial n s r) (hr : Legal n R r) (ht : t < n)
    (hm : ∀ j ∈ domain s n, r t ≤ r j)
    (hall : ∀ j < n, inside s j = false → chosen s j = true)
    (hf : Preserves n R p) (h : imageOK n s z t p = true) :
    Initial n z (r ∘ p) := by
  simp only [imageOK,List.all_eq_true,List.mem_range,beq_iff_eq] at h
  intro i hi hi' j hj hj'
  rw [h i hi] at hi'
  rw [h j hj] at hj'
  simp only [Bool.or_eq_false_iff, beq_eq_false_iff_ne] at hj'
  simp only [Function.comp_apply]
  rcases Bool.or_eq_true _ _ |>.mp hi' with h1 | h1
  · exact hp _ (hf.1 _ hi) h1 _ (hf.1 _ hj) hj'.1
  · rw [beq_iff_eq.mp h1]
    have hjn := hf.1 j hj
    have le := hm _ (mem_domain.mpr ⟨hjn,hall _ hjn hj'.1⟩)
    have ne : r (p j) ≠ r t := fun e => hj'.2 (hr.1 _ hjn _ ht e)
    omega


structure Branch where
  child : Nat
  word : List Nat
  deriving Inhabited

structure ProofData where
  maps : Maps
  steps : Array Branch
  rows : Array Node

def node (D : ProofData) (i : Nat) := D.rows.getD i default

def test (n : Nat) (R : Rules) (D : ProofData) (i t : Nat) : Bool :=
  let s := node D i
  let k := code s t - 1
  if k < R.size then
    needs n s t (rule R k)
  else
    let b := D.steps.getD (k-R.size) default
    s.branch && decide (b.child < i) &&
      (b.word.all fun j => decide (j < D.maps.size)) &&
      imageOK n s (node D b.child) t (move D.maps b.word)

def rowOK (n : Nat) (R : Rules) (D : ProofData) (i : Nat) : Bool :=
  let s := node D i
  let C := domain s n
  (!C.isEmpty) &&
    (!s.branch || (List.range n).all fun j => inside s j || chosen s j) &&
    C.all fun t => !inside s t && test n R D i t

def check (n : Nat) (R : Rules) (D : ProofData) : Bool :=
  ((List.range D.maps.size).all fun j => checkMap n R (D.maps.getD j default)) &&
    ((List.range D.rows.size).all fun i => rowOK n R D i) &&
    decide (0 < D.rows.size) && ((node D (D.rows.size - 1)).mask == 0)

theorem impossible {n : Nat} {R : Rules} {D : ProofData}
    (hg : ∀ j < D.maps.size, checkMap n R (D.maps.getD j default) = true)
    (hnode : ∀ i < D.rows.size, rowOK n R D i = true)
    (i : Nat) (hi : i < D.rows.size)
    (r : Ranks) (hr : Legal n R r) (hp : Initial n (node D i) r) : False := by
  induction i using Nat.strongRecOn generalizing r with
  | ind i ih =>
    let s := node D i
    have ok := hnode i hi
    simp only [rowOK, Bool.and_eq_true, Bool.not_eq_true', List.all_eq_true] at ok
    have nonempty : domain s n ≠ [] := by
      intro eq
      have hn : (domain s n).isEmpty = false := ok.1.1
      simp [eq] at hn
    obtain ⟨t,hmem,hm⟩ := min_rank r _ nonempty
    have ht := (mem_domain.mp hmem).1
    have hout : inside s t = false := (ok.2 t hmem).1
    have htst := (ok.2 t hmem).2
    unfold test at htst
    dsimp only at htst
    split at htst
    · rename_i hk
      exact cannot_need hp ht hout hm (hr.2 _ hk) htst
    · let k := code s t - 1
      let b := D.steps.getD (k-R.size) default
      change (s.branch && decide (b.child < i) &&
        (b.word.all fun j => decide (j < D.maps.size)) &&
        imageOK n s (node D b.child) t (move D.maps b.word)) = true at htst
      simp only [Bool.and_eq_true,decide_eq_true_eq,List.all_eq_true] at htst
      rcases htst with ⟨⟨⟨hb,hprior⟩,hw⟩,himage⟩
      have qall : ∀ j < n, inside s j = false → chosen s j = true := by
        have hall : (!s.branch || (List.range n).all (fun j => inside s j || chosen s j)) = true := ok.1.2
        simp only [hb,Bool.not_true,Bool.false_or,List.all_eq_true,List.mem_range] at hall
        intro j hj he
        simpa [he] using hall j hj
      have hf := word_sound hg hw
      have hp' := transfer hp hr ht hm qall hf himage
      exact ih b.child hprior (Nat.lt_trans hprior hi) _ (hf.2 r hr) hp'

theorem check_sound {n : Nat} {R : Rules} {D : ProofData}
    (h : check n R D = true) : ¬ ∃ r : Ranks, Legal n R r := by
  simp only [check,Bool.and_eq_true,List.all_eq_true,List.mem_range,decide_eq_true_eq,beq_iff_eq] at h
  rcases h with ⟨⟨⟨hg,hs⟩,hn⟩,hz⟩
  rintro ⟨r,hr⟩
  apply impossible hg hs (D.rows.size-1) (by omega) r hr
  intro i _ hi
  simp [inside,hz] at hi

end Refute
#print axioms Refute.check_sound
