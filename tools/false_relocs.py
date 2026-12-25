"""Remove false pointer relocations from config/eur/arm9/relocs.txt (data words that only look like
pointers). They do not change the matching build, but they break every build whose layout moves:
the linker "moves" the value along with the data.

    python tools/false_relocs.py            list them
    python tools/false_relocs.py --apply    remove them from relocs.txt; append them to
                                            config/eur/arm9/relocs_removed.txt

Symptom in a build with a moved layout: NPCs walk to wrong places. NPC route
steps (NpcMoveStep {s16 x, s16 y, s8 dir, u8 anim, s16 wait}) read as a u32 give x | y << 16, and
for y = 512..767 that is 0x0200xxxx..0x02FFxxxx - a main-RAM address. dsd took 228 of them for
pointers (`kind:load`), so growing the binary by 0x7820 bytes turned step x = 252 into 31004.

What is removed:
* every `kind:load` relocation inside an NPC step array: all arrays reachable from s_NpcSchedules
  and the alternative tables (child, Kate, Hugh, Barney, Mimi);
* the hand-checked list FALSE_OTHER below: data relocations into .bss whose target is an odd /
  half-word address or whose owner is a value table (ADPCM steps, byte data, coordinate pairs).

Not covered: false pointers in other data tables whose target is in .rodata/.data; check new
symptoms the same way (compare the data a system reads in the moved build with
extract/eur/arm9/arm9.bin).
"""
import bisect
import re
import struct
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
RELOCS = REPO / "config/eur/arm9/relocs.txt"
REMOVED = REPO / "config/eur/arm9/relocs_removed.txt"
SYMBOLS = REPO / "config/eur/arm9/symbols.txt"
ARM9 = REPO / "extract/eur/arm9/arm9.bin"
BASE = 0x02000000

# from-address: why (all checked by hand; targets are in .bss)
FALSE_OTHER = {
    0x0215663C: "data_0215659c+0xa0: target 0x02211a19 is odd",
    0x021566DC: "data_021566d4+0x8: u16 pair (0x1502, 0x0220)",
    0x021566E8: "data_021566d4+0x14: u16 pair (0x2b02, 0x021f)",
    0x0216F8F8: "sAdpcmStepTable+0x58: ADPCM step values 494, 544",
    0x021707F4: "data_021701db+0x619: byte data, target odd",
    0x021707F8: "data_021701db+0x61d: byte data",
    0x02172AB0: "data_02171e19+0xc97: byte data",
    0x02172AB4: "data_02171e19+0xc9b: byte data, target odd",
    0x0218B7B4: "data_0218b7b0+0x4: coordinate pair (0x50, 0x220)",
    0x0218BD48: "data_0218bc84+0xc4: coordinate pair (0x108, 0x220)",
    0x0219DEB8: "data_0219d740+0x778: byte data after the warp table, target odd",
    0x0219DED0: "data_0219d740+0x790: byte data after the warp table, target odd",
    0x021A0898: "data_021a0854+0x44: coordinate pair (0x218, 0x226)",
    0x021B7654: "data_021b61bc+0x1498: byte data, target odd",
}


def u32(data, a):
    return struct.unpack_from("<I", data, a - BASE)[0]


def step_arrays():
    data = ARM9.read_bytes()
    syms = {}
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"(\S+)\s+kind:\S+\s+addr:0x([0-9a-f]+)", line)
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    table = syms["s_NpcSchedules"]
    tables = {u32(data, table + 4 * e) for e in range(0x34)} - {0}
    for name in ("s_Schedule_ChildStage0", "s_Schedule_ChildStage1", "s_Schedule_ChildStage2",
                 "s_Schedule_KateWithChild", "s_Schedule_HughWithChild", "s_Schedule_Barney", "s_Schedule_Mimi"):
        tables.add(syms[name])
    ranges = set()
    for t in tables:
        a = t
        while u32(data, a) != 0:              # ScheduleVariant {route, day..flag, nRoute}
            route, n = u32(data, a), u32(data, a + 8)
            for i in range(n):                # RouteEntry {hour, minute, map, moves}
                moves = u32(data, route + 12 * i + 8)
                if moves:
                    steps, count = struct.unpack_from("<Ii", data, moves - BASE)
                    ranges.add((steps, steps + 8 * count))
            a += 12
    return sorted(ranges)


def main(argv):
    ranges = step_arrays()
    starts = [a for a, _ in ranges]

    def in_steps(f):
        i = bisect.bisect_right(starts, f) - 1
        return i >= 0 and ranges[i][0] <= f < ranges[i][1]

    keep, drop = [], []
    for line in RELOCS.read_text().splitlines():
        m = re.match(r"from:0x([0-9a-f]+) kind:load ", line)
        if m:
            f = int(m.group(1), 16)
            if in_steps(f):
                drop.append(line + "  # NPC route step (x, y)")
                continue
            if f in FALSE_OTHER:
                drop.append(line + "  # " + FALSE_OTHER[f])
                continue
        keep.append(line)
    print("%d step arrays; %d false relocations (%d in steps, %d others)" % (
        len(ranges), len(drop), sum(1 for d in drop if "route step" in d),
        sum(1 for d in drop if "route step" not in d)))
    if "--apply" not in argv:
        for d in drop[:10]:
            print("  " + d)
        return
    RELOCS.write_text("\n".join(keep) + "\n", newline="\n")
    with REMOVED.open("a", newline="\n") as f:
        f.write("\n".join(drop) + "\n")
    print("removed from %s, listed in %s" % (RELOCS.relative_to(REPO), REMOVED.relative_to(REPO)))


if __name__ == "__main__":
    main(sys.argv[1:])
