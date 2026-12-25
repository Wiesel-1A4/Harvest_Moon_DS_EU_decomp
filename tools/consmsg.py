"""Dump the console message file (/console/cons_msg<lang>.bin) as read by ConsMsg_LoadBlock
(0x02026678): ConsMsg_LoadBlock(&msg, group, block) + ConsMsg_Get(&msg, index).

File layout: u32 offset per group at group * 4; at the group's offset a table of u32 file offsets
(block i = [off[i], off[i+1])); each block is LZ10-compressed: u16 string offsets, then the strings.

usage:
  python tools/consmsg.py GROUP BLOCK [INDEX ...]   # strings of one block (all, or the given indices)
  python tools/consmsg.py --find TEXT               # every (group, block, index) whose string contains TEXT
  python tools/consmsg.py --list                    # number of blocks per group, strings per block
  options: --lang E|F|G|I|S|'' (default E)
"""
import argparse
import struct
import sys

from paths import REPO


def lz10(src: bytes) -> bytes:
    assert src[0] == 0x10, "not LZ10"
    size = int.from_bytes(src[1:4], "little")
    out = bytearray()
    i = 4
    while len(out) < size:
        flags = src[i]
        i += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & (0x80 >> bit):
                b0, b1 = src[i], src[i + 1]
                i += 2
                n = (b0 >> 4) + 3
                disp = ((b0 & 0xF) << 8 | b1) + 1
                for _ in range(n):
                    out.append(out[-disp])
            else:
                out.append(src[i])
                i += 1
    return bytes(out)


class ConsMsg:
    def __init__(self, lang="E"):
        self.data = (REPO / "extract" / "eur" / "files" / "console" / f"cons_msg{lang}.bin").read_bytes()

    def u32(self, off):
        return struct.unpack_from("<I", self.data, off)[0]

    def num_groups(self):
        """Groups whose offsets ascend (0..10 in cons_msgE.bin; the words after them are not groups)."""
        g = 1
        while self.u32(g * 4) > self.u32((g - 1) * 4):
            g += 1
        return g

    def group_off(self, g):
        return self.u32(g * 4)

    def num_blocks(self, g):
        go = self.group_off(g)
        return (self.u32(go) - go) // 4 - 1

    def block(self, g, b):
        go = self.group_off(g)
        lo, hi = self.u32(go + b * 4), self.u32(go + b * 4 + 4)
        return lz10(self.data[lo:hi])

    def strings(self, g, b):
        """Strings of a string-table block; blocks that are one raw text page (groups 1, 4.., help
        and tutorial pages read directly, not through ConsMsg_Get) come back as one string."""
        blk = self.block(g, b)
        first = struct.unpack_from("<H", blk, 0)[0]
        n = first // 2
        if first % 2 or first > len(blk) or n == 0:
            return [blk.split(b"\0")[0].decode("cp1252", errors="replace")]
        res = []
        for i in range(n):
            o = struct.unpack_from("<H", blk, i * 2)[0]
            e = blk.find(b"\0", o)
            res.append(blk[o:e].decode("cp1252", errors="replace"))
        return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("args", nargs="*")
    ap.add_argument("--find")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--lang", default="E")
    a = ap.parse_args()
    m = ConsMsg(a.lang)
    sys.stdout.reconfigure(encoding="utf-8", errors="backslashreplace")
    out = sys.stdout
    if a.list or a.find:
        for g in range(m.num_groups()):
            try:
                nb = m.num_blocks(g)
            except struct.error:
                continue
            counts = []
            for b in range(nb):
                try:
                    s = m.strings(g, b)
                except Exception:
                    counts.append("?")
                    continue
                counts.append(str(len(s)))
                if a.find:
                    for i, t in enumerate(s):
                        if a.find.lower() in t.lower():
                            out.write(f"{g}/{b}/{i} (0x{i:X}): {t!r}\n")
            if a.list:
                out.write(f"group {g}: {nb} blocks: {' '.join(counts)}\n")
        return
    g, b = int(a.args[0], 0), int(a.args[1], 0)
    s = m.strings(g, b)
    idx = [int(x, 0) for x in a.args[2:]] or range(len(s))
    for i in idx:
        out.write(f"{i} (0x{i:X}): {s[i]!r}\n")


if __name__ == "__main__":
    main()
