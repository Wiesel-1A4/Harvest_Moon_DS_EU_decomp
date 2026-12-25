"""Assemble the final TU list (all sections) from the evidence pipeline and write delinks entries.

python tools/tu/assemble.py [--out docs/tu_split_delinks.txt] [--report build/tu_report.txt]
                            [--symbols docs/tu_split_symbols.txt]

Steps (see docs/tu_split.md):
 1. tusplit.run_pipeline -> components (cores) of items that must share a TU
 2. .text: secure area, crt0, game cores (+ free functions assigned to a neighbour by affinity),
    library objects (libobjs.groups)
 3. data sections: items fixed by their component's TU; unfixed runs split between the two
    neighbouring TUs (.data: per-TU marker word / string->block transition; .bss/.rodata: size drop)
 4. ranges are made contiguous (padding goes to the preceding TU) and written in dsd syntax;
    boundaries that fall inside a dsd symbol are listed as symbols to add.
"""
import argparse
import re
import sys
from collections import defaultdict, Counter

import tulib
import tusplit
import libobjs
import evidence as ev

SECURE_END = 0x02000800
CRT0_END = 0x02000BB4        # crt0 code + _start_ModuleParams (BuildInfo); main() starts here
SECS = [".text", ".init", ".rodata", ".ctor", ".data", ".bss"]
SEC_RANGE = {n: (s, e) for n, s, e in tulib.SECTIONS}


class TU:
    def __init__(self, kind, name=None):
        self.kind = kind          # 'secure', 'crt0', 'game', 'gap', 'lib'
        self.name = name
        self.text = []            # .text items
        self.roots = set()
        self.items = defaultdict(list)   # sec -> items
        self.ranges = {}          # sec -> [start, end)
        self.evidence = []        # notes about the boundary evidence
        self.conf = None
        self.core = []            # text items tied by evidence (excludes free functions)

    @property
    def start(self):
        return self.text[0].addr


def comp_sizes(sp):
    cnt = Counter()
    for it in sp.cl.nodes:
        cnt[id(sp.cl.find(it))] += 1
    return cnt


def affinity(db, sp, f, root):
    """how strongly function f is tied to component root (calls, shared tables/data)"""
    find = sp.cl.find
    a = 0.0
    for g in f.refs_out:
        if find(g) is root:
            a += 1.0
    for g in f.refs_in:
        if find(g) is root:
            a += 1.0
        elif g.kind != "function":
            # f is referenced by a table that also references functions of root
            if any(find(h) is root for h in g.refs_out if h.kind == "function"):
                a += 0.5
    return a


def build_text_tus(db, sp):
    find = sp.cl.find
    size = comp_sizes(sp)
    text = [it for it in db.items if it.sec == ".text"]
    tus = []
    sec_tu = TU("secure", "libs/nitro/init/secure_area.c")
    crt0 = TU("crt0", "libs/nitro/init/crt0.c")
    game = [it for it in text if CRT0_END <= it.addr < libobjs.LIB_START]
    for it in text:
        if it.addr < SECURE_END:
            sec_tu.text.append(it)
        elif it.addr < CRT0_END:
            crt0.text.append(it)
    tus += [sec_tu, crt0]
    sec_tu.conf = crt0.conf = "high"
    sec_tu.evidence.append("BIOS secure area (fixed 2 KiB)")
    crt0.evidence.append("NitroSDK crt0 (sdk_matches) + module params")

    # units: maximal runs of items with the same component; a unit is an anchor when its
    # component owns data (text+data core), otherwise it is free (single function or a cluster
    # of functions tied only by calls / shared vtables)
    has_data = set()
    for it in sp.cl.nodes:
        if it.sec not in (".text",):
            has_data.add(id(find(it)))
    units = []
    for it in game:
        r = find(it)
        if units and units[-1][0] is r:
            units[-1][1].append(it)
        else:
            units.append([r, [it]])
    out = []
    pending = []
    for r, its in units:
        if id(r) in has_data:
            t = TU("game")
            t.text = list(its)
            t.core = list(its)
            t.roots.add(r)
            if pending:
                assign_free(db, sp, pending, out[-1] if out else None, t, out)
                pending = []
            out.append(t)
        else:
            pending.append(its)
    if pending:
        assign_free(db, sp, pending, out[-1] if out else None, None, out)
    tus += out
    # library
    for obj, fs in sp.lib_groups:
        t = TU("lib", lib_name(obj, fs[0].addr))
        t.text = list(fs)
        t.conf = "high" if not obj.startswith("unk_") else "low"
        t.evidence.append(f"library object {obj} (docs/sdk_matches.tsv)")
        tus.append(t)
    # roots of all text items
    for t in tus:
        for it in t.text:
            t.roots.add(find(it))
    return tus


