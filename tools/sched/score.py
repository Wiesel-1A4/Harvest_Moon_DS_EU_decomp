"""score.py PREFIX... [--grid] [--show] [--noid] [k=v ...]: run the post-RA model (model.py) on every
PREFIX_in_N / PREFIX_exp_N block pair written by pairs.py (input = cc_nopost listing, expected =
normal compile; or cc_none -> cc_nopre); print the number of exactly reproduced blocks (failing ones
with --show; --noid skips pairs whose input already equals the expected order)."""
import glob
import itertools
import os
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import model as sim

args = sys.argv[1:]
prefixes = [a for a in args if not a.startswith("-") and "=" not in a]
opts = dict(a.split("=") for a in args if "=" in a)
for k, v in opts.items():
    sim.OPT[k] = {"True": True, "False": False}.get(v, int(v) if v.lstrip("-").isdigit() else v)
sim.OPT.setdefault("objects", [])


def lines(p):
    return [l.strip() for l in open(p).read().split("\n") if l.strip()]


pairs = []
for pre in prefixes:
    for f in sorted(glob.glob(pre + "_in_*.txt")):
        pairs.append((lines(f), lines(f.replace("_in_", "_exp_")), f))


def evaluate(show=False):
    ok = 0
    fails = []
    for a, b, f in pairs:
        if a == b and "--noid" in args:
            continue
        if any(x.startswith(("push", "pop", "sub sp", "add sp, sp")) or " sp, sp" in x for x in a):
            continue
        try:
            out = sim.run(a)
        except Exception as e:  # noqa
            fails.append((f, "ERR %s" % e))
            continue
        if out == b:
            ok += 1
        else:
            fails.append((f, out, b))
    return ok, fails


if "--grid" in args:
    grid = {
        "lit_lat": [1, 2, 3],
        "ldr_lat": [2, 3],
        "blk_alias": ["range", "all"],
        "glob_alias": [False, True],
        "ptr_alias": [False, True],
        "ldm_first": ["base", "reg0"],
        "blk_minus": [0, 1],
    }
    keys = list(grid)
    res = []
    for vals in itertools.product(*[grid[k] for k in keys]):
        sim.OPT.update(dict(zip(keys, vals)))
        ok, _ = evaluate()
        res.append((ok, vals))
    res.sort(reverse=True)
    print("pairs", len(pairs), "identity", sum(1 for a, b, f in pairs if a == b))
    for ok, v in res[:10]:
        print(ok, dict(zip(keys, v)))
else:
    ok, fails = evaluate()
    print("pairs", len(pairs), "ok", ok, "identity", sum(1 for a, b, f in pairs if a == b))
    if "--show" in args:
        for fl in fails:
            print("==", fl[0])
            if len(fl) == 2:
                print(fl[1])
                continue
            out, exp = fl[1], fl[2]
            for i in range(max(len(out), len(exp))):
                x = out[i] if i < len(out) else ""
                y = exp[i] if i < len(exp) else ""
                print("%s %-36s %s" % (" " if x == y else "!", x, y))
