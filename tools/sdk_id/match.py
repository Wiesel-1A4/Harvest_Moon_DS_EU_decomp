"""Identify library functions (NitroSDK, NitroSystem, MSL, runtime) in the HMDS ARM9 binary.

Compares every HMDS function (config/eur/arm9/symbols.txt + relocs.txt) against reference
objects built by build_refs.py, then resolves ambiguity with the call graph and object order.

usage:
  python tools/sdk_id/match.py                    # writes docs/sdk_matches.tsv (+ sdk_objects.tsv, sdk_data_matches.tsv)
  python tools/sdk_id/match.py --dump 0x02136000 0x02140700   # annotated listing of a range
  python tools/sdk_id/match.py --sets pd_sdk.20base pd_asm ...  # choose reference sets (order = priority)

Passes: exact byte matches (+ call/pool-target consistency, object order, library family of the neighbours)
-> call-graph / function-pointer propagation -> fuzzy matching of the rest -> hand-checked entries from
tools/sdk_id/manual.tsv.

Confidence levels:
  exact      normalized bytes identical (relocated words masked), same size, and call targets consistent
  callgraph  name inferred from a matched caller/callee (call at the same offset / same call order)
  likely     high fuzzy similarity to a reference function, consistent with object order / call graph
"""
import argparse
import difflib
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import BUILD, ROOT, Hmds, RefObj, compare_sigs, hexaddr  # noqa: E402

DEFAULT_SETS = ["pd_sdk.20base", "pd_asm", "pd_msl", "pd_nns", "ntr_sdk.20base", "ntr_nns", "st_msl.20sp1"]


# Address ranges searched for library code (crt0, ITCM autoload, NitroSystem..runtime tail of .text).
DEFAULT_REGIONS = [(0x01FF8000, 0x01FF8400), (0x02000000, 0x02000C00), (0x021311C8, 0x021478F4)]


# ntrtwl NitroSystem file names (main.c, heap.c, ...) are too generic: prefix their stems
STEM_PREFIX = {"ntr_nns": "nns_"}  # (build_refs.py already names ntrtwl objects <lib>_<file>)
NNS_FND = ("allocator", "archive", "expheap", "frameheap", "heapcommon", "list", "unitheap")


def library_of(obj: str) -> str:
    """Library family from a reference object name (pokediamond / ntrtwl naming)."""
    o = obj.split("/")[-1]
    if o.startswith("nns_"):
        o = o[4:]
        if o.startswith(("fnd_", "snd_")):
            return "NitroSystem " + o[:3].upper()
        return "NitroSystem " + ("FND" if o in NNS_FND else "SND")
    up = o.upper()
    if o.startswith("NNS_"):
        return "NitroSystem " + o.split("_")[1]
    if o.startswith("MSL_"):
        return "MSL_C"
    if o.startswith("RUNTIME_"):
        return "runtime"
    if o in ("crt0", "init_crt0"):
        return "NitroSDK init(crt0)"
    if o.startswith("_svc") or o.startswith("svc"):
        return "NitroSDK syscall"
    for p in ("OS", "MI", "GX", "FX", "SND", "FS", "CARD", "PXI", "RTC", "TP", "SPI", "CTRDG", "MATH", "DGT", "CP",
              "STD", "WM", "MB", "EXI", "CPS", "SOC", "SSL", "WCM", "DWC"):
        if up.startswith(p + "_"):
            return "NitroSDK " + p
    if o in ("arith", "rand"):
        return "MSL_C"
    if o.startswith("libVCT"):
        return "libVCT"
    # ntrtwl lower-case file names (os_alarm, gx_vramcnt, g2, g3b, fx_vec, ...)
    lo = o.lower()
    for p, lib in (("os_", "OS"), ("mi_", "MI"), ("gx", "GX"), ("g2", "GX"), ("g3", "GX"), ("fx", "FX"),
                   ("snd_", "SND"), ("fs_", "FS"), ("card_", "CARD"), ("pxi_", "PXI"), ("rtc_", "RTC"),
                   ("spi_", "SPI"), ("tp_", "SPI"), ("ctrdg", "CTRDG"), ("math", "MATH"), ("dgt", "DGT"),
                   ("cp_", "CP"), ("std_", "STD"), ("wm_", "WM"), ("mb_", "MB"), ("env_", "ENV"), ("ext_", "EXT"),
                   ("crt0", "init(crt0)")):
        if lo.startswith(p):
            return "NitroSDK " + lib
    return "?"