def lib_name(obj, addr):
    p = libobjs.lib_path(obj)
    if obj.startswith("unk_"):
        if addr < 0x02135C54:
            p = f"libs/nitro_system/snd/{obj}.c"
        elif addr < 0x021406E4:
            p = f"libs/nitro/{obj}.c"
        elif addr < 0x02143FC0:
            p = f"libs/msl/{obj}.c"
    if obj in ("internal", "external", "convert"):
        p = f"libs/nitro/rtc/{obj}.c"
    return p


GAP_TU_MIN = 0x400   # a zero-affinity free run at least this big becomes its own TU


def assign_free(db, sp, units, prev, nxt, out):
    """Split a run of free units (lists of functions) between the previous TU and the next one:
    maximise call/table affinity; a large zero-affinity stretch becomes its own (gap) TU."""
    k = len(units)
    pr = list(prev.roots) if prev else []
    nr = list(nxt.roots) if nxt else []
    ap = [sum(affinity(db, sp, f, r) for f in u for r in pr) for u in units]
    an = [sum(affinity(db, sp, f, r) for f in u for r in nr) for u in units]
    best, bj = None, k
    for j in range(k + 1):
        sc = sum(ap[:j]) + sum(an[j:])
        if best is None or sc > best or (sc == best and j == k):
            best, bj = sc, j
    if prev is None:
        bj = 0
    if nxt is None:
        bj = k
    head, tail = units[:bj], units[bj:]
    flat = lambda us: [f for u in us for f in u]
    if prev is not None:
        z = len(head)
        while z > 0 and ap[z - 1] == 0:
            z -= 1
        zero = flat(head[z:])
        if zero and zero[-1].end - zero[0].addr >= GAP_TU_MIN:
            prev.text += flat(head[:z])
            if z:
                prev.evidence.append(f"+{len(flat(head[:z]))} free fn (affinity {sum(ap[:z])})")
            g = TU("gap")
            g.text = zero
            g.conf = "low"
            g.evidence.append("functions without data/call ties to neighbours (own TU because large)")
            out.append(g)
        elif head:
            prev.text += flat(head)
            prev.evidence.append(f"+{len(flat(head))} free fn appended (affinity {sum(ap[:bj])})")
    elif head:
        g = TU("gap")
        g.text = flat(head)
        g.conf = "low"
        out.append(g)
    if tail:
        if nxt is not None:
            nxt.text[:0] = flat(tail)
            nxt.evidence.append(f"+{len(flat(tail))} free fn prepended (affinity {sum(an[bj:])})")
        else:
            g = TU("gap")
            g.text = flat(tail)
            g.conf = "low"
            out.append(g)


def find_root(sp, t):
    for it in t.text:
        r = sp.cl.find(it)
        return r
    return None


# --- data assignment -------------------------------------------------------------------
BIG_DATA_RUN = 0x800   # unclaimed data stretch at least this big -> own data-only TU


def lis(points):
    """longest non-decreasing subsequence of [(k, c)] by c (keeps order of k)"""
    import bisect
    tails, tidx, prev = [], [], [None] * len(points)
    for i, (k, c) in enumerate(points):
        j = bisect.bisect_right(tails, c)
        if j == len(tails):
            tails.append(c)
            tidx.append(i)
        else:
            tails[j] = c
            tidx[j] = i
        prev[i] = tidx[j - 1] if j > 0 else None
    out = []
    k = tidx[-1] if tidx else None
    while k is not None:
        out.append(points[k])
        k = prev[k]
    return out[::-1]


