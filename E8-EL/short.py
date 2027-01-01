"""No input files. Two necessary precedence rules in W(E8), and their images.
Standard Python 3.9+. Compare the seeds and the pruning step with the proof.
Coordinates are doubled. Negative coordinate indices stand for minus signs.
"""
from itertools import combinations, combinations_with_replacement, product
from collections import defaultdict

def check(p):
    if not p:
        raise ValueError("consistency check")

def root(i,j):
    return tuple(2*((abs(i)==k)*(1 if i>0 else -1)+(abs(j)==k)*(1 if j>0 else -1))
                 for k in range(1,9))

def add(x,y): return tuple(a+b for a,b in zip(x,y))
def line(x): return max(x,tuple(-a for a in x))
def ip(x,y):
    u,v = divmod(sum(a*b for a,b in zip(x,y)),4)
    check(v==0)
    return u

def s(r,x):
    u=ip(r,x)
    return tuple(b-u*a for a,b in zip(r,x))
def act(word,x):
    for r in reversed(word):x=s(r,x)
    return x

roots = {x for x in product((-1,1),repeat=8) if x.count(-1)%2==0}
roots.update(root(i,j*z) for i,j in combinations(range(1,9),2) for z in (-1,1))
roots.update(tuple(-a for a in x) for x in list(roots))
R = sorted({line(x) for x in roots})
n = len(R)
check(len(roots)==240 and n==120)
ids = {x:i for i,x in enumerate(R)}
def no(x): return ids[line(x)]
base = [(1,-1,-1,-1,-1,-1,-1,1),root(1,2)]+[root(j,1-j) for j in range(2,8)]
W = {x:act(base*5,x) for x in roots}
check(all(add(x,W[W[x]])==W[x] for x in roots))

# The generating tuple starts with the four reflections that support both rules.
a,b,d,r = root(7,-8),root(-1,-6),root(6,-7),root(1,-8)
H = [a,add(a,d),add(b,d)]
other = [b,add(a,add(b,d)),d]
check(all(act(H,x)==act(other,x) for x in base))
gens = [r]+H+[root(4,5),root(1,4),
        (1,-1,-1,-1,-1,1,-1,-1),(1,1,-1,-1,-1,-1,1,1)]
check(set(gens)<=roots and all(act(gens,x)==W[x] for x in base))
orbit = set(gens)
while True:
    more = {s(r,x) for r in gens for x in orbit}
    if more<=orbit:break
    orbit |= more
check(orbit==roots)

# Each table acts on the first 120 bytes by s_v s_{wv} and fixes the tail.
tables = []
for v in [root(3,-4),root(4,-5),root(2,4),root(6,-7)]:
    def g(x):return s(v,s(W[v],x))
    check(all(g(W[x])==W[g(x)] for x in base))
    p = bytes(no(g(x)) for x in R)
    check(sorted(p)==list(range(n)))
    tables.append(p+bytes(range(n,256)))
group = [bytes(range(n))]
seen = set(group)
for q in group:
    for p in tables:
        h = q.translate(p)
        if h not in seen:
            group.append(h)
            seen.add(h)
check(len(group)==77760 and {p[0] for p in group}==set(range(n)))

# The projected square has two diagonals a,b and the four sides below.
side = [d,add(a,d),add(b,d),add(a,add(b,d))]
M = side+[s(r,q) for q in side]
def seed(i,j,t,need):
    return no(i),no(j),no(t),sorted({no(x) for x in need})

# (i,j,t,L) means: if i,j are earlier than t, so is some member of L.
rules = defaultdict(set)
for i,j,t,L in [seed(a,a,b,side),seed(s(r,a),b,r,M)]:
    for g in group:
        key = min(g[i],g[j]),max(g[i],g[j])
        rules[key].add((1<<g[t],sum(1<<g[x] for x in L)))
check(sum(len(v) for (i,j),v in rules.items() if i==j)==12960)
check(sum(len(v) for (i,j),v in rules.items() if i!=j)==12960)
print("lines",n,"permutations",len(group),"rules",25920,flush=True)

# Store actual maps sending any ordered pair to a fixed representative.
reps = {min(g[j] for g in group if g[0]==0) for j in range(1,n)}
maps = defaultdict(list)
color = [[0]*n for _ in R]
for g in group:
    i = g.index(0)
    table = g+bytes(range(n,256))
    for k in reps:
        j = g.index(k)
        maps[i,j].append(table)
        color[i][j]=k
check(len(maps)==n*(n-1))
def reduce(S):
    if len(S)==1:return b"\0"
    # Invariant profiles shorten a minimum. Any one such image suffices.
    profile = {i:sorted(color[i][j] for j in S) for i in S}
    def cost(i,j): return color[i][j],profile[i],profile[j]
    best = min(cost(i,j) for i in S for j in S if i!=j)
    return min(bytes(sorted(S.translate(g))) for i in S for j in S
               if i!=j and cost(i,j)==best for g in maps[i,j])

def options(S):
    placed = sum(1<<i for i in S)
    active = [(t,L) for k in combinations_with_replacement(S,2)
              for t,L in rules[k] if (t|L)&placed==0]
    C = 0
    for t,L in active:C |= t
    blocked = C|placed
    while C:
        D = 0
        for t,L in active:
            if L&C==L:D |= t
        if D==C:return []
        C=D
    return [i for i in range(n) if not (1<<i)&blocked]

layer = {b""}
print("size  visited  open  extensions  next",flush=True)
for k in range(n):
    nxt = set()
    live = count = 0
    for S in layer:
        choices = options(S)
        live += bool(choices)
        count += len(choices)
        for i in choices:nxt.add(reduce(S+bytes([i])))
    print(k,len(layer),live,count,len(nxt),flush=True)
    if not nxt:
        print("NO ORDER")
        break
    layer = nxt
else:
    raise RuntimeError("order not excluded")
