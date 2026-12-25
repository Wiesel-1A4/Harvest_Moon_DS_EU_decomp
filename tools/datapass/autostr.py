"""autostr.py FILE: replace every dsd string symbol of the file's .data range that the file declares
as `extern (const) char data_X[];` with the literal (lit.py). Fails if the range has other symbols."""
import re, subprocess, sys
sys.path.insert(0, "tools")
from fmatch import Target
t = Target("eur")
path = sys.argv[1]
tu = open("docs/tu_split_delinks.txt").read().split("\n")
i = tu.index(path + ":")
rng = None
for line in tu[i + 1:]:
    if not line.strip():
        break
    p = line.split()
    if p[0] == ".data":
        rng = (int(p[1].split(":")[1], 16), int(p[2].split(":")[1], 16))
    elif p[0] != ".text":
        sys.exit("has other data kinds")
src = open(path).read()
syms = []
for line in open("config/eur/arm9/symbols.txt"):
    m = re.match(r"(\S+) kind:\S+ addr:0x([0-9a-fA-F]+)", line)
    if m and rng[0] <= int(m.group(2), 16) < rng[1]:
        syms.append(m.group(1))
if not syms or t.resolve(syms[0]) != rng[0]:
    sys.exit("range does not start with a symbol")
for s in syms:
    if not re.search(r"^extern (const )?char %s\[\];" % s, src, re.M):
        sys.exit("symbol not a char extern here: " + s)
r = subprocess.run([sys.executable, "tools/datapass/lit.py", path] + syms, capture_output=True, text=True)
print(r.stdout + r.stderr)
sys.exit(r.returncode)
