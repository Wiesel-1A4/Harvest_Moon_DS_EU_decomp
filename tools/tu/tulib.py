"""Shared loaders for the translation-unit (TU) boundary analysis.

Reads config/eur/arm9/{symbols,relocs,delinks}.txt and extract/eur/arm9/arm9.bin and builds
an item list (functions + data/bss symbols, each with an extent) and a reference graph.

Usage from other scripts:  import tulib; db = tulib.load()
"""
import bisect
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CFG = ROOT / "config" / "eur" / "arm9"
BIN = ROOT / "extract" / "eur" / "arm9" / "arm9.bin"
BASE = 0x02000000

SECTIONS = [  # name, start, end (from delinks.txt module header)
    (".text", 0x02000000, 0x021478F4),
    (".init", 0x021478F4, 0x02147C3C),
    (".rodata", 0x02147C3C, 0x02174650),
    (".ctor", 0x02174650, 0x02174660),
    (".data", 0x02174680, 0x021BF900),
    (".bss", 0x021BF900, 0x022C2080),
]


def section_of(addr):
    for name, s, e in SECTIONS:
        if s <= addr < e:
            return name
    return None


class Item:
    __slots__ = ("name", "addr", "size", "kind", "mode", "sec", "refs_out", "refs_in")

    def __init__(self, name, addr, size, kind, mode, sec):
        self.name, self.addr, self.size, self.kind, self.mode, self.sec = name, addr, size, kind, mode, sec
        self.refs_out = set()   # items this item references
        self.refs_in = set()    # items referencing this item

    @property
    def end(self):
        return self.addr + self.size

    def __repr__(self):
        return f"{self.name}@{self.addr:08x}+{self.size:x}"


class DB:
    def __init__(self):
        self.items = []         # all items sorted by address
        self.addrs = []
        self.by_name = {}
        self.bin = BIN.read_bytes()

    def item_at(self, addr):
        """Item containing addr (or None)."""
        i = bisect.bisect_right(self.addrs, addr) - 1
        if i >= 0:
            it = self.items[i]
            if it.addr <= addr < max(it.end, it.addr + 1):
                return it
        return None

    def u32(self, addr):
        o = addr - BASE
        return int.from_bytes(self.bin[o:o + 4], "little")

    def bytes(self, addr, n):
        o = addr - BASE
        return self.bin[o:o + n]

    def sec_items(self, sec):
        return [it for it in self.items if it.sec == sec]


SYM_RE = re.compile(r"^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-fA-F]+)")


