"""Print the strings of the ARM9 image at the given addresses (string literals / path names that the
asm baseline still references as `data_XXXXXXXX`).

usage:
  python tools/romstr.py ADDR|data_XXXXXXXX ...     # the NUL-terminated string at each address
  python tools/romstr.py --file src/x.cpp           # every data_ symbol named in the file that holds a string
"""
import re
import sys

from paths import REPO

BASE = 0x02000000
IMG = (REPO / "extract" / "eur" / "arm9" / "arm9.bin").read_bytes()


def string_at(addr: int):
    o = addr - BASE
    if not 0 <= o < len(IMG):
        return None
    e = IMG.find(b"\0", o)
    s = IMG[o:e]
    if not s or len(s) > 400:
        return None
    printable = sum(32 <= c < 127 or c in (9, 10) or c >= 0x80 for c in s)
    if printable < len(s) or sum(32 <= c < 127 for c in s) < len(s) * 0.6:
        return None
    return s.decode("cp1252", errors="backslashreplace")


def main():
    sys.stdout.reconfigure(encoding="utf-8", errors="backslashreplace")
    args = sys.argv[1:]
    if args[:1] == ["--file"]:
        text = open(args[1], encoding="utf-8", errors="replace").read()
        names = sorted(set(re.findall(r"\bdata_(0[0-9a-fA-F]{7})\b", text)))
        for n in names:
            s = string_at(int(n, 16))
            if s is not None:
                print(f"data_{n}: {s!r}")
        return
    for a in args:
        addr = int(a[5:], 16) if a.startswith("data_") else int(a, 0)
        print(f"0x{addr:08X}: {string_at(addr)!r}")


if __name__ == "__main__":
    main()
