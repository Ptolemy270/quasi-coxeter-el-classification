import AllVerified
import CaseF4
import CaseOrbits
open E8Verified
namespace Extended

theorem all_checks :
    CaseF4.Verified CaseF4.raw ∧
    CaseOrbits.Verified CaseOrbits.raw CaseOrbits.cert ∧
    Positive CaseE7.raw 4160 26208 ∧
    Positive CaseE7a1.raw 5280 35112 ∧
    Positive CaseE7a2.raw 5700 38475 ∧
    Positive CaseE7a3.raw 6688 46816 ∧
    Positive CaseE7a4.raw 8192 59904 ∧
    Positive CaseE8a0.raw 25080 188100 ∧
    Positive CaseE8a1.raw 33592 266304 ∧
    Positive CaseE8a2.raw 38896 315520 ∧
    Positive CaseE8a3.raw 46305 385560 ∧
    Positive CaseE8a4.raw 46475 390390 ∧
    Positive CaseE8a5.raw 52003 444360 ∧
    Positive CaseE8a6.raw 64827 576240 ∧
    Positive CaseE8a7.raw 67200 601200 ∧
    (¬ ∃ L : Bridge.Labels, Bridge.LocalEL CaseE8a8.graph L) ∧
    (¬ ∃ L : Bridge.Labels, Bridge.TwoLevels CaseE8a8.graph L) :=
  ⟨CaseF4.result, CaseOrbits.result, AllVerified.all_graphs⟩

#print axioms all_checks
end Extended
