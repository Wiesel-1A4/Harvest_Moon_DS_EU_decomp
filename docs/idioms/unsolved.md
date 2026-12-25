# The hard cases

> Names of helpers, and of scripts that are not in `tools/`, belong to experiments that are not part of
> this repository.

The functions that resisted longest, with what was tried and what finally worked. Four are still in assembly (first
section); the entries after it are a record of the work, so "still asm" and draft percentages in them are the state at
that time. Batch tags in brackets.

## Final state: the four functions still in asm

Every other function named in this file matches today. Only these four remain, each analysed down to one compiler behaviour,
with a patched-compiler oracle that produces the exact ROM bytes:

* **Shop49_Construct 0x02081078 / Shop4E_Construct 0x020801E4** (99.7 %, `mul` vs `smulbb` in the loop
  test). Needs a pcode-block boundary between `and i, #0xff` and the test's mul at post-RA-peephole
  time (FUN_0058aab0 needs both operand defs in one block), in a block of weight 1. Every in-loop
  statement gets weight 8^(IRO loop depth) (IroLinearForm FUN_00548420 / FUN_005483d0) and new blocks
  inherit the current statement's weight, so at weight 8 the counter's spill cost is ≥ 56 (three
  unavoidable runs) while the ROM's colouring needs ≤ 44 (sim.py). Ruled out: dead-double splits
  (95 %), rotated loops, goto loops, every loop pragma, counter-loop marking, optimize_for_size, inline
  asm (switches IRO off), exceptions, ~45 in-block forms.
* **CardListMenu_Update 0x020330D4** (98.6 %, two spill slots swapped).
  The message bytes need the zero def invisible to the post-RA value-range analysis FUN_00589d70
  (same-block defs, follows `_mov` copies) – achieved by a dead-double split – but the split moves the
  numbering of two large-offset base adds, and spill slots follow node numbers. Every zero spelling
  selects to a visible `mov #0`.
* **UnwindStack 0x02146514** (94.6 %, 30 lines; `#if 0` draft in its file). Address-mode propagation
  (FUN_005134f0) sinks an early `p + 1` into the call argument, and pass 1 picks the flag `and` first
  (FUN_004ff590: critical, then successors freed, height, class, ready order); both patched out give
  18 lines.

A compiler-version / flag / pragma sweep over all four is negative (round 24 [PX] below).

## Register allocation / callee-saved permutations

* Farm animals [FA] (src/unk/unk_020c32bc.cpp): 0x020D1F68 (K3 new-day update, 97 % `#if 0`): the
  tile y (third vfuncEC argument, computed first) is r4 and the three `||` temps r5-r7 in the ROM;
  mwcc gives the temps r4-r6 whatever form (named / unnamed y, flags, inlines); the K4 twin 0x020D4AF4
  (matched) tests the same box with plain `&&` branches. [XN] 4 more attempts (35 forms): a `tx`
  local (ternary, if/else, self-ternary `tx = c ? X : tx`), the whole call in one expression, explicit
  `a/b/c` flags (both materialisations), the negated `&&` form, ty/ok as `const`, ty or ok sharing the
  earlier `age` / `p` variables, inline helpers for TX / Ok / the call, local GetTileX/Y copies with
  an if/else body: no change (the `&&`-negated and if-forms change the code). (The ROM's chain is
  `X < 0xa8 || X > 0xdf || Y < 0x1f9 || Y < 0x234`: the last test is really `<`.)
  K1 0x020CA050 and K2 0x020CD85C updates: **MATCH [NE]** (case-0 locals declared at function scope
  between the long-lived locals, `s8 pdir`; regalloc.md / scheduling.md [NE]).
* 0x02074B74 (list rebuild) [R, U, NM, SC, RA]: **solved [SH]** - the entry pointer is no named `p` but
  the spelled-out `s_Goods_Blacksmith[i].field` of a non-const table (a CSE temp, created after the
  `icon*0x1c` temp), and `y` is an `int` with u8 updates (`y = (u8)(y + 2)`): a u8 y is merged into
  the CSE temp of its `(int)` conversion (two Print calls) and coloured last (regalloc.md [SH]).
* 0x02074B74 (list rebuild, 95.5%, `#if 0`): the row counter `y` is always coloured after the entry
  pointer (y and the entry pointer swap registers), whatever the declaration order or position [R, U].
  [NM]: `p` block-scoped / `const` and all 24 orders of y/i/icon/n with it: no change; without the
  named `p` (CSE temporary) y moves to r4 but self/scene/e change registers (80.9%).
  [SC]: the ROM order here (self r4, text base r5, y r6, i r7, icon r8, n r9, p r10) is the same
  "hoisted bases, counters, entry pointer" order as the constructors' loop (shop constructor entry
  below); not retried separately.
  [RA] dump: `y` has no node of its own - it is coalesced into the CSE temp of the shared `0`
  initialiser (@1015 = v27, `mov #0` copied into i/icon/n, as in the ROM), which keeps the temp's
  low number, while `p` is the highest named local (v38); `sim.py --move v27=38.5 --move v38=27.5`
  (y's node and p's swapped) gives the ROM. So in the ROM the zero/y node is new and p old; y
  declared first / late / inside the if, chained or copied zero initialisers, p inner / spelled
  out (CSE temp) - no change or worse (80-95 %).
* 0x020B3594 (84.6%, the u8 argument `flag` loads earlier than in the ROM), 0x020B3BBC (74.7%, bx/by vs
  the table registers swapped), 0x020B4394 (85.8%) and 0x020B2974 (75.8%) (callee-saved permutations)
  [V]. Not attempted: 0x020B0924, 0x020B2144, 0x020B2BA8 [V]. (0x020A7A30 solved: u8 locals,
  scheduling.md.)
* 0x0210F530: MATCH [N2] - `int mp = *(volatile int *)&map;` right before the FBC map load
  (regalloc.md [N2] "Stack parameter read first"). History: (92.6%, `map` parameter vs shifted sprite x registers, `#if 0` draft) [AD].
  [RA] dump: sprite.x >> 8 is v31, the `GameData_FBC()->map` load v28, the stack-parameter load of
  `map` v37 (created at the compare); `sim.py --move v28=37.5` gives the ROM (m r0, map r4, x ip):
  the FBC map load must be created *after* the parameter load. Every spelling of the compare
  (operand order, `m` assigned in the condition, after dx/dy, inline helpers) gives the same IR; a
  volatile read of the parameter changes the schedule (89.5 %).
* [RA] 0x020D1F68 (farm K3, 95.3 %): `ty` (third vfuncEC argument) is the split temp @5637 of the
  GetTileY result, the three `||` flags are @5572..@5576 (created long before: `||` temps are made
  early, the inline/ternary result temps late); `sim.py --move v40=65.5` (ty older than the flags)
  gives the ROM's r4..r7. Named/ternary/if-else `ty`, the chain in a template inline: same @ order;
  re-associated or split `||` chains change the code.
