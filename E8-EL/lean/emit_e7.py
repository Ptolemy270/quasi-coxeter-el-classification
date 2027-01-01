"""Rebuild the five E7 graphs with the published E7 verifier."""
import hashlib
from pathlib import Path
import verify_e7 as e

def one(name):
    r = Path(e.__file__).resolve().parent
    _,lev,edges = e.interval(e.top(name))
    labels = list(map(int,(r/(name+".el")).read_bytes().split()))
    if len(labels)!=len(edges):
        raise ValueError("E7 length")
    lines = [[str(d)] for d in lev]
    for (x,y,_),a in zip(edges,labels):
        lines[x].extend((str(y),str(a)))
    body = "".join(" ".join(t)+"\n" for t in lines).encode("ascii")
    with Path(name+".graph").open("xb") as f:
        f.write(body)
    print(name,len(lines),len(edges),hashlib.sha256(body).hexdigest(),flush=True)

if __name__=="__main__":
    for key in e.CASES:
        one(key)
