"""Split a function that dsd merged with the out-of-line function emitted right after it.

mwcc stops inlining inside huge functions and emits the small inline functions out of line directly
after them; when such a copy is only reached by `bl` from the big function, dsd may count it as part
of it. This gives the tail its own symbol in symbols.txt (shrinking the owner) and moves its words
out of the owner's asm block into a new asm block `func_<addr>` (the owner must still be asm). The
inverse of tools/fold_tail.py.

usage: python tools/split_func.py SRC_FILE OWNER_ADDR SPLIT_ADDR [--version eur]
"""
import argparse
import re
from pathlib import Path

from paths import REPO


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("owner")
    ap.add_argument("split")
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    owner, split = int(a.owner, 16), int(a.split, 16)
    name = "func_%08x" % split

    sym = REPO / "config" / a.version / "arm9" / "symbols.txt"
    lines = sym.read_text(encoding="utf-8").split("\n")
    for i, l in enumerate(lines):
        if l.endswith(" addr:0x%08x" % owner) and "kind:function" in l:
            m = re.search(r"kind:function\((arm|thumb)[^)]*size=0x([0-9a-f]+)", l)
            size = int(m.group(2), 16)
            assert owner < split < owner + size, "split address is not inside the owner"
            assert (split - owner) % 4 == 0
            lines[i] = l.replace("size=0x%x" % size, "size=0x%x" % (split - owner))
            new = "%s kind:function(%s,size=0x%x) addr:0x%08x" % (name, m.group(1), owner + size - split, split)
            lines.insert(i + 1, new)
            break
    else:
        raise SystemExit("no function symbol at the owner address")
    assert not any(l.startswith(name + " ") for l in lines[:i + 1] + lines[i + 2:]), name + " exists"

    src = Path(a.src)
    text = src.read_text(encoding="utf-8")
    om = re.search(r"// 0x%08x\nasm [^\n]*\{\n    nofralloc\n(.*?)^\}\n" % owner, text, re.S | re.M | re.I)
    assert om, "owner is not an asm block in " + a.src
    body = om.group(1).split("\n")[:-1]  # one 4-byte word per line
    k = (split - owner) // 4
    assert len(body) * 4 == size, f"asm block has {len(body)} words, symbol size is {size:#x}"
    head, tail = body[:k], body[k:]
    new_text = (text[:om.start(1)] + "\n".join(head) + "\n}\n\n"
                + "// 0x%08x\nasm void %s(void) {\n    nofralloc\n" % (split, name)
                + "\n".join(tail) + "\n" + text[om.end(1):])  # the old closing brace closes the new block

    sym.write_text("\n".join(lines), encoding="utf-8", newline="\n")
    src.write_text(new_text, encoding="utf-8", newline="\n")
    print(f"split {name} ({owner + size - split:#x} bytes) off {owner:#010x}")


if __name__ == "__main__":
    main()
