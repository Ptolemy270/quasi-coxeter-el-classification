import ReadData
open ELCheck
namespace CaseE7a4
def raw : String := include_str "E7a4.graph"
theorem nativeCheck : audit raw 8192 59904 = true := by native_decide
theorem result : (parse raw).size = 8192 ∧ edgeCount (parse raw) = 59904 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE7a4
