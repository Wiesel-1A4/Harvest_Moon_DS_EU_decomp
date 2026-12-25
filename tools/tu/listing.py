"""Write a per-item listing of data sections with their (transitive) referencing functions."""
import sys, tulib
db = tulib.load()

def anchor_funcs(it, depth=4):
    seen = set(); funcs = set(); frontier = [it]
    for _ in range(depth):
        nxt = []
        for x in frontier:
            for r in x.refs_in:
                if r in seen: continue
                seen.add(r)
                if r.kind == "function": funcs.add(r)
                else: nxt.append(r)
        frontier = nxt
        if not frontier: break
    return funcs

out = open(sys.argv[1], "w", encoding="utf-8")
for sec in [".rodata", ".ctor", ".data", ".bss"]:
    out.write(f"#### {sec}\n")
    for it in db.sec_items(sec):
        direct = sorted(r.addr for r in it.refs_in if r.kind == "function")
        dref = sorted(r.addr for r in it.refs_in if r.kind != "function")
        fun = sorted(f.addr for f in anchor_funcs(it))
        s = tulib.ascii_string(db, it) if sec != ".bss" else None
        # outgoing pointers to functions
        ofn = sorted(r.addr for r in it.refs_out if r.kind == "function")
        desc = ""
        if s is not None: desc = "STR " + repr(s[:40])
        elif ofn: desc = f"->fn x{len(ofn)} {ofn[0]:08x}..{ofn[-1]:08x}"
        rng = f"{fun[0]:08x}..{fun[-1]:08x} n{len(fun)}" if fun else "-"
        out.write(f"{it.addr:08x} {it.size:6x} {'D' if not direct else 'F'}{len(direct):<3d} d{len(dref):<3d} [{rng}] {desc}\n")
