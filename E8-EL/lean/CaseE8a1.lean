import ReadData
open ELCheck
namespace CaseE8a1
def raw : String := include_str "E8a1.graph"
theorem nativeCheck : audit raw 33592 266304 = true := by native_decide
theorem result : (parse raw).size = 33592 ∧ edgeCount (parse raw) = 266304 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a1