def norm_tokens(sig):
    """Instruction-level tokens for fuzzy comparison (relocated words abstracted)."""
    toks = []
    step = 4
    for off in range(0, sig.size - 3, step):
        w = int.from_bytes(sig.data[off:off + 4], "little")
        if off in sig.calls:
            toks.append(("call", w >> 28))
        elif off in sig.loads:
            toks.append(("pool",))
        elif ((w >> 25) & 7) == 5:
            toks.append(("b", w >> 24))
        else:
            toks.append(w)
    return toks


class Matcher:
    def __init__(self, sets, regions=DEFAULT_REGIONS):
        self.regions = regions
        self.h = Hmds()
        self.sets = sets
        self.refs = []      # FuncSig with .obj (set/objstem), .set
        self.objs = {}      # obj -> [FuncSig in order]
        for st in sets:
            d = BUILD / "refs" / st
            if not d.exists():
                print(f"warning: missing reference set {st} (run build_refs.py)", file=sys.stderr)
                continue
            for o in sorted(d.glob("*.o")):
                stem = STEM_PREFIX.get(st.split(".")[0], "") + o.stem
                ro = RefObj(o, f"{st}/{o.stem}", stem)
                for s in ro.sigs:
                    s.obj = ro.label
                    s.set = st
                    s.stem = stem
                self.objs[ro.label] = ro.sigs
                self.refs += ro.sigs
        self.hsigs = {a: self.h.sig(a) for a in self.h.sorted_funcs}
        self.defs = defaultdict(list)   # name -> reference sigs defining it
        for r in self.refs:
            self.defs[r.key].append(r)
        self.by_size = defaultdict(list)
        for r in self.refs:
            self.by_size[r.size].append(r)
        # results
        self.name_at = {}    # addr -> (name, conf, evidence, refsig or None)
        self.addr_of = {}    # name -> addr

    # ------------------------------------------------------------------
    def exact_candidates(self, addr):
        s = self.hsigs[addr]
        out = []
        for r in self.by_size.get(s.size, []):
            if r.thumb != s.thumb:
                continue
            if compare_sigs(r, s)[2]:
                out.append(r)
        return out

    def informative(self, sig):
        """number of words that are compared literally (not relocated)"""
        return sig.size // 4 - len(sig.calls) - len(sig.loads)

    def calls_consistent(self, r, addr):
        s = self.hsigs[addr]
        for off, nm in r.calls.items():
            to = s.calls.get(off)
            if to is None:
                return False
            if nm in self.addr_of and self.addr_of[nm] != to:
                return False
            if to in self.name_at and self.name_at[to][0] != nm:
                return False
        # function pointers in the literal pool must agree with what is already known
        for off, nm in r.loads.items():
            to = s.loads.get(off)
            if to is None:
                continue
            if nm in self.addr_of and self.addr_of[nm] != to:
                return False
            if to in self.name_at and to in self.hsigs and self.name_at[to][0] != nm:
                return False
        return True

    def mapped_calls(self, r, addr):
        """number of distinct call targets of r already named consistently"""
        s = self.hsigs[addr]
        return len({nm for off, nm in r.calls.items() if self.addr_of.get(nm) == s.calls.get(off)})

    def assign(self, addr, name, conf, evidence, ref=None):
        if addr in self.name_at or name in self.addr_of:
            return False
        if ref is None and self.defs.get(name):
            ref = min(self.defs[name], key=lambda r: self.sets.index(r.set) if r.set in self.sets else 99)
        self.name_at[addr] = (name, conf, evidence, ref)
        self.addr_of[name] = addr
        return True

    # ------------------------------------------------------------------
    def in_regions(self, a):
        return any(lo <= a < hi for lo, hi in self.regions)

    def run(self):
        cands = {}
        sites = defaultdict(set)
        for a in self.h.sorted_funcs:
            if not self.in_regions(a):
                continue
            c = self.exact_candidates(a)
            if c:
                cands[a] = c
                for r in c:
                    sites[r.key].add(a)
        self.cands = cands
        self.linked = set()
        changed = True
        min_info = 6
        rounds = 0
        while changed and rounds < 50:
            rounds += 1
            changed = False
            for a, cs in cands.items():
                if a in self.name_at:
                    continue
                ok = [r for r in cs if r.key not in self.addr_of and self.calls_consistent(r, a)]
                names = {r.key for r in ok}
                if len(names) > 1:
                    # same bytes under different names in different reference families (pokediamond = SDK 3.2
                    # vs ntrtwl = SDK 4.2): prefer the higher-priority family (closer to SDK 3.0)
                    fam = lambda r: r.set.split("_")[0]
                    best = min(ok, key=lambda r: self.sets.index(r.set))
                    ok = [r for r in ok if fam(r) == fam(best)]
                    names = {r.key for r in ok}
                if len(names) > 1:
                    # candidates whose call/pool targets demonstrably agree win
                    best_ag = max(self.agreement(r, a) for r in ok)
                    if best_ag > 0:
                        ok = [r for r in ok if self.agreement(r, a) == best_ag]
                        names = {r.key for r in ok}
                if len(names) > 1 and self.linked:
                    # prefer objects that are demonstrably linked into HMDS
                    pref = [r for r in ok if r.stem in self.linked]
                    if pref:
                        ok = pref
                        names = {r.key for r in ok}
                if len(names) != 1:
                    ok = self.filter_by_order(a, ok)
                    names = {r.key for r in ok}
                if len(names) != 1:
                    continue
                r = ok[0]
                strong = self.informative(r) + 2 * self.mapped_calls(r, a) >= min_info or (r.calls and all(
                    nm in self.addr_of for nm in r.calls.values()))
                # the same bytes occur at several unnamed HMDS addresses: let object order decide
                if len([x for x in sites[r.key] if x not in self.name_at]) > 1:
                    strong = False
                unique_site = len(sites[r.key]) == 1 and len({k for x in sites[r.key] for k in
                                                              [y.key for y in cands[x]]}) == 1
                weak_ok = ((unique_site and self.informative(r) >= 3) or self.agreement(r, a) > 0)                     and self.family_ok(a, r)
                # libsyscall stubs (svc #n; bx lr) live in the secure area, in no particular order
                weak_ok |= 0x02000000 <= a < 0x02000800 and r.stem.startswith("_svc") and unique_site
                if not strong and not self.order_supported(a, r) and not weak_ok:
                    continue
                objs = sorted({x.obj for x in ok})
                ev = f"bytes==({', '.join(objs[:3])}{'…' if len(objs) > 3 else ''})"
                if self.assign(a, r.key, "exact", ev, r):
                    changed = True
                    if self.informative(r) >= min_info:
                        self.linked.add(r.stem)
            changed |= self.propagate_calls()
            changed |= self.propagate_loads()
        self.upgrade_exact()
        return self

    def upgrade_exact(self):
        """A name found through the call graph whose bytes also match exactly is reported as exact."""
        for a, (key, conf, ev, r) in list(self.name_at.items()):
            if conf == "exact":
                continue
            same = [c for c in self.cands.get(a, []) if c.key == key]
            if same:
                objs = sorted({x.obj for x in same})
                self.name_at[a] = (key, "exact", f"bytes==({', '.join(objs[:3])}); {ev}", same[0])

    def propagate_calls(self):
        changed = False
        for a, (name, conf, ev, r) in list(self.name_at.items()):
            if r is None or conf not in ("exact",):
                continue
            name = name.split(":")[-1]
            s = self.hsigs[a]
            for off, nm in r.calls.items():
                to = s.calls.get(off)
                if to is None or nm.startswith(".") or to not in self.hsigs:
                    continue
                if to in self.name_at or nm in self.addr_of:
                    continue
                # only name real functions that start exactly at the target, at a plausible location
                defs = self.defs.get(nm)
                if defs and not any(self.location_ok(to, d) for d in defs):
                    continue
                if self.assign(to, nm, "callgraph", f"called by {name} (+{off:#x})"):
                    changed = True
        return changed

    def spans(self):
        sp = {}
        for a, (k, conf, ev, r) in self.name_at.items():
            if r is None or a < 0x02000000:  # ITCM/DTCM parts of an object live elsewhere
                continue
            lo, hi = sp.get(r.stem, (a, a))
            sp[r.stem] = (min(lo, a), max(hi, a))
        return sp

    def location_ok(self, a, r, slack=0x400):
        """r's object is plausible at address a: near the other functions already matched from the same object,
        or (object not seen yet) not inside the span of another object."""
        if a < 0x02000000:
            return True
        sp = self.spans()
        if r.stem in sp:
            lo, hi = sp[r.stem]
            return lo - slack <= a <= hi + slack
        return not any(lo < a < hi for st, (lo, hi) in sp.items() if library_of(st) != "?")

    def family_ok(self, a, r):
        """r's library family (NitroSDK / NitroSystem / MSL_C / runtime) agrees with a named neighbour."""
        fam = library_of(r.stem).split()[0]
        seen = False
        for d in (-1, 1):
            nb = self.neighbors(a, d, 8)
            if nb:
                seen = True
                if library_of(self.name_at[nb[0]][3].stem).split()[0] == fam:
                    return True
        return not seen

    def agreement(self, r, addr):
        """number of call/pool references of r whose (known) target agrees with HMDS"""
        s = self.hsigs[addr]
        n = 0
        for refs, hrefs in ((r.calls, s.calls), (r.loads, s.loads)):
            for off, nm in refs.items():
                if nm in self.addr_of and self.addr_of[nm] == hrefs.get(off):
                    n += 1
        return n

    # object order helpers ----------------------------------------------
    def neighbors(self, addr, direction, maxdist=8):
        idx = self.h.sorted_funcs.index(addr)
        for k in range(1, maxdist + 1):
            j = idx + direction * k
            if not 0 <= j < len(self.h.sorted_funcs):
                return None
            b = self.h.sorted_funcs[j]
            if b in self.name_at and self.name_at[b][3] is not None:
                return b, k
        return None

    def order_supported(self, addr, r):
        """r sits in the right place relative to matched neighbours from the same object."""
        prev = self.neighbors(addr, -1)
        nxt = self.neighbors(addr, +1)
        ok = False
        for nb, sign in ((prev, -1), (nxt, +1)):
            if not nb:
                continue
            ref = self.name_at[nb[0]][3]
            if ref.stem != r.stem:
                continue
            if sign == -1 and ref.index < r.index:
                ok = True
            elif sign == +1 and ref.index > r.index:
                ok = True
            else:
                return False
        return ok

    def filter_by_order(self, addr, rs):
        return [r for r in rs if self.order_supported(addr, r)]

    # ------------------------------------------------------------------
    def fuzzy(self, lo, hi, threshold=0.75, solo=0.90, margin=0.08):
        """Name remaining functions in [lo, hi) by fuzzy similarity (instruction tokens).
        Accepted when the best candidate sits in the right place relative to matched neighbours of the
        same object (score >= threshold), or when it is clearly the best (score >= solo, margin over
        the next different name) for a function of at least 8 words."""
        tok_cache = {}

        def toks(sig):
            k = id(sig)
            if k not in tok_cache:
                tok_cache[k] = norm_tokens(sig)
            return tok_cache[k]

        prio = {st: i for i, st in enumerate(self.sets)}
        pending = [a for a in self.h.sorted_funcs
                   if lo <= a < hi and self.in_regions(a) and a not in self.name_at]
        scores = {}
        for a in pending:
            s = self.hsigs[a]
            ts = toks(s)
            lst = []
            for r in self.refs:
                if r.thumb != s.thumb or abs(r.size - s.size) > max(0x40, s.size // 2):
                    continue
                sm = difflib.SequenceMatcher(None, ts, toks(r), autojunk=False)
                if sm.real_quick_ratio() < 0.6 or sm.quick_ratio() < 0.6:
                    continue
                sc = sm.ratio()
                if sc >= 0.6:
                    lst.append((sc, r))
            lst.sort(key=lambda x: (-x[0], prio.get(x[1].set, 99)))
            scores[a] = lst
        added = True
        while added:
            added = False
            for a in pending:
                if a in self.name_at:
                    continue
                s = self.hsigs[a]
                lst = [(sc, r) for sc, r in scores[a] if r.key not in self.addr_of]
                if not lst:
                    continue
                pick = None
                ordered = [(sc, r) for sc, r in lst if sc >= threshold and self.order_supported(a, r)]
                if ordered:
                    pick = ordered[0]
                    how = "object order"
                else:
                    b1, r1 = lst[0]
                    b2 = max((sc for sc, r in lst if r.key != r1.key), default=0)
                    if (b1 >= solo and b1 - b2 >= margin and s.size >= 0x20 and self.location_ok(a, r1)
                            and self.family_ok(a, r1)):
                        pick = (b1, r1)
                        how = f"unique best (next {b2:.2f})"
                if pick is None:
                    continue
                sc, r = pick
                ev = f"fuzzy {sc:.2f} vs {r.obj} (size {r.size:#x} vs {s.size:#x}; {how})"
                if self.assign(a, r.key, "likely", ev, r):
                    added = True
                    self.propagate_fuzzy_calls(a, r)
                    self.propagate_loads()

    def propagate_loads(self):
        """Function pointers in literal pools of matched functions name their targets."""
        changed = False
        for a, (name, conf, ev, r) in list(self.name_at.items()):
            if r is None or conf not in ("exact", "likely"):
                continue
            s = self.hsigs[a]
            if conf == "likely" and r.size != s.size:
                continue  # pools only line up when the layout is identical
            for off, nm in r.loads.items():
                to = s.loads.get(off)
                if to is None or "+" in nm or nm.startswith(".") or to not in self.hsigs:
                    continue
                if to in self.name_at or nm in self.addr_of or nm not in self.defs:
                    continue
                if not any(self.location_ok(to, d) for d in self.defs[nm]):
                    continue
                if self.assign(to, nm, "callgraph", f"address taken in {name.split(':')[-1]} (+{off:#x})"):
                    changed = True
        return changed

    def propagate_fuzzy_calls(self, a, r):
        s = self.hsigs[a]
        rc = [r.calls[o] for o in sorted(r.calls)]
        hc = [s.calls[o] for o in sorted(s.calls)]
        if len(rc) != len(hc):
            return
        for nm, to in zip(rc, hc):
            if nm.startswith(".") or to not in self.hsigs or to in self.name_at or nm in self.addr_of:
                continue
            defs = self.defs.get(nm)
            if defs and not any(self.location_ok(to, d) for d in defs):
                continue
            self.assign(to, nm, "callgraph", f"call order in {r.name} (likely match)")


    def apply_manual(self, path):
        """Merge hand-checked identifications (tools/sdk_id/manual.tsv)."""
        self.manual_lib = {}
        for line in Path(path).read_text().splitlines()[1:]:
            if not line.strip() or line.startswith("#"):
                continue
            f = line.split("	")
            addr, name, lib, conf, ev = int(f[0], 16), f[1], f[2], f[3], f[4]
            override = len(f) > 5 and f[5].strip() == "override"
            if addr in self.name_at and not override:
                continue
            old = self.name_at.pop(addr, None)
            if old:
                self.addr_of.pop(old[0], None)
            self.name_at[addr] = (name, conf, f"manual: {ev}", None)
            self.addr_of[name] = addr
            self.manual_lib[addr] = lib

    def library(self, name, ref=None):
        if ref is not None:
            return library_of(ref.stem)
        libs = sorted({library_of(r.stem) for r in self.defs.get(name, [])})
        return libs[0] if libs else "?"

    def write_tsv(self, path):
        cols = ["address", "hmds_symbol", "name", "library", "confidence", "evidence"]
        with open(path, "w", newline="\n") as f:
            f.write("\t".join(cols) + "\n")
            plain = defaultdict(int)
            for key, *_ in self.name_at.values():
                plain[key.split(":")[-1]] += 1
            for a in sorted(self.name_at):
                key, conf, ev, ref = self.name_at[a]
                name = key
                if ":" in key:
                    stem, name = key.split(":", 1)
                    ev += f"; static in {stem}"
                elif plain[name] > 1 and ref is not None:
                    # global in the (asm) reference, but the name exists in several objects -> file-local
                    ev += f"; static in {ref.stem}"
                if a in self.h.funcs:
                    sym = self.h.funcs[a][0]
                else:
                    fa = self.h.func_containing(a)
                    sym = f"(inside {self.h.funcs[fa][0]}+{a - fa:#x})" if fa is not None else "(no dsd symbol)"
                lib = getattr(self, "manual_lib", {}).get(a) or self.library(key, ref)
                row = [hexaddr(a), sym, name, lib, conf, ev]
                f.write("\t".join(row) + "\n")


def canonical_object(stem: str) -> str:
    """Normalise reference object names across repos to '<library>/<file>' (SDK-style lower-case names)."""
    s = stem
    lib = library_of(s)
    low = s.lower()
    if lib.startswith("NitroSystem"):
        for p in ("nns_", "snd_", "fnd_"):
            if low.startswith(p):
                low = low[len(p):]
        if low.startswith("snd_") or low.startswith("fnd_"):
            low = low[4:]
        return f"nns{lib.split()[1].lower()}/{low}"
    if lib == "MSL_C":
        for p in ("msl_common_", "msl_arm_", "msl_dpmath_", "msl_"):
            if low.startswith(p):
                low = low[len(p):]
                break
        return f"msl/{low}"
    if lib == "runtime":
        return "runtime/" + (low[8:] if low.startswith("runtime_") else low)
    if s in ("crt0", "init_crt0"):
        return "init/crt0"
    if s.startswith("_svc"):
        return "syscall/svc"
    fixes = {"gx_state": "gxstate", "gx_asm": "gxasm", "ctrdg_common": "ctrdg", "spi_tp": "spi_tp",
             "math_pop": "math", "fx": "fx"}
    low = fixes.get(low, low)
    return f"{lib.split()[-1].lower()}/{low}" if lib != "?" else low


def write_objects_tsv(m, path):
    """Contiguous runs of functions from the same reference object = candidate translation units."""
    runs = []
    for a in sorted(m.name_at):
        key, conf, ev, r = m.name_at[a]
        if r is None:
            continue
        obj = canonical_object(r.stem)
        size = m.h.funcs[a][2] if a in m.h.funcs else 4
        if runs and runs[-1][0] == obj:
            runs[-1][2] = a + size
            runs[-1][3] += 1
        else:
            runs.append([obj, a, a + size, 1, library_of(r.stem)])
    with open(path, "w", newline="\n") as f:
        f.write("\t".join(["start", "end", "object", "library", "functions_named"]) + "\n")
        for obj, lo, hi, n, lib in runs:
            f.write("\t".join([hexaddr(lo), hexaddr(hi), obj, lib, str(n)]) + "\n")


def write_data_tsv(m, path):
    """Data symbols referenced from literal pools of exactly matched library functions."""
    seen = defaultdict(lambda: defaultdict(set))  # addr -> name -> {function}
    for a, (key, conf, ev, r) in m.name_at.items():
        if conf != "exact" or r is None or a not in m.hsigs:
            continue
        s = m.hsigs[a]
        if r.size != s.size:
            continue
        for off, nm in r.loads.items():
            to = s.loads.get(off)
            if to is None or "+" in nm or nm.startswith((".", "@")) or nm in m.defs:
                continue  # skip section symbols, compiler-local literals (@123) and functions
            seen[to][nm].add(key.split(":")[-1])
    with open(path, "w", newline="\n") as f:
        f.write("\t".join(["address", "name", "confidence", "referenced_by"]) + "\n")
        for to in sorted(seen):
            names = seen[to]
            real = [n for n in names if not n.startswith("SDK_")]  # SDK_* = linker-generated addresses
            conf = "exact" if len(real) <= 1 else "conflict"
            for nm, fns in sorted(names.items()):
                c = "linker" if nm.startswith("SDK_") else conf
                f.write("\t".join([hexaddr(to), nm, c, ", ".join(sorted(fns)[:6])]) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--sets", nargs="*", default=DEFAULT_SETS)
    ap.add_argument("--dump", nargs=2, metavar=("LO", "HI"))
    ap.add_argument("--fuzzy", nargs=2, metavar=("LO", "HI"), default=("0x01FF8000", "0x021478F4"))
    ap.add_argument("--out", default=str(ROOT / "docs" / "sdk_matches.tsv"))
    ap.add_argument("--no-write", action="store_true")
    ap.add_argument("--no-manual", action="store_true", help="skip tools/sdk_id/manual.tsv")
    a = ap.parse_args()
    m = Matcher(a.sets).run()
    print(f"exact/callgraph pass: {len(m.name_at)} named")
    m.fuzzy(int(a.fuzzy[0], 16), int(a.fuzzy[1], 16))
    m.upgrade_exact()
    if not a.no_manual:
        m.apply_manual(Path(__file__).resolve().parent / "manual.tsv")
    print(f"after fuzzy pass: {len(m.name_at)} named")
    if not a.no_write:
        Path(a.out).parent.mkdir(parents=True, exist_ok=True)
        m.write_tsv(a.out)
        write_data_tsv(m, Path(a.out).with_name("sdk_data_matches.tsv"))
        write_objects_tsv(m, Path(a.out).with_name("sdk_objects.tsv"))
    if a.dump:
        lo, hi = int(a.dump[0], 16), int(a.dump[1], 16)
        for addr in m.h.sorted_funcs:
            if lo <= addr < hi:
                n = m.name_at.get(addr)
                size = m.h.funcs[addr][2]
                cs = sorted({r.name for r in m.cands.get(addr, [])})
                print(f"{hexaddr(addr)} {size:5x} {n[0] if n else '-':40} {n[1] if n else '':10} "
                      f"{(n[2] if n else ' '.join(cs))[:90]}")


if __name__ == "__main__":
    main()
