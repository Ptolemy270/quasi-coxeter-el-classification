import ReadData
open ELCheck
namespace CaseE8a4
def raw : String := include_str "E8a4.graph"
theorem nativeCheck : audit raw 46475 390390 = true := by native_decide
theorem result : (parse raw).size = 46475 ∧ edgeCount (parse raw) = 390390 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a4
