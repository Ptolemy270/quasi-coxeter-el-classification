"""Rational obstruction to shellability of (1,c^5) in E8. Python 3.9+.
No input files or external modules. See the proof for Hurwitz transitivity.
"""

from heapq import heapify, heappush, heappop

from time import perf_counter

if not __debug__:
    raise RuntimeError("Keep Python assertions enabled.")
R = range(8)
I = range(7)
ALL = 127
def ip(x,y):
    n,r=divmod(sum(a*b for a,b in zip(x,y)),4)
    assert not r
    return n

def ref(x,y):
    u=ip(x,y)
    return tuple(b-u*a for a,b in zip(x,y))

def apply(f,x):
    for r in reversed(f): x=ref(r,x)
    return x

def start():
    # Doubled Euclidean coordinates, with the rightmost reflection acting first.
    F=[(2,0,0,0,0,0,0,-2), (0,0,0,0,0,0,2,-2),
       (0,0,0,0,0,2,0,-2), (-2,0,0,0,0,0,-2,0),
       (0,0,0,2,2,0,0,0), (2,0,0,2,0,0,0,0),
       (1,-1,-1,-1,-1,1,-1,-1), (1,1,-1,-1,-1,-1,1,1)]
    S=[(1,-1,-1,-1,-1,-1,-1,1), (2,2,0,0,0,0,0,0)]
    for i in range(6):
        S.append((0,)*i+(-2,2)+(0,)*(6-i))
    for a in S:
        b=apply(F,a)
        assert apply(5*S,a)==b
        assert apply(F,b)==tuple(y-x for x,y in zip(a,b))
    orbit=set(F)
    todo=list(F)
    for x in todo:
        for a in F:
            y=ref(a,x)
            if y not in orbit:
                orbit.add(y)
                todo.append(y)
    assert len(orbit)==240 and set(S)<=orbit
    return [[ip(x,y) for y in F] for x in F]

def canonical(A):
    # Normalize root signs on a deterministic breadth-first spanning tree.
    signs=[1]+[0]*7
    queue=[0]
    for i in queue:
        for j in R:
            if A[i][j] and not signs[j]:
                signs[j]=signs[i]*A[i][j]
                queue.append(j)
    assert len(queue)==8 and all(abs(x)==1 for x in signs)
    return tuple(tuple(a*signs[i]*signs[j] for j,a in enumerate(row))
                 for i,row in enumerate(A))

def move(A,i):
    # Replace (x,y) by (y,x-<x,y>y), preserving the product of reflections.
    j=i+1
    c=A[i][j]
    B=[list(row) for row in A]
    for k in R:
        if k!=i and k!=j:
            B[i][k]=B[k][i]=A[j][k]
            B[j][k]=B[k][j]=A[i][k]-c*A[j][k]
    B[i][j]=B[j][i]=-c
    return canonical(B)

def generators():
    grams=[canonical(start())]
    ids={grams[0]:0}
    T=[[] for _ in I]
    for A in grams:
        for i in I:
            B=move(A,i)
            if B not in ids:
                ids[B]=len(grams)
                grams.append(B)
            T[i].append(ids[B])
    n=len(grams)
    for i,t in enumerate(T):
        assert sorted(t)==list(range(n))
        for a in range(n):
            assert t[t[a]]==a or t[t[t[a]]]==a
            for j in range(i):
                s=T[j]
                if j+1==i:
                    assert s[t[s[a]]]==t[s[t[a]]]
                else:
                    assert t[s[a]]==s[t[a]]
    return T

