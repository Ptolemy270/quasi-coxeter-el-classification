"""Build the actual graph and one explicitly checked EL section.
Paths are relative to the E8-EL directory supplied by the caller.
"""
import sys
from pathlib import Path

def prepare(root, path):
    root=Path(root).resolve()
    sys.path.insert(0,str(root))
    sys.path.insert(0,str(root/'E7'))
    import sections as s
    import verify_e7 as e7
    from verify import N,R
    data=s.incidence(*s.conjugacy())
    s.match_public(data)
    out,transport,g=data
    roots=sorted((a for a in range(N) if R[a][-1]==0),key=lambda i:R[i][:7])
    inv={a:i for i,a in enumerate(roots)}
    def restrict(h):
        return bytes(inv[h[a]%N]+(63 if h[a]>=N else 0) for a in roots+[a+N for a in roots])
    vertices,level,edges=e7.interval(e7.top('E7a4'))
    source={restrict(h):x for x,h in transport.items()}
    assert len(source)==len(vertices)==8192
    names=[source[v] for v in vertices]
    label=list(map(int,(root/'E7'/'E7a4.el').read_bytes().split()))
    assert len(edges)==len(label)==59904
    assert len(out)==102014 and sum(map(len,out))==983040
    with Path(path).open('x',encoding='ascii',newline='\n') as f:
        print(len(out),file=f)
        for i,row in enumerate(out):
            nums=[v for x,t in row for v in ((x,t) if i==0 else (x,))]
            print(len(row),*nums,file=f)
        print(len(names),len(edges),file=f)
        print(*names,file=f)
        for (x,y,_),a in zip(edges,label):print(x,y,a,file=f)
    print('Graph and labels written. All local-to-global maps are checked separately.')
if __name__=='__main__':prepare(*sys.argv[1:])
