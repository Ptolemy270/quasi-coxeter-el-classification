import ReadData
open ELCheck
namespace CaseE8a0
def raw : String := include_str "E8a0.graph"
theorem nativeCheck : audit raw 25080 188100 = true := by native_decide
theorem result : (parse raw).size = 25080 ∧ edgeCount (parse raw) = 188100 ∧
    encode (parse raw) = raw ∧ EL (parse raw) :=
  verified nativeCheck
#print axioms result
end CaseE8a0
