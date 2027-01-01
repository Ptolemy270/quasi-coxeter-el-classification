import ReadData
open ELCheck
namespace CaseE8a7
def raw : String := include_str "E8a7.graph"
theorem nativeCheck : audit raw 67200 601200 = true := by native_decide
theorem result : (parse raw).size = 67200 ∧ edgeCount (parse raw) = 601200 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a7