* 0x0210A004 (97.4%): the ROM materialises `0x180` in r2 *before* the `strb` of the bss counter (r1 still
  holds the bss address), mwcc here reuses r1 after it; zero/BOOL/u8 locals for the stored 0 and the
  return value, a bss pointer local, `int v = 0x180`, a u8 `frame` local, chained forms, swapped or
  volatile stores, PlayerBss views declared 0x1B..0x80 bytes and the optimisation pragmas change
  nothing [NM]. 0x0210C148 (96.6%): `self->data` gets r3 / held.id r0 where the ROM has ip / r3; `d`
  declared/initialised anywhere, no `d`, id locals (int/s16), volatile reads of data or id: no change
  [NM]. [XN] (helper, round 7): 0x0210A004 and 0x0210C148 retried with the round-6 idioms, still
  97.4 % / 96.6 % with the same register differences (scratch copies, no draft change). 0x02109774 (70%, the u16 loop counter gets
  r10 instead of r4), 0x0210CF28 (65%, the predicated `moveq/streq` then-block), 0x0210A1D0 (the ROM's
  `sub r1, lim, #0x700; cmp x, r1; movlt r1, #0; cmp r1, #0; beq` range test and an uninitialised `u8
  dir`) [AE]. Not finished: 0x0210D4C0 (throw landing, 0xEA8 bytes, 47% draft in the helper's notes), the
  32 KB update 0x020FEB68 and the 6.7 KB 0x02107408 [AE].
  [DR] 0x0210A004 / 0x0210A1D0 explained: the counters at g_Player_Reset_0+0x1A / +0x1C are
  *function-local statics* (they do not alias the `self->` stores, scheduling.md [DR]); with a
  `static` stand-in both MATCH - waiting for the data pass of player_020fe49c.cpp (the .bss
  g_Player_Reset_0, 0x64 bytes, is probably this TU's statics; the `unk1D[0]/[1]` counters look the
  same; layout order of function-local statics not worked out). 0x0210A1D0 has a 96.1 % `#if 0`
  draft: its range test is a statement-expression macro `NEAR(v, c)` with `lim` in its own local
  (an inline returning BOOL materialises the result), the `flags31D == 1` exit is the fall-through
  after an `!= 1` block, and `dir` is really an uninitialised u8.
  [PD] Solved: player_020fe49c owns its data; 0x0210A004, 0x0210A1D0 and 0x0210CF28 (the 65 %
  "predicated then-block": the `flags31D[0xC]` test with the != 0 arm first, statics, `frames` used
  directly) MATCH with function-local statics (globals_data.md [PD]). Still asm here: Player_Update,
  Player_UpdateAction, 0x02109774, Player_LoadAnimItemPalette, 0x0210C148, Player_ThrowHeldItem (its
  .bss +0x34..+0x4C are its local statics too).
  [PU] Solved: Player_UpdateAction, 0x02109774, Player_LoadAnimItemPalette and 0x0210C148 MATCH (0x0210C148:
  `Field_PutDownItem` takes a 4th argument `d->held.id` - the "liveness difference" was a hidden
  argument already in r3, calls_args.md [PU]). Only **Player_Update (0x020FEB68)** is still asm.
* **Player_Update 0x020FEB68: MATCH [GY]** (21 dead doubles in `PU_SplitBlock()` before case 0's
  `Player_LoadToolPalette` place the 100-pcode split the ROM had, scheduling.md [GY]). History:
  **[PU2] compiled as a whole: 12 of 8186 aligned lines differ (99.85 %, fmatch 99.8 %)** (size 0x7FE8 and frame 0x5B8 = ROM, every other
  function of the file still MATCH with it, dmatch MATCH). Snapshot in the `#if 0` block in front of the asm. What it took: helper
  declaration retypes merged, all posts one depth-1 `PU_Post`, clock / PlayerArg10 slot groups
  (stack_frames.md [PU2]), the inline-budget pragma, the global allocation and spill order (regalloc.md
  [PU2], helper RA: function-scope `x, y, side`, case 15 `gd` + non-const Item cast, `PU_Action`, case 14
  named ints), case 14's flag local, case 11 `(u8)(r + 0xff)`, two draft bugs in case 3 (`->ty` field,
  `self->anim6Frames`).
  **[PU3]: 5 of 8186 lines left (99.94 %), one spot.** Fixed: case 14 (0x7178, the spilled `m` reload
  hoisted above the stack-argument stores: `int q = size / 100; s16 m = q;` with `(s16)q * 100` in the
  arithmetic, scheduling.md [PU3], helper H14) and case 15 (0x71DC, fp/r5 swap of the template fields:
  `s16 tid; s8 tvar; s8 tu3;` declared before `dir` at function scope and assigned in the loop,
  regalloc.md [PU3], helper H15). Open:
  - case 0 (ROM 0x7B4) `Player_ShowToolIcon` arguments: ROM `ldr r1; ldr r2; ldr r3; add r0; add r1`,
    ours `add r0` first = pass-1 pressure mode (cc_nopress gives the ROM; the ROM's count is ~8 lower,
    scheduling.md [PU2]). The ROM order is impossible in pressure mode (the `add r1` that last-uses the
    item pointer scores 15 and would be picked as soon as it is ready), so the ROM's pass 1 had fewer
    live values there: a block boundary after `Player_SetAction` (any real branch there, e.g. a
    predicated `if`, gives the ROM order) that leaves no code. The ~35 forms tried
    on a small reproduction [PU3]: goto/label, while(1)/for/do-while(0), switch default,
    self-compares, `(u32)x >= 0`, `sizeof`, inline early returns, comma expressions and a
    LoadToolPalette-calling inline argument, identical arms (merged by the front end: no boundary, only
    the condition's load moves first), 100-pcode limits 3..20 (small splits are merged back),
    function-scoped optimisation pragmas (no effect or whole-function changes), inline `asm` (switches
    the function's optimisation off)). Not tried: a real-source reason for a split there (another
    construct that the back end removes before pass 1), see scheduling.md [PU3];
    [GX]: still 5 lines. The decompiled pipeline shows no back-end pass before pass 1 that removes a
    branch (scheduling.md [GX] "What can change the CFG"), and the front end folds every constant /
    unreachable / goto-next form (~70 more). Confirmed: a
    100-pcode split after `Player_LoadToolPalette` gives the ROM byte for byte (T <= 16), and splits after a call are never merged back. The arm holds 17 pcodes at selection,
    so the original either had ~84 more pcodes there that later passes delete (unknown construct; views
    give +1 per call) or a different branch structure whose layout still allows the predicated
    `moveq; streq; beq` of the NULL arm (that block must directly follow the `cmp id` branch; else-arm /
    re-test / flag forms give the ROM order but keep extra `b`/`cmp`). Next: look for front-end constructs
    that leave many dead pcodes for the back-end DCE (e.g. dead stores into a local aggregate, unused
    class-pointer results of inlines, big inline bodies whose results die), measured with
    a block-limit sweep;
  - the `.bss` vs `g_Player_Reset_0` pool word is only the relocation name (no diff for fmatch).
* Pet updates 0x020F8C00, 0x020FAC64, 0x020FCF10 (self r9 vs ROM r4 for three rounds): **MATCH [NE]**
  (helper PET2: the loop counter reset in each arm of `if (day)`, a split-lifetime node that keeps
  self's degree up; regalloc.md [NE]).
* 0x020F27A4 (maker draw, 85.9%): the ROM schedules the `i % 3` smull chain before the 1-bit field test
  [BC]. Title 0x0212E99C / 0x0212EAF4 (see the drafts) [BC].
  [NE] (helper MO): the chain block needs `hmpatch.py live=K` with K <= -3 (K != 0 breaks the head
  and stage blocks) = a block boundary, not one value; even pressure-free the smull registers are
  `smull r2, r1` / `smull r1, r3` vs the ROM's `r1, r2` / `r2, r3` (another creation order too).
  `continue`, int/u8 locals, ternary, BOOL local: no gain.
* Run-time initialised function-local statics: all three MATCH (0x020C774C [FA-PDP], 0x020C7330 and
  0x020C7544 [N2], globals_data.md [FA-PDP], scheduling.md [N2]). History: 0x020C7330 (87.2 %), 0x020C7544 (55.4 %), 0x020C774C
  (84.2 %, everything else matches), drafts in `#if 0` [AC, LO]: the ROM's guard block is `ldr G,
  [g]; tst G, #1; bne; ldr rV, =values; orr G, G, #1; mov rC, #C; str rC, [rV, #k]; str G, [g]` (the
  `| 1` computed in G's own register before the constant); mwcc gives `mov C; str; orr rX, G, #1;
  str` (or the guard stored first) for the macro, explicit guard locals, guard pointers, a bitfield
  guard, volatile accesses and real `static` locals of int or class type. No `__register_global_object`
  is involved (the [BC] fix does not apply).
* 0x020C8114 and FarmAnimal_ListBuy 0x020C9750: **MATCH [NE]** (helper FB: increments duplicated in a
  `continue` path, and the early return as an else arm; scheduling.md [NE]).
  11 forms (+-1/2 live values, i at the top, named i/j for vfunc1C, days local, three named FaClock
  objects, rec earlier): no change.
  [BC]. Title 0x0212E99C / 0x0212EAF4 (0x0212EAF4 matched [DR]: a wrong call argument,
  regalloc.md) [BC]. [NM]: 0x0212E99C (95.3%, stack parameter
  `mainScreen` loaded after the r1-r3 copies instead of right after `self->data`): a local copy of it
  (BOOL/int/u32), an `old` data local, `offsets`/`chr` declared first change nothing. 0x0212EAF4
  (98.0%): all 25 placements of the `-1` / `timer = 0` stores give identical code (the scheduler
  normalises the stores); `++timer`, `+= 1`, a timer pointer, volatile/int compares, `s->` alias: no
  change - the self+0x3400 base of `timer` is coloured after the zero and self+0x1000 here, before them
  in the ROM. [XN] (helper): 0x0212EAF4 still 98.0 % (32 more forms: `++`/pre-increment, grouped or
  inline/macro stores, u16/int inlines, the 0x341A store before/after), 0x0212E99C still 95.3 % (local
  types int/u16/u8/u32 for the copies; u32 for the BOOL breaks it, 19.5 %).
  [DR] 0x0212E99C analysed: selection order (cc_none) is `mov r8; mov r7; mov r6; mov r5; ldr r4,
  [sp, #0x80]; ldr r0, [r8, #4]; bl`, and cc_nopre (pass 2 alone) and cc_nopost (pass 1 alone) both
  give ours. The pass-2 model (tools/sched/model.py on that block) predicts the *ROM* order (the
  stack-parameter load, height 3, beats the copies, height 2), so the real scheduler has a dependency
  the model lacks that keeps an incoming stack-parameter load behind the register-parameter copies.
  In the ROM it was scheduled like an ordinary load: look for a form where the fifth argument is
  read as ordinary memory, not as an incoming parameter (not found; not retried this round).
  [N2] cc_nopost = ours (pass 1 decides: mov r8, ldr data, copies, param load); a named volatile
  read of mainScreen at the top (BOOL / int, before or after an `old = self->data` local) - the form
  that matched the stack-parameter compare 0x0210F530 - gives identical code. FA2: the parameter is
  *homed* (one load at entry, `ldr =v34, r13, @mainScreen` in the dump, also for the volatile read);
  cc_nopress = ours, and pass1.py on the whole function predicts the ROM (stack load height 35 vs 34
  for the copies), so the real pass 1 has a constraint the model lacks keeping a homed stack-parameter
  load behind the r1-r3 copies. `const BOOL &ms` (19.5 %), `BOOL *pms` / `*const pms` uses, a renamed
  parameter copied into a local: no change. ROM scan: 56 prologues load a stack parameter before an
  r1-r3 copy, many matched C (FarmAnimal_ListHearBellAt loads the 5th argument even before `mov sb, r0`;
  Map_DrawFieldTileRect - there a once-used stack parameter is loaded at its use, not homed). Next:
  diff the cc_none / cc_nopost listings of such matched functions with this one.
* [DR] 0x020D845C (90.3 %, helper, 16 forms): register colouring only (cc_none = cc_nopost = normal
  order in the differing regions). ROM job r2 / team r6 (shared with first/id) / base r3 / record
  base r1; draft job r3 / team r2 / base r1 / record r2 / id r6. A named `SpriteJob *j` (any
  position, also declared-before-assigned-after), s8/int `team` locals and team shared with `first`
  all give 86.6 % (job moves to r6); `first` as s16 adds an `smulbb`; base declared earlier and
  res/n declaration/initialisation orders 89.2-90.3 %; `first` before `base` breaks the code.
* Sprite work team/unk4 loads [NM]: `job->maps[job->unk4]` and `job->team * 12` (s8 fields of
  SpriteJob) - the ROM gives the first-loaded value the lower register, here the higher one:
  0x020D82F0 (94.5%), 0x020D7C98 (82.1%), 0x020D845C (75.8%). Source order of the two reads, index
  locals, map/i/idx declared at the top (all positions), types of i/end/map (48 combinations), reusing
  `team` for the index, volatile reads through inline accessors (maps/team/base), the optimisation
  pragmas and declared sizes of g_SpriteWork_WorkerJobWater_0 (stored just before in 0x020D82F0): no change.
  [XN]: 0x020D82F0 matched - `int map;` declared before `i`, assigned after it (regalloc.md
  "Declared before, assigned after"); 0x020D845C 90.3 % draft (same tail trick, `int res` written
  `(s8)(res + 1)`, one shared `s16 i2; u16 k2;` pair for the two n > 6 loops; left: section-2 head,
  ROM job r2 / team r6 / base r3 / record base r1); 0x020D7C98 still 82.1 % (8 attempts: all 18
  orders of i/end/map incl. the 82F0 trick, accessors, volatile, const job, casts, index spellings).
  [RA] 0x020D7C98 matched: `int u = *(volatile s8 *)&job->unk4;` declared *first* (regalloc.md
  [RA] "Volatile named local"). 0x020D845C 91.4 % without the named `base`; the dump says the
  team*12 CSE temp must be created before the first/id induction temp (both front-end @ temps).
* Run-time initialised function-local statics 0x020C7330/0x020C7544/0x020C774C (`FA_STATIC_INIT`, register
  allocation around them; retry with the `void *__register_global_object` prototype, cpp_classes.md) [AC].
* `this` in r6/r7 instead of r4 in _ZN2vt10FieldScene10CallNativeEi: solved by the missing case 0xEF + frame layout [NS] (switches.md).
* [EB] 0x02024D9C (mode 4 window update, `#if 0` draft in src/bottom_window_0202258c.cpp, ~95 % aligned): the
  touch loop allocates the width `w` before the TouchRect temporary and the hit flag (ROM: i r6, rect r7,
  hit r8, w r9); tried `u32 i` first, w inside the loop / as int / as inline parameter. Its mode 3
  sibling 0x02024980 has the same loop (not drafted).
  [RA] dump (draft 86.0 %): i v40, w v39 (named), the TouchRect / Contains temps @2443 v32 and
  @2445 v31; the ROM order i, rect, hit, w needs w *below* v31, i.e. a front-end temp newer than
  @2445 (e.g. a later lifetime of a reused variable, regalloc.md [RA] rule 4). w as a two-statement
  if/else or inside the TouchRect call changes the code; a `k` ternary local: same.
  [N2] (MS, ~10 compiles, still 86.0 %): `sim.py --move v39=17.5` (any position 17..30.5) gives
  exactly the ROM, so w must be a front-end temp newer than @2445. A first lifetime of `w` holding
  `unk4` (u16 changes the compare, u32 adds a re-truncation: 8.8 / 13.8 %), `i` reused for unk4 or
  w (86.0 %), a function-level u16 shared with `trg` / `keys` of the else branch (82.2 %: the touch
  branch is first in flow order, so w stays the named first lifetime). Needs a u16 variable defined
  earlier in flow order without code - none found; probably not reachable from plain source.
* [EB] 0x020233F4 (mode 2 text buffer): placement new of Array<u8, 128> / HeapArray<u8> on `self +
  0x16F4`; after the join the ROM keeps `self + 0x2F4` in a new register and adds 0x1400 at each use
  (one more callee-saved register than any draft; ~78 %). [TL] `#if 0` draft, 6 of 49 lines: the
  per-use `add #0x1400` comes from a member-array view path + named `u8 *base` (addressing.md [TL]);
  left base r7 / size r6 vs ROM r6 / r7 (regalloc.md [TL]).
* [EB] 0x0200ED68 (state 0x71 constructor, draft in src/dvd_list_0200ed68.cpp (was unk_0200dbb4.cpp), ~97 %): only the register
  of the late touch-area constants (0x18 materialised in r2 right before its store, -1 derived from it).
* [XR] Map entities / sconmap / warps (batch X leftovers, 8 attempts each, no draft unless noted):
  * 0x020E4DDC (sconmap strip mirror, 68.4 %): `for y<4 { u16 *r = scr + 31; for x<16 { a = *r ^
    0x400; b = *scr ^ 0x400; *scr++ = a; *r-- = b; } scr += 16; }` is right except the inner counter
    and `r` swap lr/r4; declaration orders, pointer/index forms, do/while, inline row helpers, u8/u32
    counters: no change.
  * 0x020EB078 (warp link, 80.8 %): the ROM's duplicated `add r7, y2, #6` in both arms comes from
    `if (map == 0x35) { index = 4; wy = y * 2 + 6; } else { index = 5; wy = y * 2 + 6; }` (int
    locals; `wx = x * 2 + 3` after the `if`); left: the ROM computes `x * 2` into r1 between `moveq` and
    `addeq`, mwcc after `addne` into r0 (arm orders, u8 locals, `x *= 2`, operand orders: no change).
    [NE] (helper ME): model.py gives the ROM order only with `x * 2` computed before the arms; with
    `int y2 = y * 2;` before the if and `x2 = x * 2; wy = y2 + 6;` in both arms (`wx = x2 + 3` after)
    cc_nopost has the ROM's pass-1 order except the join pair `mov r1, r5; add r6, r2, #3` (ROM add
    first), which also costs x2's register; forced pressure mode fixes the pair but breaks `mov r0, #1`.
    ~600 type / order / spelling combinations: no change.
  * 0x020EAFC8 (barn/coop warp, 84.1 %): same shape on a FarmBuildingRec (`rec = gd->farmBuildings; rec +=
    map - 0x41` keeps the unfolded address); the record reads need `*(volatile u8 *)&rec->x/y/type`
    for the ROM's x, y, type load order; left: `y * 2` scheduled before the `cmp` (r1) in the ROM.
    With `int x = V rec->x * 2; int y = V rec->y * 2; wx = x + 4;` the whole head matches but then
    `wy = y + 8` is hoisted out of both arms (31.8 %).
    [NE] (helper ME): the `wy = y * 2 + 8` form with `int x = V rec->x * 2; int y = V rec->y * 2;`
    (31.8 %) is MATCH with only the first post-RA head-merge call removed (`hmpatch.py X hm1`): that
    call hoists the identical leading `add r6, r1, #8` out of both arms, the ROM keeps it in both
    (merge conditions: scheduling.md [NE] "Which head-merge call hoists"). Source form to defeat it
    open: one-iteration loops, inline helpers, goto layouts, a switch, -O3/-O2: no change.
  * 0x020E58DC (charged rectangle, kind 0, ~83 % aligned, size +8): the ROM CSEs the `w`/`h` loads of
    the x/y start computation with the loop's entry test across the `self->x = ...` store; mwcc
    reloads them. Declared sizes / bitfield / const views of g_ToolAction, defining it (it is this
    file's .bss), pointer locals, u8/int/u32 counters: no change. `w / 2u` gives the ROM's `lsr`.
    [CT] 86.8 %, same size, 20 of 151 lines: the entry CSE comes from a *local bound reloaded in the
    increment*: `u8 w = D.w; self->x = D.x - w / 2u; for (i = 0; i < w; i++, w = D.w) { if (i == 0 ||
    i == w - 1) { u8 h = D.h; self->y = D.y - h / 2u; for (j = 0; j < h; j++, h = D.h) { call;
    self->y++; } } else { two calls with D.y -/+ D.h / 2u } self->x++; }` (D = g_ToolAction; the
    inner loop then matches completely). Left, registers only: the head (`ldr =s_ToolTiles_Axe` /
    timer swap r0/r1; `D.x = self->x` load vs the 0x20 constant swap r1/r2) and the outer `w` / `x +
    1` registers (r1/r2). Tried without change: restrict / member-function `this`, a file-static
    copy of the rectangle, declared sizes 0xC..0x50, const views for the start reads, guarded
    do-while, `for (i = 0, self->x = ...)`, pointer local, head with/without the `full` local, shake
    stores before/after the rectangle stores, `w = D.w, i++` order, `w` declared before `i`.
    0x020E5B38 (the second rectangle) has this loop five times (kinds 2 and the four directions):
    not attempted.
    [XL] 93.4 % `#if 0` draft in the file: `for (...; i++, self->x++, w = D.w)` (x++ moved into the
    increment) fixed the outer loop registers; only the head is left: ROM table address r0 / timer
    r1 (mwcc r1 / r0) and rect x r2 / constant 0x20 r1 (mwcc r1 / r2), i.e. the `full` local
    (`u8 full = tbl[level]; if (self->timer == full) {... shake.timer = full - 0x22 ...}`, kept in r4
    for the subtraction). [PD] g_ToolAction is this TU's statics (statics.py: +0x00 kind shared by
    0x020E50B4/0x020E5568, +0x01..+0x0B only 0x020E58DC, +0x0C..+0x47 only 0x020E5B38, +0x48..+0x4D
    only 0x020E6B60): with `static u8 w; static u8 h; static int x; static int y;` in the function
    (scratch copy with a 1-byte head object `g_ToolAction` before the first function) the natural
    loops `for (i = 0; i < w; i++, self->x++) { ... for (j = 0; j < h; j++) {...} }` without the
    bound reloads give the same 93.4 % - the CSE across the `self->x` store is the static's; the
    head registers stay (8 forms: no `full`, int full, shake order, operand order, timer local, i/j
    first). Needs the file's data pass (not done: specialist RA's file). The direction heads of 0x020E5B38 without such a local match. No change
    from: comparison operand order, `full` int/u16/s32, assignment inside the test, a timer local,
    volatile timer / x / level reads, shake or rect stores in any order or through inline helpers
    (parameters in either order), a MapShake / rect pointer, all 120 declaration orders of
    full/i/j/w/h at the top, `else` / `level <= 4` structures, nested `% 12` test, level local,
    locals for 0x20 / `full - 0x22` before the stores. Without `full` (re-indexing the const table)
    the table byte is reloaded.
    [XL] 0x020E5B38: 98.4 % `#if 0` draft, everything matches except the same kind-2 head (the
    `self->item` reload of the switch default was the off-by-one register shift of the whole
    function, regalloc.md [XL]); `ToolActionState::dir[4]` are the four direction rectangles.
    [XN] 6 more attempts on the kind-2 head (~65 forms): a table pointer local, chained `w2 = h2 =
    3` (both orders), an 8-byte XY struct copy of x/y, `timer - full == 0`, re-indexing the table with
    a `u8 level` local (CSE'd, same code), `const u8 &full`, full assigned inside the arm or only
    after the compare, full reused for the `% 12` timer reload (shared variable), local-struct inline
    helpers for rect / shake / the whole head, s8 / u16 locals for 0x20 and `full - 0x22`, inverted
    test with an empty arm: no change. Pattern: ROM table address r0 before timer, 0x20 before x; mwcc
    the other way in both, only in the heads with the `full` local.
    [DR] (helper, ~45 forms on a cut-down copy of the head + the real function): not a scheduling
    problem - cc_nopost = normal compile there, and pass 1 can only produce the ROM's order (the table
    load is critical). The registers come from the colouring order (regalloc.md [DR] "Colouring
    order"): the ROM needs the timer load *created* before the table address and the 0x20 constant
    after `full - 0x22`. Tried in addition: comma forms, timer locals (forward-substituted), inline
    helpers in both argument orders and for the whole head, redundant casts/masks on full / timer /
    0x20 / `full - 0x22`, `full` assigned inside the then-block, a static rectangle, the table or 0x20
    used in another block. `self->timer == tbl[self->level]` without the local does load timer
    first (ROM's table/timer registers) but then the byte is reloaded or CSE-hoisted for the `- 0x22`.
    Correction: the shake store order *does* change the code in 0x020E5B38 (`shake.timer` before
    `shake.amount` moves the `sub` right after the x load, full to r2; not the ROM either).
    [RA] SOLVED, both MATCH: `u8 t = *(volatile u8 *)&self->timer;` declared before `full`, and `int tm = full - 0x22;` after the y store with a second `self->shake.timer = (s16)tm;` store (regalloc.md [RA] "Placing a value's creation point"). History:
    declared before `full` gives the table/timer registers (58DC 96.0 %, 5B38 99.1 %, drafts
    updated). Left in both: the dump numbers the then-block values x v36, y v37, 0x20 v38,
    `full - 0x22` v39; `tools/ra/sim.py --move v38=39.5` (0x20 created after the subtraction) gives
    exactly the ROM registers. So the 0x20 constant must be *created* after `full - 0x22` while its
    `mov` stays first in the pass-1 order (with the timer store written first, pass 1 puts the
    `sub` first: o2 form). ~30 store / inline / default-argument / const-ref / volatile / chained
    forms give identical code (cut-down head: the forms are canonicalised).
  * 0x020E4598 (sconmap init, 88.9 %): everything matches up to the end; the ROM keeps `REG_DISPSTAT
    |= 0x20; flags = 2; dirty = 1;` and the three hook stores in strict order (literal loads after the
    byte stores, r0-r4 only), mwcc interleaves the hook literal loads (needs r7). The strip loop
    matched as `g_SconMapStrips[i].field` for every field. Views of g_SconMap (0x1C..0xE0), hook
    views, volatile stores, inline GX/hook setters: no change; the order `flags; dirty; DISPSTAT;
    hooks` gives 12 differing lines (DISPSTAT address derived from VCOUNT then).
  * 0x020DF568 (sprite harvest): **MATCH [NE]** (helper HS, the loop version of 0x020DE400 with the same
    switch-head form; `int t = self->unk62;` for the s16 re-extension; regalloc.md [NE]).
  * 0x020E3664 (vfunc24): matched [RA] - cx/cy as if/else with two-statement arms (named variables, not ternary temps), declarations `tool, px, py, cx, cy, dir` (regalloc.md [RA]).
  * 0x020DE400 (sprite collects an animal product): **MATCH [NE]** (helper HS: the switch head keeps
    base/off/id live, `int off = (id - 0x37) * 0x18; AnimalRec *animals = gd->animals; switch
    (((AnimalRec *)((u8 *)animals + off))->kind)`, cases through `&animals[id - 0x37]`; regalloc.md [NE]).
  * 0x020E104C: matched [XL] (top-tested `for (;;) { if (i >= 16) break; ... }` loops, `id = i +
    0xb3; i++;` before each inlined spawn; loops_arith.md, addressing.md, control_flow.md [XL]).

## Scheduling / store order

* **Negative results, round 7 [XN-A]** – what *not* to retry:
  - mwcc canonicalises store order and constant placement inside one basic block: in 0x0212EAF4 ~70
    spellings of one store block (orders, chained/zero-local forms, inline helpers, macros, pointer and
    volatile forms) give identical bytes, and deleting the preceding test+call leaves the registers
    wrong – the cause is the block's interference graph or expression types, not statement order. Lead:
    the case at body offset 0x7C4 of the same function has an identical `-1 / timer = 0 / state = 0`
    tail that already gets the ROM's registers (self+0x3400 in r1, zero in r3) – diff the two.
    [DR] Solved: the draft passed the wrong argument to the call after the block (regalloc.md).
  - Stack-parameter copy order (0x0212E99C): the incoming stack argument is always loaded after the
    r1–r3 copies (all 72 int/u16/u8/u32 × BOOL/u32 type combinations, volatile parameter, address-taken,
    member function, inline frees); the matched sibling 0x02025D58 loads it last too but has no
    `self->data` load before its first call.
  - Constant materialised before an aliasing store (0x0210A004, sibling 0x0210A1D0 shows `mov r2, #0xa0`
    before the bss `ldr`): locals, inline parameters, comma forms all propagate the constant to its use;
    writing `self->zVelocity` first does move the str first (95.7 %), so the two stores alias. [DR]
    Explained: function-local statics (scheduling.md [DR]), needs the data pass. [PD] Matched after the data pass.
  - 0x02124320: [DR] matched with a redundant inner mask (scheduling.md "Redundant masks are pass-1
    nodes") - the hypothesis "one more instruction before scheduling" was right.
  - 0x0210C148 (96.6 %): early returns, flipped compares, `Item *held`, volatile reloads, switch forms,
    declaration orders – the registers of `d` (`self->data`) and `held.id` never change.
    [N2] analysed: an interference (liveness) difference, not creation order - no renumbering can
    give d ip / id r3 (d needs r0..r3 taken by coloured neighbours, id needs r0..r2). `sim.py
    --add v56-v92 --add v56-v91 --add v56-v58` (held.id live through the following `self->unk63C
    != -1` test block, whose self+0x600 / -1 / byte values hold r0/r1/r2) gives exactly the ROM.
    Redundant `id != 0x188` tests in the later conditions change the code (no jump threading).
    FA2 (6 more): `switch (d->held.id)` with the chain in default (36 %), volatile named id, a dead
    `id = 0;` after the chain, `|| id == 0x188` in the 63C test (38.8 %), identical if/else arms on id
    (merged by the front end before RA), an empty `else if (id == 0x188) {}` arm (47.5 %): every form
    that keeps id live leaves a visible use; no use that disappears only after RA was found.

* Shop constructors [R, U, SC, SH, SH2]: **goods-list loop solved [SH]** (regalloc.md [SH]: real class,
  icon member with an empty destructor, spelled-out entries of a non-const table, spill slots in node
  order): 0x4B, 0x44, 0x42, 0x43, 0x4A MATCH (and the medal shop 0x0207B178). **Touch-area store order
  solved [SH2]**: mwcc's 100-pcode block split (scheduling.md [SH2]); with the button member
  constructors called through void views (game/ShopState.h `shopctor::`) 0x45, 0x46, 0x47 and 0x4D
  (plus its second split: four `shop4dret::` class-pointer results) MATCH. Left, `#if 0` drafts at
  99.7 %: 0x49 (0x02081078) and 0x4E (0x020801E4, the same code), only the loop test `mul r1, i, r0`
  (ours `smulbb`): explained but not solved - a block boundary between `add r0, i, #1` and `and i, r0,
  #0xff` at post-RA-peephole time that the branch optimiser merges afterwards (loops_arith.md [SH2];
  a patched-compiler split before the test gives `mul` but raises i's spill cost 40 -> 56 and rotates
  i/icon/n). Tried [SH2]: labels, `continue`, inline/member-wise copies, temporaries for i + 1,
  duplicated tails, index casts. [FIN] (helper FS): the boundary must lie between `and i` and the
  test's `mul` (not add/and); with a patched compiler that starts a new block of loop *weight 1*
  before the do-while test and has the merge right after instruction selection disabled (call at
  0x471a41) the unchanged draft gives MATCH (weight 8: 95.0 %, i's cost 40 -> 56). So in the ROM the
  test sat in its own weight-1 block at peephole time and was merged back before pass 2; the early
  merge always fires on our B7 (~30-34 pcodes). Tried in FIN, all 99.7 % or worse: for / while /
  `while (1)` + break / goto loops (test at bottom or top), `continue`, user labels, inline accessor
  tests (s16, pointer, BOOL), duplicated tails, 11 test and 11 increment spellings; a compiler that
  splits before every weight-1 statement finds none inside the loop. Next: which IR pass sets the
  statement weights (FUN_004ffc90's argument, callers from 0x500316) and which statements it leaves at
  1 (a loop test created or duplicated after it?).
  [NU] where the weights come from (Ghidra export of mwccarm, tools/ra/ghidra/run_mwcc.ps1): the
  *front end* stamps every statement it creates (FUN_004a4840, IR stmt +8) with the global
  DAT_0063a324, which `do` / `while` / `for` parsing multiplies by 8 on entry (FUN_004a3bf0) and divides
  on exit (FUN_004a3c30); for all three the condition is parsed inside (weight 8), only a `for` init
  statement is outside. Code generation (FUN_005002d0 -> FUN_004ffc90) sets the current pcode block's
  weight from each statement while the block is still empty; labels (type 2) start a block without
  touching the weight. Statements the front end creates outside the loop parsers (inline expansion
  FUN_004e5880 / FUN_004e9f10 copy the calling statement's weight) inherit the global value, which is
  1 after the function body - so the ROM's weight-1 test is most likely a statement created later
  (IRO pass / inline expansion / a statement stamped after the loop closed), not a source loop
  form. Rotated `for` loops over `s_Shop49_Construct_0.items` (the guard folds to `[d30, #0xf4]`, the body
  keeps the e24 literal only with a `ShopEntry *tbl` local) give 95.9 %, still `smulbb`, and a
  split-before-every-weight-1-statement compiler finds none before their test either.
* 0x0206D8D4: MATCH [SH2] - a section-start struct view (globals_data.md [SH2]); was: a constant-index table read in a loop whose hoisted loads come out in
  another order [Q].
* Console mini games [S]: (1) a FileObj opened with the constant path "/console/background.bin" keeps the
  path in a callee-saved register across the Init call only when it is a string literal (the extern data
  symbol is folded into the Open call; [MID] SOLVED: 0x020832DC & co. MATCH after the data
  pass, globals_data.md); (2) the 4bpp pixel test `chr[(s16)((y>>3)<<8) + (s16)(x&~7) + (s16)(y-(y&~7))]
  >> (s16)((x-(x&~7))<<2)` is scheduled x-first instead of y-first (0x0208C6D8, 0x02086E2C, 0x02095800,
  0x02097598, every source form gives the same code); (3) the read and the write of a record field
  through `(arg - 0x34) * 0x18` recompute the index in the ROM, mwcc CSEs it (0x0208DA1C: [MID] MATCH, addressing.md; the `(u32)`
  idiom of addressing.md solved the same shape in 0x020FA504). (Item (4), 0x0208CC18, matched with a
  function-scoped `#pragma opt_dead_assignments off`, scheduling.md [NM].)
* (0x02124320 matched [DR]: `Wave((u8)((u8)(step * 2) & 0xff))`, scheduling.md.)

## State messages

* **[N2] SOLVED for 0x02048BCC, 0x0200A52C, 0x02066924, 0x02019B94, 0x020647E8** (helper MS): the extra pass-1
  live value is an early-created, late-stored 2-use local (state_messages.md [N2]). The history
  below stays for the still-open 0x020647E8 / 0x020330D4 and the giants' messages.
* Message 0xA/10 load order [W]: 0x02019B94 (93.4%), 0x020647E8 (77.8%, plus callee-saved order) and
  0x0200A52C (96.0%): the ROM loads d.unk4 / the second choice before the first one and stores the vptr
  early; all 720 orders of the constructor statements, outer-built data, by-value templates, aliases and
  declared sizes of the template / name table give the same instructions in another order (`#if 0`
  drafts with the best order). 0x02066924 (96.6%): still swaps two registers (state_messages.md).
* Message 9: the type-store vs `add rX, sp, #d+4` swap in 0x02048BCC (`#if 0` draft at 99.0%) [W]; with two
  rows (0x0205C660) the vptr and t2 registers are still swapped [BE]. [NM]: 71 placements of the
  vptr/type stores in the StateMenuMsg2 constructor (body, init list, mixed) and 32 combinations of
  constructor/inline parameter orders and w[0]/w[1] fill orders (incl. the CEMenuMsg form of 0x0205C660)
  leave it at 99.0%. Shared symptom of the message 9/10 family: the ROM stores the vptr (or type)
  *before* the `add rX, sp, #d+N` that addresses the template copy's sub-block for the member-wise copy
  (0x02048BCC, 0x0200A52C, 0x02066924); no compiler version (2.0/sp1 .. sp2p4) changes it.
  [M9]: cause located, source form not found. The order comes from mwcc's pre-RA scheduling pass and
  its register-pressure mode (scheduling.md "How mwcc schedules", state_messages.md [M9]); the ROM
  needs one more value live around the vt/type stores of each menu block. All round-6 angles
  (destructors, by-value returns, three inline levels, `const T &`, base-class vptr) and ~60 other
  forms tried (list in state_messages.md). Next: find which source construct keeps an extra value live
  in pass 1 but is rematerialised by RA (a frame address or constant CSE'd across the menu blocks, a
  `this` pointer kept until the call), using `tools/sched/` (patch.py, pass1.py, modes.py) - the
  modes script enumerates the pressure/normal pick sequences that give the ROM.
  -proc variants (arm946e/966e/926ej/v5te give the same code) and all `-O4` pragmas: no change.
  [DR] 10 more forms on 0x02048BCC, looking for a pass-1 node that the back end removes later (the
  0x02124320 mechanism): `unk1C = d.unk1C` (forwarded), `type = 9 & 0xff`, a doubled `type = 9` /
  `unk0 = d.unk0` store, `d.unk0 & 0xffffffff`, `(u32)t2 & 0xffffffff`, `(void *)((u32)vt | 0)`,
  `(u32)(int)d.unk0`: 99.0 % (the front end folds them); a doubled vtable store keeps both stores
  (98.5 %), d.unk1C zeroed after the vt/type stores 96.9 %. The stored values here are pointers and
  constants, so there is no narrow value whose redundant mask survives to pass 1. With the fitted
  `p0=-12` the pass-1 model is still 4 instructions off our cc_nopost order for menu block 0, too
  imprecise to search for a phantom live range. 0x0200A52C (96.0 %) shows the same family in its
  first menu block (t1/t2 literal loads swapped, `mov r6, #1` and `str r2, [sp, #0x618]` one slot
  off); not pursued further.
* 0x020330D4 (arg block zeroed `p[0]` then `p[1]`, b4 reloaded with `ldrsb`, b6 as `and #0xff` of the
  zero register; `#if 0` draft at 97.1%). Sharper [NM]: here mwcc forwards the constant into msg.b4
  (`mov r2, r2`) and msg.b6 (`mov r1, r1`); the ROM forwards only b5 and treats a/c as a non-constant
  zero register (reload of b4, `and` for b6). `int`/`u8` zero locals in any argument position
  (const-propagated) and all 24 orders of the StateMsgArg constructor's value/b4/b5/b6 stores: no change.
  [M9] (~150 compiles): the ROM's `ldrsb` reload of b4 and `and #0xff` of b6 appear whenever a and c
  are ints mwcc only learns are 0 late (b stays a literal 0): `const int &` parameters through every
  inline level fed with literal 0 give exactly that pair, but the 0 then comes from a pool load (70 %);
  a loop variable `int z = 0` reassigned in the loop also gives it, but z takes a callee-saved register
  (44 %). No effect: message/temporary field types, all 64 int/s8/u8/u32 parameter type combinations,
  zero locals of every kind (`*&z`, arrays, const, two locals, `found = z = 0`), folded zero
  expressions (`v - v`, `v ^ v`, `v & 0`, `v >> 32`, ...), chained temporary fields, extra inline
  levels (93.9 %), `StateMsg msg(8)` + assigned arg block. Next idea: a zero obtained by store-to-load
  forwarding of a member the inline constructor just zeroed (0x020508E4 `int z = b2->touch.state`).
  [DR] The difference is already in the cc_none (selection) order: the forwarding is decided in the
  IR, before either scheduling pass and before RA, so the scheduler tools cannot help; the function
  has no member zeroed just before the post to forward from.
  [N2] not retried (MS): the difference is decided in the IR before scheduling and allocation, so
  neither model reaches it; reading: in the ROM a and c reach store-to-load forwarding as
  non-constant ints.
* 0x020647E8: MATCH [N2] (message-10 early local + CSE'd name expressions + non-const gd assigned
  in the block, regalloc.md [N2]). History: [M9]: `GameData *const gd = g_GameData;` (regalloc.md [BD]) gives scene r4 / self r5
  (77.8 -> 91.1 %); left a rotation sel r4 / gd r6 / name r7 (ROM r7 / r4 / r6) - see the draft
  comment; 24 declaration orders, const/int sel, index copies, a block-shared name (fixes sel/name
  but swaps self/scene, 78.3 %), early returns: no change; an inline instead of HIRE_OPTION stops
  the menu message from being inlined.
  [DR] Register allocation only: cc_none, cc_nopost and cc_nopre all give sel r4 (`ldrsb r4, [r0,
  #0xb6]`), so the schedule does not decide it. The ROM keeps the `-1` of `cursor.selected = -1;
  if (ListCursor_Update(...) == -1)` in r4 across that call (ours r6, because sel holds r4), so in the
  ROM sel was coloured after the short-lived values. 8 more forms: a function-level `name`
  (before/after sel) with gd in the block or at the top, gd assigned after a top declaration:
  74.7-78.3 %.

## Addressing

* map_area 0x020EB1C4 (`#if 0` draft, 4 aligned lines; fmatch 76.5 % from a 1-instruction shift) [X, LO,
  NE]: the farm-building record address is solved (twice-assigned pointer, addressing.md); [NE] the
  0x283/0x284 range test reads `((volatile MapArea *)tbl)[i].id` (the return reloads, addressing.md
  [NE]). Left: that read is `add r0, r7, r8; ldr r1, [r0, #8]`, the ROM's `ldr r1, [r4, r8]` from the
  CSE'd tbl+8 base the other id tests use (`const volatile`, `+ i` forms: same; `*(volatile int
  *)&tbl[i].id`, field pointers: 40 lines; byte/int index forms: 52).

## Huge functions (drafts + generators)

* _ZN2vt10FieldScene10CallNativeEi (25 KB script-native switch): SOLVED [NS2] - MATCH (switches.md [NS2]); the same
  "only the objects with a constructor-kept `this` are named, the rest temporaries" check may help the
  contest entry 0x0205C660 and diary 0x02012BA8 drafts.
* Contest entry Update 0x0205C660 [BE]: message slots and inline budget in stack_frames.md; message 9
  above.
* Diary Update 0x02012BA8 [BE]: callee-saved order (ret r4, scene r5, self r6) still wrong in the draft
  (touch rectangles: globals_data.md; message 10 per language: state_messages.md).
* _ZN2vt10FieldScene10CallNativeEi (25 KB script-native switch): 239/242 cases identical, 99.1 % exact; open 0x3E/0xEF/0xF0 (switches.md [NS]).
* Contest entry Update 0x0205C660 [BE, GI]: `#if 0` draft at 97.6 % aligned (98 of 4131 lines; fmatch
  72 %; was 87 %). Solved in GI: the menu messages ([N2]), the waitScript / cancel / `sel` / price
  block structure (control_flow.md [GI]), animal tests compared after the temporary's destructor,
  the reloaded id (regalloc.md "Breaking or forcing CSE"). [FIN] (helper FC): price-block registers
  solved with `{ int id = *(volatile int *)&self->ids[sel]; price += price / 10 * CE_VarR(id); }`
  (regalloc.md [FIN] "back-end vregs"), now 82 of 4131 lines. Open: (2) the common-head hoisting before the text chains with a final `else` (kind 2/3): ours also
  hoists `mov r2, #2` (ROM only `ldr r5; mov r3, #1; add r0, sp, #0x400`; the ROM's per-branch order
  is text literal, `add`, then `mov r2, #2`); InitText prototype views (int/u8/s8), inline-parameter
  and local forms of the a/b/c arguments and text locals change nothing; (3) two literal pools
  placed elsewhere. [FIN] (2) is the post-RA head merge (scheduling.md [FIN] "HEAD TAIL MERGE"):
  the ROM needs a pass-1 leaf order with the message address (`lda r0`) before `mov r3`, or the text
  literal before `lda r0`; ours is always `ldr owner; mov r3; lda r0; lda r1; mov r2; str r3`.
  Unchanged by: a TextMsg class with ctor/dtor (_ZN2vt10FieldScene10CallNativeEi style), int/s8/u8 a/b/c and constant
  locals, one more inline level, ctor defined after its use, reference/u32 text parameters, local
  pointers, nine optimisation pragmas. Disabling either head-merge call (patched compiler) fixes the
  kind-2/3 chains but breaks the k3 chain - the source difference changes the pass-1 leaf order.
  [CE2] still 82 lines (all 13 extra `mov r2` hoists + the two pools they shift). The merge rule is
  now exact (scheduling.md [CE2] "Head merge, exact rule"): the only consistent ROM pass-1 leaf order
  is `ldr owner; add sp (msg); ...; mov r3, #1 ... mov r2, #2` (text literal first is ruled out by
  the class tie-break). Pass 1 picks the stack argument's constant right after the owner load in
  every form tried (~70 variants: prototype views and return types, ctor/temporary forms, text and
  owner locals/references, member caller, forced pressure mode / live counts 1..14 via
  tools/sched/hmpatch.py); the test bed only moved `add r0, sp` up when the owner load itself took
  longer (owner read from a global). Next idea: find what makes the owner `ldr` + stack `str` pair
  less critical in the ROM (an alias-edge difference between `ldr [self, #8]` and the outgoing
  `str [sp]`, e.g. a differently typed owner field / self pointer), or a pcode in front of the
  stack store that pass 1 sees and a later pass removes.
  [GX] (helper CE3) still 82 lines, but the target is narrower: only the bottom pair of each chain
  (`lang == 1` leaf + final `else` leaf) is head-merged, and only *one* of its leaves needs a
  different pass-1 start (after owner + `mov r3`, anything but the `add r0, sp, #0x600` half: the
  stack `str` or the text `lda`) - scheduling.md [GX] "Head merge on a compare chain". Shown on the
  full draft with code-changing forms on the k5A else leaf only (`(u32)text + 4` 40 lines; owner as
  `StateMachine *const &` 28 lines, owner reloaded; bottom pair as `switch (lang) { case 1: ...;
  default: ...; }` 29 lines, but then `add sp` stays too). Why no plain spelling works: the pass-1
  model reproduces our leaf; selection order is fixed (stack argument, r0, r1, r2, r3; address
  constants are forward-substituted through inline parameters), text vs message address is a full tie
  decided by that order, and pressure mode would need live=K 8..10. Next: a pass-1-only node or alias
  difference confined to the else leaf (per the [GX] pressure rule, extra r0-r3 defs earlier in the
  same block count too).
  [GY] **4 of 4131 lines, size equal** (draft in src, `#if 0`): the final-else leaf of the five chains
  posts through `CE_TEXT_S` (25 dead doubles after the owner copy = a code-free pass-1 split before
  InitText, scheduling.md [GY]); the two pools are fixed with it. Left: the two 2-way pairs `if (k == 2)
  TEXT else TEXT` at 0x3480 / 0x35E4 (else leaves s_Txt_ContestEntry_Update_34 / s_Txt_ContestEntry_Update_36): ROM parent `ldr r5;
  mov r3, #1; add r0, sp, #0x400`, ours `ldr r5; add r0; mov r3` (with the split the else leaf's pass-1
  order is `[O] | [M R3 T R2 S]`, so call 1 hoists M; the ROM needs `O R3 (T|S) M` in the else leaf).
  All 34 placements (none/pre/site/d1/mid/post on then x else leaf) give 4
  or 8 lines. Next: a form that puts R3 (or the stack store) in the split-off block, or a pressure pick
  in block B.
* Diary Update 0x02012BA8: MATCH [GD] (helper GD of round GI): message slots, rectangles,
  message 10 and `sel` per language (globals_data.md, state_messages.md, regalloc.md [GD]).
* GameData new-game init 0x020A30A0 [BG]: matched [CD] - one shared loop counter (regalloc.md) and
  the stack views destroyed by out-of-line destructors at the end of their block
  (scheduling.md "Fillers one slot early or late").
* Console colour counters 0x02089800 / 0x02092B58 [BG]: matched [CD] (regalloc.md "Bit tests, self-ternaries").
* Player record page 0x0203FD50 [BG]: matched [CD] - the birthday is a non-POD class returned by
  value (stack_frames.md "class returned by value").
* Title scene constructor 0x0212CB6C: MATCH [FIN] (helper FT; loops_arith.md [FIN] star loop,
  scheduling.md [FIN] splits). Skipped as tangled [BG]: 0x0201AFEC (constructor of an untyped scene object with three-level vptr stores for
  every member; needs the class hierarchy first).

## Mid-size functions (0x200-0x1000 bytes) [MID]

* **[TL] SOLVED** (DvdList_ShowEntries, ReadingList_OpenEntry, ReadingList_RebuildPage MATCH, helper H1): a
  100-pcode block split placed with class-pointer return views of UseArea0/1 (scheduling.md [TL]).
  History: **Second `TextRenderer::SetStyle` copy** (DvdList_ShowEntries 0x0200FC74 `#if 0` 93.3 %; the same
  shape in ReadingList_OpenEntry 0x02008118 and ReadingList_RebuildPage, not drafted): everything matches except
  the registers of the second by-value style copy (ROM: word 0 in ip and stored to the stack right
  after its load, word 1..3 in r7/r6/r4; ours: word 0 in r7, word 1 stored first). The sibling
  DvdList_ShowCategories matches with the same source. Named `TextStyle st = ...` local, direct
  `style = ...` assignment (other code), a `ConsMsg_Get` local, a split Print block: no change. Looks like
  a pass-1 order / pressure difference of the copy block (scheduling.md [M9]); try cc_nopost + the
  [N2] "one more live value" trick next. cc_nopost (and cc_nopress) of the draft already have the
  short-lived word 1 (`ldr w0; ldr w1; str w0; str w1`), so it is a pass-1 order without the pressure
  mode; the ROM's registers need all five loads before the stack stores. A pointer / volatile view of
  the source style: no change.
* WindowText_Expand 0x02022FBC (`#if 0` 96.4 %): only `hi` r4 / the hoisted `&title` (stack HeapArray
  of case 0x47) r5 swapped. `sim.py --move` of hi between the hoist and lo's CSE temp gives the ROM;
  hi must be a CSE temp created after the hoist, but every `u8`/`u32`/volatile/reused-variable form keeps
  it a named local (the measuring twin 0x02022D04 matched with plain locals).
* WindowMode2_Draw 0x02023734 (`#if 0` 92.4 %): the in-loop row/y/textPos updates go through hoisted
  field addresses (a `u32 &row` reference gives the `% 3` one); left: `(row + 1)` gets its own register
  (ROM reuses the load's) and the preheader order of the text base.
* Inventory_FindKindSlot 0x020B8DFC: MATCH [MID2] (the call result in a named local before the compare,
  regalloc.md [MID2]).
* BuildingListMenu_DrawAnimals (barn/coop lines, 80.5 %, no draft; best form: `int *cnt = count; cnt[0] = 0; cnt[1] =
  0;` for the zeroing/increments (the ROM re-reads `count[i]` after calls), `kinds[b][cnt[b]] = kind;
  cnt[b]++;`, a `row` pointer `+= 7` in the outer loop): the outer counter i (ROM r4) is replaced by an
  @ temp and coloured after `row`; `sim.py` wants i numbered above the named locals and `row` below the
  inner counters. kinds[i][j], `int *row = kinds[i];`, `kinds[0][i * 7 + j]`: worse.
* TextRenderer_DrawFrameBox (text window frame box, 0x0202DB34, no draft): the ROM keeps the first loop's counter
  in two registers (`add r4, r4, #1; ...; mov r6, r4`), spills x and x + w (frame 0xC vs 8) and is 5
  instructions longer; the three plain loops (`for (i = x + 1; i < x + w - 1; i++) Set(i, y, 3);` ...)
  give the short form whatever the loop variables.
* HSprite_GiveScreenBuildList 0x02022244 (no draft, ~55 % aligned): `#pragma opt_strength_reduction off`
  and a record accessor with `[(u32)(id - 0x53)]` give the ROM's per-iteration `sub id, #0x53; mul` record
  addressing; left: self in sb instead of r4 and one extra spill (frame 0x20 vs 0x1C); 24 declaration
  orders of the locals: no change.
* Map_SetupObjects 0x020ED640 (`#if 0` 99.8 %): only the map-2 block: ROM `mov r5, #0x78` before the
  s_TreePatches_Map2 literal load, ours after; cc_nopost (pass 1) of the draft already has the ROM order, so
  pass 2 reorders ours - the ROM's pass-1 input must differ somewhere in that block. The sub7808 max
  needed `Unk7808 &lv = g_GameData->sub7808;` (unk4 read as `[&sub7808, #4]`) and, in the 0x30 case,
  `int a = lv.unk0; int b = lv.unk4; switch (a < b ? b : a)`. [MID2]: the same pass-2 swap of a literal
  address load and a stack-argument store as MineGrid_Setup (scheduling.md [MID2]); argument temporaries,
  casts and seven declared types of s_TreePatches_Map2: no change.
  [NE] (helper MO): the ROM order of both blocks (Map_SetupObjects and MineGrid_Setup) is exactly our
  cc_nopost order, pass 2 changes ours; the same block gets the ROM order whenever it is the
  function's *last* block (pass 2 skips it, scheduling.md [NE]), so small testbeds must not end with
  it. model.py mispredicts these blocks; the cause is probably an alias record of the outgoing-argument
  stores (FUN_00559a20, scheduling.md [NE] "Pass-2 alias test"). ~18 in-file variants: no change.
* [MID2] round 13 drafts / open: StorageMenu_SwapItems 0x0201C9C8 MATCH [TL] (the sum computed in the test and
  again with `+=`, loops_arith.md [TL]); Credits_Construct 0x02029FA8 (16
  of 331 lines: block split solved, left the HeapArray init
  order - wrong already in pass 1 - and two PrintStyle stores one slot off); Icon_Load / Icon_Load256 and
  title TitleScene_LoadSpriteGfx (stack parameter coloured last, regalloc.md [MID2]); DramaChannel_Construct
  0x0204FDD4 (65 %: self/text swapped, the text local has degree 15 and is coloured first);
  ShopMenu_Construct 0x0206E630 (37 %: loop spill set, frame 0x50 vs 0x4C); CalendarState_Construct
  0x02008D2C (118 of 598 lines: frame 0x38 vs 0x30, byte-offset counter next to `i`); MusicPlayer_Construct
  0x0204E20C (99 of 395 lines: PostText message slots, second button pointer CSE'd); TextPrinter_DrawChar8
  0x0202F56C (87 of 155 lines: the ROM keeps &seq, &o, &area in callee-saved registers). Drafts (whole-file copies,
  check with fmatch --as). WindowText_Expand: `char c; while
  ((c = *s) != 0)`, `const u8 *` reads and a `(u8)s[0]` macro (reloads after calls) don't make `hi` a
  late temporary.
  [CE2] Credits_Construct: MATCH (cpp_classes.md [CE2]). MusicPlayer_Construct now 11 of 395 lines
  (6 real): left the Sprite_GetEndTile argument (ROM `[sp, #8]`
  offset variable, ours `i lsl #5`; ~20 spellings CSE it or add a second IV) and two schedule slots.
  CalendarState_Construct 51 of 598 (frame now 0x38, loop 1
  identical): left the order of the two GameClockObj vptr stores, the `firstWeekday` strh one slot
  early, loop 2's `off`/`py8` registers swapped (+4 bytes). TextPrinter_DrawChar8 unchanged (99 of
  155: `&seq`/`&o`/`&area` kept in callee-saved registers in the ROM; next: build the rectangles
  through pointer/reference variables). ShopMenu / DramaChannel not retried.
* MapAreaView_Update 0x02004D18 and BuildPlacement_HandleInput 0x0200BEA0 (not attempted): touch arrows
  with a guarded function-local static scroll speed (`data_02174900 + 0x14 = 0x200`, guard g_MavClamp_0;
  `data_02175450 + 0x14 = 0x1000`, guard data_021bf90c) inside a static rectangle-size object (w/h at
  +0x10/+0x12). BuildPlacement's static sits at the start of build_placement_02009f88's .data, so its
  TU boundary needs checking first (globals_data.md [FA-PDP] for the guard form). (BuildPlacement_HandleInput
  MATCH [DR3]: real statics in the merged TU, globals_data.md [DR3]; MapAreaView_Update is the same recipe -
  its file already owns its data.)

## Round 14 tail [TL]

* Save_ReadSlotInfos 0x020B67EC (`#if 0`, 18 of 346 lines): the ROM initialises `error` (r4) and the
  loop counters (sl) by *reloading* spilled locals (`ldr r4, [sp, #0x2c]` = used0, `ldr sl, [sp,
  #0x1c]` = found) and keeps a `mov r0, r0` copy for used1: the shared `TRUE` / `0` constant temp is
  coalesced into the spilled used0 / found in the ROM, into error / i (registers) here. Chained
  (`error = used1 = used0 = TRUE`), copied (`used1 = used0`) and reordered initialisations: copies are
  propagated, orders only worse (21-40 lines). Needs a look at coalescing order (regalloc.md
  "Coalescing").
* MineGrid_Setup / Map_SetupObjects: scheduling.md [TL] (model and 7 obj-read forms, no change).
* Console PenAt pixel test: in ConsoleScreenGameD_PenAt 0x02097598 the index written `((s16)(x & ~7) +
  (s16)((y >> 3) << 8)) + (s16)(y - (y & ~7))` (casts inline, not s16 locals) gives the ROM's add
  structure (row materialised, col/line as `asr #16` operands; 61.4 %, 16 lines); left the pass-1 order
  of the bic/sub/shift chains (ROM `asr y; bic y; bic x; lsl`, ours `asr y; bic x; lsl; bic y`).
* Helper drafts of this round (`#if 0` in the files, reasons in their comments): effect 0x02127510 77.8 %
  and 0x021259F8 67.5 % (spill slots, index folding `(a1 >> 14) + (a0 >> 13) * 4`), TouchFx_ParticlesSpawn
  0x02098A00 82.6 % (`sim.py --move v31=32.5`: i must be created before the i*0x14 CSE temp),
  ScriptVM_Load 0x0212BD68 84.3 % (src/dst of the byte copies swapped), MapAreaView_Dtor / DeletingDtor
  0x02004654 / 0x020047FC 73 % (self/pos swapped, pos degree 14), ContestEntry_SetRowIcons 0x02060844
  88.6 %, AnimalTutorialMenu_Construct 0x02050E10 97.6 % (`(1 - lang) * -9` mul), BuildPlacement_HandleInput
  0x0200BEA0 88.3 % (the scroll-speed guard is a compiler static guard -> needs a dynamic-init static,
  data in build_placement_02009f88's .data), BuildPlacement_Construct 0x02009F88 91.4 % (pass 1 hoists the
  0x6290 literal; pool order of the language-2 GXS_LoadBG3Char), WholeMap_Draw 0x0202D250 88.2 % (two
  instructions, pass-1 order), WholeMap_PlaceMarker 0x0202D0C8 (ROM keeps `mapX * 8`), 0x02001F74 72.7 %
  (stack parameter coloured last), 0x02121F50 (~19 %: ROM copies `value` and does both umulls first),
  BgChar_LoadSolid 0x0202598C (ROM keeps `&buf` in r4 across `_Znam`), Tint_Calc 0x020C0510 67.8 % (24
  statement orders), Entity_GetName 0x020BA7C8 (needs the file's data pass), TextRenderer_DrawFrameBox 0x0202DB34
  (62 of 140 lines; `x1 = x + 1` named), TextSlot_SetDate 0x0204F33C (75 of 279 lines, whole-file draft), Icon_Load 0x020189C8 65 % (`int ms = *(volatile int *)&mainScreen;` first; ROM colours
  the stack parameter first). Maker_DrawAll 0x020F27A4: cc_none and cc_nopress give the ROM's order, so
  ours is in pass-1 pressure mode there (one more live value).
* Not attempted this round: StorageMenu_Update, SellMenu_Construct, BirthdayState_Construct,
  TextWindow_FillFrame, DrawChar8/16, MapAreaView_Update, the sprite screen inits (0x02060F7C,
  0x02062D94, 0x02063D58, 0x02065F40, SpriteWork_Init), SpriteInfoChannel_Update,
  ContestEntry_BuildList, 0x0211FB10, 0x02122988, 0x020384F4, shops 0x49/0x4E. (HumanNpc_SelectSchedule,
  K1/K2 and the pet updates: MATCH [NE].)

## Round 15 tail drafts [DR3]

Solved from the [TL] list: WholeMap_Draw, BuildPlacement_Construct / _HandleInput, DvdList_Construct,
BgChar_LoadSolid, TouchFx_ParticlesSpawn, Maker_DrawAll, AnimalTutorialMenu_Construct,
ContestEntry_SetRowIcons, Entity_GetName (scheduling/regalloc/globals_data.md [DR3]). Every remaining
draft was also scanned with block-limit compilers (T=60..130, 20..100 for the small ones): flat, so none
of them is a block split. Still open:
* SpriteGfx_RepackCells 0x02127510 88.9 %, SpriteMgr_AddCellOams 0x021259F8 87.3 % (spill slots fixed; drafts updated, the
  rest is pass-1 placement of one load / head register pairs - see the draft comments).
* MapAreaView_Dtor / DeletingDtor 89.6 / 89.8 %: pos must be created after the second `v` (sim.py
  --move v23=33.5), i.e. as a back-end pcode-CSE value; no source spelling found.
* TextRenderer_DrawFrameBox 71.4 % (spills fixed via cost, regalloc.md [DR3]; colouring order of two constant temps
  vs the parameter y left; simscan of all 720 declaration orders: none).
* Icon_Load 0x020189C8 65 %: pass 1 sinks the 5th (stack) parameter's load below the inline FileObj ctor's
  vptr store, so it loses its interference with the vtable literal (`sim.py --add v20-v28` = ROM); the ROM's
  order needs pressure mode (cc_press1 / `hmpatch live=10`) or no pass 1 (cc_nopre 81.7 %).
* ScriptVM_Load 84.3 %: mwcc's unaligned struct-move expansion creates the source pointer before the
  destination unless the destination address is already a register expression (`h[i]`, twice-assigned
  pointer); 15 single-assignment spellings fold to the stack local. Block limits flat.
* Tint_Calc 67.8 % (pass-1 order of the tint loads; cc_nopress identical, block limits flat),
  WindowMode2_BuildText 87.8 % (Size() selection temp v42 vs named base v26: sim.py --move v42=25.5 gives
  the ROM; `sz` is always substituted away), Save_ReadSlotInfos (coalescing order still to analyse with
  probe.py --dump), WholeMap_PlaceMarker (the front end's `mapX << 3` CSE temp is folded into both blocks,
  the ROM only into the first), ConsoleScreenGame*_PenAt (scheduling.md [DR3]), TextSlot_SetDate (38 %,
  unchanged), MineGrid_Setup (left to worker NE: entity file), 0x02001F74, 0x02121F50 (not retried).
## Round 15 UI [NU]

* MATCH: HSprite_RulesScreenInit 0x02062D94, HSprite_DaysScreenInit 0x02063D58, SpriteMapScreen_Init
  0x02065F40, SpriteWork_Init 0x020D6BD8, SpriteInfoChannel_Update 0x0204CB00 (idioms [NU] in
  scheduling.md, regalloc.md, control_flow.md, addressing.md, stack_frames.md, loops_arith.md,
  globals_data.md).
* BirthdayState_Construct 0x020059F4 (`#if 0`, 99.5 %, 4 instructions): only the ConsBg_Load argument
  schedule (scheduling.md [NU]).
* SellMenu_Construct 0x0206FC2C (`#if 0`, ~96 %, adiff 30 of 787): the bg1Screen `U16Buf<768>` member
  adds the inline Array constructor (extra vtable store) but is what puts the 100-pcode splits where
  the ROM has them; raw bytes / an out-of-line Array ctor / 26 class-pointer views (pairs, sets of 3-6):
  85+ lines (self+0x82F4 / 0x8324 CSE'd across calls).
* StorageMenu_Update 0x0201CF64 (`#if 0`, ~95 %, adiff 38 of 785): name buffer self+0xC13C CSE'd into r4
  across Item_GetName (ROM recomputes, like SellMenu), `selected` vs the -1 constant swapped in case 1 /
  the A button, the `% 3` product register.
* HSprite_TeamScreenInit 0x02060F7C (92.4 %):
  only spill-slot offsets left (ROM row+2 at sp+8/0xC, width 0x10, n 0x14, row 0x18; ours row at sp+8,
  the rest one slot up); 24 n/row declaration orders, init orders and `int row`: no change.
* Shops 0x49 / 0x4E: unchanged (99.7 %); weight analysis above ("Shop constructors").
* Not attempted: StorageMenu_Construct 0x0201AFEC, ShopMenu_Construct, DramaChannel_Construct,
  TextPrinter_DrawChar8/16, BuildingListMenu_DrawAnimals, func_020384F4, func_0211FB10, CardListMenu_Update.

## Round 16 UI [UX]

* MATCH: MapAreaView_Dtor / DeletingDtor / Update, WindowText_Expand, TextWindow_FillFrame, ContestEntry_BuildList
  (helper UXB), RucksackMenu_Construct, Save_ReadSlotInfos (helper UXA), HSprite_TeamScreenInit (idioms [UX] in
  regalloc.md, scheduling.md, cpp_classes.md, globals_data.md, loops_arith.md).
* BirthdayState_Construct 0x020059F4 (`#if 0`, 99.5 %): unchanged - the ConsBg_Load argument schedule (ROM `mov r3,
  #4` before `str r2, [sp]`); inline wrappers, a dst local, an int 5th-parameter view, NULL/FALSE and 10 address
  spellings: no change; tscan 96..108 no fix; cc_nopost already has our order (in our selection order the stack
  argument comes first and `mov r3` last).
* MusicPlayer_Construct 0x0204E20C (99.2 %, 3 lines): the c1 spill store
  two slots late in the ROM (after `mov sb, #0; add r8, r6, #0x3ac`); u32/cast c0/c1 forms worse, tscan flat.
* CalendarState_Construct 0x02008D2C (95.2 %, adiff 32 of 598, size
  right): GameClockObj vptr store order, firstWeekday strh early, loop 2 in pass-1 pressure mode (cc_nopress =
  ROM there).
* StorageMenu_Update 0x0201CF64 (`#if 0`, adiff 6 of 785): case 1 coalesces `self->selected` into r1 (ROM r4 with -1
  in r1 and `mov r1, r4` before the beq); ~20 spellings no change.
* StorageMenu_Construct 0x0201AFEC (first attempt, 96.8 %, adiff 47
  of 1049, ~33 real: five schedule spots; no block limit / patched compiler gives the ROM).
* SellMenu_Construct 0x0206FC2C (`#if 0`, adiff 30): unchanged; the self+0x82F4 / 0x8324 CSE happens inside one
  block (pcode dump), only the real `Array<u16,768>` member type stops it - next: IRO log U16Buf vs raw.
* WindowMode2_Draw 0x02023734 (`#if 0`, 98.3 %, 4 lines): text base hoisted 3 slots early (cc_none already).
  WindowMode2_BuildText 0x020233F4 87.8 % unchanged (~90 variants; `base` looks like a back-end pcode-CSE value).
* TextPrinter_DrawChar8 0x0202F56C (adiff 57 of 155): &seq in r5, one
  callee-saved register too many, s_TextPrinter_DrawChar8_2[1] / screen size loaded early. DrawChar16 not retried.
* ShopMenu_Construct 0x0206E630 (41.7 %): the loop keeps the icons
  base in r4 and recomputes `icons + icon * 0x1c`, spills -1 and n in the ROM.
* DramaChannel_Construct 0x0204FDD4 65.1 % unchanged (sim.py `--move v21=15.5`: text must be pushed in an early
  sweep - ours has degree 15 from 7 call clobbers + 7 argument temps).
* func_020384F4 0x020384F4 (0xE50): MATCH [UX] (helper UXB; control_flow.md [UX]). TextPrinter_DrawChar16
  0x0202F84C: draft (52.9 %, adiff 59 of 155, DrawChar8's form);
  DrawChar8's `&area` reference is created at the top of the rectangle block in pass 1 (ROM: sp-relative
  `&area.x` there, r4 only after the first InRange call), so the rect vtable constant needs fp.
* TextRenderer_DrawFrameBox 71.4 %: not retried.

## Round 17 UI [VX]

* MATCH: WindowMode2_Draw, WindowMode2_BuildText (helper VXB), MusicPlayer_Construct, WholeMap_PlaceMarker
  (idioms [VX] in scheduling.md, regalloc.md).
* BirthdayState_Construct 0x020059F4 (`#if 0`, 99.5 %): the ROM's pass-1 input must have the g_VramFreeOffset load
  *before* the stack-argument store (a `u32 t0 = *(volatile u32 *)&g_VramFreeOffset;` local puts `str r2, [sp]` last,
  as in the ROM, but drags the bic/add chain up: 97.8 %); non-volatile forms (2-use local, inline wrappers taking
  the address/base, inline returning the address) are all substituted back. [GY] dead-double splits before
  ConsBg_Load / the button macro / ConsObj: worse (the split moves the earlier blocks' schedule).
* TitleScene_LoadSpriteGfx 0x0212E99C (`#if 0`, 96.5 %): the stack-parameter entry order is solved with 26 block-scoped
  dead doubles before the first statement (the entry block then has no call, regalloc.md [EX] group (b)); left the
  next block's NULL-store / `add r0, sp` order (see the draft comment). Icon_Load / Icon_Load256 have the same
  entry shape - try the same split there (not done).
* CalendarState_Construct 0x02008D2C (96.8 %, adiff 23): helper
  VXB fixed the clock vptr order (inline `const T &` temporary + named local in another inline) and the
  firstWeekday strh (`extern const u32 g_VramFreeOffset`); loop 2 still pressure-mode order - live=K -12..4, block
  limits 8..124 and a dead-double split after the first call: no change.
* ShopMenu_Construct 0x0206E630 (63.6 %, size right, adiff 45):
  `sim.py --cost v29=80 --move v31=37.5` gives the ROM's loop registers (the `icon * 0x1c` CSE needs one more
  weighted use, icons base numbered above y); not found in source.
* StorageMenu_Construct 0x0201AFEC (98.5 %, adiff 26): split
  placed with views + a pointer local in the StoreScreen61 ctor; glyphs1 via a ctor with a redundant second vptr
  store (`vtable = vt; data = NULL; vtable = vt; count = n;`), 26 dead doubles before the glyphs1 GXS_LoadBG1Char. SellMenu_Construct 0x0206FC2C
  (adiff 21): same tricks; left the inline Array ctor store and
  the TextPrinter `str r0, [sp]` slot (shared with StorageMenu_Construct).
* StorageMenu_Update 0x0201CF64 (adiff 6): helper VXA: `self->selected` is merged into r1 by the *second*
  coalescing run (FUN_0050b610 with physical registers, before pass 1); the ROM's node must interfere with r1
  elsewhere; ~10 forms no change.
* TextRenderer_DrawFrameBox (71.4 %): RA dump re-read - ROM y r7 / x1 r8 / constant 3 + j sb; not retried further.
* ClockHud_PutTwoDigits (19.4 %): ROM = tens umull first, then the % umull on a copy of value, `sub` after the first strh
  (if-converted blocks merged before pass 2); 7 statement orders of ones/tens: no change.

## Cannot be written in C++ (stay asm)

* (Solved [FX]/[TL]: a string/data address that appears twice in one literal pool - write one as an
  offset from the next symbol; 0x0202E4EC MATCH, globals_data.md [TL].)
* (Rucksack ctor 0x020272C4: MATCH [UX] as a real constructor - the ROM never had placement new,
  cpp_classes.md [UX].)
* 0x02060844: the tail matched (dead `cmp`, control_flow.md) but other register differences remain [P].
* This-adjusting thunks: the two of src/item_msg_archive_020ac9a0.cpp [V] and the five of the secondary
  (ScriptRunner) vtable [BA] (would need real multiple inheritance).
* Runtime functions compiled with exceptions on; branches into the middle of another function
  (libraries.md).
## Round 16 console / map / entity / libs [EX]

* MATCH: the 8 console PenAt functions (regalloc.md [EX]), Field_TrySpawnBigCrop, __cxa_vec_ctor,
  __cxa_vec_cleanup, __cxa_vec_ctor_cleanup, GX_DispOff / GX_DispOn / GX_SetGraphicsMode, OS_InitLock, OS_InitThread
  (globals_data.md [EX]), CTRDGi_InitModuleInfo (libraries.md [EX]).
* MapArea_GetId 0x020EB1C4 (`#if 0`, 2 instructions): only the return's reload address (addressing.md [EX]).
* Warp_PlaceFarmBuildingDoor 0x020EAFC8: a draft is MATCH with the
  first head merge removed; the merge conditions are decompiled (scheduling.md [EX]) - needs a source
  construct that gives one arm another predecessor or another statement weight. Warp_PlaceFarmDoor
  0x020EB078: the [NE] draft form was not re-found (EXB's forms 61-65 %).
* Field_FellTree 0x020B3594 84.6 % (stack-parameter load placed by pass 1, scheduling.md [EX]),
  Field_GrazeGrass 0x020B3BBC 74.7 %, SconMap_FlipStrip 68.4 %, Prowler_Update 74.1 % (`#if 0` draft only), PictureIcon_CopyRemapped 72.7 %: numbering cures known, no source form (regalloc.md [EX]).
* ScriptVM_Load 84.3 %, Tint_Calc 67.8 %, SpriteGfx_RepackCells 88.9 %, WildAnimalList_Spawn 68 %: retried, unchanged.
* MapAreaView_Update / _Dtor / _DeletingDtor were matched twice (UX and helper EXB, same recipes);
  UX's version is the one in the tree.
* SconMap_Init 0x020E4598: `#if 0` 88.9 % again (helper EXA; scheduling.md [EX]).
* Map_SetupObjects / MineGrid_Setup: the ROM's block order is exactly the pass-1 order - the ROM block was
  probably never pass-2 scheduled (scheduling.md [EX] "Pass 2 skipped"), not an alias question.
* Not attempted: func_021259f8.
* libs: __cxa_vec_ctor / __cxa_vec_cleanup / __cxa_vec_ctor_cleanup MATCH with exceptions on (libraries.md [EX]);
  HandleUnexpected 0x02146F9C `#if 0` 91.7 % (pass-1 order of two parameter copies); UnwindStack
  0x02146514 (0x8B0) `#if 0` draft (helper EXB, 89 of 556 aligned lines, 8 bytes short): left the `cmp
  flag, #0` placement after the decoder call in every conditional-destroy case (ROM: after the second
  `orr` of the inline dtor-pointer read), action pointer / switch index registers r0/r1 (ROM r2/r0), and
  the array cases 5/9/18 (ptr/dtor registers swapped, case 9 lays out the register path first).
  All other libs/ asm blocks are hand-written SDK/runtime asm (inline asm with real mnemonics, as
  intended); CTRDGi_InitModuleInfo 0x021404AC MATCH (libraries.md [EX]).
## Round 17 non-UI tail [FX]

* MATCH: Map_SetupObjects, MineGrid_Setup, SconMap_Init, Field_FellTree (dead-double block splits,
  scheduling.md [FX]); Field_GrazeGrass, SconMap_FlipStrip, PictureIcon_CopyRemapped (helper FXA), SpriteGfx_RepackCells,
  SpriteMgr_AddCellOams, ScriptVM_Load, WildAnimalList_Spawn (helper FXB) (regalloc.md [FX]), HandleUnexpected (helper
  FXC, libraries.md [FX]; UnwindStack draft 30 lines there). So the [EX] "pass 2
  skipped" and "stack-parameter load order" classes were both 100-pcode split positions.
* MapArea_GetId 0x020EB1C4 (2 instructions): the
  range test as `(u32)(tbl[i].id - 0x283) <= 1` gives the ROM's `add r1, r1, r0; cmp r1, #1; bhi` and the
  dead trailing `pop`; the return must *reload* `[r4, r8]` (tbl+8 base, i*12) instead of reusing the
  test's load. Plain `tbl[i].id` is always CSE'd (also via a modified local, switch, `||` forms, all
  pragmas); a punned / const / volatile / `*(u32 *)&tbl[i].id` spelling avoids the CSE but is addressed
  from the loop's `&tbl[i]` (`add r0, r7, r8; ldr [r0, #8]`, or `[sb, #8]` keeping it callee-saved);
  `(&tbl->id)[i * 3]` recomputes i*3. Open: an expression that IRO does not CSE but the back end still
  reassociates to (tbl + 8) + i*12.
* Warp_PlaceFarmBuildingDoor 0x020EAFC8: 2 lines with a dead-double split in one arm (scheduling.md [FX]).
* Prowler_Update 74.1 % (same size now): only the callee-saved
  rotation; `sim.py --move v76=59` - the switch-head `self->save` load must be a named node between px and
  anim, but a pointer local from a field load is always forward-substituted.
* Tint_Calc 67.8 %: unchanged (`t0` double-assigned fixes the tint part, palette_020bf2a0.t0first.cpp,
  but loses the fade loads; no dead-double position helps).
* Not retried: shops 0x49/0x4E (dead doubles give a split but weight 8, the ROM test needs weight 1),
  Warp_PlaceFarmDoor 0x020EB078.
## Round 18 non-UI tail [JX]

* MATCH: BuildingListMenu_DrawAnimals (helper JXB: `long i`, `int count[2] = {0, 0}`, regalloc.md [JX]), MapArea_GetId
  (unsigned union view, addressing.md [JX]), Warp_PlaceFarmBuildingDoor and Warp_PlaceFarmDoor (helper JXA:
  arm-duplicated decoy for the head merge, dead-double split before Warp_Get, scheduling.md [JX]).
* ContestEntry_Update 0x0205C660: still 4 of 4131 lines (`#if 0` in src unchanged). Helper JXA (~40 variants): only two pass-1 leaf orders are reachable, neither gives the ROM's hoists
  (scheduling.md [JX]); next idea: a pass-1-only node in one leaf.
* Prowler_Update 74.1 %, UnwindStack 94.6 % (30 lines): analysed to the end (regalloc.md [JX]); no source form.
* Shops 0x49 / 0x4E 99.7 %: with the [GY] split before the test the `mul` is right but i's spill cost rises
  40 -> 56 and i/icon/n rotate (95.0 %); `sim.py --cost i<=44` = ROM; every loop form gives weight 8
  (regalloc.md [JX]; `?:`/`if` float dead stores in the test block: worse).
* Tint_Calc 0x020C0510: `#if 0` draft now 96.6 % / 2 lines (helper JXB, scheduling.md [JX]); left the ROM's
  `cmp; lsl r4, r6, #16; movne r7, #100` (ours `movne` before the `lsl`, a pass-2 tie in the if-converted
  block; l16 locals, store orders, else arms, a split after the if: no change).
* TextSlot_SetDate 0x0204F33C: 69 adiff lines (was 75): default-branch season index `s_TextSlot_SetDate_2[0][season + (language * 4 - 4)][0]`. Left:
  the language 3/5/4 `day / 10` blocks are pure colouring (tens v74 is a selection-time value coloured late;
  sim.py needs it numbered among the division's back-end values v234-v240), and the default branch divides a
  *copy* of day for the ones (own sign `lsr`), which every copy form folds back into day.
## Round 18 UI [HX]

* MATCH: Icon_Load, Icon_Load256, TitleScene_LoadSpriteGfx (byte stack parameter read as a word, scheduling.md [HX]),
  TextPrinter_DrawChar8 / DrawChar16 (helper HXA), ShopMenu_Construct (helper HXC, regalloc.md [HX]).
* DramaChannel_Construct 0x0204FDD4 (87.3 %, adiff 18 of 166,
  needs the rename to `_ZN10DramaStateC1EP12StateMachine`): real ctor + two volatile reads fix the head and the
  this/text registers; left the order of the block before ConsObj_Load (ROM `mov r2, #0; str r2, [sp]` early,
  lang ldrb before the ldrh loads, res1E74 address in r1); tscan flat, ddscan 1..26 and pressure patches: no gain.
* StorageMenu_Construct 0x0201AFEC (98.7 %, adiff 24, ~10 real):
  glyphs1 upload via an inline wrapper fixed; left (a) the last screen's arr vptr store vs the name-buffer vptr
  store at 0x540 (ROM computes `add #0xc000` before the second vt load; cc_nopost/press1/live=K all ours) and
  (b) glyphs1 `add r6, sp, #0xb8` before the field stores + the TextPrinter `str r0, [sp]` slot (shared with
  SellMenu_Construct).
* SellMenu_Construct (adiff 21), StorageMenu_Update (adiff 6), CalendarState_Construct (adiff 23, loop 2 needs
  live=-11: several missing live values, scheduling.md [HX]): unchanged (helper HXB). SellMenu idea not tried:
  `U16Buf768 : U16Buffer, Array<u16,768>` with Array as a second base whose ctor is out of line.
* CardListMenu_Update 0x020330D4 (97.1 %): ddscan 8/26 no gain - the difference is in selection order (store
  forwarding of b4/b6); ROM's a/c share the zeroing register r3, b a separate 0 in r2 (probably a non-constant
  zero variable). TextRenderer_DrawFrameBox 71.4 % (y must be pushed later in simplify), ClockHud_PutTwoDigits 19.4 % (`/10` and `%10`
  must share the magic in one block; `u32 tq = value / 10; u32 ones = value % 10;` gives that but pass 1 runs the
  `%` chain first): unchanged (helper HXA).
* Not attempted: HSprite_GiveScreenBuildList, BirthdayState_Construct (99.5 %, unchanged).
## Round 19 near-misses [KX]

* MATCH: HSprite_GiveScreenBuildList (regalloc.md [KX]), BirthdayState_Construct, Tint_Calc, DramaChannel_Construct
  (helper KXB; real ctor `_ZN10DramaStateC1EP12StateMachine`) (scheduling.md [KX]).
* StorageMenu_Construct 0x0201AFEC: 99.2 %, adiff 20 (helper KXA): spot (a) fixed with a shadow polymorphic name-buffer member (needs the symbol
  `_ZTVN2vt10ArrayU8x92E kind:data(any) addr:0x02177ef8`); left (b) glyphs1 `add r6, sp, #0xb8` and the
  TextPrinter `str r0, [sp]` slot (model.py reproduces the ROM only if the outgoing-argument store had an alias
  edge to the later `ldr r3, [sp, #glyph+8]` reload).
* SellMenu_Construct 0x0206FC2C: 99.4 %, adiff 19: raw bg1Screen
  struct (no .data warning) + the same `vt::ArrayU8x92` member; left button8370's touch-init zero register (the
  split falls 2 statements late after removing the Array ctor's 2 pcodes; +1/+2 knobs: 19-23) and the
  TextPrinter slot.
* StorageMenu_Update 0x0201CF64 (adiff 6): unchanged. In the ROM `self->selected` (s) sits in callee-saved r4
  with -1 in r1 and `mov r1, r4` before the beq, so s must interfere with r1 (or a call); ours keeps the
  -1 constant in r4 (shared with the `slot != -1` test before the SlotToPos call) and coalesces s into r1.
* CardListMenu_Update 0x020330D4: 98.6 % / 4 lines only with a private StateMsgArg copy whose copy ctor holds a
  dead-double split (scheduling.md [KX]); left the spill slots
  of the hoisted self+0x3000 / self+0x2000 ([sp,#8]/[sp,#0xc]: cost/degree tie broken by number).
* Shops 0x49 / 0x4E: not retried beyond analysis (the test block's `mul` needs the `and i` in another block at
  peephole time; i is referenced in three weight-8 blocks then).
* Not attempted: CalendarState_Construct (loop 2 still live=-11), contest entry, the register-numbering cases.
## Round 20 near-misses [LX]

* MATCH: StorageMenu_Update (helper LXB, regalloc.md [LX]), ClockHud_PutTwoDigits (helper LXD, loops_arith.md [LX]). Symbol
  `_ZTVN2vt10ArrayU8x92E` (0x02177EF8) added for the shadow name-buffer member.
* SellMenu_Construct 0x0206FC2C: 99.7 %, 2 real lines (button8370 fixed by
  a dead double before the member ctor call, scheduling.md [LX]). Left only the TextPrinter `str r0, [sp]` / `add r1, r4,
  #0x24c` order: needs a pass-2 alias edge from the outgoing store to the glyph data reload (model.py on the whole
  block confirms it); alias-record analysis and the ~25 forms tried are in scheduling.md [LX].
* StorageMenu_Construct 0x0201AFEC: 99.2 %, unchanged: the style
  literal is r1 in ours (pass 1 puts `add r0, r8, #0x30c` before the outgoing store), r0 in the ROM - the same alias
  edge already in pass 1 would explain it; glyphs1 `add r6, sp, #0xb8` not retried.
* CardListMenu_Update 0x020330D4: 98.6 %, unchanged: the slot swap is the node numbering of the two base adds across
  the KD block boundary (regalloc.md [LX]); every split that fixes the message bytes swaps them. Needs a form that
  gives the ldrsb/`and` copies without a pcode block boundary between the sm load and the windowEnabled store.
* CalendarState_Construct 0x02008D2C: 96.8 % unchanged (helper LXE): loop 2 starts with
  16 live-in values (6 hoisted constants + 3 addresses + args), so pass 1 is in pressure mode from cycle 1; a compiler
  without the first back-end LICM call (va 0x471baa) removes
  the hoists but not the pressure order; in-place `d %= 10` moves the chain ahead of the stores but also the `sub`
  (29 lines); pragmas, ddscan 5..26: no gain.
* Not attempted: shops 0x49/0x4E, contest entry, UnwindStack, Prowler_Update, TextRenderer_DrawFrameBox, TextSlot_SetDate.
## Round 21 near-misses [MX]

* MATCH: SellMenu_Construct (`_ZN10SellMenu60C1EP12StateMachine`) and StorageMenu_Construct
  (`_ZN11StoreMenu61C1EP12StateMachinei`): the chr global `s_CookConfirm_Redraw_0` const (outgoing-argument store no longer
  ordered behind its load, scheduling.md [MX]); CalendarState_Construct (helper MXB: block-local element base before
  the sprite stores, scheduling.md [MX]).
* CardListMenu_Update 0x020330D4: 98.6 %, unchanged (helper MXA). Decoded: the
  expansion walk and the post-RA peephole see the same pcode blocks (no pass in between adds or merges blocks), so with
  the StateMachine_Message call between the sm load and the windowEnabled store, the ROM slots need both in one block,
  while the ROM's ldrsb / `and` (no forwarding, no fold) need the temp's zero stores and the b4/b6 copies in different
  peephole blocks. From the RA dump (attempt 2): b5 and b6 are already `and v, zero, #255` in pass 1, and b6's rematerialised zero is
  turned into `mov r1, r3` across the KD boundary (apparently the post-RA CSE FUN_00505100(1) is not limited to one block while the
  peephole is). Variant s1 (KD before the post statement) has the ROM slots and only b4/b6 folded (97.1 %). Open: an in-block condition that stops the peephole's
  store-forwarding / mask fold (pattern bodies LAB_00586200 / LAB_00586320 are not exported by ExportMwcc.java).
* Shops 0x49 / 0x4E: unchanged. Front-end statement weights (FUN_004a4840 stamps DAT_0063a324; loops multiply by 8
  on entry FUN_004a3bf0, divide on exit with a floor of 1 FUN_004a3c30; FUN_004a9670 resets it to 1 when a function
  body is generated). Tested: implicit dtor / default ctor / copy ctor / operator= generated on first use inside the
  loop before a 26-double split: still weight 8 (95.0 %, same as the plain split). Spill cost formula: regalloc.md [MX].
* Not attempted: contest entry, UnwindStack, Prowler_Update, TextRenderer_DrawFrameBox, TextSlot_SetDate.
## Round 22 register numbering [NX]

* MATCH: TextSlot_SetDate 0x0204F33C (helper NXB: in-place `day %= 10`, tens before ones), TextRenderer_DrawFrameBox 0x0202DB34
  (helper NXC: plain int-counter loops) - regalloc.md [NX].
* Prowler_Update 0x0211FB10: 97.8 %, 9 lines (whole file, fmatch --as): the
  callee-saved rotation is solved (one uninitialised `anim` per case, regalloc.md [NX]). Left: case 1's range check
  (ROM idx r2 / x r3 / tx r5 / ty r4, ours idx r3 / x r2 / tx r3): tx must interfere with idx at RA time (idx live
  past tx's load, e.g. a second address computation merged post-RA); ty-first / spelled-out / pre-shifted / s16 /
  pointer / index-local forms: no change or worse; permsim over the block's numbers: no
  fit without an extra edge.
* UnwindStack 0x02146514: unchanged 94.6 % (regalloc.md [NX] last item).
* Not attempted: shops 0x49/0x4E, contest entry, CardListMenu_Update.
## Round 23 last six [OX]

* MATCH: Prowler_Update 0x0211FB10 (FarmAnimal_ListAttack takes the index as third parameter; volatile tx read,
  calls_args.md / regalloc.md [OX]).
* CardListMenu_Update 0x020330D4: 97.1 % (ROM spill slots, b4/b6 folded)
  / 98.6 % (kx draft: slots wrong). Helper OXA decoded the peephole rule (scheduling.md [OX]): s1 MATCHES on a
  compiler whose value-range analysis does not follow `_mov`. Needed in the source: r3's `mov r3, #0` (p[1] = 0,
  p[0] = 0) invisible to FUN_00589d70 from the b4/b6 copies, i.e. a peephole block boundary between them on an EBB
  edge, with b5's zero on the earlier side - but every boundary there moves the sm load into the earlier block and
  swaps the 0x3000/0x2000 spill slots (KD split in the temporary's ctor: 91.8 %; sm loaded after the split: 70 %).
  Ideas left: an access to self+0x2xxx after the sm load that dies before expansion (renumbers the 0x2000 add), or
  the 0x3000 add spilled only in a later colouring attempt.
* UnwindStack 0x02146514: 94.6 %, 30 lines (draft in libs/runtime/RUNTIME_CPLUS_ExceptionHandler.cpp). Helper OXB:
  two obstacles, both needed (scheduling.md [OX]): address-mode propagation re-sinks any early `p + 1` into the
  call's argument move, and pass 1 prefers the flag `and` by its unlock count. A `q = p + 1` form on a compiler with
  both disabled (cc_amp_nounl) fixes every p / switch-index line (30 -> 18, the rest
  side effects of the global patch). `#pragma opt_lifetimes off`: p r2 / index r0 right but r4/r5 swapped in every
  flag case (84.9 %). Tried: pragma exception_arm / exceptions off regions, u64 locals, empty gcc asm.
  Open: a free redefinition of p (or a second reaching def) between `q = p + 1` and the call.
* Shops 0x49 / 0x4E (99.7 %), ContestEntry_Update (4 lines): not retried beyond re-checking the drafts (contest: still 4 lines). Their
  differing spots involve no call with an argument register the source leaves unset (contest: StateMsg_InitText
  gets all five; shops: the loop-test multiply), so the calls_args.md [OX] lesson does not apply there.
## Round 24 compiler version / flag sweep [PX]

Hypothesis: the last five functions' translation units were built with another compiler release or other flags.
**Negative for every function: no version, flag or pragma improves any of them** (each file scored
under a config list, cells = fmatch score / aligned differing lines (adiff, robust to size
changes) of the target; "others" = the other functions of the file that still MATCH). Drafts: UnwindStack
(`#if 0` in libs/runtime, tools/ra/draft.py), CardListMenu_Update s1 and kx, Shop49_Construct (0x4E is the same code),
ContestEntry_Update.

| setting | UnwindStack | CardList s1 | CardList kx | Shop49 | ContestEntry |
|---|---|---|---|---|---|
| 2.0/sp1 ... sp2 (game default sp1p5) | 94.6 / 30 | 97.1 / 6 | 98.6 / 4 | 99.7 / 1 real | 99.9 / 4 |
| 2.0/sp2p2, sp2p3, sp2p4 | = | = | = | = | 47.7 / 55 |
| 2.0/base | = | 92.1 / 29 (others 11/12) | 91.0 / 25 (11/12) | 88.3 / 47 (6/7) | 6.2 / 352 (4/5) |
| 1.2/base ... sp4 | <= 2.9 / 441 (2/13) | <= 36 / 185 | <= 38 / 174 | 0 / 219+ | <= 3.9 / 2420+ |
| dsi/1.1 ... 1.6sp2 (all identical) | 8.6 / 191 (5/13) | 11.5 / 170 | 11.5 / 170 | <= 4.7 / 161 | 0.3 / 5877 |
| -O3,p | 92.4 / 42 | = (11/12) | = (11/12) | 43.9 / 192 | = |
| -O2 | 75.0 / 119 | 52.1 / 36 | 51.8 / 35 | 36.6 / 178 | = |
| -O4,s / optimize_for_size | 9.5 / 406 | 3.9 / 113 | 3.6 / 113 | 0.6 / 128 | 2.1 / 4795 |
| best other single flag | opt_scalarizeliveranges 92.4 / 42 | none better | none better | no-opt_treetransformation = (6/7) | none better |
| best-scoring flag pair (of the flags that change it) | 92.4 / 42 | 85.1 / 28 | 86.5 / 32 | 94.2 / 23 | 71.1 / 257 |

Swept (each on all five, default 2.0/sp1p5): -O0..-O4,p/s, -opt all/level=4,speed; -inline auto/on/off/all/
deferred/level=0,1,8/nobottomup; -ipa file/function; -sym off/full, -g; -enum min, -char unsigned, -bool off,
-Cpp_exceptions on, -RTTI on, -str noreuse/pool, -[no]constpool, -nointerworking, -pic, -pid, -gccext off, -strict,
-iso_templates, -for_scoping, -msext, -wchar_t off, -big; -proc v4/v4t/v5t/v5te/v6/arm7tdmi/arm9tdmi/arm920t/
arm926ej/arm9ej/arm966e/arm1020e/XScale/generic; `-flag [no-]X` for 85 on/off pragmas (every `opt_*` the exe
names, peephole, global_optimizer, inline_bottom_up(_once), auto_inline, dont_inline, always_inline, defer_codegen,
side_effects, optEH(C), reg_class_allocs, late_fixes, experimental, old_pods, ...); numeric pragmas
`opt_usedef_mem_limit` / `opt_defuse_mem_limit` 1..100000, `opt_unroll_count` 0..8, `inline_max_size(n)`,
`inline_optimization_max_size(n)`, `inline_max_total_size(n)`, `inline_depth(0..8)`, `optimization_level 0..4`;
all pairs of the flags that changed a function.
Conclusions:
* The four game functions match nothing better than the game default; every 2.0 from sp1 to sp2 gives
  the same score and differing lines for all five (and their files), so the TU's release cannot be told apart and does not matter.
* UnwindStack's file matches 13/13 with every 2.0 (base included) and nothing else, so the runtime TU is "some
  2.0"; all of them give the same UnwindStack. The patched behaviours are in every release: the pass-1 unlock
  compare UnwindStack needs changed (OX; sp1p5 va 0x4ff6b0) is byte-identical in every 1.2/2.0/DSi exe, the
  value-range code that follows `_mov` (va 0x589da0, which CardList s1 needs disabled) in every 2.0. No released compiler behaves like the patched ones.
* The 4 contest-entry lines and the shop `mul`/`smulbb` line do not move at -O2/-O3/-O4 or with any single pragma;
  `opt_unpromotetypes` changes a shop `ldrh` into `ldrsh` but leaves the `smulbb`.
* UnwindStack + `#pragma opt_lifetimes off` (84.9 %: p / switch index right, r4/r5 swapped in every
  flag case): all 720 declaration orders of p/q/action/next/reg/reg2 give the identical 84.9 % / 84 lines; block-local / unsigned char flag, one function-level dtor, the top byte read first,
  reversed `|` chain, push/pop scoping: 85.1 % at best (block-local `int reg`).