def assign_data(db, sp, tus, log):
    """Assign every data item to a TU (monotone). Returns list of data-only TUs as (key, TU)."""
    find = sp.cl.find
    root_tu = {}
    for i, t in enumerate(tus):
        for it in t.text:
            root_tu[id(find(it))] = i
    func_tu = {}
    for i, t in enumerate(tus):
        for it in t.text:
            func_tu[id(it)] = i
    for it in db.items:
        if it.sec == ".init":
            r = root_tu.get(id(find(it)))
            if r is not None:
                func_tu[id(it)] = r
    marker_set = set(db.markers)
    # one static initializer per TU: components holding a __sinit_* must not share a TU
    sinit_roots = {id(find(it)) for it in db.items if it.sec == ".init"}
    sinit_owner = {}   # TU index -> sinit root id
    for rid in sinit_roots:
        if rid in root_tu:
            sinit_owner[root_tu[rid]] = rid
    extra = []
    # data sections first; .init/.ctor items then follow the TU of their component's data
    for sec in [".rodata", ".data", ".bss", ".init", ".ctor"]:
        items = [it for it in db.items if it.sec == sec]
        fixed = [root_tu.get(id(find(it))) for it in items]
        last = -1
        for it, f in zip(items, fixed):
            if f is not None:
                if f < last:
                    log.append(f"NON-MONOTONE {sec} {it.addr:08x} tu {f} < {last}")
                last = max(last, f)
        # referrer TUs of unfixed items (candidates are chosen per run among TUs in [a, b])
        refcnt = []
        for it, f in zip(items, fixed):
            cnt = {}
            if f is None:
                for r in it.refs_in:
                    ti = func_tu.get(id(r))
                    if ti is not None:
                        cnt[ti] = cnt.get(ti, 0) + 1
            refcnt.append(cnt)
        assign = list(fixed)
        n = len(items)
        i = 0
        while i < n:
            if fixed[i] is not None:
                i += 1
                continue
            j = i
            while j < n and fixed[j] is None:
                j += 1
            a = fixed[i - 1] if i > 0 else None
            b = fixed[j] if j < n else None
            if a is None:
                a = b if b is not None else 0
            if b is None:
                b = len(tus) - 1 if sec != ".init" else a
            cand = {}
            for k in range(i, j):
                inr = {t: c for t, c in refcnt[k].items() if a <= t <= b}
                if inr:
                    cand[k] = max(inr, key=lambda x: (inr[x], -x))
                rid = id(find(items[k]))
                if rid in sinit_roots and rid not in root_tu:
                    owners = [sinit_owner[t] for t in range(a, (cand.get(k, a)) + 1) if t in sinit_owner]
                    if any(o != rid for o in owners):
                        free_t = [t for t in range(a, b + 1) if t not in sinit_owner]
                        cand[k] = free_t[0] if free_t else b
            soft = sorted(cand.items())
            chosen = lis(soft)
            pts = [(i - 1, a)] + chosen + [(j, b)]
            for (k1, c1), (k2, c2) in zip(pts, pts[1:]):
                if k2 < j:
                    assign[k2] = c2
                lo, hi = k1 + 1, k2
                if lo >= hi:
                    continue
                size = items[hi - 1].end - items[lo].addr
                claimable = any(k in cand for k in range(lo, hi))
                if not claimable and (size >= BIG_DATA_RUN and c1 != c2 or size >= 4 * BIG_DATA_RUN):
                    t = TU("data")
                    t.conf = "low"
                    t.items[sec] = items[lo:hi]
                    t.evidence.append(f"unclaimed {sec} stretch (no references from neighbouring TUs)")
                    extra.append((c1 + 0.5 + len(extra) * 1e-6, t))
                    for k in range(lo, hi):
                        assign[k] = -1
                elif c1 == c2:
                    for k in range(lo, hi):
                        assign[k] = c1
                else:
                    p = split_point(db, sec, items, lo, hi, marker_set, log, c1, c2)
                    for k in range(lo, hi):
                        assign[k] = c1 if k < p else c2
            i = j
        for it, t in zip(items, assign):
            if t >= 0:
                tus[t].items[sec].append(it)
                rid = id(find(it))
                root_tu.setdefault(rid, t)
                if rid in sinit_roots:
                    sinit_owner.setdefault(root_tu[rid], rid)
    return extra


def split_point(db, sec, items, i, j, marker_set, log, a, b):
    """index p in [i, j]: items[i:p] -> TU a, items[p:j] -> TU b"""
    def aligned(k):
        return k >= j or items[k].addr % 4 == 0
    if sec == ".data":
        ms = [k for k in range(i, j) if items[k].addr in marker_set]
        if ms:
            if len(ms) > 1:
                log.append(f"run {items[i].addr:08x}-{items[j-1].end:08x} has {len(ms)} markers (TU {a}->{b})")
            return ms[0]
        cls = ["S" if tulib.text_like(db, items[k]) else "N" for k in range(i, j)]
        if i > 0 and not tulib.text_like(db, items[i - 1]):
            # previous TU ends inside its non-string block: leading non-string items continue it
            k = 0
            while k < len(cls) and cls[k] == "N":
                k += 1
            if aligned(i + k):
                return i + k
        for k in range(1, len(cls)):
            if cls[k - 1] == "S" and cls[k] == "N" and aligned(i + k):
                return i + k
    # size drop heuristic (blocks are sorted by size in the first flush)
    def sz(k):
        return items[k].size
    best, bp = None, j
    for p in range(i, j + 1):
        if not aligned(p):
            continue
        left = sz(p - 1) if p - 1 >= 0 else 0
        right = sz(p) if p < len(items) else 0
        drop = left - right
        if best is None or drop > best or (drop == best and p == j):
            best, bp = drop, p
    return bp


