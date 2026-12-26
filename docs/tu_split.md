# ARM9 translation-unit split (Harvest Moon DS, EUR `ABCP`)

This is the analysis from the start of the project. Some files were split or renamed later (see *Corrections after
review*); the current list is `config/eur/arm9/delinks.txt`.

Proposal for the file entries of `config/eur/arm9/delinks.txt`, derived only from the binary
(`symbols.txt`, `relocs.txt`, `arm9.bin`), `docs/sdk_matches.tsv` and compiler experiments.

| deliverable | content |
|---|---|
| `docs/tu_split_delinks.txt` | 443 file entries in dsd syntax, whole module covered, no gaps, link order = address order in every section |
| `docs/tu_split_symbols.txt` | 124 extra `data_XXXXXXXX` symbols that **must be added to `symbols.txt`** (TU boundaries that fall inside an existing dsd data symbol; dsd refuses symbols that cross a file boundary) |
| `docs/tu_split_report.tsv` | per file: kind, boundary class (confidence) towards the previous file, #functions, ranges, evidence notes |
| `tools/tu/` | the analysis (re-runnable, see *Reproduce*) |

**Validation:** in a scratch worktree (`git worktree add`, `tools/setup_worktree.py`), delinks.txt =
module header + `tu_split_delinks.txt`, symbols.txt + `tu_split_symbols.txt`, then
`python configure.py && python tools/build.py` → `build\hmds_eur.nds: OK (c7613da8…)`, `check modules`
OK for ARM9/ITCM/DTCM, no dsd warnings except its existing INFO about the pre-code pool at
0x0211d784 (the file boundary is placed at 0x0211d784 accordingly).

## 1. Compiler findings (string literals, data layout, flags)

Experiments with mwccarm 2.0/sp1p5 (our CC_FLAGS), 2.0/base, 2.0/sp2p4, 1.2/sp3, 1.2/sp4, with
`-str reuse|noreuse|pool`, `-ipa file|function`, `-lang c|c++`:

* **Every string literal is its own section** (`.data`, align 1, symbol `@N`) with both `-str reuse`
  and `-str noreuse`. The linker script uses `ALIGNALL(4)` (as the NitroSDK lcf does), so each literal
  lands 4-aligned with zero padding — exactly what the binary shows. Nothing to change for that, and it
  does not contradict the model: the literals were never packed.
* `-str pool` puts all literals of a file into one `@stringBase0` object, **unaligned** → not used.
  `-rostr`/`-readonlystrings` would move them to `.rodata`; the game's literals are in `.data` → not used.
* **The game was built with `-str reuse` (the mwcc default), not `-str noreuse`:**
  * pointer tables contain the same literal twice (e.g. season table 0x02174ab0: German "Winter   " and
    Spanish "Primavera" reuse the English/Italian literal; yes/no table 0x02148308 reuses "No");
  * 283 literal texts exist in several copies (e.g. "Yes"/"Non"/"Nein" ×8), but **no function references two
    copies** and the closest referrers of two copies are 0x478 bytes apart → one copy per TU, i.e. reuse
    within a TU, separate copies across TUs.
  → `configure.py` uses `-str reuse`. This also makes
  duplicate literal copies a hard "different TU" signal (used below).
* **Function order = source order** (2.0 behaviour; the 1.2 compilers emit a file's functions in
  reverse order). Literals referenced directly by code follow function order (101 increasing vs 3
  decreasing pairs).
* **Data emission order (2.0, no IPA):** everything defined before the first function ("first flush")
  is emitted **sorted by size**: initializer string literals, one 4-aligned `.data` block per TU
  (all non-char initialised variables and vtables of the file), one `.rodata` block, one `.bss` block;
  char/u8 arrays get their own align-1 sections. Later definitions/literals follow in source order.
  The binary shows exactly this (e.g. 0x02174cfc..: literals of two const tables interleaved and
  sorted by length, followed by the literals used directly in code). `-ipa file` would sort *all*
  initializer literals (also function-local static tables) and is ruled out by e.g. 0x02174dd8.
