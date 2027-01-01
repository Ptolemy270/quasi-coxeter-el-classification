import ReadData
open ELCheck
namespace CaseE7a3
def raw : String := include_str "E7a3.graph"
theorem nativeCheck : audit raw 6688 46816 = true := by native_decide
theorem result : (parse raw).size = 6688 ∧ edgeCount (parse raw) = 46816 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE7a3