# --- ranges and output -----------------------------------------------------------------
# functions that dsd extends backwards over a "pre-code constant pool" (dsd delink INFO message)
PRE_POOL = {0x0211D790: 0x0211D784}


def compute_ranges(db, tus):
    # .text: from first item to next TU's first item
    for sec in SECS:
        owners = [t for t in tus if (t.text if sec == ".text" else t.items.get(sec))]
        s0, s1 = SEC_RANGE[sec]
        for k, t in enumerate(owners):
            its = t.text if sec == ".text" else t.items[sec]
            start = its[0].addr if k > 0 else s0
            end = owners[k + 1].text[0].addr if sec == ".text" and k + 1 < len(owners) else None
            if sec != ".text":
                end = (owners[k + 1].items[sec][0].addr) if k + 1 < len(owners) else s1
            if end is None:
                end = s1
            t.ranges[sec] = [start, end]
        if sec == ".text":
            for k in range(1, len(owners)):
                st = owners[k].ranges[sec][0]
                if st in PRE_POOL:
                    owners[k].ranges[sec][0] = PRE_POOL[st]
                    owners[k - 1].ranges[sec][1] = PRE_POOL[st]
        # every object file's section starts 4-aligned (ALIGNALL(4)): an unaligned first item is
        # really preceded by more objects of the same TU -> move the boundary down
        for k in range(1, len(owners)):
            t, p = owners[k], owners[k - 1]
            s = t.ranges[sec][0]
            if s % 4:
                a = s & ~3
                t.ranges[sec][0] = a
                p.ranges[sec][1] = a
                t.evidence.append(f"{sec} start {s:08x} snapped to {a:08x}")


LIB_TOPIC = {"card": "backup", "snd": "sound", "rtc": "clock", "spi": "touch_power",
             "fs": "file", "ctrdg": "cartridge"}


def lib_use_name(t, lib_of):
    """name a game TU after the library module it calls most (backup, sound, clock, ...)"""
    cnt = Counter()
    for it in t.text:
        for r in it.refs_out:
            m = lib_of.get(id(r))
            if m in LIB_TOPIC:
                cnt[LIB_TOPIC[m]] += 1
    if cnt and cnt.most_common(1)[0][1] >= 2:
        return cnt.most_common(1)[0][0]
    return None


def name_tus(db, tus):
    old = load_old_names()
    lib_of = {}
    for t in tus:
        if t.kind == "lib":
            parts = t.name.split("/")
            mod = parts[2] if len(parts) > 3 else parts[1]
            for it in t.text:
                lib_of[id(it)] = mod
    for t in tus:
        if t.name:
            continue
        if not t.text:
            sec, its = next((k, v) for k, v in t.items.items() if v)
            t.name = f"src/data/{sec[1:]}_{its[0].addr:08x}.c"
            if sec == ".rodata" and its[0].addr == 0x0216F954 and its[-1].end - its[0].addr == 0x4000:
                t.name = "libs/nitro/fx/fx_sincos.c"   # FX_SinCosTable_ (4096 x {sin, cos} fx16)
            continue
        a = t.text[0].addr
        if any(it.name == "main" for it in t.text):
            t.name = "src/main.cpp"
            continue
        names = [old[it.addr] for it in t.text if it.addr in old]
        nm = guess_name(names, t, db) or lib_use_name(t, lib_of)
        t.name = f"src/{nm}_{a:08x}.cpp" if nm else f"src/unk/unk_{a:08x}.cpp"


def load_old_names():
    out = {}
    p = tulib.ROOT.parent / "arm9" / "symbols.tsv"
    if not p.exists():
        return out
    for line in p.read_text(encoding="utf-8").splitlines()[1:]:
        f = line.split("\t")
        if len(f) >= 2:
            try:
                out[int(f[0], 16)] = f[1]
            except ValueError:
                pass
    return out


