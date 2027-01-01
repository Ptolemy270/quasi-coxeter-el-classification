"""Check simple connectivity from the rank 1,2,3 truncation.
Pass the E8-EL review directory as the first argument.
"""
from collections import deque
from pathlib import Path
import sys

def check(ok, message):
    if not ok: raise ValueError(message)

def verify(levels, out):
    atoms = [x for x,k in enumerate(levels) if k==1]
    rank2 = [x for x,k in enumerate(levels) if k==2]
    rank3 = [x for x,k in enumerate(levels) if k==3]
    graph = {x:set() for x in atoms+rank2}
    below = {y:[] for y in rank3}
    for a in atoms:
        for x,t in out[a]:
            graph[a].add(x)
            graph[x].add(a)
    for x in rank2:
        for y,t in out[x]: below[y].append(x)
    edges = {(a,x) for a in atoms for x in graph[a]}
    # Breadth first spanning tree; paths in it provide a fixed reference.
    marked = set()
    root=atoms[0]
    reached = {root}
    queue=deque([root])
    while queue:
        x = queue.popleft()
        for y in sorted(graph[x]):
            if y not in reached:
                reached.add(y)
                queue.append(y)
                marked.add(tuple(sorted((x,y))))
    check(len(marked)+1==len(reached)==len(graph) and marked<=edges, "tree")
    print("ranks",len(atoms),len(rank2),len(rank3),"edges",len(edges),"tree",len(marked))
    # For a rank-three y, the graph strictly underneath it is coned off by y.
    # Add an edge if its endpoints already have a marked path in that graph.
    # Within a pass use only the edges marked before that pass.
    while len(marked)<len(edges):
        new=set()
        for y in rank3:
            links=[(a,x) for x in below[y] for a in graph[x]]
            local={}
            for a,x in links:
                if (a,x) in marked:
                    local.setdefault(a,[]).append(x)
                    local.setdefault(x,[]).append(a)
            group={}
            for r in local:
                if r in group:continue
                group[r]=r
                todo=[r]
                for u in todo:
                    for v in local[u]:
                        if v not in group:
                            group[v]=r
                            todo.append(v)
            for a,x in links:
                if (a,x) not in marked and a in group and group[a]==group.get(x):
                    new.add((a,x))
        print("new",len(new))
        check(bool(new) and new<=edges,"incomplete closure")
        marked.update(new)
    check(marked==edges,"all edges")
    # Also check that all cones subsequently added have connected bases.
    # Process vertices from the bottom. Each lower cover contributes its
    # own connected cone, with overlaps whenever they share some atom.
    support=[0]*len(out)
    conn=[[] for _ in range(len(out))]
    for i,a in enumerate(atoms):support[a]=1<<i
    counts=[0]*8
    for x,k in enumerate(levels):
        if k<1 or k>7:continue
        if k>=3:
            todo=conn[x]
            check(bool(todo),"empty base")
            current=todo[0]
            while True:
                old=current
                for u in todo:
                    if u&current:current|=u
                if current==old:break
            check(current==support[x],"disconnected lower open interval")
            counts[k]+=1
        for y,_ in out[x]:
            if k<7:
                support[y]|=support[x]
                conn[y].append(support[x])
    print("connected bases at ranks 3 through 7",counts[3:])
    check(sum(counts)==102012-3360,"uncovered vertex")
    print("PASS fundamental group is trivial")

if __name__=="__main__":
    sys.path.insert(0,str(Path(sys.argv[1]).resolve()))
    import verify as v
    levels,keys,out=v.build(8)
    verify(levels,out)