* **NitroSDK/NitroSystem objects show reverse function order** (e.g. `NNS_FND_frameheap`:
  `NNS_FndFreeByStateToFrmHeap` first, `InitFrameHeap` last) → libraries were built by an older
  compiler; irrelevant for the game code.
* Every section of every object starts 4-aligned (ALIGNALL(4)) → **TU starts in data sections are
  4-aligned**; the 3 places where evidence put a start on an unaligned item were snapped down.
* **vtables** have an 8-byte header `{0, 0}` before the first function pointer; code (and dsd's symbol)
  points to vt+8. Boundaries account for the header.
* **Per-TU `.data` marker:** 127 TU `.data` blocks start with the word `0xffff0000` followed by a few
  small values (2, 4, 0, 1, 0x33, 0x37, 0x52, … in varying order) — apparently header-defined statics
  that sort first in the size-sorted block. 125 of the 127 coincide with a proposed TU start (the
  other two: 0x021778d4 is preceded by a 4-byte item of the same TU; 0x02189be0, see open questions).

## 2. Method

1. **Items** (`tulib.py`): functions from `symbols.txt`, data/bss symbols with size = distance to the
   next symbol, references from `relocs.txt`. Refinements: a literal that dsd merged with following
   unreferenced data is split after the literal; `.data` items are split at marker words; vtables are
   extended 8 bytes back over their header.
2. **Same-TU evidence** (`evidence.py`), applied with a union-find closure (`closure.py`) that enforces
   the layout rules — *contiguity* (a TU is one interval per section) and *order* (TUs appear in the same
   order in every section; two components ordered differently in two sections must be one TU):
   * hard: string literal ↔ every referrer (literals are TU-local `@N` objects; 2549 edges, 0 conflicts
     after excluding one SJIS char-array at 0x02193970 and 1-char "strings" that are really small ints);
     `__sinit_*` ↔ the object it constructs; library functions ↔ their SDK object;
   * soft, accepted only when consistent with the monotone text↔data mapping of the current cores and
     with all cannot-links (bad groups found by bisection): function-pointer tables/vtables ↔ functions
     referenced only by that table (clustered), data referenced only from a ≤0x1000-byte text window ↔
     those functions, dsd function fragments (the script dispatcher 0x021192d0 is split by dsd into
     6 "functions"), static-helper calls (callee only called from a ≤0x800 window), adjacent functions
     referenced by the same vtables (inherited base methods). Local/call/vtable edges only attach free
     items to a core; they never join two cores (such "bridges" are reported instead).
3. **Different-TU evidence (cannot-links):** duplicate literal copies; consecutive marker words; the
   marker item vs. the item before it (unless that item is a string used only by the marker's block);
   different SDK objects; at most one `__sinit_` per TU.
4. **Assembly** (`assemble.py`): `.text` = secure area, crt0, game, library. Every component that owns
   data is a TU core; runs of evidence-less functions between two cores are split by call/vtable
   affinity, a large (≥0x400) zero-affinity run becomes its own TU. Data items not fixed by evidence are
   placed monotonically: by referrer TU (longest monotone subsequence), else `.data` marker / string→block
   transition / block continuation, `.bss`/`.rodata` largest size drop (first-flush blocks are sorted by
   size); large unclaimed stretches become data-only TUs. A marker-less TU whose `.data` directly
   continues the previous TU's block (no literal in between) is merged into it (22 merges).
5. **Library** (`libobjs.py`): consecutive functions with the same byte-matched object in
   `docs/sdk_matches.tsv` form one file; call-graph-only matches take their object from a small
   SDK-layout table (e.g. `OS_InitThread`→os_thread), unmatched runs of ≥4 functions become `unk_*`.
   **Re-run `assemble.py` when `sdk_matches.tsv` changes** (the game part is unaffected).

## 3. Result and confidence

| kind | files | notes |
|---|---|---|
| secure area / crt0 | 2 | `libs/nitro/init/secure_area.c` 0x02000000–0x02000800, `crt0.c` –0x02000bb4 (incl. module params) |
| game | 291 | evidence cores (+ attached free functions); 4322 game functions in 309 files incl. gap files, median 5 functions / 0x620 bytes |
| game "gap" | 18 | runs of functions without any data/call tie to a neighbour (low confidence) |
| data-only | 3 | `.rodata` 0x02158970–0x0216f77c (94 KiB of tables), `.data` 0x0218cd3c–0x021bf4a4 (200 KiB, gift table, embedded resources…), `libs/nitro/fx/fx_sincos.c` (`FX_SinCosTable_`, 0x4000 bytes at 0x0216f954) |
| library | 129 | NitroSystem FND/SND, NitroSDK FX/GX/OS/MI/SND/PXI/FS/TP/PM/RTC/CARD/CTRDG, MSL, runtime; 2 `unk_` runtime groups |

Game boundaries (column `boundary_to_previous` of the report), 307 in total:

| class | count | meaning |
|---|---|---|
| proven-exact | 16 | the two sides are proven different TUs (duplicate literal / marker cannot-link) **and** the `.text` cut lies between two evidence-backed functions |
| proven-approx | 66 | proven different TUs; free functions near the cut were assigned by affinity (cut may move by a few functions) |
| data-exact (+bridge) | 69 (+16) | both sides own evidence-backed data, cut exact, but not proven distinct (could be one TU); "+bridge" = a call/data edge links them (more likely one TU) |
| data-approx (+bridge) | 100 (+4) | as above, cut position approximate |
| guess | 36 | next to a "gap" file (no evidence) |

So ~82 game boundaries are proven, ~190 more are supported by each side owning its own data (the
data ranges of every TU are evidence-based and consistent: no literal is referenced from another file,
no duplicate literal copy shares a file, every marker starts a file except the two noted), and 36 are
guesses. The data-section boundaries follow from the text split plus the rules above; where they fall
inside a dsd symbol a new symbol is listed in `tu_split_symbols.txt`.

Static initializers (`.init` / `.ctor` order): `__sinit_021478f4` → `src/cons_bg_020255cc.cpp` (fills
the .data struct at 0x02179590), `__sinit_021479b8` → `src/sys/palette_020bf2a0.cpp` (u16 table 0x0218aba8; was
`src/font_020bde2c.cpp` before its split, see *Corrections*),
`__sinit_02147ba8` → `src/unk/unk_020c1570.cpp` (array 0x022b6cd0, by elimination: one sinit per TU),
`__sinit_02147be8` → `src/effect_02124fdc.cpp` (object 0x022bcb88).

Names: `src/main.cpp` (NitroMain), otherwise `src/<topic>_<addr>.cpp` where a topic is evident (old
analysis names like `Npc_*`, `Item_*`, `GameData_*`; file-path literals such as `/console/cons_msg?.bin`;
dominant SDK module called: backup/sound/clock/file/cartridge), else `src/unk/unk_<addr>.cpp`. All
game names are tentative.

## 4. Open questions / caveats

* **Over-splitting is likely**: adjacent cores are kept separate unless something proves they are one
  file. Typical case: the NPC/player accessors of the old analysis (`NpcRef::NpcRef` 0x020af784 …
  `NpcRef::AddAffection` 0x020afb14 … `GetMoney`/`AddMoney` 0x020b00c4) end up in three files
  (`npc_020acaec` gap file, `npc_020af8fc` with the clamp constants 0x0218a1c8–0x0218a208,
  `unk_020afba4` gap file) although they are probably one or two; evidence-less functions are the
  weak spot. The `+bridge` boundaries are the first candidates for merging.
* **dsd function boundaries**: 0x021192d0–0x0211f480 is one giant switch (script natives) that dsd
  split into fragments; the file boundary near 0x0211d784 (pre-code pool) is uncertain — fix the
  function symbols first. Other mis-sized functions would distort the split the same way.
* 0x02189be0 marker lies 0x60 bytes inside `game_data_020a0f58` (clamp constants 0x02189b80.. used by
  0x020a10c4, which sits between GameData vtable methods) — either the marker is not always first in
  the block or GameData's text starts later; unresolved.
* The two big data-only stretches are several data files each. Solved for `.rodata`: 0x0215896c–0x02158bc4 is one table
  (s_BoyCharaPacks), then come 52 villager schedules, one file each (src/npc_schedule/; every file is a run of
  constants sorted by size), and the templates of the script commands (src/data/script_templates.cpp). In `.data` the
  gift reactions, field areas and map warps are files of their own (src/data/); the rest is pictures.
* `.bss` 0x021c6814–0x022b6814 (~1 MiB, heap/buffers referenced from 0x020c0760) is inside
  `font_020bde2c`; boundary placement in `.bss` relies on the size-drop heuristic when no reference
  decides.
* Library: object boundaries are only as good as `sdk_matches.tsv`; `unk_02145eec`/`unk_021473b8`
  (MW runtime/C++ support) are unidentified; NNS SND `.bss` (0x022be1b0–0x022bf00c) and the 0x700-byte
  `.rodata` table at 0x02173b58 (used by NNS SND, placed in `fx_atan`) are uncertain.
* Text inside dsd "gaps" (unsymbolised code) carries no references in this analysis.

## 5. Reproduce

```
python tools/tu/assemble.py            # -> docs/tu_split_delinks.txt, tu_split_symbols.txt, tu_split_report.tsv, build/tu_report.txt
python tools/tu/check.py               # literal locality, duplicate literals, markers vs. file starts
python tools/tu/validate.py <worktree> # writes delinks/symbols into a scratch worktree and builds there
```
Helpers: `listing.py` (data items with referrers), `view.py A B` (functions with data refs),
`explain.py A B` (evidence edges per function), `who.py ADDR` (references of an item),
`markers.py`, `nruns.py`, `outliers.py`, `strorder.py`, `strstats.py`, `dupfuncs.py`, `runs_dbg.py`,
`libobjs.py`.

## Corrections after review

* 0x021192d0–0x0211f4f4 is a single 0x6224-byte function (the game-side script native dispatcher: a
  299-entry jump table whose cases span the whole range; dsd had split it into 7 fragments plus four
  unanalysed gaps). The TU boundary is at 0x021192d0, not 0x0211d784: the dispatcher alone owns the
  .data block starting with the marker word at 0x0218c3d8, while the preceding functions own
  0x0218c314–0x0218c3d8 and the .bss range. File: `src/script_native_game.cpp`.
* `src/font_020bde2c.cpp` (0x020bde2c–0x020c1570) was nine TUs, now `src/sys/*.cpp`: file 0x020bde2c,
  font 0x020bdfd4, input 0x020bea98, heap 0x020bf1f8, palette 0x020bf2a0, random 0x020c066c, sound
  0x020c0760, util (fixed-point helpers + Mover + DMA queue) 0x020c0ab8, archive 0x020c0d50 (data ranges in
  `tu_split_delinks.txt`). Proven distinct: file|font|input (`#pragma opt_strength_reduction off` covers
  exactly the font functions, whose weak inline copies end the TU), input|heap (.bss: the 0x54-byte input
  struct is followed by the 4-byte heap pointer; mwcc 2.0 sorts first-flush .bss by *ascending* size,
  checked by experiment), palette|random (.data: 4-byte seed after the palette's 0x32-byte tables),
  sound|util (.bss: 4-byte DMA count after the 0xF00EC-byte sound state). heap|palette, random|sound and
  util|archive only rest on each side owning its own data block. The fixed-point helpers 0x020c0ab8–0x020c0bdc
  and the Mover 0x020c0bdc own no data; they are kept with the DMA queue (TU boundary unknown).
  `0x0218ad64` (vtable referenced by the font constructor 0x020be110) lies in the archive TU's .data.