def guess_name(names, t, db):
    pre = Counter()
    for n in names:
        p = n.split("_")[0]
        if p and p[0].isupper():
            pre[p] += 1
    if pre and pre.most_common(1)[0][1] >= 2:
        p, c = pre.most_common(1)[0]
        return re.sub(r"(?<!^)(?=[A-Z][a-z])", "_", p).lower()
    # file-name strings referenced by the TU
    for it in t.items.get(".data", []):
        s = tulib.ascii_string(db, it)
        if s and s.startswith("/") and "." in s:
            base = s.rsplit("/", 1)[1].split(".")[0]
            base = re.sub(r"[^a-z0-9]+", "_", base.lower()).strip("_")
            base = re.sub(r"_?[efgis]$", "", base) if re.search(r"_[efgis]$|msg[efgis]$", base) else base
            if base:
                return base
    return None


def merge_continuations(db, sp, tus, log):
    """Merge a game TU B into the preceding game TU A when B's .data looks like the continuation of
    A's single 4-aligned .data block: B has no marker word, B's first non-string .data item directly
    follows A's non-string .data (no string literal in between), and nothing proves A != B."""
    import nruns
    items, cls = nruns.classify(db)
    cidx = {id(it): i for i, it in enumerate(items)}
    mk = set(db.markers)
    tu_of = {}
    for i, t in enumerate(tus):
        for sec in SECS:
            for it in (t.text if sec == ".text" else t.items.get(sec, [])):
                tu_of[id(it)] = t
    distinct = set()
    for g in sp.dups:
        ts = [tu_of.get(id(x)) for x in g]
        for x in ts:
            for y in ts:
                if x is not None and y is not None and x is not y:
                    distinct.add((id(x), id(y)))
    sinit_tus = {id(tu_of.get(id(it))) for it in db.items if it.sec == ".init"}
    out = []
    merged = 0
    for t in tus:
        a = out[-1] if out else None
        ok = (a is not None and a.kind == "game" and t.kind == "game" and a.text and t.text
              and (id(a), id(t)) not in distinct
              and not (id(a) in sinit_tus and id(t) in sinit_tus))
        if ok:
            bd = t.items.get(".data", [])
            ad = a.items.get(".data", [])
            ok = bool(bd) and bool(ad) and not any(it.addr in mk for it in bd)
            if ok:
                first_n = next((it for it in bd if cls[cidx[id(it)]] == "N"), None)
                ok = (first_n is not None and bd[0] is first_n
                      and sp.cl.find(first_n) in t.roots and sp.cl.find(ad[-1]) in a.roots)
                if ok:
                    k = cidx[id(first_n)]
                    ok = k > 0 and cls[k - 1] == "N" and items[k - 1] is ad[-1]
        if ok:
            for sec in SECS:
                if sec == ".text":
                    a.text += t.text
                elif t.items.get(sec):
                    a.items[sec] += t.items[sec]
            a.core += t.core
            a.roots |= t.roots
            a.evidence.append(f"merged {t.text[0].addr:08x} (data continues block, no marker)")
            for sec in SECS:
                for it in (t.text if sec == ".text" else t.items.get(sec, [])):
                    tu_of[id(it)] = a
            merged += 1
            continue
        out.append(t)
    log.append(f"merged {merged} continuation TUs")
    return out


def classify_boundaries(db, sp, tus):
    """For consecutive game/gap TUs: is the split proven (cannot-link evidence between the two
    sides) and is its .text position exact (no free functions on either side of it)?"""
    find = sp.cl.find
    tu_of = {}
    for i, t in enumerate(tus):
        for sec in SECS:
            for it in (t.text if sec == ".text" else t.items.get(sec, [])):
                tu_of[id(it)] = i
    distinct = set()
    for g in sp.dups:
        idx = sorted({tu_of.get(id(x)) for x in g if tu_of.get(id(x)) is not None})
        for x, y in zip(idx, idx[1:]):
            if y == x + 1:
                distinct.add(x)
    bridged = Counter()
    for tier, g in getattr(sp, "bridges", []):
        idx = sorted({tu_of.get(id(x)) for e in g for x in e[:2] if tu_of.get(id(x)) is not None})
        for x, y in zip(idx, idx[1:]):
            if y == x + 1:
                bridged[x] += 1
    stats = Counter()
    for i in range(len(tus) - 1):
        a, b = tus[i], tus[i + 1]
        if a.kind not in ("game", "gap") or b.kind not in ("game", "gap") or not a.text or not b.text:
            continue
        proven = i in distinct
        exact = bool(a.core) and bool(b.core) and a.text[-1] is a.core[-1] and b.text[0] is b.core[0]
        both_data = bool(a.core) and bool(b.core)
        if proven:
            cls = "proven-exact" if exact else "proven-approx"
        elif both_data:
            cls = "data-exact" if exact else "data-approx"
        else:
            cls = "guess"
        if bridged[i] and not proven:
            cls += "+bridge"
            b.evidence.append(f"{bridged[i]} call/data bridge(s) to previous TU: maybe the same TU")
        b.boundary = cls
        stats[cls] += 1
    return stats


