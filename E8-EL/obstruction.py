"""Self-contained check of a finite necessary condition for an atom order.
Run with python3 obstruction.py. No files, network, packages, or random choices.
"""
from itertools import combinations, combinations_with_replacement, product
from collections import Counter, defaultdict


def dot(a, b):
    d = sum(x*y for x,y in zip(a,b))
    if d%4: raise ArithmeticError("nonintegral pairing")
    return d//4

def add(a,b): return tuple(x+y for x,y in zip(a,b))
def neg(a): return tuple(-x for x in a)
def ref(a,b):
    d = dot(a,b)
    return tuple(y-d*x for x,y in zip(a,b))

def vec(i,j,x,y):
    a = [0]*8
    a[i],a[j] = x,y
    return tuple(a)

roots = {v for v in product([-1,1],repeat=8) if v.count(1)%2==0}
roots.update(vec(i,j,x,y) for i,j in combinations(range(8),2) for x,y in product([-2,2],repeat=2))
lines = sorted(v for v in roots if v > neg(v))
N = len(lines)
def number(v): return index[max(v,neg(v))]
index = dict(zip(lines,range(N)))
simple = [(1,-1,-1,-1,-1,-1,-1,1),vec(0,1,2,2)] + [vec(i,i+1,-2,2) for i in range(6)]
def act(factors,x):
    for r in reversed(factors): x = ref(r,x)
    return x

def check(condition):
    if not condition: raise ValueError("failed check")

check(len(roots)==240 and N==120)
W = {v:act(simple*5,v) for v in roots}
check(set(W.values())==roots)
check(all(add(W[W[v]],v)==W[v] for v in roots))
def F(a,b): return dot(W[a],b)
def rootsystem():
    # Reconstruct positive roots in the basis of simple roots by root strings.
    coord = {(0,)*8:(0,)*8}
    todo = list(coord)
    for u in todo:
        for i,x in enumerate(simple):
            v = add(u,x)
            if v in roots and v not in coord:
                row = list(coord[u]); row[i]+=1
                coord[v] = tuple(row)
                todo.append(v)
    positive = sorted(todo[1:],key=coord.get)
    check(len(positive)==N)
    return positive
def quasi():
    basis = rootsystem()
    factors = [basis[i] for i in [0,2,5,9,13,40,82,97]]
    check(all(act(factors,x)==W[x] for x in roots))
    closure = set(factors)
    while True:
        more = {ref(r,v) for r in factors for v in closure}
        if more <= closure:break
        closure |= more
    check(closure==roots)
    return factors

def obstructions():
    G = {(a,b):dot(a,b) for a in roots for b in roots}
    triples = set()
    for a in lines:
        for b in roots:
            if G[a,b]!=0 or G[W[a],b]!=1: continue
            for c in roots:
                if G[a,c]!=-1 or G[b,c]!=-1 or G[W[a],c]!=-1 or G[W[b],c]!=0: continue
                diag = tuple(sorted((number(a),number(b))))
                face = tuple(sorted(map(number,(c,add(a,c),add(b,c),add(a,add(b,c))))))
                triples.add((diag,face))
    def adjacent(t,r):
        return {r,number(ref(lines[t],lines[r]))}
    rules = set()
    count = Counter()
    for (a,b),face in triples:
        rules.add((a,a,b,face))
        rules.add((b,b,a,face))
        for t,v in enumerate(lines):
            if any(G[W[v],lines[i]] for i in [a,b,face[0]]): continue
            need = tuple(sorted(set().union(*(adjacent(t,i) for i in face))))
            for u,v in product(adjacent(t,a),adjacent(t,b)):
                count[len(need)]+=1
                check(t not in need and t!=u and t!=v and u!=v and u not in need and v not in need)
                rules.add((min(u,v),max(u,v),t,need))
    print("A3 configurations",len(triples),"lifted by size",sorted(count.items()),"distinct rules",len(rules),flush=True)
    return rules
def rotations():
    S = set()
    for r in lines:
        def g(v):return ref(r,ref(W[r],v))
        check(all(g(W[x])==W[g(x)] for x in lines))
        p = tuple(number(g(x)) for x in lines)
        check(sorted(p)==list(range(N)))
        S.add(p)
    return sorted(S)


def quotient():
    # Each reduction uses one actual permutation, even if the group is incomplete.
    gen = [bytes(p)+bytes(range(N,256)) for p in rotations()]
    group = [bytes(range(N))]
    seen = set(group)
    for p in group:
        for g in gen:
            h = p.translate(g)
            if h not in seen:
                seen.add(h)
                group.append(h)
    fixed = [g for g in group if g[0]==0]
    reps = {min(g[j] for g in fixed) for j in range(1,N)}
    print("projective action",len(group),"pair representatives",sorted(reps),flush=True)
    # For each distinct i,j index permutations that send them to 0,r.
    actions = defaultdict(list)
    color = [[0]*N for i in range(N)]
    for p in group:
        i = p.index(0)
        for r in reps:
            j = p.index(r)
            actions[i,j].append(p)
            color[i][j] = r
    check(len(actions)==N*(N-1))
    def reduce(S):
        if len(S)<2: return (0,)
        # Filter by invariant profiles solely to shorten the list of permutations.
        profile = {i:tuple(sorted(color[i][j] for j in S)) for i in S}
        def score(i,j):return (color[i][j],profile[i],profile[j])
        cost = min(score(i,j) for i in S for j in S if i!=j)
        return min(tuple(sorted(p[t] for t in S)) for i in S for j in S
                   if i!=j and score(i,j)==cost for p in actions[i,j])
    return reduce

def obstruction():
    print("generating tuple",quasi(),flush=True)
    rules = defaultdict(list)
    bit = [1<<j for j in range(N)]
    for i,j,t,M in obstructions():
        rules[i,j].append((bit[t],sum(bit[x] for x in M)))
    reduce = quotient()
    def options(S):
        placed = sum(bit[i] for i in S)
        active = [(t,m) for ij in combinations_with_replacement(S,2)
                  for t,m in rules[ij] if not t&placed and not m&placed]
        # If a nonempty set of future targets requires a strictly earlier
        # member of itself for each of its members, there is no completion.
        C = 0
        for t,m in active:C |= t
        possible = [x for x in range(N) if not bit[x]&(C|placed)]
        while C:
            D = 0
            for t,m in active:
                if m&C==m:D |= t
            if C==D:return []
            C = D
        return possible
    states = {()}
    print("size    visited    open    children   next",flush=True)
    for length in range(N):
        following = set()
        live = arrows = 0
        for S in states:
            choices = options(S)
            live += bool(choices)
            arrows += len(choices)
            for t in choices: following.add(reduce(S+(t,)))
        print(length,len(states),live,arrows,len(following),flush=True)
        if not following:
            print("NO ORDER")
            return
        states = following
    raise RuntimeError("order not excluded")

if __name__=="__main__":obstruction()
