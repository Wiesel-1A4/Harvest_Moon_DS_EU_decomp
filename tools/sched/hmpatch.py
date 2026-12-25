"""Make patched copies of mwccarm 2.0/sp1p5 for head-merge / pass-1 experiments [CE2].

usage (repo root): python tools/sched/hmpatch.py NAME PATCH...   -> build/sched/NAME/
  hm      both post-RA head-merge calls removed (FUN_00503200 at va 0x503c35 / 0x503cc8 in
          FUN_00503c10, "AFTER HEAD TAIL MERGE OPTIMIZATION")
  hm1     only the first call removed;  hm2  only the second
  post    pass 2 (post-RA scheduler, va 0x471d51) removed
  pre     pass 1 (pre-RA scheduler, va 0x471c4f) removed
  press1  pass-1 register-pressure mode always on (FUN_004fea00 returns 1); press0: never
  live=K  pass-1 live count starts at K instead of 0 (FUN_004fe750, va 0x4fe7eb imm)
e.g. `hmpatch.py cc_nohm_nopost hm post` shows the pass-1 order of every block before the head
merge (blocks then contain the instructions the merge would hoist). Compile with
fmatch --cc=<abs>/build/sched/NAME or tools/ra/probe.py --cc=... (scheduling.md [CE2]).
"""
import os
import shutil
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import paths  # noqa: E402

TEXT_VA, TEXT_RAW = 0x401000, 0x400


def main():
    src = str(paths.mwcc_dir("2.0/sp1p5"))
    data = bytearray(open(os.path.join(src, "mwccarm.exe"), "rb").read())

    def put(va, b, expect=None):
        o = va - TEXT_VA + TEXT_RAW
        if expect is not None and data[o] != expect:
            sys.exit("unexpected byte at %#x: %02x" % (va, data[o]))
        data[o:o + len(b)] = b

    if len(sys.argv) < 3:
        sys.exit(__doc__)
    name = sys.argv[1]
    for p in sys.argv[2:]:
        if p in ("hm", "hm1"):
            put(0x503c35, b"\x90" * 5, 0xE8)
        if p in ("hm", "hm2"):
            put(0x503cc8, b"\x90" * 5, 0xE8)
        if p == "post":
            put(0x471d51, b"\x90" * 5, 0xE8)
        elif p == "pre":
            put(0x471c4f, b"\x90" * 5, 0xE8)
        elif p == "press1":
            put(0x4fea00, b"\xb0\x01\xc3")
        elif p == "press0":
            put(0x4fea00, b"\x31\xc0\xc3")
        elif p.startswith("live="):
            put(0x4fe7ef, struct.pack("<i", int(p[5:])))
        elif p not in ("hm", "hm1", "hm2"):
            sys.exit("bad patch " + p)
    d = os.path.join(ROOT, "build", "sched", name)
    os.makedirs(d, exist_ok=True)
    for f in os.listdir(src):
        q = os.path.join(src, f)
        if os.path.isfile(q):
            shutil.copy2(q, os.path.join(d, f))
    open(os.path.join(d, "mwccarm.exe"), "wb").write(bytes(data))
    print(d)


if __name__ == "__main__":
    main()
