"""explain.py START END : component membership and the evidence edges of each function in a text range.

python tools/tu/explain.py 02041700 02041e00
"""
import sys

import evidence as ev
import tulib
import tusplit

db = tulib.load()
sp = tusplit.run_pipeline(db)
A, B = int(sys.argv[1], 16), int(sys.argv[2], 16)
edges = (ev.string_edges(db) + [e for g in sp.table_groups() for e in g] + ev.local_edges(db)
         + ev.call_edges(db) + ev.cotable_edges(db) + ev.fragment_edges(db) + ev.sinit_edges(db))
inc = {}
for a, b, w in edges:
    inc.setdefault(id(a), []).append((b, w))
    inc.setdefault(id(b), []).append((a, w))
for it in db.items:
    if it.sec != ".text" or not (A <= it.addr < B):
        continue
    c = sp.cl.find(it)
    es = [(o, w) for o, w in inc.get(id(it), []) if sp.cl.find(o) is c]
    print(f"{it.addr:08x} {it.size:5x} comp={c.addr:08x} " + " ".join(f"{w}:{o.addr:08x}" for o, w in es[:10]))
