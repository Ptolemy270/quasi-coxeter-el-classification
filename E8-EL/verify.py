"""Portable verification of the positive E8 cases. Standard Python, no CAS.
A letter can follow a reduced prefix iff it is orthogonal to all earlier
letters for the asymmetric pairing <(I-w)^(-1) a,b>. See the accompanying note.
"""
from pathlib import Path
from collections import Counter
import argparse
import hashlib

def check(ok, detail):
    if not ok:
        raise ValueError(detail)

# Bourbaki numbering. Columns act on the left.
WORDS = ["12345678", "3412345678", "435412345678", "23451234567812345678",
         "23435412345678", "12345678"*2, "12345678"*3,
         "1231425423465412345678", "12345678"*5]
ORDER = [30,24,20,12,18,15,10,12,6]
SIZE = [25080,33592,38896,46305,46475,52003,64827,67200,102014]
MU = [17342,37145,50388,71874,83300,105105,186624,202125,591251]
N = 120

def scalar(u,v):
    return sum(x*y for x,y in zip(u,v))

def root_system():
    G = [[2*int(i==j) for j in range(8)] for i in range(8)]
    for i,j in ((1,3),(2,4),(3,4),(4,5),(5,6),(6,7),(7,8)):
        G[i-1][j-1] = G[j-1][i-1] = -1
    basis = [tuple(int(i==j) for i in range(8)) for j in range(8)]
    roots = set(basis)
    queue = list(basis)
    for a in queue:
        for i in range(8):
            u = list(a)
            u[i] -= scalar(G[i],a)
            b = tuple(u)
            if b not in roots:
                roots.add(b)
                queue.append(b)
    positive = sorted(a for a in roots if min(a)>=0)
    R = positive + [tuple(-x for x in v) for v in positive]
    check(len(positive)==N and len(roots)==2*N and set(R)==roots, "E8 roots")
    pos = {a:i for i,a in enumerate(R)}
    def cov(a):
        return tuple(scalar(r,a) for r in G)
    def reflection(a):
        u = cov(a)
        check(scalar(u,a)==2,"root norm")
        def image(b):
            z = scalar(u,b)
            return pos[tuple(y-z*x for x,y in zip(a,b))]
        return bytes(image(b) for b in R) + bytes(range(2*N,256))
    return R,list(map(cov,positive)),list(map(reflection,positive)),list(map(pos.get,basis))

R,dual,ref,simple = root_system()
I = bytes(range(256))
def mul(x,y):
    return y.translate(x)

def product_of(indices):
    w = I
    for i in indices:
        w = mul(w,ref[i])
    return w

def orthogonality(w,h):
    # h is the order of w. Sum w^j is zero, so -Sum j*w^j = h*(I-w)^(-1).
    p = I
    powers = []
    for j in range(h):
        powers.append(p)
        p = mul(p,w)
        check((p==I)==(j==h-1),"order")
    masks = []
    for i in range(N):
        rows = [R[g[i]] for g in powers]
        check(all(sum(d)==0 for d in zip(*rows)),"fixed space")
        v = tuple(-sum(j*d[j] for j in range(h)) for d in zip(*rows))
        check(scalar(v,dual[i])==h,"diagonal of the form")
        masks.append(sum(1<<j for j in range(N) if not scalar(v,dual[j])))
    return masks

def support(mask):
    while mask:
        a = mask & -mask
        yield a.bit_length()-1
        mask -= a

def build(case):
    w = product_of(simple[int(c)-1] for c in WORDS[case])
    mask = orthogonality(w,ORDER[case])
    current = {I:(1<<N)-1}
    out,levels,keys = [],[],[]
    def key(x):
        return bytes(x[i] for i in simple)
    for d in range(9):
        start = len(out)
        nxt = {}
        for x,allowed in current.items():
            es = []
            levels.append(d)
            keys.append(key(x))
            check(bool(allowed)==(d<8),"rank")
            for i in support(allowed):
                y = mul(x,ref[i])
                after = allowed & mask[i]
                check(nxt.setdefault(y,after)==after,"different continuations")
                es.append((y,i))
            out.append(es)
        if d<8:
            current = {x:nxt[x] for x in sorted(nxt,key=key)}
            position = {x:len(out)+i for i,x in enumerate(current)}
            for x in range(start,len(out)):
                out[x] = [(position[y],i) for y,i in out[x]]
    check(list(current)==[w] and len(out)==SIZE[case] and len(set(keys))==len(out),"top")
    # Check a reduced generating factorization without relying on a class name.
    x,sequence=0,[]
    for _ in range(8):
        x,t=out[x][0]
        sequence.append(t)
    check(product_of(sequence)==w,"chosen factorization")
    closure=set(sequence)
    todo=sequence[:]
    for t in todo:
        for j in sequence:
            u=ref[j][t]%N
            if u not in closure:
                closure.add(u)
                todo.append(u)
    check(len(closure)==N,"generation")
    print("E8a%d"%case,"levels",list(Counter(levels).values()),"generating",sequence,flush=True)
    return levels,keys,out

