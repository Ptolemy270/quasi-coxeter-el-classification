import ReadDAG
import ReadData
/- Small format and graph controls. Run with --lean. No certificate
   files are modified. A regression causes elaboration to fail. -/
namespace ReaderTests
open Refute.Wire

def zeros (n : Nat) := String.ofList (List.replicate n '!')
def row (s : String) := (table s.toUTF8 1 23 ruleAt).isSome
-- a=b=0, t=1, side set {2,3,4,5}, four unused slots
def good := "!!!!\"!%#!$!%!&!" ++ zeros 8
#guard row good
#guard !row (good ++ "?")
#guard !row (good.dropEnd 1).toString
#guard !row (" " ++ (good.drop 1).toString)
#guard !row ("a" ++ (good.drop 1).toString)
#guard !row ("Y\"" ++ (good.drop 2).toString)
#guard !row ("!!!!\"!*" ++ (good.drop 7).toString)
#guard !row ("!!!!\"!%#!#!%!&!" ++ zeros 8)
#guard !row ((good.dropEnd 1).toString ++ "\"")

def word (s : String) := (table s.toUTF8 1 25 wordAt).isSome
#guard word (zeros 25)
#guard word ("\"$" ++ zeros 23)
#guard !word ("\"%" ++ zeros 23)
#guard !word (":" ++ zeros 24)
#guard !word (zeros 24 ++ "\"")

-- Missing words must not default to the identity.
def link (s : String) := (table s.toUTF8 1 6 (linkAt #[[]])).isSome
#guard link "!!!!!!"
#guard !link "!!!\"!!"
#guard !link "!!!!"
#guard !link "SA&!!!"
#guard !link ("!!!" ++ "!" ++ String.singleton (Char.ofNat 96) ++ "3")

-- The following tests concern syntax. A row of zero codes is well
-- formed but fails the nonempty-domain requirement of Refute.rowOK.
#guard (field "X\"".toUTF8 0 2 atoms) == some 119
#guard (field "Y\"".toUTF8 0 2 atoms).isNone
#guard (field ("!3" ++ String.singleton (Char.ofNat 96)).toUTF8 0 3 rules).isNone
def node (s : String) := (table s.toUTF8 1 501 nodeAt).isSome
#guard node (zeros 501)
#guard !node (zeros 20 ++ "#" ++ zeros 480)
#guard !node (zeros 21 ++ "Z=5\"" ++ zeros 476)

def cone (s : String) := (table s.toUTF8 1 9 coneAt).isSome
#guard cone "BU!\"!!#!!"
#guard !cone "BU!\"!!#!!?"
#guard !cone "BU!\"!!\"!!"
#guard !cone ".33\"!!#!!"

-- A diamond, two competing rising chains, repeated targets,
-- a second source, a second sink, and an illegal label.
#guard ELCheck.audit "0 1 1 2 3\n1 3 2\n1 3 1\n2\n" 4 4
#guard !ELCheck.audit "0 1 1 2 1\n1 3 2\n1 3 2\n2\n" 4 4
#guard !ELCheck.audit "0 1 1 1 1\n1\n" 2 2
#guard !ELCheck.audit "0 1 1 1 2\n1\n" 2 2
#guard !ELCheck.audit "0 2 1\n0 2 1\n1\n" 3 2
#guard !ELCheck.audit "0 1 1 2 1\n1\n1\n" 3 2
#guard !ELCheck.audit "0 1 0\n1\n" 2 1
#guard !ELCheck.audit "0 1 1\n1\n " 2 1
end ReaderTests
