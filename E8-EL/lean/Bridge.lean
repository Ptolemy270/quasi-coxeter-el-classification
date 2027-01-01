import Refute

/- A bridge from local EL conditions, or the first two levels of a recursive
atom ordering, to a family of restrictions on the order of the bottom atoms.
The input graph lists lower covers. The bottom is vertex 0, atoms are 1..120.
Only length-two and length-three intervals in the first four levels are used. -/
namespace Bridge
open Refute

abbrev Graph := Array (List Nat)
abbrev Labels := Nat → Nat → Nat
def lower (G : Graph) (y : Nat) := G.getD y []
def mid (G : Graph) (x y : Nat) :=
  (lower G y).filter fun a => (lower G a).contains x

theorem middle {G : Graph} {x y a : Nat} :
    a ∈ mid G x y ↔ a ∈ lower G y ∧ x ∈ lower G a := by
  simp [mid]

def Atom (G : Graph) (x z a : Nat) :=
  ∃ y ∈ lower G z, a ∈ mid G x y

def Rise3 (G : Graph) (L : Labels) (x z a : Nat) :=
  ∃ y ∈ lower G z, a ∈ mid G x y ∧ L x a < L a y ∧ L a y < L y z

-- A relaxation of EL: unique lexicographically least strict rise on length
-- two, and at most one starting atom of a strict rise on length three.
def PairEL (G : Graph) (L : Labels) :=
  ∀ x y u, u ∈ mid G x y →
    ∃ a ∈ mid G x y, L x a < L a y ∧
    ∀ b ∈ mid G x y, b ≠ a →
      L b y ≤ L x b ∧ (L x a < L x b ∨ (L x a = L x b ∧ L a y ≤ L b y))

def LocalEL (G : Graph) (L : Labels) :=
  PairEL G L ∧ ∀ x z a b, Rise3 G L x z a → Rise3 G L x z b → a = b

def First (G : Graph) (L : Labels) (x z a : Nat) :=
  ∀ y ∈ lower G z, a ∈ mid G x y → ∀ b ∈ mid G x y, L x a ≤ L x b

def One (G : Graph) (L : Labels) :=
  ∀ x z a b, Atom G x z a → Atom G x z b →
    First G L x z a → First G L x z b → a = b

def Cut (G : Graph) (L : Labels) :=
  ∀ t a u, t ∈ mid G 0 a → t ∈ mid G 0 u →
    (∃ i ∈ mid G 0 a, i ≠ t ∧ L 0 i ≤ L 0 t) →
    (∀ i ∈ mid G 0 u, L 0 t ≤ L 0 i) → L t a < L t u

def Necessary (G : Graph) (L : Labels) := One G L ∧ Cut G L

theorem least_rises {G : Graph} {L : Labels} (h : PairEL G L)
    {x y a : Nat} (ha : a ∈ mid G x y)
    (hle : ∀ b ∈ mid G x y, L x a ≤ L x b) : L x a < L a y := by
  obtain ⟨b,hb,hr,hu⟩ := h x y a ha
  by_cases heq : a = b
  · exact heq.symm ▸ hr
  have hu' := hu a ha heq
  have le := hle b hb
  omega

theorem win_unique {G : Graph} {L : Labels} (h : PairEL G L)
    {x y a b : Nat} (ha : a ∈ mid G x y) (hb : b ∈ mid G x y) (hne : b ≠ a)
    (hle : L x b ≤ L x a) : L a y ≤ L x a := by
  obtain ⟨c,hc,hr,hu⟩ := h x y a ha
  by_cases heq : a = c
  · subst c
    have h' := hu b hb hne
    omega
  · exact (hu a ha heq).1

theorem start {G : Graph} {L : Labels} (h : PairEL G L)
    {x z a : Nat} (ha : Atom G x z a) (hf : First G L x z a) :
    Rise3 G L x z a := by
  obtain ⟨y,hy,hay⟩ := ha
  have step := (middle.mp hay).2
  obtain ⟨v,hv,hr,_⟩ := h a z y (middle.mpr ⟨hy,(middle.mp hay).1⟩)
  obtain ⟨hvz,hav⟩ := middle.mp hv
  have hm : a ∈ mid G x v := middle.mpr ⟨hav,step⟩
  exact ⟨v,hvz,hm,least_rises h hm (hf _ hvz hm),hr⟩

