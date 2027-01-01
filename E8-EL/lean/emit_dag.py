"""Emit proof data for the order obstruction. No external packages.
Run from a fresh output folder with this directory and obstruction.py importable.
Only the interpretation of the rule input is needed from the root model.
The Lean checker verifies the permutation claims, all witnesses and the DAG.
"""
from collections import defaultdict
from itertools import combinations_with_replacement
from pathlib import Path
import hashlib
from obstruction import N, check, rotations, obstructions, quasi

def enc(v,d=1):
    check(0<=v<1<<(6*d))
    return bytes(33+((v>>(6*i))&63) for i in range(d))

def write(name,body):
    path = Path(name+'.cert')
    print(path,len(body),hashlib.sha256(body).hexdigest(),flush=True)
    with path.open('xb') as f:f.write(body)

def image(rule,p):
    a,b,t,M = rule
    return min(p[a],p[b]),max(p[a],p[b]),p[t],tuple(sorted(p[k] for k in M))

def rulebook(rules,gen):
    # A record has 23 bytes. Fields have widths 2,2,2,1,2*8.
    small = [enc(i,2) for i in range(N)]
    out = bytearray()
    for a,b,t,M in rules:
        out.extend(small[a]+small[b]+small[t]+enc(len(M)))
        for m in M:out.extend(small[m])
        out.extend(b'!!'*(8-len(M)))
    write('rules',out)
    index = {r:i for i,r in enumerate(rules)}
    out = bytearray()
    for p in gen:
        for i in p: out.extend(small[i])
        for r in rules:out.extend(enc(index[image(r,p)],3))
    write('maps',out)

def action(gen):
    first = bytes(range(N))
    members = [first]
    words = [b'']
    ids = {first:0}
    tables = [p+bytes(range(N,256)) for p in gen]
    for h,p in enumerate(members):
        for j,g in enumerate(tables):
            q = p.translate(g)
            if q not in ids:
                ids[q] = len(members)
                members.append(q)
                words.append(words[h]+enc(j))
    print("group",len(members),"longest word",max(map(len,words)),flush=True)
    wordbook = bytearray()
    for w in words:
        check(len(w)<=24)
        wordbook.extend(enc(len(w))+w.ljust(24,b'!'))
    write('words',wordbook)
    fixed = [p for p in members if not p[0]]
    reps = sorted({min(g[j] for g in fixed) for j in range(1,N)})
    actions = defaultdict(list)
    color = [[0]*N for i in range(N)]
    inv = {}
    for p in members:
        a = bytearray(N)
        for j,k in enumerate(p):a[k]=j
        inv[p] = ids[bytes(a)]
        i = a[0]
        for r in reps:
            j = a[r]
            actions[i,j].append(p)
            color[i][j] = r
    def reduce(S):
        if len(S)==1:
            p=next(p for p in members if p[S[0]]==0)
            return (0,),inv[p]
        profile={i:tuple(sorted(color[i][j] for j in S)) for i in S}
        def score(i,j):return color[i][j],profile[i],profile[j]
        cost=min(score(i,j) for i in S for j in S if i!=j)
        T,p=min((tuple(sorted(p[t] for t in S)),p) for i in S for j in S
                if i!=j and score(i,j)==cost for p in actions[i,j])
        return T,inv[p]
    return reduce

def build():
    print("quasi",quasi(),flush=True)
    generators=rotations()
    gen=[bytes(generators[i]) for i in (0,1,4,12)]
    rules=sorted(obstructions())
    rulebook(rules,gen)
    reduce=action(gen)
    bits=[1<<i for i in range(N)]
    full=(1<<N)-1
    indexed=defaultdict(list)
    for i,(a,b,t,m) in enumerate(rules):
        indexed[a,b].append((t,sum(bits[u] for u in m),i+1))
    def witness(S):
        placed=sum(bits[i] for i in S)
        by=defaultdict(list)
        for ij in combinations_with_replacement(S,2):
            for t,m,rid in indexed[ij]:
                if not bits[t]&placed and not m&placed:by[t].append((m,rid))
        C=sum(bits[t] for t in by)
        while C:
            D=0
            dead={}
            for t,choices in by.items():
                for m,rid in choices:
                    if m&C==m:
                        D |= bits[t]
                        dead[t]=rid
                        break
            if C==D:return placed,False,dead
            C=D
        return placed,True,{t:(by[t][0][1] if t in by else 0) for t in range(N) if not bits[t]&placed}
    # code 0 is outside C. Codes 1..len(rules) point to rules.
    # Larger codes refer to a child record together with a reindexing word.
    level={()}
    position={}
    records=[]
    links=[]
    while level:
        nxt=set()
        opened=0;count=len(links)
        for S in sorted(level):
            position[S]=len(records)
            placed,whole,why=witness(S)
            check(why)
            opened+=whole
            buf=bytearray(enc(placed,20)+enc(int(whole)))
            for t in range(N):
                if t not in why:
                    buf.extend(b'!!!!')
                elif why[t]:
                    buf.extend(enc(why[t],4))
                else:
                    check(whole)
                    U,h=reduce(S+(t,))
                    nxt.add(U)
                    links.append((U,h))
                    buf.extend(enc(len(rules)+len(links),4))
            records.append(buf)
        print("layer",len(next(iter(level))),len(level),opened,len(links)-count,len(nxt),flush=True)
        level=nxt
    out=bytearray()
    for T,h in links:
        out.extend(enc(len(records)-1-position[T],3)+enc(h,3))
    write('links',out)
    write('nodes',b''.join(reversed(records)))
    print("nodes",len(records),"transitions",len(links),flush=True)

if __name__=="__main__":build()
