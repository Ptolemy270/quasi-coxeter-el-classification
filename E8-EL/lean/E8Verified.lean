import CaseE8a2
import CaseE8a3
import CaseE8a4
import CaseE8a5
import CaseE8a6
import CaseE8a7
import CaseE8a8
open ELCheck
namespace E8Verified
def Positive (raw : String) (n m : Nat) :=
  (parse raw).size = n ∧ edgeCount (parse raw) = m ∧ encode (parse raw) = raw ∧ EL (parse raw)

theorem all_graphs :
    Positive CaseE8a2.raw 38896 315520 ∧
    Positive CaseE8a3.raw 46305 385560 ∧
    Positive CaseE8a4.raw 46475 390390 ∧
    Positive CaseE8a5.raw 52003 444360 ∧
    Positive CaseE8a6.raw 64827 576240 ∧
    Positive CaseE8a7.raw 67200 601200 ∧
    (¬ ∃ L : Bridge.Labels, Bridge.LocalEL CaseE8a8.graph L) ∧
    (¬ ∃ L : Bridge.Labels, Bridge.TwoLevels CaseE8a8.graph L) :=
  ⟨CaseE8a2.result, CaseE8a3.result, CaseE8a4.result, CaseE8a5.result,
    CaseE8a6.result, CaseE8a7.result, CaseE8a8.noLocalEL, CaseE8a8.noTwoLevels⟩

#print axioms all_graphs
end E8Verified
