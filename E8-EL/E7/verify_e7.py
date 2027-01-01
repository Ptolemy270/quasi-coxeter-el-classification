"""Standalone verification of the five E7 certificates. Python 3.9+ standard library.
No solver, project modules, algebra package, or precomputed poset is needed.
Run without -O. With no arguments, check *.el next to this script (all five).
Each integer is a label, in lexicographic (source ID, target ID) order.
"""
from itertools import product, combinations
from pathlib import Path
from time import perf_counter
from collections import Counter
from hashlib import sha256
import sys, json

if not __debug__:
    raise RuntimeError("assertions must be enabled")

C = (7,6,5,4,3,2,1)
# name: simple word, order, a generating reflection word (positive-root indices, zero-based).
CASES = {
    'E7':   ((1,4,6,2,3,5,7),              18, (62,36,24,29,53,43,13)),
    'E7a1': ((4,2)+C,                      14, (62,20,12,51,35,57,52)),
    'E7a2': ((6,5,4,2)+C,                  12, (62,15,11,21,51,57,52)),
    'E7a3': ((2,4,2,3,5,4,2,7,6,5,4,3,1),30, (62,10,6,54,42,50,56)),
    'E7a4': (C*3,                           6, (62,61,60,6,54,44,34)),
}

# E7 in the hyperplane v[6]+v[7]=0. All roots have squared length 8.
S = [(1,-1,-1,-1,-1,-1,-1,1), (2,2,0,0,0,0,0,0)]
for j in range(5):
    S.append((0,)*j + (-2,2) + (0,)*(6-j))
def dot(a,b):
    return sum(x*y for x,y in zip(a,b))
def neg(a):
    return tuple(-x for x in a)

def coords(r):
    # Solve sum c_i S[i] = r and check the solution in Z^8.
    a = -r[6]
    g = (r[5]+a)//2
    f = g+(r[4]+a)//2
    e = f+(r[3]+a)//2
    d = e+(r[2]+a)//2
    b = (r[0]+r[1]+2*d)//4
    c = b+(a-r[0])//2
    v = (a,b,c,d,e,f,g)
    assert tuple(dot(col,v) for col in zip(*S)) == r
    assert min(v)>=0 or max(v)<=0
    return v

def roots():
    R = set()
    for i,j in combinations(range(6),2):
        for a,b in product((-2,2),repeat=2):
            u = [0]*8
            u[i],u[j] = a,b
            R.add(tuple(u))
    for s in [-1,1]:
        R.add((0,)*6+(2*s,-2*s))
        for h in product((-1,1),repeat=6):
            if h.count(-1)%2:
                R.add(h+(s,-s))
    pos = sorted((r for r in R if min(coords(r))>=0),key=coords)
    full = pos+[neg(r) for r in pos]
    assert len(pos)==63 and set(full)==R and len(R)==126
    assert all(dot(r,r)==8 and r[6]+r[7]==0 for r in full)
    assert { (i+1,j+1) for i,j in combinations(range(7),2)
            if dot(S[i],S[j])==-4 } == {(1,3),(2,4),(3,4),(4,5),(5,6),(6,7)}
    assert all(dot(S[i],S[j]) in (0,-4) for i,j in combinations(range(7),2))
    return full

