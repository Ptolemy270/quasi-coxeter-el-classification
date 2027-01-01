import ReadData
open ELCheck
namespace CaseE8a5
def raw : String := include_str "E8a5.graph"
theorem nativeCheck : audit raw 52003 444360 = true := by native_decide
theorem result : (parse raw).size = 52003 ∧ edgeCount (parse raw) = 444360 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a5
