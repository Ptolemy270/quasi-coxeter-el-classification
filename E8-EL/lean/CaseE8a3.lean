import ReadData
open ELCheck
namespace CaseE8a3
def raw : String := include_str "E8a3.graph"
theorem nativeCheck : audit raw 46305 385560 = true := by native_decide
theorem result : (parse raw).size = 46305 ∧ edgeCount (parse raw) = 385560 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a3