def faces(T):
    # A mask records the ranks retained. Identify facets by moves at omitted ranks.
    n=len(T[0])
    reduced=[None]*128
    reduced[ALL]=list(range(n))
    for m in range(ALL-1,-1,-1):
        bit=(~m)&(m+1)
        t=T[bit.bit_length()-1]
        par=reduced[m|bit].copy()
        def find(x):
            while par[x]!=x:
                par[x]=par[par[x]]
                x=par[x]
            return x
        for a,b in enumerate(t):
            u,v=find(a),find(b)
            if u!=v:par[max(u,v)]=min(u,v)
        reduced[m]=[find(x) for x in range(n)]
    assert set(reduced[0])=={0}
    # Rows of facets[d] are the (mask, representative) pairs of size d.
    facets=[[] for _ in R]
    ids={}
    for m,f in enumerate(reduced):
        cells=facets[bin(m).count("1")]
        for a,b in enumerate(f):
            if a==b:
                ids[m,a]=len(cells)
                cells.append((m,a))
            for i in I:
                if m>>i&1:
                    g=reduced[m^(1<<i)]
                    assert g[a]==g[b]
    boundary=[[]]
    for d in range(1,8):
        cols=[]
        for m,a in facets[d]:
            small=[m^(1<<i) for i in I if m>>i&1]
            rows=[ids[s,reduced[s][a]] for s in small]
            assert len(set(rows))==len(rows)==d
            for i in range(d):
                for j in range(i):
                    assert boundary[d-1][rows[i]][j]==boundary[d-1][rows[j]][i-1]
            cols.append(rows)
        boundary.append(cols)
    return list(map(len,facets)),boundary

def binary_rank(columns):
    # A rank lower bound over Q, even if the group order is even.
    piv={}
    for c in columns:
        v=sum(1<<i for i in c)
        while v:
            i=v.bit_length()-1
            if i not in piv:
                piv[i]=v
                break
            v^=piv[i]
    return len(piv)

def modular_rank(rows,columns,omit):
    # Sparse elimination in F_7. Skip rows corresponding to the previous pivots.
    p=7
    A=[{} for _ in range(rows)]
    B=[set() for _ in columns]
    for j,col in enumerate(columns):
        for k,i in enumerate(col):
            if i not in omit:
                A[i][j]=(-1)**k % p
                B[j].add(i)
    heap=[(len(row),i) for i,row in enumerate(A) if row]
    heapify(heap)
    piv=set()
    while heap:
        w,i=heappop(heap)
        row=A[i]
        if len(row)!=w:continue
        j=min(row,key=lambda x:len(B[x]))
        assert j not in piv
        piv.add(j)
        neg=-pow(row[j],-1,p)
        for l in row:B[l].remove(i)
        for k in list(B[j]):
            a=A[k]
            scale=neg*a[j]%p
            for l,y in row.items():
                c=(a.get(l,0)+scale*y)%p
                if c:
                    if l not in a:B[l].add(k)
                    a[l]=c
                else:
                    del a[l]
                    B[l].remove(k)
            if a:heappush(heap,(len(a),k))
        assert not B[j]
        row.clear()
    return piv

def main():
    t=perf_counter()
    T=generators()
    print("Gram classes",len(T[0]),flush=True)
    counts,M=faces(T)
    chi=sum((-1)**(7-d)*c for d,c in enumerate(counts))
    print("dimensions from -1 to 6",counts,"reduced Euler",chi,flush=True)
    top=binary_rank(M[7])
    print("mod 2 top boundary rank",top,"rational top dimension at most",counts[7]-top,flush=True)
    assert len(T[0])==5670 and counts==[1,18,219,1950,8370,17037,16065,5670]
    assert top==5651 and chi==20 and counts[7]-top<chi
    print("LOWER RATIONAL HOMOLOGY IS NONZERO",flush=True)
    lower=[0]
    omit=set()
    for d in range(1,8):
        omit=modular_rank(counts[d-1],M[d],omit)
        lower.append(len(omit))
        print("rank lower bound",d-1,len(omit),flush=True)
    assert lower==[0,1,17,202,1748,6622,10414,5651]
    lower.append(0)
    gaps=[counts[i]-lower[i]-lower[i+1] for i in R]
    assert gaps==[0,0,0,0,0,1,0,19]
    # Each boundary is adjacent to a zero gap. Every lower bound is exact over Q.
    assert all(min(gaps[i-1],gaps[i])==0 for i in range(1,8))
    print("rational invariant reduced Betti numbers from -1 to 6",gaps)
    print("PASS",round(perf_counter()-t,3),"s")
if __name__=='__main__':main()
