"""Fold a dead-epilogue symbol back into the function in front of it.

dsd splits the epilogue that mwcc emits after an infinite loop (no branch reaches it) into its own
symbol, so the real function looks too short and can never MATCH. This drops the tail symbol from
symbols.txt, grows the owner by the tail's size, and moves the tail's words into the owner's asm
block (the owner must still be asm; decompile it afterwards).

usage: python tools/fold_tail.py SRC_FILE OWNER_ADDR TAIL_ADDR [--version eur]
"""
import argparse
import re
from pathlib import Path

from paths import REPO


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("owner")
    ap.add_argument("tail")
    ap.add_argument("--version", default="eur")
    a = ap.parse_args()
    owner, tail = int(a.owner, 16), int(a.tail, 16)

    sym = REPO / "config" / a.version / "arm9" / "symbols.txt"
    lines = sym.read_text(encoding="utf-8").split("\n")
    out, tail_size, grown = [], None, False
    for l in lines:
        if l.endswith(" addr:0x%08x" % tail) and "kind:function" in l:
            tail_size = int(re.search(r"size=0x([0-9a-f]+)", l).group(1), 16)
            continue
        out.append(l)
    assert tail_size is not None, "no function symbol at the tail address"
    for i, l in enumerate(out):
        if l.endswith(" addr:0x%08x" % owner) and "kind:function" in l:
            m = re.search(r"size=0x([0-9a-f]+)", l)
            size = int(m.group(1), 16)
            assert owner + size == tail, f"owner ends at {owner + size:#x}, not at the tail"
            out[i] = l.replace(m.group(0), "size=0x%x" % (size + tail_size))
            grown = True
    assert grown, "no function symbol at the owner address"

    src = Path(a.src)
    text = src.read_text(encoding="utf-8")
    block = r"// 0x%08x\nasm [^\n]*\{\n    nofralloc\n(.*?)^\}\n"
    tm = re.search(block % tail, text, re.S | re.M | re.I)
    assert tm, "tail is not an asm block in " + a.src
    words = tm.group(1)
    text = text[:tm.start()] + text[tm.end():].lstrip("\n")
    om = re.search(block % owner, text, re.S | re.M | re.I)
    assert om, "owner is not an asm block in " + a.src
    end = om.end() - 2  # the owner's closing brace
    text = text[:end] + words + text[end:]

    sym.write_text("\n".join(out), encoding="utf-8", newline="\n")
    src.write_text(text, encoding="utf-8", newline="\n")
    print(f"folded {tail:#010x} ({tail_size:#x} bytes) into {owner:#010x}")


if __name__ == "__main__":
    main()
