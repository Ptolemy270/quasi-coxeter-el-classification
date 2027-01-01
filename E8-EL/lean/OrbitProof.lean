/- Integer chains in sparse presentation. Equality of chains means equality
   of all evaluations against integer functions, in particular every
   coordinate test. A column is given by its ordered list of deletions.
   No group assumptions or numerical linear algebra enter this file. -/
namespace OrbitProof
abbrev Chain := List (Nat × Int)
abbrev Test := Nat → Int
abbrev Matrix := Array (List Nat)

def eval (u : Test) : Chain → Int
  | [] => 0
  | (i,a) :: c => a * u i + eval u c

def coefficient (i : Nat) : Chain → Int
  | [] => 0
  | (j,b) :: c => if j = i then b + coefficient i c else coefficient i c

def eraseIndex (i : Nat) : Chain → Chain
  | [] => []
  | (j,b) :: c => if j = i then eraseIndex i c else (j,b) :: eraseIndex i c

theorem split (i : Nat) (u : Test) (c : Chain) :
    eval u c = coefficient i c * u i + eval u (eraseIndex i c) := by
  induction c with
  | nil => simp [eval, coefficient, eraseIndex]
  | cons t c ih =>
    rcases t with ⟨j,b⟩
    by_cases h : j = i
    · subst j
      simp only [eval, coefficient, eraseIndex, ite_true, Int.add_mul]
      omega
    · simp only [eval, coefficient, eraseIndex, ite_eq_right h]
      omega

def cancel : Nat → Chain → Bool
  | 0, c => c.isEmpty
  | _+1, [] => true
  | n+1, (i,a) :: c =>
      (a + coefficient i c == 0) && cancel n (eraseIndex i c)

theorem cancel_sound {n : Nat} {c : Chain} (h : cancel n c = true) (u : Test) :
    eval u c = 0 := by
  induction n generalizing c with
  | zero =>
    cases c <;> simp_all [cancel, eval]
  | succ n ih =>
    cases c with
    | nil => rfl
    | cons t c =>
      rcases t with ⟨i,a⟩
      simp only [cancel, Bool.and_eq_true, beq_iff_eq] at h
      rw [split i u, coefficient, eraseIndex, ite_eq_left rfl, ite_eq_left rfl,
          h.1, Int.zero_mul, Int.zero_add]
      exact ih h.2

def column : List Nat → Int → Chain
  | [], _ => []
  | i :: t, a => (i,a) :: column t (-a)

def boundary (D : Matrix) : Chain → Chain
  | [] => []
  | (j,a) :: c => column (D.getD j []) a ++ boundary D c

def alt (u : Test) : List Nat → Int
  | [] => 0
  | i :: t => u i - alt u t

theorem append_eval (u : Test) (a b : Chain) :
    eval u (a ++ b) = eval u a + eval u b := by
  induction a with
  | nil => simp [eval]
  | cons t a ih =>
    rcases t with ⟨i,b⟩
    simp only [List.cons_append, eval, ih, Int.add_assoc]

theorem column_eval (u : Test) (t : List Nat) (a : Int) :
    eval u (column t a) = a * alt u t := by
  induction t generalizing a with
  | nil => simp [column, eval, alt]
  | cons i t ih =>
    simp only [column, eval, ih, alt, Int.mul_add, Int.neg_mul, Int.mul_neg, Int.sub_eq_add_neg]

def coboundary (D : Matrix) (u : Test) : Test := fun j => alt u (D.getD j [])

theorem transpose (D : Matrix) (u : Test) (c : Chain) :
    eval u (boundary D c) = eval (coboundary D u) c := by
  induction c with
  | nil => rfl
  | cons t c ih =>
    rcases t with ⟨j,a⟩
    rw [boundary, append_eval, column_eval, ih]
    rfl

theorem vanish {D : Matrix} {u : Test} (h : ∀ t ∈ D.toList, alt u t = 0)
    (c : Chain) : eval u (boundary D c) = 0 := by
  rw [transpose]
  induction c with
  | nil => rfl
  | cons t c ih =>
    rcases t with ⟨j,a⟩
    have hz : coboundary D u j = 0 := by
      unfold coboundary
      by_cases hj : j < D.size
      · rw [Array.getD, dite_eq_left hj]
        exact h _ (by simp)
      · simp [Array.getD, hj, alt]
    rw [eval, hz, ih, Int.mul_zero, Int.zero_add]

/-- All columns of D5 have zero D4-boundary. -/
def complexCheck (D4 D5 : Matrix) : Bool :=
  D5.toList.all fun t =>
    let c := boundary D4 (column t 1)
    cancel c.length c

theorem square {D4 D5 : Matrix} (h : complexCheck D4 D5 = true)
    (y : Chain) (u : Test) :
    eval u (boundary D4 (boundary D5 y)) = 0 := by
  rw [transpose]
  apply vanish
  intro t ht
  simp only [complexCheck, List.all_eq_true] at h
  have hx := cancel_sound (h t ht) u
  rwa [transpose, column_eval, Int.one_mul] at hx

def check (D4 D5 : Matrix) (z : Chain) (u : Test) : Bool :=
  complexCheck D4 D5 &&
  cancel (boundary D4 z).length (boundary D4 z) &&
  D5.toList.all (fun t => alt u t == 0) && (eval u z == 12)

/-- No nonzero integer multiple of z is the boundary of any integer chain.
    A rational filling would give such a multiple by clearing denominators. -/
def Witness (D4 D5 : Matrix) (z : Chain) (u : Test) : Prop :=
  (∀ y v, eval v (boundary D4 (boundary D5 y)) = 0) ∧
  (∀ v, eval v (boundary D4 z) = 0) ∧
  (∀ y, eval u (boundary D5 y) = 0) ∧
  eval u z = 12 ∧
  (∀ m : Int, m ≠ 0 → ∀ y : Chain,
    ¬ ∀ v : Test, eval v (boundary D5 y) = m * eval v z)

theorem sound {D4 D5 : Matrix} {z : Chain} {u : Test}
    (h : check D4 D5 z u = true) : Witness D4 D5 z u := by
  simp only [check, Bool.and_eq_true, List.all_eq_true, beq_iff_eq] at h
  have hv := vanish (D := D5) (u := u) h.1.2
  refine ⟨square h.1.1.1, cancel_sound h.1.1.2, hv, h.2, ?_⟩
  intro m hm y he
  have eq := he u
  rw [hv, h.2] at eq
  omega
end OrbitProof
