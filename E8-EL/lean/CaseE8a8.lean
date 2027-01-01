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
  let b := witnessText.toUTF8
  Refute.make (b.size / 9) fun i =>
    ⟨Refute.natAt b (9*i) 3,Refute.natAt b (9*i+3) 3,Refute.natAt b (9*i+6) 3⟩

theorem nativeCheck :
    (graph.size == 74893 && count graph == 491520 && reencode graph == downText &&
      cones.size == 259200 && certOK graph NoOrder.input cones) = true := by native_decide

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
  exact ⟨check.1.1.1.1,check.1.1.1.2,check.1.1.2,noLocalEL,noTwoLevels⟩

#print axioms result
end CaseE8a8
