/- Strict EL-labeling of a directed, labeled, graded graph.
A path retains both the target and the label of every traversed edge.
The checker and the generic soundness proof need only Lean's Init.
-/
namespace ELCheck

abbrev Edge := Nat × Nat
abbrev Path := List Edge
abbrev Graph := Array (Nat × List Edge)
def row (g : Graph) (x : Nat) := g.getD x (0, [])
def rank (g : Graph) (x : Nat) := (row g x).1
def out (g : Graph) (x : Nat) := (row g x).2

inductive Walk (g : Graph) : Nat → Path → Nat → Prop where
  | nil (x : Nat) : Walk g x [] x
  | step {x y : Nat} {e : Edge} {p : Path} :
      e ∈ out g x → Walk g e.1 p y → Walk g x (e :: p) y

def Rising (p : Path) : Prop := p.Pairwise (fun a b => a.2 < b.2)
def Before (q p : Path) : Prop :=
  List.Lex (· < ·) (q.map Prod.snd) (p.map Prod.snd)

def EL (g : Graph) : Prop :=
  ∀ x y : Nat, x < g.size → (∃ p, Walk g x p y) →
    ∃ q, Walk g x q y ∧ Rising q ∧
      ∀ p, Walk g x p y → (Rising p → p = q) ∧ (p ≠ q → Before q p)

def rises : Path → Bool
  | [] => true
  | a :: p => p.all (fun b => decide (a.2 < b.2)) && rises p

theorem rises_iff (p : Path) : rises p = true ↔ Rising p := by
  unfold Rising
  induction p with
  | nil => simp [rises]
  | cons a p ih =>
    simp only [rises, Bool.and_eq_true, List.all_eq_true, decide_eq_true_eq,
               List.pairwise_cons, ih]

def earlier : Path → Path → Bool
  | [], _ => false
  | _ :: _, [] => false
  | a :: q, b :: p =>
    decide (a.2 < b.2) || (a.2 == b.2 && earlier q p)

theorem earlier_sound (q p : Path) (h : earlier q p = true) : Before q p := by
  unfold Before
  induction q generalizing p with
  | nil => simp [earlier] at h
  | cons a q ih =>
    cases p with
    | nil => simp [earlier] at h
    | cons b p =>
      simp only [earlier, Bool.or_eq_true, Bool.and_eq_true, beq_iff_eq, decide_eq_true_eq] at h
      simp only [List.map_cons]
      rcases h with hlt | ⟨heq, htail⟩
      · exact List.Lex.rel hlt
      · rw [heq]
        exact List.Lex.cons (ih p htail)

def valid (g : Graph) : Nat → Nat → Path → Bool
  | x, y, [] => x == y
  | x, y, e :: p => (out g x).contains e && valid g e.1 y p

theorem valid_sound {g : Graph} {x y : Nat} {p : Path}
    (h : valid g x y p = true) : Walk g x p y := by
  induction p generalizing x with
  | nil =>
    simp only [valid, beq_iff_eq] at h
    subst y
    exact .nil _
  | cons e p ih =>
    simp only [valid, Bool.and_eq_true, List.contains_iff_mem] at h
    exact .step h.1 (ih h.2)

def layered (g : Graph) (k : Nat) : Bool :=
  (List.range g.size).all fun x =>
    decide (rank g x ≤ k) && (out g x).all fun e =>
      decide (e.1 < g.size ∧ rank g e.1 = rank g x + 1)

theorem bounded {g : Graph} {k x y : Nat} {p : Path}
    (hl : layered g k = true) (hx : x < g.size) (hw : Walk g x p y) :
    rank g x + p.length ≤ k := by
  simp only [layered, List.all_eq_true, List.mem_range, Bool.and_eq_true,
             decide_eq_true_eq] at hl
  induction hw with
  | nil x => simpa using (hl x hx).1
  | @step x y e p he hw ih =>
    obtain ⟨hv,hr⟩ := (hl x hx).2 e he
    have h := ih hv
    rw [List.length_cons]
    omega