def load(refine=True):
    db = DB()
    raw = []
    for line in (CFG / "symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        name, kind, extra, addr = m.group(1), m.group(2), m.group(3) or "", int(m.group(4), 16)
        if kind == "label":
            continue
        size = None
        mode = None
        if kind == "function":
            parts = dict(p.split("=") if "=" in p else (p, True) for p in extra.split(","))
            size = int(parts["size"], 16)
            mode = "thumb" if "thumb" in parts else "arm"
        raw.append([name, addr, size, kind, mode])
    raw.sort(key=lambda r: r[1])
    # sizes for data/bss: up to next symbol in the same section (or section end)
    for i, r in enumerate(raw):
        if r[2] is None:
            sec = section_of(r[1])
            send = next(e for n, s, e in SECTIONS if n == sec) if sec else r[1] + 4
            nxt = send
            for j in range(i + 1, len(raw)):
                if raw[j][1] > r[1]:
                    nxt = min(raw[j][1], send)
                    break
            r[2] = nxt - r[1]
    for name, addr, size, kind, mode in raw:
        it = Item(name, addr, size, kind, mode, section_of(addr))
        db.items.append(it)

    # relocations
    db.relocs = []
    for line in (CFG / "relocs.txt").read_text().splitlines():
        f = dict(p.split(":", 1) for p in line.split() if ":" in p)
        if "from" not in f:
            continue
        frm = int(f["from"], 16)
        to = int(f["to"], 16) if f.get("to", "").startswith("0x") else None
        db.relocs.append((frm, f["kind"], to, f.get("module", "")))

    if refine:
        refine_items(db)
    for it in db.items:
        db.by_name[it.name] = it
    db.addrs = [it.addr for it in db.items]

    for frm, kind, to, module in db.relocs:
        if to is None or module != "main":
            continue
        a = db.item_at(frm)
        b = db.item_at(to & ~1) if kind != "load" else db.item_at(to)
        if b is None:
            b = db.item_at(to & ~1)
        if a is not None and b is not None and a is not b:
            a.refs_out.add(b)
            b.refs_in.add(a)
    return db


def refine_items(db):
    """Fix dsd data-item extents that matter for TU boundaries:
    * a string literal followed by unreferenced data (dsd merged them) -> split after the string;
    * vtables: code references vt+8 (after the 2 zero header words) -> move the start back by 8."""
    func_addrs = {it.addr for it in db.items if it.kind == "function"}
    func_addrs |= {a + 1 for a in func_addrs}
    rel_at = {}
    for frm, kind, to, module in db.relocs:
        rel_at[frm] = (kind, to, module)
    code_targets = {to for frm, kind, to, module in db.relocs
                    if to is not None and section_of(frm) in (".text", ".init")}
    new = []
    for it in db.items:
        if it.kind != "function" and it.sec == ".data" and it.size > 4:
            data = db.bytes(it.addr, it.size)
            nul = data.find(bytes(1))
            if nul >= 2 and all(data[:nul]):
                txt = data[:nul]
                send = (nul + 4) & ~3
                no_ptr = not any(a in rel_at for a in range(it.addr, it.addr + send, 4))
                if looks_text(txt) and send < it.size and any(data[send:]) and no_ptr:
                    tail = Item(f"{it.name}_tail", it.addr + send, it.size - send, it.kind, None, it.sec)
                    it.size = send
                    new.append(it)
                    new.append(tail)
                    continue
        new.append(it)
    db.items = new
    # split .data items at the per-TU marker word 0xffff0000 (start of a TU's .data block)
    new = []
    marker = bytes([0, 0, 0xFF, 0xFF])
    for it in db.items:
        if it.kind != "function" and it.sec == ".data" and it.size > 4:
            data = db.bytes(it.addr, it.size)
            cuts = [o for o in range(4, it.size, 4) if data[o:o + 4] == marker]
            if cuts:
                prev_o = 0
                for o in cuts + [it.size]:
                    if prev_o == 0:
                        it.size = o
                        new.append(it)
                    else:
                        new.append(Item(f"{it.name}_m{prev_o:x}", it.addr + prev_o, o - prev_o, it.kind, None, it.sec))
                    prev_o = o
                continue
        new.append(it)
    db.items = new
    db.markers = [a for a in range(0x02174680, 0x021BF900, 4)
                  if db.bin[a - BASE:a - BASE + 4] == marker]
    for prev, it in zip(db.items, db.items[1:]):
        if it.kind == "function" or it.sec != ".data" or prev.sec != ".data" or prev.end != it.addr:
            continue
        r = rel_at.get(it.addr)
        if not (r and r[1] in func_addrs and it.addr in code_targets):
            continue
        if prev.size >= 8 and db.bytes(it.addr - 8, 8) == bytes(8)                 and (it.addr - 8) not in rel_at and (it.addr - 4) not in rel_at:
            prev.size -= 8
            it.addr -= 8
            it.size += 8
    db.items = [it for it in db.items if it.size > 0 or it.kind == "function"]


def is_func(it):
    return it.kind == "function"


def ascii_string(db, it):
    """Return the decoded string if the item looks like a NUL-terminated text string padded with zeros."""
    data = db.bytes(it.addr, it.size)
    if not data:
        return None
    nul = data.find(b"\0")
    if nul <= 0:
        return None
    if any(b for b in data[nul:]):
        return None
    s = data[:nul]
    ok = sum(1 for c in s if 0x20 <= c < 0x7F or c in (9, 10, 13) or c >= 0x80)
    if ok != len(s):
        return None
    # require mostly printable ASCII
    pr = sum(1 for c in s if 0x20 <= c < 0x7F)
    if pr < max(1, len(s) // 2):
        return None
    return s.decode("latin-1")


def looks_text(s):
    """bytes (without NUL) that look like game text: ASCII with letters/digits (accented bytes
    allowed), or valid Shift-JIS double-byte text."""
    if not s:
        return True
    if any(c < 0x20 and c not in (9, 10, 13) for c in s):
        return False
    has_alnum = any(c < 0x80 and chr(c).isalnum() for c in s)
    if has_alnum:
        ok = sum(1 for c in s if 0x20 <= c < 0x7F or c >= 0x80 or c in (9, 10, 13))
        return ok >= 0.8 * len(s)
    i = 0
    while i < len(s):
        c = s[i]
        if 0x81 <= c <= 0x9F or 0xE0 <= c <= 0xEF:
            if i + 1 < len(s) and 0x40 <= s[i + 1] <= 0xFC and s[i + 1] != 0x7F:
                i += 2
                continue
            return False
        if 0x20 <= c < 0x7F or c in (9, 10, 13):
            i += 1
            continue
        return False
    return True


def text_like(db, it, minlen=0):
    """Loose string test for layout analysis (accepts Shift-JIS / accented text / the empty string):
    NUL-terminated, zero padding only (< 4 bytes after the NUL)."""
    data = db.bytes(it.addr, it.size)
    nul = data.find(bytes(1))
    if nul < 0 or nul < minlen or any(data[nul:]):
        return False
    if it.size - nul > 4:
        return False
    return looks_text(data[:nul])