def labels(path,out):
    v = [int(a) for a in path.read_bytes().split()]
    check(len(v)==sum(map(len,out)) and min(v)>0,"labels")
    return v

def serialize(levels,out,labs):
    k=0
    for rank,row in zip(levels,out):
        s=[str(rank)]
        for y,_ in row:
            s.extend((str(y),str(labs[k])))
            k+=1
        yield (" ".join(s)+"\n").encode("ascii")

def verify(levels,out,labs,case):
    # Fix the top endpoint and traverse downward, rank by rank.
    n=len(out)
    incoming=[[] for _ in range(n)]
    k=0
    for x,row in enumerate(out):
        for y,_ in row:
            incoming[y].append((x,labs[k]))
            k+=1
    closed=[0]*9
    paths=[0]*9
    top=max(labs)+1
    first=[0]*n
    rising=[0]*n
    ties=[False]*n
    count=[0]*n
    mu=[0]*n
    mu[-1]=1
    for z in reversed(range(n)):
        first[z]=rising[z]=top
        count[z]=1
        q=[z]
        for v in q:
            if rising[v]!=first[v] or ties[v]:
                raise ValueError(("non-EL interval",v,z,first[v],rising[v],ties[v]))
            d=levels[z]-levels[v]
            closed[d]+=1
            paths[d]+=count[v]
            if v!=z:
                mu[v]-=mu[z]
            for x,a in incoming[v]:
                if not count[x]:
                    q.append(x)
                    first[x]=a
                elif a<first[x]:
                    first[x]=a
                    ties[x]=False
                elif a==first[x]:
                    ties[x]=True
                count[x]+=count[v]
                if a<first[v]:
                    if rising[x]:
                        raise ValueError(("two rises",x,z))
                    rising[x]=a
        for v in q:
            count[v]=rising[v]=first[v]=0
            ties[v]=False
    check(mu[0]==MU[case],"Mobius value")
    print("intervals by length",closed)
    print("chains by length",paths)
    print(f"PASS E8a{case} labels={len(labs)} max={max(labs)} nontrivial={sum(closed)-n} "
          f"chains={sum(paths)} mu={mu[0]}",flush=True)
    return sum(closed)-n,sum(paths)

def run(case,path,dump=None,compare=None):
    a,keys,o=build(case)
    v=labels(path,o)
    if case in (0,1):
        order = list(map(int,(path.parent/"natural.txt").read_bytes().splitlines()[case].split()))
        check(sorted(order)==list(range(120)), "reflection order")
        pos = {t:i+1 for i,t in enumerate(order)}
        check(v==[pos[t] for row in o for _,t in row], "natural labeling")
    name="E8a%d.graph"%case
    result=verify(a,o,v,case)
    raw=b"".join(serialize(a,o,v))
    if compare is not None:
        check(raw==(Path(compare)/name).read_bytes(),"graph mismatch")
    if dump is not None:
        with (Path(dump)/name).open("xb") as f:f.write(raw)
    print("graph",name,hashlib.sha256(raw).hexdigest(),flush=True)
    return result

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--labels',type=Path,default=Path(__file__).resolve().parent/'labels')
    p.add_argument('--dump',type=Path,help='create .graph files in an existing empty directory')
    p.add_argument('--compare',type=Path,help='compare an existing set of .graph files')
    p.add_argument('cases',type=int,nargs='*',help='indices, default 2 through 7')
    args=p.parse_args()
    cases=args.cases or list(range(2,8))
    results=[]
    for k in cases:
        check(k in range(8),"case outside 0..7")
        path=args.labels/("E8a%d.el"%k)
        results.append(run(k,path,args.dump,args.compare))
    print("PASS",cases,"nontrivial",sum(v[0] for v in results),"chains",sum(v[1] for v in results))
if __name__=="__main__":main()
