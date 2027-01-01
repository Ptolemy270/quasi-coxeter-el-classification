import NoOrder
import Bridge

open Bridge
namespace CaseE8a8

def downText : String := include_str "lower.graph"
def witnessText : String := include_str "cones.cert"
def readDown (s : String) : Graph :=
  (((s.splitOn "\n").filter (fun l => !l.isEmpty)).map fun l =>
    ((l.splitOn " ").drop 1).map fun a => a.toNat?.getD 0).toArray
def reencode (g : Graph) : String := String.intercalate "\n"
  ((List.range g.size).map fun i =>
   String.intercalate " " ((i :: lower g i).map toString)) ++ "\n"

def graph := readDown downText
def count (G : Graph) := G.foldl (fun n row => n + row.length) 0
def cones : Array Witness :=
  ((Refute.Wire.readCones witnessText).getD #[]).map fun (z,a,b) => ⟨z,a,b⟩

-- Downward lists use the published numbering by rank. This is only
-- a truncation: the many vertices of the last rank are all allowed.
def level (i : Nat) : Nat :=
  if i == 0 then 0 else if i ≤ 120 then 1 else if i ≤ 3360 then 2
  else if i ≤ 27120 then 3 else 4

def downShape (G : Graph) : Bool := Id.run do
  if G.size != 74893 then return false
  let mut covered := Array.replicate 27121 false
  for i in [0:G.size] do
    let down := lower G i
    if down.isEmpty != (i == 0) then return false
    let mut next := 0
    for j in down do
      if j < next || j ≥ i || level j + 1 != level i then return false
      covered := covered.setIfInBounds j true
      next := j+1
  return covered.all id

theorem nativeCheck :
    (graph.size == 74893 && count graph == 491520 && reencode graph == downText &&
      cones.size == 259200 && downShape graph && certOK graph NoOrder.input cones) = true := by native_decide

theorem noNecessary : ¬ ∃ L : Labels, Necessary graph L := by
  have check := nativeCheck
  simp only [Bool.and_eq_true] at check
  rintro ⟨L,hL⟩
  exact NoOrder.result.2 ⟨ord L,construct_order check.2 hL⟩

theorem noLocalEL : ¬ ∃ L : Labels, LocalEL graph L := by
  rintro ⟨L,hL⟩
  exact noNecessary ⟨L,el_necessary hL⟩

theorem noTwoLevels : ¬ ∃ L : Labels, TwoLevels graph L := by
  rintro ⟨L,hL⟩
  exact noNecessary ⟨L,order_necessary hL⟩

theorem result :
    graph.size = 74893 ∧ count graph = 491520 ∧ reencode graph = downText ∧
    (¬ ∃ L : Labels, LocalEL graph L) ∧ (¬ ∃ L : Labels, TwoLevels graph L) := by
  have check := nativeCheck
  simp only [Bool.and_eq_true,beq_iff_eq] at check
  exact ⟨check.1.1.1.1.1,check.1.1.1.1.2,check.1.1.1.2,noLocalEL,noTwoLevels⟩

#print axioms result
end CaseE8a8
