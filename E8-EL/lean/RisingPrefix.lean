import ELCheck
/- Exhausting rising prefixes and their one-edge extensions is sufficient.
All candidate paths carry proofs of validity and strict increase. -/
namespace ELCheck

theorem stepRight {g : Graph} {x u : Nat} {p : Path} {e : Edge}
    (h : Walk g x p u) (he : e ∈ out g u) : Walk g x (p ++ [e]) e.1 := by
  induction h with
  | nil u => exact .step he (.nil _)
  | step ha _ ih => exact .step ha (ih he)

theorem splitRight {g : Graph} {x y : Nat} {p : Path} (h : Walk g x p y) :
    (x = y ∧ p = []) ∨
    ∃ (q : Path) (e : Edge) (u : Nat), Walk g x q u ∧ e ∈ out g u ∧ y = e.1 ∧ p = q ++ [e] := by
  induction h with
  | nil => exact .inl ⟨rfl,rfl⟩
  | @step x y e p he hw ih =>
    right
    rcases ih with ⟨rfl,rfl⟩ | ⟨q,f,u,hq,hf,rfl,rfl⟩
    · exact ⟨[],e,x,.nil _,he,rfl,rfl⟩
    · exact ⟨e::q,f,u,.step he hq,hf,rfl,rfl⟩

theorem earlier_add (a b : Path) (e : Edge) (h : earlier a b = true) :
    earlier (a ++ [e]) (b ++ [e]) = true := by
  induction a generalizing b with
  | nil => simp [earlier] at h
  | cons x a ih =>
    cases b with
    | nil => simp [earlier] at h
    | cons y b =>
      simp only [earlier, List.cons_append, Bool.or_eq_true, Bool.and_eq_true] at h ⊢
      exact h.imp id (fun ⟨h1,h2⟩ => ⟨h1,ih b h2⟩)

theorem earlier_trans (a b c : Path) (h : earlier a b = true) (k : earlier b c = true) :
    earlier a c = true := by
  induction a generalizing b c with
  | nil => simp [earlier] at h
  | cons x a ih =>
    cases b with
    | nil => simp [earlier] at h
    | cons y b =>
      cases c with
      | nil => simp [earlier] at k
      | cons z c =>
        simp only [earlier, Bool.or_eq_true, Bool.and_eq_true, decide_eq_true_eq, beq_iff_eq] at h k ⊢
        rcases h with h | ⟨h,h'⟩ <;> rcases k with k | ⟨k,k'⟩
        · exact .inl (Nat.lt_trans h k)
        · exact .inl (by omega)
        · exact .inl (by omega)
        · exact .inr ⟨h.trans k,ih b c h' k'⟩

theorem upAppend {p : Path} {e : Edge} (h : Rising p)
    (s : p.all (fun a => decide (a.2 < e.2)) = true) : Rising (p ++ [e]) := by
  simp only [List.all_eq_true, decide_eq_true_eq] at s
  simpa [Rising,List.pairwise_append] using And.intro h s

def gather (g : Graph) (x : Nat) (fuel u : Nat) (p : Path)
    (hw : Walk g x p u) (hr : Rising p) (t : Table g x) : Table g x :=
  let c : Candidate g x := ⟨(u,p),hw,hr⟩
  let t' := t.setIfInBounds u (some c)
  match fuel with
  | 0 => t'
  | k+1 => (out g u).attach.foldl (fun tab e =>
      if h : p.all (fun a => decide (a.2 < e.val.2)) = true then
        gather g x k e.val.1 (p ++ [e.val]) (stepRight hw e.property) (upAppend hr h) tab
      else tab) t'
termination_by fuel

def traverse (g : Graph) (f : Nat → Path → Bool) : Nat → Nat → Path → Bool
  | 0, u, p => f u p
  | k+1, u, p => f u p && (!rises p || (out g u).all fun e =>
      traverse g f k e.1 (p ++ [e]))

theorem tested {g : Graph} {f : Nat → Path → Bool} {k u : Nat} {p : Path}
    (ht : traverse g f k u p = true) : f u p = true := by
  cases k with
  | zero => exact ht
  | succ k => exact (Bool.and_eq_true _ _ |>.mp ht).1

theorem extend_tested {g : Graph} {f : Nat → Path → Bool} {k u : Nat} {p : Path} {e : Edge}
    (ht : traverse g f (k+1) u p = true) (hr : Rising p) (he : e ∈ out g u) :
    traverse g f k e.1 (p ++ [e]) = true := by
  have hh := (rises_iff p).mpr hr
  simp only [traverse,hh,Bool.not_true, Bool.false_or,Bool.and_eq_true,List.all_eq_true] at ht
  exact ht.2 e he

