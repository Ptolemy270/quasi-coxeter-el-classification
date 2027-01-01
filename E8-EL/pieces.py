"""Each component of each disconnected minimal open interval.
Count facets and reduced Euler characteristics, and recover a full-rank
reflection subgroup directly from one flag in each component.
"""
from collections import Counter
import H
import F4
import verify as E

if not __debug__:raise RuntimeError("Enable assertions")

def inv(x):
    y=bytearray(len(x))
    for i,j in enumerate(x):y[j]=i
    return bytes(y)

def report(name,I,w,dn,mul,nt):
    # dn contains the down-neighbors, including incidences to endpoints.
    order=[w]
    rank={w:0}
    for x in order:
        for y in dn[x]:
            if y not in rank:
                rank[y]=rank[x]+1
                order.append(y)
            assert rank[y]==rank[x]+1
    assert order[-1]==I and len(order)==len(dn)
    n=len(order)
    # Compute lower ideals as bitsets. The bit positions are local to this run.
    verts=order[::-1]
    pos={x:j for j,x in enumerate(verts)}
    lower=[0]*n
    paths=[0]*n
    mu=[0]*n
    mu[0]=paths[0]=1
    for i in range(1,n):
        x=verts[i]
        for y in dn[x]:
            j=pos[y]
            assert j<i
            lower[i]|=lower[j]|(1<<j)
            paths[i]+=paths[j]
        mu[i]=-sum(mu[j] for j in E.support(lower[i]))
    assert lower[-1]==(1<<(n-1))-1
    # Union-find on covers of the open interval.
    p=list(range(n))
    def root(i):
        while p[i]!=i:
            p[i]=p[p[i]]
            i=p[i]
        return i
    for i in range(1,n-1):
        for y in dn[verts[i]]:
            if y!=I:
                a,b=root(i),root(pos[y])
                p[max(a,b)]=min(a,b)
    parts={}
    for i in range(1,n-1):parts.setdefault(root(i),set()).add(verts[i])
    assert len(parts)>1
    data=Counter();count=0
    for part in parts.values():
        tops=sorted(set(dn[w])&part)
        assert tops
        f=sum(paths[pos[x]] for x in tops)
        count+=f
        cmu=-1-sum(mu[pos[x]] for x in part)
        # Generate the subgroup of one maximal chain and check exact membership.
        x=w
        gens=[]
        while x!=I:
            y=tops[0] if x==w else min(dn[x])
            a=mul(inv(y),x)
            assert mul(a,a)==I and mul(y,a)==x and a in nt
            gens.append(a)
            x=y
        assert len(gens)==rank[I]
        sub={I}
        todo=[I]
        for x in todo:
            for t in gens:
                y=mul(x,t)
                if y not in sub:sub.add(y);todo.append(y)
        assert (sub&dn.keys())==part|{w,I}
        assert (set(nt)&sub)=={t for t in part if I in dn[t]}
        assert (-1)**rank[I]*cmu>0
        data[len(part),f,cmu,len(sub)]+=1
    assert count==paths[-1] and mu[-1]==len(parts)-1+sum(k[2]*v for k,v in data.items())
    print(name,"rank",rank[I],"vertices",n,"reduced Euler",mu[-1],
          "components",sorted(data.items()),flush=True)
    expected={
        'H3-9':{(6,6,-1,8):5},
        'H4-25':{(47,150,16,100):6}, 'H4-32':{(47,150,16,100):6},
        'H4-26':{(40,125,14,120):5,(47,150,16,100):1},
        'H4-28':{(52,192,27,192):5},
        'H4-31':{(23,54,4,36):10},
        'F4':{(23,54,4,36):4},
        'D4':{(14,24,1,16):3},
        'E6':{(123,2430,8,216):4},
        'E8':{(1762,1093750,196,14400):6}
    }
    assert data==expected[name]
    return data

def small(name,I,T,w,length):
    queue=[w];dn={w:[]}
    for x in queue:
        for t in T:
            y=H.comp(x,t)
            if length[y]<length[x]:
                if y not in dn:dn[y]=[];queue.append(y)
                dn[x].append(y)
    return report(name,I,w,dn,H.comp,T)

def large(name,nodes,power,order):
    js=[int(i)-1 for i in nodes]
    w=E.product_of([E.simple[j] for j in js]*power)
    mask=sum(1<<i for i,r in enumerate(E.R[:120]) if all(not a or j in js for j,a in enumerate(r)))
    perms=[E.I]
    for i in range(1,order):perms.append(E.mul(perms[-1],w))
    assert E.mul(perms[-1],w)==E.I
    after={}
    for i in E.support(mask):
        v=[sum(j*a for j,a in enumerate(c)) for c in zip(*(E.R[x[i]] for x in perms))]
        after[i]=sum(1<<j for j in E.support(mask) if E.scalar(v,E.dual[j])==0)
    allowed={E.I:mask}
    dn={E.I:[]}
    queue=[E.I]
    for x in queue:
        for i in E.support(allowed[x]):
            y=E.mul(x,E.ref[i]);a=allowed[x]&after[i]
            if y not in dn:
                dn[y]=[];queue.append(y);allowed[y]=a
            assert allowed[y]==a
            dn[y].append(x)
    assert queue[-1]==w and not allowed[w]
    return report(name,E.I,w,dn,E.mul,[E.ref[i] for i in E.support(mask)])

def main():
    for n in (3,4):
        I,S,T=H.roots(n)
        length={x:len(v) for x,v in H.close(I,T).items()}
        for j,C in enumerate(H.cases(H.close(I,S),S)):
            w=C[0]
            if (n==3 and len(C)==1 and w!=I) or (n==4 and j in (25,26,28,31,32)):
                small('H%d-%d'%(n,j),I,T,w,length)
    w=next(w for word,w,k in F4.cases() if word=='1213213432132343')
    small('F4',F4.I,F4.T,w,F4.length)
    large('D4','2345',3,2)
    large('E6','123456',4,3)
    large('E8','12345678',6,5)

if __name__=='__main__':main()