-- Supply a candidate per target. Its method of discovery is irrelevant
-- to soundness: every occupied cell is a certified rising walk.
abbrev Candidate (g : Graph) (x : Nat) :=
  {z : Nat × Path // Walk g x z.2 z.1 ∧ Rising z.2}
abbrev Table (g : Graph) (x : Nat) := Array (Option (Candidate g x))

def collect (g : Graph) (x : Nat) : Nat → Nat → Path → Table g x → Table g x
  | fuel, u, p, t =>
    if h : (rises p && valid g x u p) = true then
      let hp := (Bool.and_eq_true _ _).mp h
      let c : Candidate g x := ⟨(u,p),valid_sound hp.2,(rises_iff p).mp hp.1⟩
      let t' := t.setIfInBounds u (some c)
      match fuel with
      | 0 => t'
      | k+1 => (out g u).foldl (fun tab e => collect g x k e.1 (p ++ [e]) tab) t'
    else t
termination_by fuel _ _ _ => fuel

def lookup {g : Graph} {x : Nat} (t : Table g x) (y : Nat) := t.getD y none

def accepts {g : Graph} {x : Nat} (t : Table g x) (y : Nat) (p : Path) : Bool :=
  match lookup t y with
  | none => false
  | some c =>
    c.val.1 == y && (c.val.2 == p || (!rises p && earlier c.val.2 p))

theorem accepted {g : Graph} {x y : Nat} {p : Path} {t : Table g x}
    (h : accepts t y p = true) :
    ∃ c, lookup t y = some c ∧ c.val.1 = y ∧
       (c.val.2 = p ∨ (¬ Rising p ∧ Before c.val.2 p)) := by
  unfold accepts at h
  cases he : lookup t y with
  | none => simp [he] at h
  | some c =>
    simp only [he, Bool.and_eq_true, Bool.or_eq_true, beq_iff_eq, Bool.not_eq_true'] at h
    refine ⟨c,rfl,h.1,?_⟩
    rcases h.2 with h1 | ⟨h2,h3⟩
    · exact .inl h1
    · refine .inr ⟨?_,earlier_sound _ _ h3⟩
      rw [← rises_iff, h2]
      decide

-- Check all continuations, including stopping at the present vertex.
def scan (g : Graph) (f : Nat → Path → Bool) : Nat → Nat → Path → Bool
  | 0, u, rev => f u rev.reverse
  | k+1, u, rev => f u rev.reverse &&
    (out g u).all fun e => scan g f k e.1 (e :: rev)

theorem scan_sound {g : Graph} {f : Nat → Path → Bool} {k x y : Nat} {p rev : Path}
    (hw : Walk g x p y) (hcap : p.length ≤ k)
    (h : scan g f k x rev = true) : f y (rev.reverse ++ p) = true := by
  induction hw generalizing k rev with
  | nil x =>
    cases k with
    | zero => simpa [scan] using h
    | succ k =>
      simp only [scan, Bool.and_eq_true] at h
      simpa using h.1
  | @step x y e p he hw ih =>
    cases k with
    | zero => simp at hcap
    | succ k =>
      simp only [scan, Bool.and_eq_true, List.all_eq_true] at h
      simp only [List.length_cons, Nat.succ_le_succ_iff] at hcap
      simpa [List.reverse_cons] using ih hcap (h.2 e he)

def check (g : Graph) (k : Nat) : Bool :=
  layered g k && (List.range g.size).all fun x =>
    let t := collect g x k x [] (Array.replicate g.size none)
    scan g (accepts t) k x []

theorem sound {g : Graph} {k : Nat} (h : check g k = true) : EL g := by
  simp only [check, Bool.and_eq_true, List.all_eq_true, List.mem_range] at h
  intro x y hx reach
  let t := collect g x k x [] (Array.replicate g.size none)
  have every (p : Path) (hp : Walk g x p y) : accepts t y p = true := by
    have hbound := bounded h.1 hx hp
    have hlen : p.length ≤ k := by omega
    have hs : scan g (accepts t) k x [] = true := h.2 x hx
    simpa using scan_sound hp hlen hs
  obtain ⟨p,hp⟩ := reach
  obtain ⟨c,hc,hy,_⟩ := accepted (every p hp)
  refine ⟨c.val.2, hy ▸ c.property.1, c.property.2, ?_⟩
  intro q hq
  obtain ⟨d,hd,_,hcases⟩ := accepted (every q hq)
  rw [hc] at hd
  cases Option.some.inj hd
  rcases hcases with hq' | ⟨hnot,hlt⟩
  · exact ⟨fun _ => hq'.symm,fun ne => False.elim (ne hq'.symm)⟩
  · exact ⟨fun hr => False.elim (hnot hr),fun _ => hlt⟩

end ELCheck
#print axioms ELCheck.sound
