import ReadDAG
open Refute
namespace NoOrder
def raw : String := include_str "rules.cert"
def g : String := include_str "maps.cert"
def w : String := include_str "words.cert"
def l : String := include_str "links.cert"
def s : String := include_str "nodes.cert"

-- A failed parse maps to an empty object. The exact nonzero sizes
-- in nativeCheck reject it before any semantic check can succeed.
def input : Rules := (Wire.readRules raw).getD #[]
def proofData : ProofData := (Wire.readProof g w l s).getD ⟨#[],#[],#[]⟩

theorem nativeCheck : (input.size == 259200 && proofData.maps.size == 4 &&
    proofData.rows.size == 22578 && proofData.steps.size == 86712 &&
    check 120 input proofData) = true := by native_decide

theorem result : input.size = 259200 ∧ ¬ ∃ r : Ranks, Legal 120 input r := by
  have cert := nativeCheck
  simp only [Bool.and_eq_true,beq_iff_eq] at cert
  exact ⟨cert.1.1.1.1,check_sound cert.2⟩

#print axioms result
end NoOrder
