"""Integer certificate for H_4. No matrix elimination, no numerical libraries."""
from pathlib import Path
from gram import faces, generators

def read(block):
    v={}
    for line in block.splitlines():
        i,a=map(int,line.split())
        assert 0<=i<17037 and a and i not in v
        v[i]=a
    return v

def boundary(z,cols):
    values={}
    for i,t in z.items():
        for k,j in enumerate(cols[i]):
            values[j]=values.get(j,0)+(-1)**k*t
    return {i:a for i,a in values.items() if a}

def coboundary(u,cols):
    values=[sum((-1)**k*u.get(j,0) for k,j in enumerate(col)) for col in cols]
    return {i:a for i,a in enumerate(values) if a}

def main():
    c,D=faces(generators())
    assert c[5]==17037
    data=Path(__file__).with_name('pair.txt').read_text('ascii')
    z,u=map(read,data.strip().split('\n\n'))
    assert len(z)==42 and {abs(a) for a in z.values()}=={1}
    assert len(u)==4658 and max(map(abs,u.values()))<=9
    assert not boundary(z,D[5])
    assert not coboundary(u,D[6])
    a=sum(t*u.get(i,0) for i,t in z.items())
    assert a==12
    print("cycle",len(z),"cocycle",len(u),"pairing",a)
    print("NONZERO FOURTH RATIONAL HOMOLOGY")
    # Deliberately damage each vector separately. Both failures must be detected.
    z[min(z)]*=2
    u[min(u)]*=2
    assert boundary(z,D[5])
    assert coboundary(u,D[6])
    print("Both damaged vectors detected.")

if __name__=="__main__":main()
