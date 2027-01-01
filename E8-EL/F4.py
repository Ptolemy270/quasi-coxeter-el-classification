"""All intervals of F4, representatives by shortest simple words."""
from collections import Counter
from itertools import combinations,product
from pathlib import Path
if not __debug__:
    raise RuntimeError('Enable Python assertions.')

def compose(x,y):return bytes(x[i] for i in y)
def dot(x,y):return sum(i*j for i,j in zip(x,y))
def neg(x):return tuple(-i for i in x)
def reflect(r,x):
    a,b=divmod(2*dot(r,x),dot(r,r))
    assert not b
    return tuple(u-a*v for u,v in zip(x,r))

def roots():
    R=set(product((-1,1),repeat=4))
    for i in range(4):
        for j in [None]+list(range(i+1,4)):
            for v in [-2,2]:
                r=tuple(2 if k==i else v if k==j else 0 for k in range(4))
                R.add(r);R.add(neg(r))
    pos=sorted(r for r in R if r>neg(r))
    return pos+list(map(neg,pos))

R=roots()
assert len(R)==48
S=[(0,2,-2,0),(0,0,2,-2),(0,0,0,2),(1,-1,-1,-1)]
T=[bytes(R.index(reflect(r,x)) for x in R) for r in R[:24]]
I=bytes(range(48))
def line(r):return R.index(r)%24
simple=[T[line(r)] for r in S]
def bfs(gens):
    D={I:()};Q=[I]
    for x in Q:
        for i,t in enumerate(gens):
            y=compose(x,t)
            if y not in D:
                D[y]=D[x]+(i,)
                Q.append(y)
    return D
short=bfs(simple)
words=bfs(T)
assert short.keys()==words.keys() and len(short)==1152
length={x:len(v) for x,v in words.items()}
def conj(x,g):return compose(g,compose(x,g))
def cases():
    rest=set(short)
    for a in short:
        if a not in rest:continue
        Q=[a];rest.remove(a)
        for y in Q:
            for t in simple:
                z=conj(y,t)
                if z in rest:rest.remove(z);Q.append(z)
        yield ''.join(str(i+1) for i in short[a]) or 'e',a,len(Q)
    assert not rest

def interval(w):
    C={w}
    Q=[w]
    for y in Q:
        for t in T:
            x=compose(y,t)
            if length[x]<length[y] and x not in C:
                C.add(x);Q.append(x)
    V=sorted(C,key=lambda x:(length[x],x))
    idx={x:i for i,x in enumerate(V)}
    edges=[];out=[[] for _ in V]
    for x in V:
        for j,t in enumerate(T):
            y=compose(x,t)
            if length[x]<length[y] and y in idx:
                out[idx[x]].append(len(edges))
                edges.append((idx[x],idx[y],j))
    return V,edges,out

def walks(out,E,x):
    yield ((x,),())
    for i in out[x]:
        for seq,ee in walks(out,E,E[i][1]):
            yield ((x,)+seq,(i,)+ee)
def facets(out,E):
    n=len(out)
    F=[p for p,b in walks(out,E,0) if p[-1]==n-1]
    links={}
    for p in F:
        for j in range(1,len(p)-1):
            q=p[:j]+p[j+1:]
            links.setdefault(q,[]).append(p)
    rem=set(F);parts=[]
    while rem:
        Q=[rem.pop()]
        for p in Q:
            for j in range(1,len(p)-1):
                for w in links[p[:j]+p[j+1:]]:
                    if w in rem:rem.remove(w);Q.append(w)
        parts.append(len(Q))
    return sorted(parts)
def check_el(V,E,out,L):
    assert len(L)==len(E)
    closed=paths=0
    for x in range(len(V)):
        words={}
        for q,edges in walks(out,E,x):
            if edges:words.setdefault(q[-1],[]).append(tuple(L[i] for i in edges))
        for lists in words.values():
            rising=[z for z in lists if all(a<b for a,b in zip(z,z[1:]))]
            assert rising==[min(lists)]
            closed+=1
            paths+=len(lists)
    return closed,paths

def check_frames(V,E,out):
    assert V[-1]==bytes((j+24)%48 for j in range(48))
    frame=[]
    for i,x in enumerate(R[:24]):
        frame.append(frozenset(j for j,y in enumerate(R[:24]) if i==j or
                               (dot(x,x)==dot(y,y) and not dot(x,y))))
    assert all(len(F)==4 and all(frame[j]==F for j in F) for F in frame)
    A={frame[i] for i in range(24) if dot(R[i],R[i])==4}
    B={frame[i] for i in range(24) if dot(R[i],R[i])==8}
    assert len(A)==len(B)==3 and not A&B
    color={}
    for i,x in enumerate(V[1:-1],1):
        if length[x]==1:color[i]=frame[T.index(x)]
        if length[x]==3:color[i]=frame[T.index(compose(V[-1],x))]
    for i,x in enumerate(V):
        if length[x]!=2:continue
        low={color[a] for a,b,_ in E if b==i}
        high={color[b] for a,b,_ in E if a==i}
        assert low==high and len(low&A)==len(low&B)==1
        color[i]=next(iter(low&A))
    cross=set()
    for flag,edges in walks(out,E,0):
        if flag[-1]!=len(V)-1:continue
        names={color[i] for i in flag[1:-1]}
        assert len(names&A)<=1 and len(names&B)<=1
        x,y=color[flag[1]],color[flag[-2]]
        if x in A and y in B:cross.add((x,y))
    assert cross==set(product(A,B))
    for F in set(frame):
        for i in F:
            for j in F:
                if i!=j:
                    q=compose(T[j],V[-1])
                    assert length[q]==3 and length[compose(T[i],q)]==2
    print("K(3,3) map: 6 frames, 9 edges, connected lifts within each frame")

def run():
    lines=Path(__file__).with_name('F4.txt').read_text('ascii').splitlines()
    lab={q[0]:list(map(int,q[1:])) for q in (s.split() for s in lines)}
    assert len(lab)==len(lines)==15
    C=list(cases())
    assert len(C)==25 and sum(k for _,_,k in C)==1152
    total=[0]*3;counts=Counter()
    for i,(word,w,k) in enumerate(C):
        d=length[w]
        V,E,out=interval(w)
        ordw=1;v=w
        while v!=I:
            v=compose(v,w)
            ordw+=1
        cc=facets(out,E)
        print(word,"class",k,"length",d,"order",ordw,"size",len(V),"components",cc)
        if i==23:
            assert d==4 and ordw==3 and cc==[54]*4 and k==16
            counts['disconnected']+=k
        elif i==24:
            assert d==4 and ordw==2 and cc==[576] and k==1
            check_frames(V,E,out)
            counts['central']+=k
        else:
            assert len(cc)==1 and not (d==4 and ordw in (2,3))
            if d<=2:
                counts['short']+=k
                continue
            t=check_el(V,E,out,lab.pop(word))
            total=[a+b for a,b in zip(total,(len(E),)+t)]
            counts['certified']+=k
    assert not lab and sum(counts.values())==1152
    assert counts=={'short':215, 'certified':920, 'disconnected':16, 'central':1}
    assert total==[3120,5711,20484]
    print("15 labeled representatives: covers, intervals, paths",*total)
    print("F4 PASS",dict(counts))
if __name__=='__main__':run()
