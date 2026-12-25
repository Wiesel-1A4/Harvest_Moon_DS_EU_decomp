"""endsyms.py [--add] FILE...: check that every data range of each file (docs/tu_split_delinks.txt) ends
at an address that has a symbol (dsd needs one there, docs/MATCHING.md "Data pass"); with --add, add
the missing ones as `data_XXXXXXXX kind:data(any)` through tools/rename.py --add [DP2]."""
import re, subprocess, sys
args = sys.argv[1:]
ADD = "--add" in args
files = [a for a in args if a != "--add"]
have = set()
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"\S+ kind:\S+ addr:0x([0-9a-fA-F]+)", line)
    if m:
        have.add(int(m.group(1), 16))
tu = open("docs/tu_split_delinks.txt").read().split("\n")
for f in files:
    i = tu.index(f + ":")
    for line in tu[i + 1:]:
        if not line.strip():
            break
        p = line.split()
        if p[0] == ".text":
            continue
        e = int(p[2].split(":")[1], 16)
        if e not in have:
            print("%s %s: no symbol at end 0x%08x" % (f, p[0], e))
            if ADD:
                r = subprocess.run([sys.executable, "tools/rename.py", "--add",
                                    "data_%08x kind:data(any) addr:0x%08x" % (e, e)], capture_output=True, text=True)
                print("   ", (r.stdout + r.stderr).strip())
                have.add(e)
