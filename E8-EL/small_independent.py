"""Independent check by the rank of I-x in the simple representation.
No imports from H.py, F4.py or search code. Requires F4.txt next to this file.
"""
from pathlib import Path
from collections import Counter
if not __debug__:raise RuntimeError('Enable assertions')
def mul(a,b):
    x,y=a;u,v=b
    return x*u+y*v,x*v+y*u+y*v
def sub(a,b):return a[0]-b[0],a[1]-b[1]
def rank(A):
    A=[list(v) for v in A];k=0
    for j in range(len(A)):
        h=next((i for i in range(k,len(A)) if A[i][j]!=(0,0)),None)
        if h is None:continue
        A[k],A[h]=A[h],A[k]
        for i in range(k+1,len(A)):
            if A[i][j]!=(0,0):
                a,b=A[k][j],A[i][j]
                A[i]=[sub(mul(a,v),mul(b,w)) for v,w in zip(A[i],A[k])]
        k+=1
    return k
def comp(x,y):return y.translate(x.ljust(256,b'\0'))
def inv(x):
    y=bytearray(len(x))
    for i,j in enumerate(x):y[j]=i
    return bytes(y)

def system(typ,n):
    A=[[(2 if i==j else -int(abs(i-j)==1),0) for j in range(n)] for i in range(n)]
    if typ=='F':A[2][1]=(-2,0)
    else:A[1][0]=A[0][1]=(0,-1)
    def step(i,v):
        a=v[i]
        for j,b in enumerate(A[i]):a=sub(a,mul(b,v[j]))
        return v[:i]+(a,)+v[i+1:]
    R=[tuple((int(i==j),0) for j in range(n)) for i in range(n)]
    for r in R:
        for i in range(n):
            y=step(i,r)
            if y not in R:R.append(y)
    S=[bytes(R.index(step(i,r)) for r in R) for i in range(n)]
    I=bytes(range(len(R)))
    Q=[I];seen={I}
    for x in Q:
        for s in S:
            y=comp(s,x)
            if y not in seen:seen.add(y);Q.append(y)
    L={x:rank([[sub(a,b) for a,b in zip(R[j],R[x[j]])] for j in range(n)]) for x in Q}
    T=[x for x in Q if L[x]==1]
    return R,S,I,Q,L,T
def coords(R):
    s=[(0,2,-2,0),(0,0,2,-2),(0,0,0,2),(1,-1,-1,-1)]
    v=[tuple(sum(a*t for (a,b),t in zip(r,col)) for col in zip(*s)) for r in R]
    neg=lambda x:tuple(-a for a in x)
    pos=sorted(x for x in v if x>neg(x))
    order=[v.index(x) for x in pos+list(map(neg,pos))]
    def key(x):return tuple(order.index(x[i]) for i in order)
    def tid(t):return next(k for k,i in enumerate(order[:24]) if t[i]==order[k+24])
    return key,tid
def evaluate(typ,n):
    R,S,I,Q,L,T=system(typ,n)
    expected={'F4':(1152,24,25),'H3':(120,15,10),'H4':(14400,60,34)}[typ+str(n)]
    assert (len(Q),len(T))==expected[:2] and all(comp(t,t)==I for t in T)
    X={v:inv(v) for v in Q}
    conj={};byclass=[]
    for v in Q:
        if v in conj:continue
        C={comp(comp(h,v),X[h]) for h in Q}
        j=len(byclass)
        for y in C:
            assert y not in conj
            conj[y]=j
        byclass.append(C)
    assert len(byclass)==expected[2]
    data={}
    if typ=='F':
        key,tid=coords(R)
        assert {tid(t) for t in T}==set(range(24))
        for line in Path(__file__).with_name('F4.txt').read_text('ascii').splitlines():
            s,*items=line.split()
            w=I
            for c in s:w=comp(w,S[int(c)-1])
            assert conj[w] not in data
            data[conj[w]]=w,list(map(int,items))
    disconnected=[];checked=words=0
    for j,C in enumerate(byclass):
        w,labels=data.get(j,(min(C),None))
        d=L[w];order=1
        b=w
        while b!=I:order+=1;b=comp(w,b)
        vertices={x for x in Q if L[x]+L[comp(X[x],w)]==d}
        if d<3:continue
        # Left reflection edges, selected using exact ranks alone.
        up={x:[] for x in vertices}
        adj={x:[] for x in vertices if x not in (I,w)}
        for x in vertices:
            for t in T:
                y=comp(t,x)
                if y in vertices and L[y]==L[x]+1:
                    up[x].append(y)
                    if x!=I and y!=w:adj[x].append(y);adj[y].append(x)
        comps=[]
        while adj:
            x=next(iter(adj));todo=[x];seen={x}
            for a in todo:
                for y in adj.pop(a):
                    if y not in seen:seen.add(y);todo.append(y)
            comps.append(len(todo))
        if len(comps)>1:
            disconnected.append((d,order,len(vertices),len(comps)))
            print(typ,n,d,order,len(vertices),sorted(comps))
        if typ=='F' and labels is None:assert d==4 and order in (2,3)
        if labels is not None:
            edges=sorted(((x,y) for x in vertices for y in up[x]),
                         key=lambda p:(L[p[0]],key(p[0]),tid(comp(X[p[0]],p[1]))))
            assert len(edges)==len(labels)
            cost=dict(zip(edges,labels))
            for x in vertices:
                allwords={}
                def rec(u,q):
                    for v in up[u]:
                        r=q+(cost[u,v],)
                        allwords.setdefault(v,[]).append(r)
                        rec(v,r)
                rec(x,())
                for z,strings in allwords.items():
                    r=[s for s in strings if len(s)==len(set(s)) and tuple(sorted(s))==s]
                    assert r==[min(strings)]
                    checked+=1;words+=len(strings)
    if typ=='F':
        assert (len(data),checked,words)==(15,5711,20484)
        assert disconnected==[(4,3,94,4)]
    elif n==3:assert disconnected==[(3,2,32,5)]
    else:assert sorted(disconnected)==[(3,2,32,5),(4,3,232,10),(4,4,262,5),(4,5,249,6),
                                       (4,5,284,6),(4,5,284,6)]
    print(typ,n,"rank and open connectivity PASS","label checks",checked,"paths",words,flush=True)
if __name__=='__main__':
    evaluate('F',4)
    evaluate('H',3)
    evaluate('H',4)
