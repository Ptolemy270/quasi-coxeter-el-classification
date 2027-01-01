# Python 3.9+, no imports or data files. Do not use -O.
if not __debug__:
    raise RuntimeError("Enable assertions")
R, I = range(8), range(7)
cube = tuple(tuple(int(u//4 != v//4 and u%4 != v%4)
                   for v in R) for u in R)

def move(A, i):
    j = i+1
    B = [list(row) for row in A]
    for k in R:
        if k != i and k != j:
            B[i][k] = B[k][i] = A[j][k]
            B[j][k] = B[k][j] = A[i][k] ^ (A[i][j] & A[j][k])
    return tuple(map(tuple, B))

graphs, ids, T = [cube], {cube: 0}, []
for A in graphs:
    row = []
    for i in I:
        B = move(A, i)
        if B not in ids:
            ids[B] = len(graphs)
            graphs.append(B)
        row.append(ids[B])
    T.append(row)
N = len(T)
assert N == 5670

counts = [0]*8
for mask in range(128):
    unused = set(range(N))
    while unused:
        counts[bin(mask).count("1")] += 1
        component = [unused.pop()]
        for a in component:
            for i in I:
                b = T[a][i]
                if mask >> i & 1 and b in unused:
                    unused.remove(b)
                    component.append(b)
print(counts)
assert sum((-1)**i * n for i, n in enumerate(counts)) == 20

known = {13, 14, 15, 37, 75, 92, 94, 182, 209, 245, 373,
         414, 766, 769, 908, 1125, 1442, 2250, 3048}
assert len(known) == 19
panels = set()
for a in range(N):
    for i in I:
        b = T[a][i]
        c = T[b][i]
        assert c == a or T[c][i] == a
        panels.add(frozenset((a, b, c)))
rounds = 0
while True:
    new = set()
    for p in panels:
        if len(p - known) == 1:
            new.update(p - known)
    if not new:
        break
    known.update(new)
    rounds += 1
assert known == set(range(N))
print(rounds, "rounds, 19 coordinates determine all", len(known))
