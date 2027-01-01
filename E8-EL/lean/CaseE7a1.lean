import ReadData
open ELCheck
namespace CaseE7a1
def raw : String := include_str "E7a1.graph"
theorem nativeCheck : audit raw 5280 35112 = true := by native_decide
theorem result : (parse raw).size = 5280 ∧ edgeCount (parse raw) = 35112 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE7a1
