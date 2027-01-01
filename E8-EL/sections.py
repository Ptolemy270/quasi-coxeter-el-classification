"""All 240 maximal proper subintervals of [1,c^5] have the same E7(a4) type.
Only integer root calculations are used. Optionally compare the incidence
and the public E7(a4) edge labels by transporting them to one section.
"""
import argparse
from pathlib import Path
from verify import R,dual,scalar,product_of,ref,mul,I,N,simple,WORDS,build,check

def word(s):
    return product_of([simple[int(i)-1] for i in s])

def inverse(p):
    a=bytearray(len(p))
    for k,j in enumerate(p):a[j]=k
    return bytes(a)

def conjugacy():
    w=word(WORDS[8])
    t=R.index((2,3,4,5,4,3,2,1))
    v=w[t]
    check(v%N==119 and all(scalar(dual[v%N],R[i])==0 for i in simple[:7]),"normal")
    g=word("4567561324132")
    h=word("7654321"*3)
    check(mul(g,mul(ref[t],w))==mul(h,g),"conjugacy")
    gens=set()
    for j in range(N):
        p=mul(ref[j],ref[w[j]%N])
        check(mul(p,w)==mul(w,p),"centralizing generator")
        gens.add(p)
    orbit={t}
    todo=[t]
    for i in todo:
        for p in gens:
            u=p[i]%N
            if u not in orbit:
                orbit.add(u)
                todo.append(u)
    check(len(orbit)==N,"transitivity on root lines")
    print("centralizers",len(gens),"orbit",len(orbit),"t",t,"root",R[t])
    print("normal",R[v],"g=4567561324132","g(s_t w)g^-1=(7654321)^3")
    return w,t,g,h

def incidence(w,t,g,h):
    # Left multiplication by s_t followed by conjugation by g, on [s_t,w].
    levels,_,out=build(8)
    x=next(y for y,i in out[0] if i==t)
    mapped={x:I}
    todo=[x]
    edges=0
    counts=[0]*8
    allowed={i for i in range(N) if R[i][-1]==0}
    check(len(allowed)==63,"E7 subsystem")
    for v in todo:
        counts[levels[v]-1]+=1
        for y,i in out[v]:
            j=g[i]%N
            check(j in allowed,"image outside E7")
            b=mul(mapped[v],ref[j])
            if y not in mapped:
                todo.append(y)
                mapped[y]=b
            check(mapped[y]==b,"inconsistent transport")
            edges+=1
    check(len(set(mapped.values()))==len(mapped)==8192 and mapped[len(out)-1]==h,"bijection")
    print("transported",len(mapped),"vertices",edges,"edges",counts)
    return out,mapped,g

def match_public(data):
    import verify_e7 as e7
    out,mapped,g=data
    rr=sorted((i for i in range(N) if R[i][-1]==0),key=lambda i:R[i][:7])
    v={j:i for i,j in enumerate(rr)}
    def convert(p):
        return bytes(v[p[j]%N]+(63 if p[j]>=N else 0) for j in rr+[j+N for j in rr])
    keys={x:convert(p) for x,p in mapped.items()}
    vertices,levels,edges=e7.interval(e7.top('E7a4'))
    check(set(vertices)==set(keys.values()),"published E7 vertex set")
    ids={u:k for k,u in enumerate(vertices)}
    induced=sorted((ids[keys[x]],ids[keys[y]],v[g[i]%N]) for x in mapped for y,i in out[x])
    check(edges==induced,"all right reflection IDs and endpoints match")
    E7=Path(e7.__file__).resolve().parent
    labels=list(map(int,(E7/'E7a4.el').read_bytes().split()))
    intervals,paths,falling=e7.exhaustive(levels,induced,labels)
    print("E7a4 labels on transported section: PASS",
          "nontrivial",sum(intervals[1:]),"paths",sum(paths),"falling",falling)

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--incidence",action="store_true")
    p.add_argument("--public",action="store_true",help="requires published verify_e7.py and E7a4.el")
    opts=p.parse_args()
    q=conjugacy()
    if opts.incidence or opts.public:data=incidence(*q)
    if opts.public:match_public(data)
