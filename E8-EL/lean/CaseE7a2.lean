import ReadData
open ELCheck
namespace CaseE7a2
def raw : String := include_str "E7a2.graph"
theorem nativeCheck : audit raw 5700 38475 = true := by native_decide
theorem result : (parse raw).size = 5700 ∧ edgeCount (parse raw) = 38475 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE7a2
