import Refute

/- Strict reader for the E8(a8) fixed-width files from emit_dag.py and
   emit_local.py. This is the wire format of this instance, not an extra
   hypothesis of Refute.check_sound. All offsets and IDs are zero-based. -/
namespace Refute
namespace Wire

def atoms := 120
def rules := 259200
def generators := 4
def words := 77760
def links := 86712
def nodes := 22578

-- Compare the little-endian re-encoding directly with the source slice.
-- This avoids allocating a second copy of the large arrays.
def matchesLE (b : ByteArray) (i v : Nat) : Nat → Bool
  | 0 => v == 0
  | d+1 => b[i]? == some (UInt8.ofNat (33 + v % 64)) &&
            matchesLE b (i+1) (v / 64) d

def digits (b : ByteArray) (i : Nat) : Nat → Option Nat
  | 0 => some 0
  | d+1 => do
    let x ← b[i]?
    guard (33 ≤ x.toNat ∧ x.toNat ≤ 96)
    return x.toNat - 33 + 64 * (← digits b (i+1) d)

def field (b : ByteArray) (i width bound : Nat) : Option Nat := do
  let v ← digits b i width
  guard (v < bound)
  guard (matchesLE b i v width)
  return v

def table (b : ByteArray) (count width : Nat)
    (read : ByteArray → Nat → Option α) : Option (Array α) := do
  guard (b.size = count * width)
  let mut values := Array.emptyWithCapacity count
  for i in [0:count] do
    values := values.push (← read b (i*width))
  return values

-- 3 atom IDs, length, up to 8 sorted side atoms, then zero padding.
def ruleAt (b : ByteArray) (k : Nat) : Option Rule := do
  let a ← field b k 2 atoms
  let c ← field b (k+2) 2 atoms
  let t ← field b (k+4) 2 atoms
  let size ← field b (k+6) 1 9
  guard (a ≤ c ∧ t ≠ a ∧ t ≠ c)
  guard (size = 4 ∨ size = 6 ∨ size = 8)
  let mut need : List Nat := []
  let mut next := 0
  for j in [0:size] do
    let x ← field b (k+7+2*j) 2 atoms
    guard (next ≤ x ∧ x ≠ a ∧ x ≠ c ∧ x ≠ t)
    next := x+1
    need := x :: need
  guard (matchesLE b (k+7+2*size) 0 (2*(8-size)))
  return ⟨a,c,t,need.reverse⟩

def arrayAt (b : ByteArray) (k n width bound : Nat) : Option (Array Nat) := do
  let mut out := Array.emptyWithCapacity n
  for j in [0:n] do
    out := out.push (← field b (k+j*width) width bound)
  return out

def mapAt (b : ByteArray) (k : Nat) : Option MapInfo := do
  let perm ← arrayAt b k atoms 2 atoms
  let target ← arrayAt b (k+2*atoms) rules 3 rules
  return ⟨perm,target⟩

def wordAt (b : ByteArray) (k : Nat) : Option (List Nat) := do
  let n ← field b k 1 25
  let ids ← arrayAt b (k+1) n 1 generators
  guard (matchesLE b (k+1+n) 0 (24-n))
  return ids.toList

def linkAt (book : Array (List Nat)) (b : ByteArray) (k : Nat) : Option Branch := do
  let child ← field b k 3 nodes
  let idx ← field b (k+3) 3 words
  let word ← book[idx]?
  return ⟨child,word⟩

def nodeAt (b : ByteArray) (k : Nat) : Option Node := do
  let mask ← field b k 20 (2^atoms)
  let kind ← field b (k+20) 1 2
  -- Code 0 is unused, 1..rules refers to a rule, the rest to a link.
  let codes ← arrayAt b (k+21) atoms 4 (1+rules+links)
  return ⟨mask,kind == 1,codes⟩

def coneAt (b : ByteArray) (k : Nat) : Option (Nat × Nat × Nat) := do
  let z ← field b k 3 74893
  let a ← field b (k+3) 3 3361
  let c ← field b (k+6) 3 3361
  guard (a ≠ c)
  -- A rank-three cone at the bottom or a rank-four cone above an atom.
  guard ((3361 ≤ z ∧ z < 27121 ∧ 1 ≤ a ∧ a ≤ atoms ∧ 1 ≤ c ∧ c ≤ atoms) ∨
         (27121 ≤ z ∧ atoms < a ∧ atoms < c))
  return (z,a,c)

def readRules (s : String) : Option Rules :=
  table s.toUTF8 rules 23 ruleAt

def readCones (s : String) : Option (Array (Nat × Nat × Nat)) :=
  table s.toUTF8 rules 9 coneAt

def readProof (gs ws ls ns : String) : Option ProofData := do
  let maps ← table gs.toUTF8 generators (2*atoms+3*rules) mapAt
  let book ← table ws.toUTF8 words 25 wordAt
  let steps ← table ls.toUTF8 links 6 (linkAt book)
  let rows ← table ns.toUTF8 nodes (21+4*atoms) nodeAt
  return ⟨maps,steps,rows⟩

end Wire
end Refute
#print axioms Refute.Wire.readProof

