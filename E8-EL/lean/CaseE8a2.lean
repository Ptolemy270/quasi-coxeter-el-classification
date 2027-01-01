import ReadData
open ELCheck
namespace CaseE8a2
def raw : String := include_str "E8a2.graph"
theorem nativeCheck : audit raw 38896 315520 = true := by native_decide
theorem result : (parse raw).size = 38896 ∧ edgeCount (parse raw) = 315520 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a2
