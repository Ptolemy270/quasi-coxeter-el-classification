"""Generate the two extra Lean inputs and compare ordered orbit boundary data."""
import argparse
import hashlib
from pathlib import Path
import F4
import gram

def emit(name,body):
    with Path(name).open("xb") as out:
        out.write(body)
    print(name,len(body),"bytes",hashlib.sha256(body).hexdigest(),flush=True)

def orbits():
    counts,M=gram.faces(gram.generators())
    assert counts==[1,18,219,1950,8370,17037,16065,5670]
    # M[d] stores the oriented deletions of each d-vertex orbit. Insert the empty face.
    lines=["0\n"]
    M[0]=[[]]
    for d in range(1,8):
        for row in M[d]:
            lines.append(" ".join(map(str,[d]+row))+"\n")
    assert len(lines)==49330 and sum(d*n for d,n in enumerate(counts))==261051
    return "".join(lines).encode("ascii")

def tables():
    data=Path(F4.__file__).with_name('F4.txt').read_text('ascii').splitlines()
    cases={word:w for word,w,k in F4.cases()}
    graphs=[];total=edges=0
    for row in data:
        w,*s=row.split()
        V,E,out=F4.interval(cases.pop(w))
        assert len(s)==len(E)
        text=[[str(F4.length[x])] for x in V]
        for (x,y,_),lab in zip(E,s):
            text[x].extend([str(y),lab])
        graphs.append("".join(" ".join(line)+"\n" for line in text))
        print(w,len(V),len(E))
        total+=len(V);edges+=len(E)
    print("F4 graphs",len(graphs),"vertices",total,"edges",edges)
    assert len(graphs)==15 and edges==3120
    return "\n".join(graphs).encode("ascii")

def main():
    if not __debug__:raise RuntimeError("Enable assertions")
    p=argparse.ArgumentParser()
    p.add_argument("--compare", type=Path)
    a=p.parse_args()
    if a.compare:
        t=orbits()
        assert a.compare.read_bytes()==t
        print("EXACT AGREEMENT on 49330 face orbits and 261051 deletions",hashlib.sha256(t).hexdigest())
        return
    emit("Orbits.dat",orbits())
    emit("F4.graphs",tables())

if __name__=="__main__":main()
