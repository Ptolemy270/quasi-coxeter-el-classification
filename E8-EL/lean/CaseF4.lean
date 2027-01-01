import ReadData
open ELCheck
namespace CaseF4

def raw : String := include_str "F4.graphs"
def files (s : String) : List String :=
  (s.splitOn "\n\n").map (fun v => if v.endsWith "\n" then v else v ++ "\n")
def sizes := [(20,45),(10,17),(10,17),(20,45),(105,360),(20,46),(20,46),
    (110,400),(128,480),(20,42),(20,42),(110,390),(110,390),(124,480),(100,320)]
def auditAll (s : String) : Bool :=
  let gs := files s
  gs.length == 15 && String.intercalate "\n" gs == s &&
    (gs.map (fun g => ((parse g).size, edgeCount (parse g))) == sizes) &&
    gs.all (fun g => audit g (parse g).size (edgeCount (parse g)))

def Verified (s : String) : Prop :=
  (files s).length = 15 ∧ String.intercalate "\n" (files s) = s ∧
    (files s).map (fun g => ((parse g).size, edgeCount (parse g))) = sizes ∧
    ∀ g ∈ files s, encode (parse g) = g ∧ EL (parse g)

theorem verified {s : String} (h : auditAll s = true) : Verified s := by
  simp only [auditAll, Bool.and_eq_true, List.all_eq_true, beq_iff_eq] at h
  refine ⟨h.1.1.1, h.1.1.2, h.1.2, ?_⟩
  intro g hg
  exact (ELCheck.verified (h.2 g hg)).2.2

theorem nativeCheck : auditAll raw = true := by native_decide
theorem result : Verified raw := verified nativeCheck
#print axioms result
end CaseF4
