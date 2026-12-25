"""lit.py FILE SYM: replace uses of SYM by the string literal at its address (read from the ROM),
dropping the extern declaration line. C escapes for non-ASCII bytes."""
import re, sys
sys.path.insert(0, "tools")
from fmatch import Target
t = Target("eur")
path = sys.argv[1]
src = open(path).read()
for sym in sys.argv[2:]:
    a = t.resolve(sym)
    b = b""
    while True:
        c = t.read(a + len(b), 1)
        if c == b"\0":
            break
        b += c
    s = ""
    prev_hex = False
    for c in b:
        ch = chr(c)
        if 32 <= c < 127 and ch not in '"\\':
            if prev_hex and ch in "0123456789abcdefABCDEF":
                s += '" "'
            s += ch
            prev_hex = False
        elif ch in '"\\':
            s += "\\" + ch
            prev_hex = False
        elif c == 10:
            s += "\\n"; prev_hex = False
        else:
            s += "\\x%02x" % c
            prev_hex = True
    lit = '"' + s + '"'
    src = re.sub(r"^extern (const )?char %s\[\];.*\n" % sym, "", src, flags=re.M)
    src = re.sub(r"\b%s\b" % sym, lambda m: lit, src)
    print(sym, lit)
open(path, "w", newline="\n").write(src)