theorem last_tested {g : Graph} {f : Nat → Path → Bool} {k x u : Nat} {p pref : Path}
    {e : Edge} (hw : Walk g x p u) (hr : Rising (pref ++ p))
    (ht : traverse g f k x pref = true) (hk : p.length < k) (he : e ∈ out g u) :
    f e.1 ((pref ++ p) ++ [e]) = true := by
  induction hw generalizing pref k with
  | nil x =>
    cases k with
    | zero => omega
    | succ k =>
      simp only [List.append_nil] at hr ⊢
      exact tested (extend_tested ht hr he)
  | @step x y a q ha _ ih =>
    cases k with
    | zero => omega
    | succ k =>
      have hp : Rising pref := (List.pairwise_append.mp hr).1
      have hs := extend_tested ht hp ha
      have hq : Rising ((pref ++ [a]) ++ q) := by simpa using hr
      simp only [List.length_cons, Nat.succ_lt_succ_iff] at hk
      simpa using ih hq hs hk he

def Wins (g : Graph) (x : Nat) (t : Table g x) (y : Nat) (p : Path) : Prop :=
  ∃ c, lookup t y = some c ∧ c.val.1 = y ∧
       (c.val.2 = p ∨ (¬ Rising p ∧ earlier c.val.2 p = true))

theorem wins_accepts {g : Graph} {x y : Nat} {t : Table g x} {p : Path}
    (h : accepts t y p = true) : Wins g x t y p := by
  unfold accepts at h
  cases he : lookup t y with
  | none => simp [he] at h
  | some c =>
    simp only [he, Bool.and_eq_true, Bool.or_eq_true, beq_iff_eq, Bool.not_eq_true'] at h
    refine ⟨c,he,h.1,?_⟩
    rcases h.2 with h1 | ⟨h2,h3⟩
    · exact .inl h1
    · refine .inr ⟨?_,h3⟩
      rw [← rises_iff, h2]
      decide

theorem allWins {g : Graph} {x : Nat} {k : Nat} {t : Table g x}
    (hl : layered g k = true) (hx : x < g.size)
    (ht : traverse g (accepts t) k x [] = true)
    {y : Nat} {p : Path} (hw : Walk g x p y) : Wins g x t y p := by
  rcases splitRight hw with ⟨rfl,rfl⟩ | ⟨q,e,u,hq,he,rfl,rfl⟩
  · exact wins_accepts (tested ht)
  · have sub : Wins g x t u q := allWins hl hx ht hq
    obtain ⟨c,hlook,hy,hgood⟩ := sub
    have wc : Walk g x c.val.2 u := hy ▸ c.property.1
    have cap := bounded hl hx (stepRight wc he)
    rw [List.length_append,List.length_singleton] at cap
    have ht' : accepts t e.1 (c.val.2 ++ [e]) = true := by
      have hr : Rising ([] ++ c.val.2) := c.property.2
      exact last_tested wc hr ht (by omega) he
    obtain ⟨d,hd,hdend,hdgood⟩ := wins_accepts ht'
    refine ⟨d,hd,hdend,?_⟩
    rcases hgood with eq | ⟨hn,hb⟩
    · rw [eq] at hdgood
      exact hdgood
    · refine .inr ⟨fun h => hn (List.pairwise_append.mp h).1,?_⟩
      have h' := earlier_add _ _ e hb
      rcases hdgood with eq | ⟨_,hlt⟩
      · rw [eq]; exact h'
      · exact earlier_trans _ _ _ hlt h'
termination_by p.length
decreasing_by simp_all only [List.length_append, List.length_singleton] <;> omega

def fast (g : Graph) (k : Nat) : Bool :=
  layered g k && (List.range g.size).all fun x =>
    let t := gather g x k x [] (.nil x) (by simp [Rising]) (Array.replicate g.size none)
    traverse g (accepts t) k x []

theorem fast_sound {g : Graph} {k : Nat} (h : fast g k = true) : EL g := by
  simp only [fast, Bool.and_eq_true, List.all_eq_true, List.mem_range] at h
  intro x y hx reach
  let t := gather g x k x [] (.nil x) (by simp [Rising]) (Array.replicate g.size none)
  have ht : traverse g (accepts t) k x [] = true := h.2 x hx
  obtain ⟨p,hp⟩ := reach
  obtain ⟨c,hc,hy,_⟩ := allWins h.1 hx ht hp
  refine ⟨c.val.2, hy ▸ c.property.1, c.property.2, ?_⟩
  intro q hq
  obtain ⟨d,hd,_,hcases⟩ := allWins h.1 hx ht hq
  rw [hc] at hd
  cases Option.some.inj hd
  rcases hcases with eq | ⟨hn,hlt⟩
  · exact ⟨fun _ => eq.symm, fun ne => False.elim (ne eq.symm)⟩
  · exact ⟨fun hr => False.elim (hn hr), fun _ => earlier_sound _ _ hlt⟩

end ELCheck
#print axioms ELCheck.fast_sound
