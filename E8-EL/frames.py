"""Combinatorial check of the sphere and disk decomposition below -I in F4."""
from F4 import R,T,dot,length,compose,interval
from itertools import combinations,product
from collections import Counter
if not __debug__:raise RuntimeError("Enable assertions")

def run():
    w=bytes((i+24)%48 for i in range(48))
    V,E,out=interval(w)
    assert len(V)==140
    frame={}
    for i,x in enumerate(R[:24]):
        frame[i]=frozenset(j for j,y in enumerate(R[:24]) if
                    (dot(x,x)==dot(y,y) and dot(x,y)==0) or i==j)
    A={frame[i] for i,x in enumerate(R[:24]) if dot(x,x)==4}
    B={frame[i] for i,x in enumerate(R[:24]) if dot(x,x)==8}
    assert len(A)==len(B)==3 and all(len(f)==4 and all(frame[j]==f for j in f) for f in A|B)
    edges={(i,j) for i,j in product(range(24),repeat=2) if dot(R[i],R[j])==0}
    assert len(edges)==216
    rank1={a:T.index(x) for a,x in enumerate(V) if length[x]==1}
    rank3={b:T.index(compose(x,w)) for b,x in enumerate(V) if length[x]==3}
    assert len(rank1)==len(rank3)==24
    # Each center below corresponds to a cone on a complete bipartite graph.
    squares={f:set() for f in A|B}
    crossed={}
    mixed=[]
    triangles=0
    planes=Counter()
    all_edges=set()
    for v,x in enumerate(V):
        if length[x]!=2:continue
        low={rank1[i] for i,j,t in E if j==v}
        high={rank3[j] for i,j,t in E if i==v}
        base=set(product(low,high))
        assert base<=edges
        all_edges|=base
        triangles+=len(base)
        colors={frame[i] for i in low}
        assert colors=={frame[i] for i in high} and len(colors&A)==len(colors&B)==1
        a=next(iter(colors&A));b=next(iter(colors&B))
        X={(i,j) for i,j in base if frame[i]!=frame[j]}
        if len(low)==4:
            assert len(high)==4 and len(X)==8
            planes[a,b]+=1
            for f in colors:
                assert len(low&f)==2 and high&f==f-low
                squares[f].add(frozenset(low&f))
            for e in X:
                assert e not in crossed
                crossed[e]=v
        else:
            assert len(low)==len(high)==2 and len(X)==2
            mixed.append((a,b,X))
    assert all_edges==edges and triangles==576
    assert all(squares[f]=={frozenset(c) for c in combinations(f,2)} for f in A|B)
    assert planes==Counter({p:2 for p in product(A,B)})
    assert set(crossed)=={e for e in edges if frame[e[0]]!=frame[e[1]]}
    loops=Counter()
    for a,b,X in mixed:
        assert len({crossed[e] for e in X})==2
        loops[a,b]+=1
    assert loops==Counter({p:8 for p in product(A,B)})
    # Independent ordinary Euler count from the incidence graph.
    internal=sum(1 for i,j,t in E if i>0 and j<len(V)-1)
    chi=len(V)-2-(len(edges)+internal)+triangles
    circles=len(loops)-len(A|B)+1
    spheres=len(A|B)+sum(n-1 for n in loops.values())
    assert (len(crossed),circles,spheres,chi)==(144,4,69,66)
    print("F4 six cube boundaries, 18 shared centers, 144 free edge-triangle pairs")
    print("72 mixed disks in nine families of eight, Euler",chi,"circles",circles,"spheres",spheres)
if __name__=='__main__':run()
