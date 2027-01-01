"""Separate check of the root computations on page 1. Python 3.9+."""
from itertools import combinations, product
if not __debug__:
    raise RuntimeError("Enable assertions")
# Doubled Euclidean coordinates. Coordinate numbers here start at one.
def pair(i,j):
    return tuple(2*((k==i)+(1 if j>0 else -1)*(k==abs(j))) for k in range(1,9))
def negative(x):
    return tuple(-z for z in x)
def half(s):
    return tuple(1 if t=="+" else -1 for t in s)
def dot(x,y):
    a,r=divmod(sum(s*t for s,t in zip(x,y)),4)
    assert r==0
    return a
def act(B,x):
    for r in reversed(B):
        a=dot(r,x)
        x=tuple(u-a*v for u,v in zip(x,r))
    return x

roots={v for v in product((-1,1),repeat=8) if v.count(-1)%2==0}
for i,j in combinations(range(1,9),2):
    for k in [j,-j]:
        v=pair(i,k)
        roots.update([v,negative(v)])
assert len(roots)==240
S=[half("+------+"),pair(1,2)]+[pair(i,1-i) for i in range(2,8)]
B=[pair(7,-8),pair(4,-5),pair(2,-3),pair(2,3),
   pair(3,-5),pair(2,-7),half("+++-+++-"),half("+-+-+--+")]
assert set(B+S)<=roots
C=((0,-1,1,-1),(1,0,-1,-1),(-1,1,0,-1),(1,1,1,0))
for i,j in product(range(4),repeat=2):
    assert sum(x*y for x,y in zip(C[i],C[j]))==3*(i==j)
    assert dot(B[i],B[j])==dot(B[i+4],B[j+4])==2*(i==j)
    assert dot(B[i],B[j+4])==C[i][j]

def W(i,j):
    if i<4<=j:
        return C[i][j-4]
    if j<4<=i:
        return -C[j][i-4]
    return (i==j)*(2 if i<4 else -1)
for j,x in enumerate(B):
    assert act(B,x)==tuple(sum(W(i,j)*B[i][k] for i in range(8)) for k in range(8))
for v in roots:
    u=act(B,v)
    assert u==act(5*S,v)
    assert act(B,u)==tuple(y-x for x,y in zip(v,u))
# Directly verify generation as an additional check on the descent argument.
orbit=set(B)
todo=list(B)
for v in todo:
    for r in B:
        u=act([r],v)
        if u not in orbit:
            orbit.add(u)
            todo.append(u)
assert orbit==roots
print("PASS roots, Gram blocks, product and quadratic identity on all 240 roots")
