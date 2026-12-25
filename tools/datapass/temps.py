"""temps.py FILE SYM...: replace `extern const int SYM;` const-ref temporaries by their literal value."""
import re, sys
sys.path.insert(0, "tools")
from fmatch import Target
t = Target("eur")
path = sys.argv[1]
src = open(path).read()
for sym in sys.argv[2:]:
    a = t.resolve(sym)
    m = re.search(r"^extern const (int|u32|s32|u16|s16|u8|s8) %s;.*\n" % sym, src, re.M)
    ty = m.group(1)
    size = {"int": 4, "u32": 4, "s32": 4, "u16": 2, "s16": 2, "u8": 1, "s8": 1}[ty]
    v = int.from_bytes(t.read(a, size), "little", signed=not ty.startswith("u"))
    src = src[:m.start()] + src[m.end():]
    lit = ("0x%x" % v) if v > 9 else str(v)
    if v < 0:
        lit = str(v)
    src = re.sub(r"\b%s\b" % sym, lit, src)
    print(sym, ty, lit)
open(path, "w", newline="\n").write(src)
