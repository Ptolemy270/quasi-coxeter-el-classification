"""Derive rule witnesses directly from the first four levels of the E8a8 graph.
The rule order is that of emit_dag.py. Only the first level is renumbered.
"""
from collections import defaultdict,Counter
from itertools import combinations,product
from pathlib import Path
import hashlib
from verify import build,R
import obstruction
from emit_dag import enc,write

def emit():
    levels,keys,out=build(8)
    stop=levels.index(5)
    # Number one-dimensional subspaces by the ambient-vector order of obstruction.py.
    def line(i):
        v=tuple(sum(c*a[j] for c,a in zip(R[i],obstruction.simple)) for j in range(8))
        return obstruction.number(v)
    vertex=list(range(stop))
    for y,i in out[0]:
        vertex[y]=1+line(i)
    obstruction.check(sorted(vertex)==list(range(stop)))
    down=[[] for i in vertex]
    up=[[] for i in vertex]
    for a in range(stop):
        if levels[a]==4:break
        for b,t in out[a]:
            x,y=vertex[a],vertex[b]
            up[x].append(y)
            down[y].append(x)
    for s in down:s.sort()
    body=''.join(' '.join(map(str,[i]+p))+'\n' for i,p in enumerate(down)).encode('ascii')
    print("truncated graph",len(down),sum(map(len,down)),hashlib.sha256(body).hexdigest(),flush=True)
    with Path('lower.graph').open('xb') as f:f.write(body)
    records={}
    def record(i,j,t,M,z,a,b):
        if i>j:i,j,a,b=j,i,b,a
        key=(i-1,j-1,t-1,tuple(sorted(k-1 for k in M)))
        obstruction.check(key not in records)
        records[key]=(z,a,b)
    family=Counter()
    for x in range(121):
        cones=defaultdict(dict)
        for a in up[x]:
            for y in up[a]:
                for z in up[y]:cones[z].setdefault(y,[]).append(a)
        for z,rows in cones.items():
            vertices=set().union(*rows.values())
            if len(vertices)!=6:continue
            opposite=set(combinations(sorted(vertices),2))
            for row in rows.values():
                opposite.difference_update(combinations(sorted(row),2))
            obstruction.check(len(opposite)==1)
            a,b=opposite.pop()
            rest=vertices-{a,b}
            family[int(bool(x))]+=1
            if x==0:
                record(a,a,b,rest,z,a,b)
                record(b,b,a,rest,z,b,a)
            else:
                def alt(q):return set(down[q])-{x}
                need=set().union(*(alt(q) for q in rest))
                for i,j in product(alt(a),alt(b)):
                    record(i,j,x,need,z,a,b)
    rules=sorted(obstruction.obstructions())
    obstruction.check(records.keys()==set(rules))
    print("validated",len(rules),"induced instances",family,flush=True)
    write("cones",b"".join(enc(t,3) for rule in rules for t in records[rule]))

if __name__=="__main__":emit()
