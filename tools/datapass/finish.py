"""finish.py FILE "message" [FILE "message" ...]: dmatch, copy ranges, fmatch (no warnings), one build,
then one commit per file (delinks.txt grows file by file; symbols/renames go with the first commit)."""
import subprocess, sys
args = sys.argv[1:]
EXTRA = []
while args and args[0] == "--extra":
    EXTRA.append(args[1]); args = args[2:]
pairs = list(zip(args[0::2], args[1::2]))
py = sys.executable
DL = "config/eur/arm9/delinks.txt"
def run(*a):
    r = subprocess.run(list(a), capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr

def has_ranges(text, f):
    lines = text.split("\n")
    j = lines.index(f + ":")
    for l in lines[j + 1:]:
        if not l.strip():
            break
        if l.strip().startswith(".") and not l.strip().startswith(".text"):
            return True
    return False

for f, _ in pairs:
    rc, out = run(py, "tools/dmatch.py", f)
    print(out.strip())
    if rc:
        sys.exit("dmatch failed: " + f)
    if not has_ranges(open(DL).read(), f):
        rc, out = run(py, "tools/datapass/copyranges.py", f)
    rc, out = run(py, "tools/fmatch.py", f)
    bad = [l for l in out.splitlines() if l.strip() and not l.startswith("MATCH 100.0%") and not l.startswith("data: this file owns")]
    if bad or "(asm)" in out:
        print(out)
        sys.exit("fmatch problems: " + f)
rc, out = run(py, "tools/build.py")
last = out.strip().splitlines()[-1]
print(last)
if "OK (c7613da8" not in last:
    print(out[-3000:])
    sys.exit("build failed")
final = open(DL).read()
rc, head = run("git", "show", "HEAD:" + DL)
cur = head
for n, (f, msg) in enumerate(pairs):
    # add f's ranges from final to cur
    fl = final.split("\n"); j = fl.index(f + ":"); k = j + 1
    block = []
    while k < len(fl) and fl[k].strip():
        block.append(fl[k]); k += 1
    cl = cur.split("\n"); j2 = cl.index(f + ":"); k2 = j2 + 1
    while k2 < len(cl) and cl[k2].strip():
        k2 += 1
    cl[j2 + 1:k2] = block
    cur = "\n".join(cl)
    if n == len(pairs) - 1:
        cur = final
    open(DL, "w", newline="\n").write(cur)
    if n == 0:
        run("git", "add", "config/eur/arm9/symbols.txt")
        run("git", "add", "config/eur/renames.txt")
        run("git", "add", "docs")
        run("git", "add", "include")
        run("git", "add", "config/eur/arm9/relocs.txt")
        for extra in EXTRA:
            run("git", "add", extra)
    run("git", "add", DL)
    run("git", "add", f)
    rc, out = run("git", "commit", "-q", "-m", msg)
    print(out.strip())
    print(run("git", "log", "--oneline", "-1")[1].strip())
print(run("git", "status", "--short")[1])
