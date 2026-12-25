"""Same-TU / different-TU evidence extracted from the reference graph.

Tiers (same-TU edges):
  strings  - string literal <-> every referrer (hard: literals are TU-local objects @N)
  tables   - function-pointer table/vtable <-> functions referenced only by that table
  local    - data item referenced only by functions inside a small text window <-> those functions
  calls    - function called only from inside one small window (static helper) <-> its callers
Different-TU evidence:
  dupstr   - identical string literals at different addresses (with -str reuse a TU keeps one copy)
"""
from collections import defaultdict
import tulib

# string-looking items that are not TU-local literals (outliers.py: far off the text->data curve)
NOT_LITERALS = {0x02193970}


def is_literal(db, it):
    # literals are separate .data sections -> 4-aligned under ALIGNALL(4)
    if not (it.sec == ".data" and it.refs_in and it.addr % 4 == 0 and it.addr not in NOT_LITERALS):
        return False
    s = tulib.ascii_string(db, it)
    # 1-char "strings" are mostly small ints (e.g. 0x38 = '8'); require 2+ chars with a letter/digit/%
    return s is not None and len(s) >= 2 and any(c.isalnum() or c in "%/" for c in s)


def literals(db):
    return [it for it in db.sec_items(".data") if is_literal(db, it)]


def string_edges(db):
    out = []
    for s in literals(db):
        for r in s.refs_in:
            out.append((s, r, "str"))
    return out


def table_items(db):
    """data items holding >= 1 function pointer"""
    return [it for it in db.items if it.kind != "function" and any(r.kind == "function" for r in it.refs_out)]


def table_edges(db, window=0x4000):
    out = []
    for t in table_items(db):
        for g in t.refs_out:
            if g.kind != "function":
                continue
            dr = [r for r in g.refs_in if r.kind != "function"]
            fr = [r for r in g.refs_in if r.kind == "function"]
            if dr == [t] and all(abs(f.addr - g.addr) < window for f in fr):
                out.append((t, g, "tbl"))
    return out


def local_edges(db, window=0x1000, maxrefs=8):
    out = []
    for it in db.items:
        if it.kind == "function" or it.sec not in (".rodata", ".data", ".bss"):
            continue
        if is_literal(db, it):
            continue
        fr = [r for r in it.refs_in if r.kind == "function" and r.sec == ".text"]
        dr = [r for r in it.refs_in if r.kind != "function"]
        if not fr or dr or len(fr) > maxrefs:
            continue
        lo, hi = min(f.addr for f in fr), max(f.end for f in fr)
        if hi - lo <= window:
            for f in fr:
                out.append((it, f, "loc"))
    return out


def call_edges(db, window=0x800):
    out = []
    for g in db.items:
        if g.kind != "function" or g.sec != ".text":
            continue
        fr = [r for r in g.refs_in if r.kind == "function"]
        dr = [r for r in g.refs_in if r.kind != "function"]
        if not fr or dr:
            continue
        lo = min([f.addr for f in fr] + [g.addr])
        hi = max([f.end for f in fr] + [g.end])
        if hi - lo <= window:
            for f in fr:
                out.append((g, f, "call"))
    return out


def dup_string_groups(db):
    by = defaultdict(list)
    for s in literals(db):
        if len(tulib.ascii_string(db, s)) < 3:
            continue
        by[db.bytes(s.addr, s.size).split(b"\0")[0]].append(s)
    return [v for v in by.values() if len(v) > 1]


def marker_cannot_links(db):
    """Each 0xffff0000 marker word starts a TU's .data block (tulib.refine_items splits items there).
    -> the marker item and the item just before it are in different TUs, unless that item is a
       string referenced only from data inside this marker's block (first-flush, size-sorted);
    -> consecutive marker items are in different TUs."""
    data = db.sec_items(".data")
    pos = {id(it): i for i, it in enumerate(data)}
    mitems = [db.item_at(m) for m in db.markers]
    mitems = [it for it in mitems if it is not None]
    out = []
    for k, mi in enumerate(mitems):
        nxt_m = db.markers[k + 1] if k + 1 < len(db.markers) else 1 << 32
        if k > 0:
            out.append([mitems[k - 1], mi])
        i = pos[id(mi)]
        j = i - 1
        while j >= 0:
            p = data[j]
            if p.refs_in and all(r.sec == ".data" and mi.addr <= r.addr < nxt_m for r in p.refs_in)                     and tulib.text_like(db, p):
                j -= 1  # first-flush string of this TU
                continue
            out.append([p, mi])
            break
    return out


# objects constructed by the 4 static initializers (__sinit_* in .init) -> same TU
SINIT_OBJECTS = {
    0x021478F4: 0x02179590,  # fills a .data struct (word 0 = marker) from table sizes
    0x021479B8: 0x0218ABA8,  # fills a .data u16 table
    0x02147BA8: 0x022B6CD0,  # loops over a .bss array of 0x30-byte records
    0x02147BE8: 0x022BCB88,  # constructs a .bss object (ctor func_02124ebc, dtor registered)
}


def sinit_edges(db):
    out = []
    for f, d in SINIT_OBJECTS.items():
        out.append((db.item_at(f), db.item_at(d), "sinit"))
    return out


def cotable_edges(db, min_jaccard=0.5):
    """adjacent functions referenced by (mostly) the same set of >= 2 tables (inherited base-class
    virtuals) -> same TU"""
    funcs = [it for it in db.items if it.kind == "function" and it.sec == ".text"]
    def sig(f):
        return frozenset(r for r in f.refs_in if r.kind != "function")
    out = []
    for a, b in zip(funcs, funcs[1:]):
        sa, sb = sig(a), sig(b)
        if len(sa) >= 2 and len(sb) >= 2:
            j = len(sa & sb) / len(sa | sb)
            if j >= min_jaccard:
                out.append((a, b, "cotbl"))
    return out


def fragment_edges(db, lo=0x02000BB4, hi=0x021311E8):
    """dsd sometimes splits one huge function (switch with case bodies after the literal pool) into
    a sized head plus 'functions' at branch targets, leaving unsymbolised code between them
    (e.g. the script-native dispatcher 0x021192d0..0x0211f480). Text items separated by such a gap
    belong to the same function -> same TU."""
    texts = [it for it in db.items if it.sec == ".text" and lo <= it.addr < hi]
    out = []
    def has_prologue(f):
        return f.mode == "arm" and (db.u32(f.addr) & 0xFFFF0000) == 0xE92D0000   # push {...}
    for a, b in zip(texts, texts[1:]):
        if a.end != b.addr and not has_prologue(b):
            out.append((a, b, "frag"))
            # the fragment after the gap also continues until the next gap-free neighbour
    # chain: a fragment that ends in a gap is joined with the next item too (handled above)
    # and fragments without a gap between them inside the chain are joined as well
    chains = []
    for a, b, _ in out:
        if chains and chains[-1][-1] is a:
            chains[-1].append(b)
        else:
            chains.append([a, b])
    res = []
    for ch in chains:
        i0 = texts.index(ch[0])
        i1 = texts.index(ch[-1])
        for x, y in zip(texts[i0:i1], texts[i0 + 1:i1 + 1]):
            res.append((x, y, "frag"))
    return res