R = roots()
B = tuple(R.index(a) for a in S)
I = bytes(range(126))
def reflection(r):
    result = []
    for v in R:
        h = dot(v,r)
        assert h%4==0
        result.append(R.index(tuple(x-(h//4)*y for x,y in zip(v,r))))
    return bytes(result)
T = [reflection(r) for r in R[:63]]
def compose(g,h):
    return bytes(g[i] for i in h)
def evaluate(word):
    g = I
    for a in word:
        g = compose(g,T[a])
    return g
def closure(gens):
    # Orbit closure of roots up to sign, not an order computation.
    seen = set(gens)
    todo = list(seen)
    for r in todo:
        for t in gens:
            b = T[t][r]%63
            if b not in seen:
                seen.add(b)
                todo.append(b)
    assert seen==set(range(63))
closure(B)
assert len(set(T))==63 and all(compose(t,t)==I for t in T)

def top(name):
    s,order,gens = CASES[name]
    closure(gens)
    w = evaluate([B[i-1] for i in s])
    assert w == evaluate(gens)
    g = I
    for i in range(1,order+1):
        g = compose(g,w)
        assert (g==I)==(i==order)
    return w

def rk(images):
    # Fraction-free elimination on the first seven ambient coordinates
    # of the vectors S_j - g(S_j). Projection is injective on our hyperplane.
    a = [[x-y for x,y in zip(s[:7],R[i][:7])] for s,i in zip(S,images)]
    n = 0
    for j in range(7):
        for i in range(n,7):
            if a[i][j]:
                a[n],a[i] = a[i],a[n]
                break
        else:
            continue
        pivot = a[n]
        for i in range(n+1,7):
            z = a[i][j]
            if z:
                row = a[i]
                for m in range(j+1,7):
                    row[m] = pivot[j]*row[m]-z*pivot[m]
                row[j] = 0
        n += 1
    return n

def interval(w):
    # Every reduced length-7 path must drop rank at every backward step.
    # Test all 63 right products at each reached nonidentity vertex.
    assert rk([w[i] for i in B])==7
    layers = [set() for _ in range(8)]
    layers[7].add(w)
    small = [tuple(t[b] for b in B) for t in T]
    edges = []
    for k in range(7,0,-1):
        for y in layers[k]:
            for t,cols in enumerate(small):
                r = rk([y[j] for j in cols])
                assert r in (k-1,k+1)
                if r==k-1:
                    x = compose(y,T[t])
                    layers[k-1].add(x)
                    edges.append((x,y,t))
    assert layers[0]=={I}
    vertices = [x for layer in layers for x in sorted(layer)]
    ids = {x:i for i,x in enumerate(vertices)}
    assert len(ids)==len(vertices)
    E = sorted((ids[x],ids[y],t) for x,y,t in edges)
    ranks = [k for k,layer in enumerate(layers) for _ in layer]
    assert all(ranks[y]==ranks[x]+1 for x,y,t in E)
    assert len({(x,y) for x,y,t in E})==len(E)
    assert {x for x,y,t in E}==set(range(len(ids)-1))
    assert {y for x,y,t in E}==set(range(1,len(ids)))
    return vertices,ranks,E

def exhaustive(ranks,edges,labels):
    # DFS enumerates EVERY saturated path from EVERY starting vertex,
    # including the path of length zero. No local-to-global assumptions.
    n = len(ranks)
    assert len(labels)==len(edges)
    adj = [[] for _ in ranks]
    for (x,y,t),label in zip(edges,labels):
        adj[x].append((y,label))
    paths = [0]*8
    pairs = [0]*8
    falling = 0
    def visit(y,word,rises,falls):
        nonlocal falling
        k = len(word)
        paths[k] += 1
        if y not in best:
            pairs[k] += 1
            best[y] = word
        elif word < best[y]:
            best[y] = word
        if rises:
            assert y not in unique, ('two rising paths',x,y,unique[y],word)
            unique[y] = word
        if k==7 and falls:
            falling += 1
        for z,a in adj[y]:
            visit(z, word+(a,), rises and (k==0 or word[-1]<a),
                  falls and (k==0 or word[-1]>=a))
    for x in range(n):
        best,unique = {},{}
        visit(x,(),True,True)
        for y,word in best.items():
            assert unique.get(y)==word, ('missing or nonminimal',x,y,word,unique.get(y))
    assert pairs[7]==1 and pairs[1]==len(edges)
    return pairs,paths,falling

def check(path,compare=None):
    started = perf_counter()
    name = path.stem
    w = top(name)
    V,D,E = interval(w)
    time_group = perf_counter()-started
    data = path.read_bytes()
    L = list(map(int,data.split()))
    if compare is not None:
        m = json.loads((compare/(name+'.json')).read_text(encoding='utf8'))
        assert m['name']==name and m['rank']==D and list(map(tuple,m['edges']))==E
        assert m['meta']['vertices']==[[g[b] for b in B] for g in V]
        assert m['meta']['top']==list(w)
        assert m['meta']['roots']==[list(coords(r)) + [0]*7 for r in R[:63]]
    P,H,F = exhaustive(D,E,L)
    assert F=={'E7':2431,'E7a1':4719,'E7a2':5610,'E7a3':8970,'E7a4':15625}[name]
    natural = len({(t,a) for (_,_,t),a in zip(E,L)})==63 and len(set(L))==63
    return dict(name=name,sha256=sha256(data).hexdigest(),order=CASES[name][1],
        vertices=len(V),rank_sizes=[D.count(i) for i in range(8)],covers=len(E),
        labels=len(set(L)),natural=natural,closed_by_length=P,paths_by_length=H,
        nontrivial=sum(P[1:]),all_paths=sum(H),falling_full=F,strict_EL=True,
        compared_input=compare is not None,group_s=round(time_group,3),
        elapsed_s=round(perf_counter()-started,3))
if __name__=='__main__':
    args = sys.argv[1:]
    compare = None
    if args[:1]==['--compare']:
        compare = Path(args[1])
        args = args[2:]
    files = list(map(Path,args)) or [Path(__file__).with_name(a+'.el') for a in CASES]
    for f in files:
        print(json.dumps(check(f,compare)),flush=True)