theorem el_necessary {G : Graph} {L : Labels} (h : LocalEL G L) : Necessary G L := by
  constructor
  · intro x z a b ha hb fa fb
    exact h.2 x z a b (start h.1 ha fa) (start h.1 hb fb)
  · intro t a u ha hu hbefore hafter
    obtain ⟨i,hi,ne,le⟩ := hbefore
    exact Nat.lt_of_le_of_lt (win_unique h.1 ha hi ne le) (least_rises h.1 hu hafter)

-- The following conditions are implied directly by the two clauses of
-- a recursive atom ordering. A total order at each first-level atom is enough.
def Earlier (G : Graph) (L : Labels) (t a : Nat) :=
  ∃ i ∈ mid G 0 a, L 0 i < L 0 t

def TwoLevels (G : Graph) (L : Labels) :=
  (∀ x a b, x ∈ lower G a → x ∈ lower G b → L x a = L x b → a = b) ∧
  (∀ x z a b, Atom G x z a → Atom G x z b → L x b < L x a →
    ∃ y ∈ lower G z, a ∈ mid G x y ∧ ∃ i ∈ mid G x y, L x i < L x a) ∧
  (∀ t a u, t ∈ mid G 0 a → t ∈ mid G 0 u →
    Earlier G L t a → ¬Earlier G L t u → L t a < L t u)

theorem atom_cover {G : Graph} {x z a : Nat} (h : Atom G x z a) :
    x ∈ lower G a := by
  obtain ⟨_,_,ha⟩ := h
  exact (middle.mp ha).2

theorem order_necessary {G : Graph} {L : Labels} (h : TwoLevels G L) :
    Necessary G L := by
  constructor
  · intro x z a b ha hb fa fb
    apply h.1 x a b (atom_cover ha) (atom_cover hb)
    apply Nat.le_antisymm
    · apply Nat.le_of_not_gt
      intro lt
      obtain ⟨y,hy,hay,i,hi,sm⟩ := h.2.1 x z a b ha hb lt
      exact Nat.not_lt_of_ge (fa y hy hay i hi) sm
    · apply Nat.le_of_not_gt
      intro lt
      obtain ⟨y,hy,hby,i,hi,sm⟩ := h.2.1 x z b a hb ha lt
      exact Nat.not_lt_of_ge (fb y hy hby i hi) sm
  · intro t a u ha hu before after
    obtain ⟨i,hi,ne,le⟩ := before
    have neq : L 0 i ≠ L 0 t :=
      fun e => ne (h.1 0 i t (middle.mp hi).2 (middle.mp ha).2 e)
    refine h.2.2 t a u ha hu ⟨i,hi,by omega⟩ ?_
    rintro ⟨j,hj,lt⟩
    exact Nat.not_lt_of_ge (after _ hj) lt


structure Witness where
  z : Nat
  a : Nat
  b : Nat
  deriving Inhabited

def face (G : Graph) (x z a : Nat) (pred : Nat → Bool) : Bool :=
  ((lower G z).any fun y => (mid G x y).contains a) &&
  ((lower G z).all fun y =>
    let m := mid G x y
    !m.contains a || m.all fun b => b == a || pred b)

theorem face_atom {G : Graph} {x z a : Nat} {p : Nat → Bool} (h : face G x z a p = true) :
    Atom G x z a := by
  have ha := (Bool.and_eq_true _ _).mp h |>.1
  simpa [Atom,List.any_eq_true] using ha

