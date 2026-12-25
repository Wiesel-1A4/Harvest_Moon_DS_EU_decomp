"""batch.py FILE...: autodata each file; keep it if dmatch and fmatch pass, else restore it."""
import subprocess, sys
py = sys.executable
def run(*a):
    r = subprocess.run(list(a), capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr
GEN = "tools/datapass/autodata.py"
args = sys.argv[1:]
if args[0] == "--gen":
    GEN = args[1]; args = args[2:]
for f in args:
    rc, out = run(py, GEN, f)
    if rc and "no pointer runs" in out:
        run("git", "checkout", f)
        rc, out = run(py, "tools/datapass/autostr.py", f)
    if rc:
        print("SKIP", f, out.strip().splitlines()[-1] if out.strip() else "")
        run("git", "checkout", f)
        continue
    rc, dm = run(py, "tools/dmatch.py", f)
    rc2, fm = run(py, "tools/fmatch.py", f)
    bad = [l for l in fm.splitlines() if l.strip() and not l.startswith("MATCH 100.0%") and not l.startswith("warning: object defines data")]
    if rc or bad:
        print("FAIL", f, (dm.strip().splitlines() + [""])[1][:150], bad[:1])
        run("git", "checkout", f)
    else:
        print("OK  ", f)
