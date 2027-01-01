import RisingPrefix
namespace ELCheck

def pairs : List Nat → List Edge
  | y :: a :: rest => (y,a) :: pairs rest
  | _ => []

def parseLine (s : String) : Nat × List Edge :=
  match (s.splitOn " ").map (fun w => w.toNat?.getD 0) with
  | [] => (0,[])
  | n :: rest => (n, pairs rest)

def parse (s : String) : Graph :=
  (((s.splitOn "\n").filter (fun l => !l.isEmpty)).map parseLine).toArray

def line (r : Nat × List Edge) : String :=
  String.intercalate " " (toString r.1 :: r.2.flatMap (fun e => [toString e.1,toString e.2]))

def encode (g : Graph) : String := String.intercalate "\n" (g.toList.map line) ++ "\n"
def edgeCount (g : Graph) := g.foldl (fun n r => n + r.2.length) 0
def audit (s : String) (vertices edges : Nat) : Bool :=
  let g := parse s
  g.size == vertices && edgeCount g == edges && encode g == s && fast g 8

theorem verified {s : String} {n m : Nat} (h : audit s n m = true) :
    (parse s).size = n ∧ edgeCount (parse s) = m ∧ encode (parse s) = s ∧ EL (parse s) := by
  simp only [audit, Bool.and_eq_true, beq_iff_eq] at h
  exact ⟨h.1.1.1,h.1.1.2,h.1.2,fast_sound h.2⟩

end ELCheck
#print axioms ELCheck.verified
