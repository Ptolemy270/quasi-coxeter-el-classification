"""Run the short proof checks in a scratch directory. No third-party packages."""
from pathlib import Path
from tempfile import TemporaryDirectory
from hashlib import sha256
import argparse, os, re, shutil, subprocess, sys, time

root=Path(__file__).resolve().parent

def manifest():
    seen=set()
    for line in (root/"SHA256SUMS").read_text("ascii").splitlines():
        digest,name=line.split("  ")
        assert name and Path(name).name==name and name not in seen
        seen.add(name)
        assert sha256((root/name).read_bytes()).hexdigest()==digest,name
    assert {"cube.py","roots.py","Cube.lean","review.py","README.md"}<=seen
    for lang in ("en","zh"):
        name="E8-cube-"+lang
        assert {name+".pdf",name+".tex"}<=seen
        tex=(root/(name+".tex")).read_text("utf8")
        code=tex.split(r"\begin{verbatim}"+"\n")[1].split(r"\end{verbatim}")[0]
        assert code==(root/"cube.py").read_text("utf8")
    print("PASS",len(seen),"hashes and both printed programs",flush=True)

def execute(*cmd):
    u=subprocess.run(cmd,check=True,encoding="utf8",errors="replace",
        stdout=subprocess.PIPE,stderr=subprocess.STDOUT,env=env,cwd=work)
    print(u.stdout,end="",flush=True)
    return u.stdout

def lean(directory):
    def tool(name):
        if directory:
            return str(directory.resolve()/(name+(".exe" if os.name=="nt" else "")))
        path=shutil.which(name)
        if not path:
            raise FileNotFoundError(name)
        return path
    assert "version 4.34.0," in execute(tool("lean"),"--version")
    shutil.copyfile(root/"Cube.lean",work/"Cube.lean")
    env["LEAN_NUM_THREADS"]="2"
    a=execute(tool("lean"),"-j","2","-o","Cube.olean","Cube.lean")
    assert "sorry" not in a and "warning:" not in a
    deps=re.findall(r"'Cube\.(\w+)' depends on axioms: \[([^\]]*)\]",a)
    assert [n for n,v in deps]==["sound","result","obstruction"]
    for n,v in deps:
        standard={"propext","Classical.choice","Quot.sound"}
        vals=set(v.split(", "))
        if n=="sound":
            assert vals==standard
        else:
            assert standard<vals and len(vals)==4 and ".native_decide.ax_" in (vals-standard).pop()
    env["LEAN_PATH"]=str(work)
    a=execute(tool("leanchecker"),"--fresh","-v","Cube")
    assert "replaying Cube with --fresh" in a

if __name__=="__main__":
    if not __debug__ or sys.version_info < (3,9):
        raise RuntimeError("Use Python 3.9+ without -O")
    p=argparse.ArgumentParser()
    p.add_argument("--lean",action="store_true")
    p.add_argument("--lean-bin",type=Path,help="Lean 4.34.0 bin directory")
    args=p.parse_args()
    start=time.monotonic()
    manifest()
    env=os.environ.copy()
    for key in ("PYTHONOPTIMIZE","PYTHONPATH","LEAN_PATH"):
        env.pop(key,None)
    with TemporaryDirectory(prefix="cube-") as tmp:
        work=Path(tmp).resolve()
        for file in ("roots.py","cube.py"):
            log=execute(sys.executable,"-I","-B","-X","utf8",str(root/file))
        assert "[5670, 16065, 17037, 8370, 1950, 219, 18, 1]" in log
        assert "31 rounds, 19 coordinates determine all 5670" in log
        if args.lean or args.lean_bin:
            lean(args.lean_bin)
    print("ALL REQUESTED CHECKS PASSED in %.2fs"%(time.monotonic()-start))
