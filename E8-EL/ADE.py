"""Selected simply laced representatives in the list of minimal obstructions.
The smaller parabolics use the same simple roots as verify.py."""
from verify import I,R,N,ref,simple,product_of,mul,dual,scalar,support
from math import factorial
if not __debug__:raise RuntimeError("Enable assertions")

def run(name,diagram,exponent,order,subsize):
    d=len(diagram)
    indices=[int(s)-1 for s in diagram]
    simple_word=[simple[i] for i in indices]
    mask=sum(1<<j for j in range(N) if all(v==0 or i in indices for i,v in enumerate(R[j])))
    w=product_of(simple_word*exponent)
    q=I
    powers=[]
    for i in range(order):
        assert (q==I)==(i==0)
        powers.append(q)
        q=mul(w,q)
    assert q==I
    # Test ellipticity and compute the directed orthogonality relation on this span.
    after={}
    for i in support(mask):
        orbit=[R[p[i]] for p in powers]
        assert all(sum(c)==0 for c in zip(*orbit))
        x=[sum(k*a for k,a in enumerate(c)) for c in zip(*orbit)]
        after[i]=sum(1<<j for j in support(mask) if scalar(dual[j],x)==0)
    states={I:[mask,1,-1]}
    levels=[1]
    parent=[]
    def find(a):
        while parent[a]!=a:
            parent[a]=parent[parent[a]]
            a=parent[a]
        return a
    def join(a,b):
        a,b=find(a),find(b)
        if a!=b:parent[max(a,b)]=min(a,b)
    for r in range(d):
        nxt={}
        for x,(allowed,count,ix) in states.items():
            for j in support(allowed):
                y=mul(x,ref[j])
                val=allowed&after[j]
                if y not in nxt:
                    iy=-1 if r==d-1 else len(parent)
                    if iy>=0:parent.append(iy)
                    nxt[y]=[val,count,iy]
                else:
                    assert nxt[y][0]==val
                    nxt[y][1]+=count
                if ix>=0 and r<d-1:join(ix,nxt[y][2])
        states=nxt
        levels.append(len(nxt))
    assert set(states)=={w} and states[w][0]==0
    f=states[w][1]
    if subsize:
        b=order-1;s=d//b
        assert s*b==d
        per=factorial(d)//(factorial(b)**s)*(order**(order-2))**s
        assert f%per==0
        components=f//per
    else:components=1
    sizes={}
    for a in range(len(parent)):
        i=find(a)
        sizes[i]=sizes.get(i,0)+1
    assert len(sizes)==components
    expected={
        'D4':([1,12,18,12,1],72,[14]*3),
        'E6':([1,36,120,180,120,36,1],9720,[123]*4),
        'E8(order 5)':([1,120,840,2520,3612,2520,840,120,1],6562500,[1762]*6),
        'E8(a8)':([1,120,3240,23760,47772,23760,3240,120,1],440899200,[102012])
    }
    assert (levels,f,sorted(sizes.values()))==expected[name]
    print(name,"levels",levels,"elements",sum(levels),"facets",f,"open components",sorted(sizes.values()))
if __name__=='__main__':
    run('D4','2345',3,2,True)
    run('E6','123456',4,3,True)
    run('E8(order 5)','12345678',6,5,True)
    run('E8(a8)','12345678',5,6,False)
