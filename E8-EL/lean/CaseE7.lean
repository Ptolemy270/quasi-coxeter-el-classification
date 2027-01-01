import ReadData
open ELCheck
namespace CaseE7
def raw : String := include_str "E7.graph"
theorem nativeCheck : audit raw 4160 26208 = true := by native_decide
theorem result : (parse raw).size = 4160 ∧ edgeCount (parse raw) = 26208 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE7
