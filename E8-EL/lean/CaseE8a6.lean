import ReadData
open ELCheck
namespace CaseE8a6
def raw : String := include_str "E8a6.graph"
theorem nativeCheck : audit raw 64827 576240 = true := by native_decide
theorem result : (parse raw).size = 64827 ∧ edgeCount (parse raw) = 576240 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a6
