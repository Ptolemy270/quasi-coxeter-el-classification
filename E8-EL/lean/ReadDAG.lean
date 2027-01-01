import Refute
/- Fixed-width, little endian, six bits per printable character. The contents
of the rule table are mathematical input. Everything else is a proof hint. -/
namespace Refute

def natAt (b : ByteArray) (i : Nat) : Nat → Nat
  | 0 => 0
  | d+1 => (b[i]?.getD 33).toNat - 33 + 64 * natAt b (i+1) d

def make (size : Nat) (f : Nat → α) : Array α :=
  Array.ofFn (fun i : Fin size => f i.val)

def decodeRules (s : String) : Rules :=
  let b := s.toUTF8
  make (b.size / 23) fun i =>
    let k := 23*i
    ⟨natAt b k 2,natAt b (k+2) 2,natAt b (k+4) 2,
      (List.range (natAt b (k+6) 1)).map fun j => natAt b (k+7+2*j) 2⟩

def decodeMaps (n m : Nat) (s : String) : Maps :=
  let b := s.toUTF8
  let length := 2*n+3*m
  make (b.size / length) fun i =>
    let k := length*i
    ⟨make n (fun j => natAt b (k+2*j) 2),make m (fun j => natAt b (k+2*n+3*j) 3)⟩

def decodeSteps (ws ls : String) : Array Branch :=
  let w := ws.toUTF8
  let l := ls.toUTF8
  let words := make (w.size / 25) fun i =>
    (List.range (natAt w (i*25) 1)).map fun j => natAt w (i*25+1+j) 1
  make (l.size / 6) fun i =>
    ⟨natAt l (6*i) 3, words.getD (natAt l (6*i+3) 3) []⟩

def decodeNodes (n : Nat) (s : String) : Array Node :=
  let b := s.toUTF8
  let len := 21+4*n
  make (b.size / len) fun i =>
    let k := len*i
    ⟨natAt b k 20,natAt b (k+20) 1 == 1,make n fun j => natAt b (k+21+4*j) 4⟩

def decode (n m : Nat) (gs ws ls ns : String) : ProofData :=
  ⟨decodeMaps n m gs,decodeSteps ws ls,decodeNodes n ns⟩

end Refute
#print axioms Refute.decode