theorem face_first {G : Graph} {x z a : Nat} {L : Labels} {p : Nat → Bool}
    (h : face G x z a p = true)
    (bound : ∀ b, x ∈ lower G b → p b = true → L x a ≤ L x b) :
    First G L x z a := by
  have q := (Bool.and_eq_true _ _).mp h |>.2
  intro y hy ha b hb
  have qy := List.all_eq_true.mp q y hy
  have ha' : (mid G x y).contains a = true := by simpa using ha
  simp only [ha',Bool.not_true,Bool.false_or,List.all_eq_true] at qy
  rcases (Bool.or_eq_true _ _).mp (qy b hb) with eq | hp
  · rw [beq_iff_eq.mp eq]
    exact Nat.le_refl _
  · exact bound b (middle.mp hb).2 hp

def side (q : Rule) (v : Nat) := q.need.any fun m => m+1 == v
def via (G : Graph) (q : Rule) (u : Nat) :=
  (mid G 0 u).all fun v => v == q.t+1 || side q v

def touch (G : Graph) (t a i : Nat) : Bool :=
  (mid G 0 a).contains t && (mid G 0 a).contains i && !(i == t)

def checkWitness (G : Graph) (q : Rule) (w : Witness) : Bool :=
  decide (q.a < 120) && decide (q.b < 120) && decide (q.t < 120) &&
  (q.need.all fun j => decide (j < 120)) &&
  (if q.a == q.b then
    face G 0 w.z (q.a+1) (side q) && face G 0 w.z (q.t+1) (side q)
   else
    !(w.a == w.b) && touch G (q.t+1) w.a (q.a+1) && touch G (q.t+1) w.b (q.b+1) &&
    face G (q.t+1) w.z w.a (via G q) && face G (q.t+1) w.z w.b (via G q))

def ord (L : Labels) (i : Nat) := 120 * L 0 (i+1) + i

theorem via_first {G : Graph} {L : Labels} {q : Rule} {a z i : Nat}
    (cut : Cut G L) (cmp : L 0 (i+1) ≤ L 0 (q.t+1))
    (guard : ∀ v, side q v = true → L 0 (q.t+1) ≤ L 0 v)
    (ht : touch G (q.t+1) a (i+1) = true)
    (hf : face G (q.t+1) z a (via G q) = true) :
    First G L (q.t+1) z a := by
  have ht : ((q.t+1 ∈ mid G 0 a) ∧ (i+1 ∈ mid G 0 a)) ∧ (i+1 ≠ q.t+1) := by
    simpa [touch] using ht
  apply face_first hf
  intro b hb hv
  have ht0 := (middle.mp ht.1.1).2
  have hm := middle.mpr ⟨hb,ht0⟩
  refine Nat.le_of_lt (cut _ _ _ ht.1.1 hm ⟨i+1,ht.1.2,ht.2,cmp⟩ ?_)
  intro j hj
  rcases (Bool.or_eq_true _ _).mp (List.all_eq_true.mp hv j hj) with h | h
  · rw [beq_iff_eq.mp h]
    exact Nat.le_refl _
  · exact guard j h

theorem valid_rule {G : Graph} {L : Labels} {q : Rule} {w : Witness}
    (hn : Necessary G L) (hw : checkWitness G q w = true) : Obeys (ord L) q := by
  simp only [checkWitness,Bool.and_eq_true,decide_eq_true_eq,List.all_eq_true] at hw
  rcases hw with ⟨⟨⟨⟨ha,hb⟩,ht⟩,bound⟩,spec⟩
  intro ra rb
  have la : L 0 (q.a+1) ≤ L 0 (q.t+1) := by unfold ord at ra; omega
  have lb : L 0 (q.b+1) ≤ L 0 (q.t+1) := by unfold ord at rb; omega
  apply Classical.byContradiction
  intro hno
  have guard : ∀ v, side q v = true → L 0 (q.t+1) ≤ L 0 v := by
    intro v hv
    obtain ⟨m,hm,he⟩ := List.any_eq_true.mp hv
    have eq := beq_iff_eq.mp he
    have le : ¬ ord L m < ord L q.t := fun lt => hno ⟨m,hm,lt⟩
    have hmb := bound _ hm
    rw [← eq]
    unfold ord at le
    omega
  split at spec
  · rcases (Bool.and_eq_true _ _).mp spec with ⟨fa,fb⟩
    have pa := face_first (L := L) fa (fun b _ h => Nat.le_trans la (guard b h))
    have pb := face_first (L := L) fb (fun b _ h => guard b h)
    have h := hn.1 _ _ _ _ (face_atom fa) (face_atom fb) pa pb
    have eq := Nat.succ.inj h
    rw [eq] at ra
    omega
  · simp only [Bool.and_eq_true,Bool.not_eq_true',beq_eq_false_iff_ne] at spec
    rcases spec with ⟨⟨⟨⟨ne,ta⟩,tb⟩,fa⟩,fb⟩
    have pa := via_first hn.2 la guard ta fa
    have pb := via_first hn.2 lb guard tb fb
    exact ne (hn.1 _ _ _ _ (face_atom fa) (face_atom fb) pa pb)

def certOK (G : Graph) (R : Rules) (C : Array Witness) :=
  (List.range R.size).all fun k => checkWitness G (rule R k) (C.getD k default)

theorem construct_order {G : Graph} {L : Labels} {R : Rules} {C : Array Witness}
    (hc : certOK G R C = true) (hn : Necessary G L) : Legal 120 R (ord L) := by
  constructor
  · intro i hi j hj eq
    unfold ord at eq
    omega
  · intro i hi
    exact valid_rule hn (List.all_eq_true.mp hc i (List.mem_range.mpr hi))
end Bridge
#print axioms Bridge.construct_order
#print axioms Bridge.el_necessary
#print axioms Bridge.order_necessary
