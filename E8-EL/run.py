"""Rebuild and check the finite certificates in a new temporary directory."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
import hashlib
import os
import re
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parent
MODULES = ("ELCheck RisingPrefix ReadData CaseE8a2 CaseE8a3 CaseE8a4 CaseE8a5 CaseE8a6 "
           "CaseE8a7 Refute ReadDAG ReaderTests NoOrder Bridge CaseE8a8 E8Verified "
           "CaseE7 CaseE7a1 CaseE7a2 CaseE7a3 CaseE7a4 CaseE8a0 CaseE8a1 AllVerified "
           "CaseF4 OrbitProof CaseOrbits Extended").split()
PY = [sys.executable, "-B", "-s", "-X", "utf8"]
EXE = ".exe" if os.name == "nt" else ""

def check(ok, msg):
    if not ok:
        raise RuntimeError(msg)

def hashes(manifest, directory):
    names = set()
    for line in manifest.read_text(encoding="ascii").splitlines():
        digest, name = line.split("  ")
        check(name not in names and not Path(name).is_absolute()
              and ".." not in Path(name).parts, "invalid manifest")
        names.add(name)
        data = (directory/name).read_bytes()
        check(hashlib.sha256(data).hexdigest() == digest, "SHA-256 mismatch: "+name)
    print("SHA-256 PASS",manifest.name,len(names),flush=True)
    return names

def replay(opts, folder):
    env = os.environ.copy()
    env.pop("PYTHONOPTIMIZE", None)
    env["PYTHONPATH"] = os.pathsep.join([str(ROOT), str(ROOT/"E7"), str(ROOT/"lean")])
    def run(*args, capture=False):
        print("+", " ".join(map(str,args)),flush=True)
        t = time.monotonic()
        res = subprocess.run(args, cwd=folder, env=env, stdout=subprocess.PIPE if capture else None,
                             stderr=subprocess.STDOUT if capture else None)
        output = res.stdout.decode("utf-8","replace") if capture else ""
        if capture:
            print(output,end="",flush=True)
        res.check_returncode()
        print("elapsed %.2fs"%(time.monotonic()-t),flush=True)
        return output

    def compile_cpp(stem, standard="17", location=ROOT):
        cxx = opts.cxx or os.environ.get("CXX") or ("cl" if EXE else "c++")
        source = location/(stem+".cpp")
        binary = folder/(stem+EXE)
        if Path(cxx).stem.lower() in ("cl","clang-cl"):
            run(cxx,"/nologo","/O2","/EHsc","/std:c++"+standard,"/utf-8",source,"/Fe:"+str(binary))
        else:
            run(cxx,"-std=c++"+standard,"-O3",source,"-o",binary)
        return binary
    if opts.topology_only:
        check(not any((opts.inputs,opts.lean,opts.cpp,opts.walk,opts.search,opts.order_cpp)),
              "--topology-only does not run other sets of checks")
    else:
        for file in ("gram.py", "pair.py", "F4.py", "H.py", "small_independent.py",
                     "ADE.py", "frames.py", "pieces.py", "short.py", "obstruction.py"):
            run(*PY,ROOT/file)
        run(*PY,ROOT/"verify.py","--dump",folder)
        run(*PY,ROOT/"verify.py","--dump",folder,"0","1")
        run(*PY,ROOT/"E7"/"verify_e7.py")
        run(*PY,ROOT/"sections.py","--public")
        if opts.inputs or opts.lean:
            run(*PY,ROOT/"lean"/"emit_e7.py")
            run(*PY,ROOT/"lean"/"emit_dag.py")
            run(*PY,ROOT/"lean"/"emit_local.py")
            run(*PY,ROOT/"lean"/"emit_extra.py")
            shutil.copyfile(ROOT/"pair.txt",folder/"pair.txt")
            names = hashes(ROOT/"lean"/"inputs.sha256",folder)
            check(names == {p.name for p in folder.iterdir()} and len(names)==23, "input set")
    if opts.topology or opts.topology_only:
        here = ROOT/"topology"
        graph = folder/"poset.in"
        run(*PY, here/"simply.py", ROOT)
        run(*PY, here/"prepare.py", ROOT, graph)
        run(compile_cpp("minors","17",here),graph,here)
        run(compile_cpp("steenrod","17",here),graph,here)
    if opts.search:
        s = ROOT/"search"
        make = compile_cpp("make","20",s)
        search = compile_cpp("guided","20",s)
        seeds = (s/"seeds.txt").read_text("ascii").splitlines()
        check(len(seeds)==6,"missing priority orders")
        for j,line in enumerate(seeds,2):
            values = list(map(int,line.split()))
            check(values[0]==j and sorted(values[2:])==list(range(120)),"priority seed")
            seed = folder/("a%d.p"%j)
            seed.write_bytes((line+"\n").encode("ascii"))
            run(make,str(j),s/"words.txt")
            params = [19,33,4,24,5680] if j==7 else [1,85,8,30,0]
            rand,noise,tabu,boost,mode = map(str,params)
            tag = "found"+str(j)
            run(search,str(j),seed,"0",rand,tag,"4","9000000",noise,tabu,boost,"3600",mode,"-")
            got = (folder/(tag+".el")).read_bytes().replace(b"\r\n",b"\n")
            want = (ROOT/"labels"/("E8a%d.el"%j)).read_bytes()
            check(got==want,"search result different for "+tag)
            first = (folder/(tag+".fix")).read_text("ascii").splitlines()[0]
            check(list(map(int,first.split()))==values[:2],"changed winner count")
            print("SEARCH MATCH E8a%d"%j,flush=True)
    if opts.cpp or opts.walk:
        out = folder/"direct-orbits.dat"
        run(compile_cpp("incidence"),out,ROOT/"pair.txt")
        run(*PY,ROOT/"lean"/"emit_extra.py","--compare",out)
        checker = compile_cpp("verify")
        for j in range(8):
            name = "E8a"+str(j)
            out = folder/(name+".out")
            run(checker,str(j),ROOT/"labels"/(name+".el"),"--graph",out,*(["--all"] if opts.walk else []))
            check(out.read_bytes()==(folder/(name+".graph")).read_bytes(),"C++ graph mismatch "+name)
            # Negative control. In each supplied table this destroys a winning turn.
            labels = (ROOT/"labels"/(name+".el")).read_bytes().splitlines()
            idx = min(range(120),key=lambda t:int(labels[t]))
            labels[idx] = b"2147483646"
            bad = folder/(name+".damaged")
            bad.write_bytes(b"\n".join(labels)+b"\n")
            fail = subprocess.run([checker,str(j),bad],cwd=folder,env=env,capture_output=True)
            check(fail.returncode==1 and b"non-EL interval" in fail.stderr and
                  b"REJECT EL" in fail.stderr,"failed control "+name)
            print("CONTROL",name,"edge",idx,fail.stderr.decode("ascii").splitlines()[0],flush=True)
            bad.unlink()
        print("C++ and Python positive graphs identical",flush=True)
    if opts.order_cpp:
        run(compile_cpp("order"))
    if opts.lean:
        def tool(name):
            if opts.lean_bin:
                return str(opts.lean_bin.resolve()/(name+EXE))
            found = shutil.which(name)
            check(found,"Missing "+name)
            return found
        lean = tool("lean")
        # Set the path to the new scratch tree and the toolchain's own library.
        env.pop("LEAN_PATH",None)
        env["LEAN_NUM_THREADS"] = "2"
        version = run(lean,"--version",capture=True)
        check("version 4.34.0," in version,"use Lean 4.34.0")
        prefix = subprocess.check_output([lean,"--print-prefix"],cwd=folder,env=env,
                                         encoding="utf-8").strip()
        env["LEAN_PATH"] = os.pathsep.join([str(folder),str(Path(prefix)/"lib"/"lean")])
        for mod in MODULES:
            src = folder/(mod+".lean")
            shutil.copyfile(ROOT/"lean"/src.name,src)
            log = run(lean,"-j","2","-o",mod+".olean",src,capture=True)
            count = {"Extended":17,"AllVerified":15,"E8Verified":8,"NoOrder":1,
                     "CaseE8a8":2,"CaseF4":1,"CaseOrbits":1}.get(mod,int(mod.startswith("CaseE")))
            check("sorry" not in log and log.count(".native_decide.ax_")==count,
                  "axiom report "+mod)
            if mod in ("E8Verified","AllVerified","Extended"):
                block = re.search(r"depends on axioms:\s*\[([^\]]*)\]",log)
                check(block is not None,"missing final axiom report")
                ax = {s.strip() for s in block[1].split(",")}
                base = {"propext","Classical.choice","Quot.sound"}
                check(len(ax)==count+3 and base<=ax and
                      all(".native_decide.ax_" in s for s in ax-base),"unexpected axiom")
        log = run(tool("leanchecker"),"--fresh","-v","Extended",capture=True)
        check("replaying Extended with --fresh" in log,"no replay report")

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--inputs",action="store_true",help="also rebuild or copy and hash all 23 Lean inputs")
    p.add_argument("--lean",action="store_true",help="rebuild inputs, compile and replay with Lean 4.34.0")
    p.add_argument("--lean-bin",type=Path,help="Lean 4.34.0 bin directory")
    p.add_argument("--cpp",action="store_true",help="independent C++17 reconstruction and comparison")
    p.add_argument("--walk",action="store_true",help="as --cpp but visit every chain individually")
    p.add_argument("--order-cpp",action="store_true",help="C++17 refutation with pair reduction only")
    p.add_argument("--search",action="store_true",help="recreate all six labels from fixed priority orders (C++20)")
    p.add_argument("--cxx",help="C++ compiler executable")
    p.add_argument("--keep",type=Path,help="store generated files in a NEW directory")
    p.add_argument("--topology",action="store_true",help="include the full integral homology and homotopy checks (C++17)")
    p.add_argument("--topology-only",action="store_true",help="only check the exceptional homotopy type, including its E7 section")
    opts = p.parse_args()
    check(sys.version_info >= (3,9) and __debug__,"use Python 3.9+ without -O")
    t = time.monotonic()
    hashes(ROOT/"SHA256SUMS",ROOT)
    if opts.keep:
        target = opts.keep.resolve()
        target.mkdir()
        replay(opts,target)
    else:
        with TemporaryDirectory(prefix="e8-") as tmp:
            replay(opts,Path(tmp).resolve())
    print("ALL REQUESTED CHECKS PASSED in %.2fs"%(time.monotonic()-t))

if __name__=="__main__":
    main()
