import OrbitProof
open OrbitProof
namespace CaseOrbits

def raw : String := include_str "Orbits.dat"
def cert : String := include_str "pair.txt"
def sizes := #[1,18,219,1950,8370,17037,16065,5670]

def readRow (s : String) := (s.splitOn " ").map (fun t => t.toNat?.getD 0)
def readMatrix (s : String) : Array Matrix :=
  let lines := ((s.splitOn "\n").filter (· != "")).map readRow
  ((List.range 8).map (fun d =>
    ((lines.filter (fun l => l.head? == some d)).map List.tail).toArray)).toArray

def writeMatrix (A : Array Matrix) : String :=
  let lines := (List.range 8).flatMap fun d =>
    (A.getD d #[]).toList.map (fun l => String.intercalate " " ((d :: l).map toString))
  String.intercalate "\n" lines ++ "\n"

def shape (A : Array Matrix) : Bool :=
  A.map Array.size == sizes && (List.range 8).all fun d =>
    (A.getD d #[]).all fun t => t.length == d && t.all fun i => decide (i < sizes.getD (d-1) 0)

def display (s : String) : Chain :=
  (((s.splitOn "\n").filter (· != "")).map fun t =>
    match t.splitOn " " with
    | [i,x] => (i.toNat?.getD 0, x.toInt?.getD 0)
    | _ => (0,0))
def encode (c : Chain) : String :=
  String.intercalate "\n" (c.map fun (i,x) => toString i ++ " " ++ toString x) ++ "\n"

def data (s : String) : Chain × Chain :=
  match s.splitOn "\n\n" with
  | [p,q] => (display p, display q)
  | _ => ([],[])
def valid (c : Chain) : Bool :=
  c.all (fun (i,a) => decide (i < 17037) && a != 0) &&
  (let v := (c.map Prod.fst).toArray
   v.zipIdx.all (fun (i,j) => j == 0 || decide (v.getD (j-1) 0 < i)))
def dense (v : Chain) : Array Int :=
  v.foldl (fun t (i,x) => t.setIfInBounds i x) (Array.replicate 17037 (0:Int))

@[noinline] def lookup (a : Array Int) (j : Nat) : Int := a.getD j 0

@[noinline] def checkDense (L R : Matrix) (z : Chain) (u : Array Int) : Bool :=
  check L R z (lookup u)

def D4 (s : String) := (readMatrix s).getD 5 #[]
def D5 (s : String) := (readMatrix s).getD 6 #[]
def properties (s p : String) : Bool :=
  let A := readMatrix s
  let (z,u) := data p
  shape A && writeMatrix A == s &&
  valid z && valid u && z.length == 42 && u.length == 4658 &&
  encode z ++ "\n" ++ encode u == p

def audit (s p : String) : Bool :=
  properties s p && checkDense (D4 s) (D5 s) (data p).1 (dense (data p).2)

def Verified (s p : String) : Prop :=
  properties s p = true ∧ Witness (D4 s) (D5 s) (data p).1 (lookup (dense (data p).2))

theorem verified {s p : String} (h : audit s p = true) : Verified s p := by
  simp only [audit, checkDense, Bool.and_eq_true] at h
  exact ⟨h.1, OrbitProof.sound h.2⟩

theorem nativeCheck : audit raw cert = true := by native_decide
theorem result : Verified raw cert := verified nativeCheck
#print axioms result
end CaseOrbits
