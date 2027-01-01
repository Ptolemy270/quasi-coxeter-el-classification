"""Intervals in H3 and H4. Pairs (a,b) mean a+b phi, with phi^2=phi+1."""
from collections import Counter
if not __debug__:raise RuntimeError("Enable assertions")
def comp(p,q):return q.translate(p.ljust(256,b'\0'))
def close(I,gens):
    q=[I];data={I:''}
    for x in q:
        for j,s in enumerate(gens,1):
            y=comp(x,s)
            if y not in data:data[y]=data[x]+chr(48+j);q.append(y)
    return data
def roots(n):
    def action(r,i):
        a,b=r[i]
        x,y=-a,-b
        for k in (i-1,i+1):
            if k<0 or k>=n:continue
            c,d=r[k]
            if i+k==1:c,d=d,c+d
            x+=c;y+=d
        return r[:i]+((x,y),)+r[i+1:]
    R=[tuple((int(j==i),0) for j in range(n)) for i in range(n)]
    seen=set(R)
    for r in R:
        for i in range(n):
            b=action(r,i)
            if b not in seen:seen.add(b);R.append(b)
    assert len(R)=={3:30,4:120}[n]
    S=[bytes(R.index(action(r,i)) for r in R) for i in range(n)]
    T=S.copy();seen=set(T)
    for t in T:
        for s in S:
            z=comp(s,comp(t,s))
            if z not in seen:seen.add(z);T.append(z)
    assert 2*len(T)==len(R)
    return bytes(range(len(R))),S,T
def cases(W,S):
    q=set(W)
    for w in W:
        if w not in q:continue
        q.remove(w);C=[w]
        for y in C:
            for s in S:
                z=comp(s,comp(y,s))
                if z in q:q.remove(z);C.append(z)
        yield C
    assert not q
def test(n):
    I,S,T=roots(n)
    W=close(I,S);L={x:len(v) for x,v in close(I,T).items()}
    assert W.keys()==L.keys() and len(W)=={3:120,4:14400}[n]
    CC=list(cases(W,S));idx={x:i for i,C in enumerate(CC) for x in C}
    print("H",n,len(W),len(CC))
    stats=[]
    for i,C in enumerate(CC):
        w=C[0];d=L[w];o=1;v=w
        while v!=I:o+=1;v=comp(v,w)
        Q=[w];A={w:[]};below=set()
        for x in Q:
            for t in T:
                y=comp(x,t)
                if L[y]>=L[x]:continue
                if y not in A:A[y]=[];Q.append(y)
                if x==w:below.add(idx[y])
                A[y].append(x)
        def flags(x,p):
            if x==w:yield p
            else:
                for y in A[x]:yield from flags(y,p+(y,))
        F=list(flags(I,()))
        rem=set(F);links={}
        for f in F:
            for k in range(d-1):links.setdefault(f[:k]+f[k+1:],[]).append(f)
        parts=[]
        while rem:
            U=[rem.pop()]
            for f in U:
                for k in range(d-1):
                    for p in links[f[:k]+f[k+1:]]:
                        if p in rem:rem.remove(p);U.append(p)
            parts.append(len(U))
        stats.append((i,W[w],len(C),d,o,len(A),len(F),sorted(parts),below))
    bad={i for i,_,_,_,_,_,_,p,_ in stats if len(p)>1}
    assert len(stats)=={3:10,4:34}[n]
    minimal=[]
    for i,word,sz,d,o,a,f,p,below in stats:
        if i in bad:
            assert d>=3
            if not below&bad:minimal.append((d,o,a,f,len(p)))
        else:assert not below&bad
        print(i,word,sz,d,o,a,f,len(p),dict(Counter(p)),"disconnected predecessors",sorted(below&bad))
    print('minimal by chain graph',sorted(minimal))
    assert sum(s[2] for s in stats)==len(W)
    if n==3:
        assert len(bad)==1 and minimal==[(3,2,32,30,5)]
        return
    assert len(bad)==10
    assert sorted(minimal)==[(3,2,32,30,5),(4,3,232,540,10),(4,4,262,960,5),
                             (4,5,249,775,6),(4,5,284,900,6),(4,5,284,900,6)]
    assert stats[19][1]=='121213212132123' and stats[19][3:7]==(3,2,32,30)
    # Change just the first simple reflection and transport every product.
    # Checking all generator edges proves that the word map is well-defined.
    r='121321234321213212343212132123432121321'
    def word(s,gens):
        x=I
        for j in s:x=comp(x,gens[int(j)-1])
        return x
    U=[word(r,S)]+S[1:]
    assert U[0] in T and U[0]!=S[0]
    aut={x:word(q,U) for x,q in W.items()}
    assert set(aut.values())==set(W) and {aut[t] for t in T}==set(T)
    for x in W:
        for s,v in zip(S,U):assert aut[comp(x,s)]==comp(aut[x],v)
    assert {aut[x] for x in CC[25]}==set(CC[32])
    print("H4 reflection-preserving automorphism interchanges classes 25 and 32")
if __name__=='__main__':
    for n in (3,4):test(n)
    print("H3 and H4 PASS")