def write_delinks(tus, path):
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        for t in tus:
            f.write(f"{t.name}:\n")
            for sec in SECS:
                if sec in t.ranges:
                    s, e = t.ranges[sec]
                    f.write(f"    {sec:<11} start:0x{s:08x} end:0x{e:08x}\n")
            f.write("\n")


def symbols_to_add(db, tus):
    """data boundaries that fall strictly inside a dsd symbol -> new symbol lines"""
    syms = []
    for line in (tulib.CFG / "symbols.txt").read_text().splitlines():
        m = tulib.SYM_RE.match(line)
        if m:
            syms.append((int(m.group(4), 16), m.group(1), m.group(2)))
    addrs = {a for a, n, k in syms}
    out = []
    for t in tus:
        for sec, (s, e) in t.ranges.items():
            if sec in (".text", ".init"):
                continue
            if s not in addrs and s != tulib.SECTIONS[[n for n, _, _ in tulib.SECTIONS].index(sec)][1]:
                kind = "bss" if sec == ".bss" else "data(any)"
                out.append(f"data_{s:08x} kind:{kind} addr:0x{s:08x}")
    return sorted(set(out))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(tulib.ROOT / "docs" / "tu_split_delinks.txt"))
    ap.add_argument("--report", default=str(tulib.ROOT / "build" / "tu_report.txt"))
    ap.add_argument("--symbols", default=str(tulib.ROOT / "docs" / "tu_split_symbols.txt"))
    args = ap.parse_args()
    db = tulib.load()
    sp = tusplit.run_pipeline(db)
    tus = build_text_tus(db, sp)
    log = []
    extra = assign_data(db, sp, tus, log)
    keyed = [(float(i), t) for i, t in enumerate(tus)] + extra
    keyed.sort(key=lambda x: x[0])
    tus = [t for _, t in keyed]
    tus = merge_continuations(db, sp, tus, log)
    compute_ranges(db, tus)
    name_tus(db, tus)
    bstats = classify_boundaries(db, sp, tus)
    print("game boundaries:", dict(bstats), file=sys.stderr)
    # unique names
    seen = Counter()
    for t in tus:
        seen[t.name] += 1
    for t in tus:
        if seen[t.name] > 1:
            stem, ext = t.name.rsplit(".", 1)
            if t.text and not stem.endswith(f"{t.text[0].addr:08x}"):
                t.name = f"{stem}_{t.text[0].addr:08x}.{ext}"
    write_delinks(tus, args.out)
    syms = symbols_to_add(db, tus)
    with open(args.symbols, "w", newline="\n") as f:
        f.write("\n".join(syms) + "\n")
    with open(args.report, "w", encoding="utf-8") as f:
        for t in tus:
            rs = " ".join(f"{s}:{a:08x}-{b:08x}" for s, (a, b) in t.ranges.items())
            f.write(f"{t.kind:6s} {getattr(t, 'boundary', t.conf or '-'):13s} {t.name:50s} {rs} | {'; '.join(t.evidence)}\n")
        f.write("\n".join(log) + "\n")
    with open(tulib.ROOT / "docs" / "tu_split_report.tsv", "w", encoding="utf-8", newline="\n") as f:
        f.write("file\tkind\tboundary_to_previous\tn_functions\t" + "\t".join(SECS) + "\tevidence\n")
        for t in tus:
            rs = "\t".join(("%08x-%08x" % tuple(t.ranges[s_])) if s_ in t.ranges else "" for s_ in SECS)
            nf = sum(1 for it in t.text if it.kind == "function")
            row = [t.name, t.kind, getattr(t, "boundary", t.conf or ""), str(nf), rs, "; ".join(t.evidence)]
            f.write("\t".join(row) + "\n")
    print(f"{len(tus)} TUs -> {args.out}; {len(syms)} symbols to add; {len(log)} log lines", file=sys.stderr)
    return tus


if __name__ == "__main__":
    main()
