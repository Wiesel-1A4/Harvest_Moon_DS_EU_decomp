# Scheduling, load order and store order

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Symptom: the same instructions in another order (loads hoisted/sunk, stores swapped). Scheduling is
global: one extra temporary can fix differences hundreds of instructions later. See also
globals_data.md (loads of globals and tables: `const`, declared size) and calls_args.md (argument
evaluation order).

## Store order

* Two stores scheduled after both values are computed: an inline setter (`item->SetPos(x << 8, y << 8)`) [L].
* `self->a = self->b = 0` gives the ROM's store order [Z]. Chained `self->unk8 = self->unk9 = 0;`
  reproduced the ROM's zero materialised *before* the `mov r4, r0` copy of `self` (0x020F9E58) and the
  `mov r3, #0` ahead of the `add r0, self, #0x100` of a u16 field address (0x020F8290: `b.unk8 = b.unk9
  = 0;`, `c.unk8 = c.unk9 = c.unk78 = 0;`); sequential stores give the other order [BC].
* A store kept ahead of an independent load needs the store in both arms of a clamp (`if (t >= 99) f =
  99; else f = t;`) [Q].
* Re-reading a member just stored (`self->item = item; f(self->owner, self->item->id, ...)`) gives `str`
  before `mov r0, r1` (0x0210EED4) [AD].
* The shop cursor vptr must be stored through the member pointer (`*(void **)c = data_021749c8`) and the
  money-draw character `chr + 0x20` lives in its own local (`u32 chr2 = chr + 0x20`) [U]. (The cursor
  touch-area store order per shop: unsolved.md.)
* A value loaded *after* a struct was zeroed through a pointer came from a constructor taking the value
  by reference (`ScreenArg(const u16 &v)`) [O].
* **Outgoing stack argument stored before a table load** (`str y, [sp]; sub r2, lang, #1; ldr r3, [fmt,
  r2, lsl #2]; str r3, [sp, #4]` where mwcc hoists the `sub; ldr` above the `str y`): the table must be
  declared *non-const* (`extern const char *s_FarmAssetsMenu_LayoutRecipes_DE[5];`, not `const char *const`) - a load of a
  writable global may alias the argument store and stays behind it. 0x0203B164 (the language-indexed
  format of the farm-assets page; with `const` 91.3 %, every local/type form unchanged) [FX].
* `ldreq r0, =g; moveq r1, #0; beq join` / `...; ldr r0, =g; add r1, ...` / `join: str r1, [r0, #k]`
  (the global's address loaded in both arms, one shared store) is the store written in both arms (`if
  (!scene) g.ofs = 0; else g.ofs = ...;`); a value local stored after the `if` loads the address once
  after the join (0x020E40C4) [XR].
* **Pointer computed in both arms** [XR]: `ldrsb v; cmp v, #4; add r0, gd, #0x420; add r1, r0, #0x7000;
  bgt` (the record pointer computed *after* the compare, between `cmp` and the branch) is `if (v <= 4)
  { Unk7420 *s = &gd->sub7420; ...s->unk2... } else { Unk7420 *s = &gd->sub7420; ...s->unk3... }`: the
  common code of both arms is hoisted to the end of the test block. One pointer before the `if` puts
  the adds before the `cmp` (0x020E7388, 52 -> 16 differing lines; matched [CT], regalloc.md).
* **Chained zero kept in a local** [NM]: `item.variant = ((u16 *)&result)[1] = 0;` gave the ROM's
  registers and load-slot fill but stored `variant` before `id`; separate stores (`hi = 0; item.id =
  result.id; item.variant = 0;`) scheduled the call's `add r0, sp, #view` into the load slot instead of
  the `unk3` store, and `item.id = ...; item.variant = hi = 0;` swapped the zero/reload registers. The
  ROM's form: `u16 z = ((u16 *)&result)[1] = 0; item.id = result.id; item.variant = z; item.unk3 = 1;`
  (0x020F6CC4). Try it whenever a chained `a = b = 0` is right except for the store order.

## Local types change the schedule [NM]

* Same instructions and registers, one spill store scheduled one slot later (`str r3, [sp, #0xc]`
  after instead of before an `lsr`): the locals holding bitfield reads were `int`; as `u8 f1, ...;`
  (the fields are `u8 x : 1`) the code is identical except for the schedule, which then matched
  (0x020A7A30: 120 read orders x 120 declaration orders gave 99.5%, the type change 100%). The
  zero-extension nodes of narrow locals are folded away but change the IR order the scheduler sees:
  when a near-miss differs only in the order of independent instructions, try `u8`/`s8`/`u16`/`u32`
  for the locals involved before permuting statements. (Did not help: 0x02124320, 0x020D7C98.)

## Optimisation pragmas on schedule-only diffs [NM]

* 0x0208CC18 (98.7%: `ldr =tbl; add r1, self, #0x114` of a later MI_CpuCopy8 scheduled after instead
  of before a `strb`) matched with `#pragma push` / `#pragma opt_dead_assignments off` / ... /
  `#pragma pop` around the function: identical code, only the schedule changes (statement orders,
  temporaries and argument spellings could not do it). TU-wide it breaks three other functions of the
  file, so it stays function-scoped (precedent: event_flags_020a0b54.cpp, loops_arith.md).
* Cheap check for any schedule-only near-miss: score the draft once per pragma (`scheduling off`
  is ignored by mwcc ARM; `opt_propagation`, `opt_common_subs`, `opt_lifetimes`,
  `opt_dead_assignments`, `opt_loop_invariants`, `opt_strength_reduction` off, `peephole off`,
  `optimization_level 2/3`, `optimize_for_size on`). Tried without success on 0x02124320, 0x02048BCC,
  0x0212EAF4, 0x0210A004, 0x020330D4, 0x0210C148, 0x0200A52C, 0x02074B74, 0x0212E99C, 0x020D82F0,
  0x020D7C98, 0x02019B94, 0x02066924, 0x0210F530, 0x020F6798. Also scan the declared size of any
  global stored to nearby (globals_data.md; that solved 0x020BFFD4).

## Loads around calls

* A global pointer loaded before a call but its field after (`ldr rX,[g]; bl; add rY,rX,#0x8000; ldr
  [rY,#..]`) is `GD()->field >= f()` with `inline GameData *GD()`; a field loaded completely before the
  call is an inline accessor (`inline u32 Now() { return g->time; }`) [Q].
* A GameData sub-struct kept across a call (`add #0x3bc ... [#0xc04]`) is an inline returning the struct
  pointer (`PL_FBC()->field == f()`) [AE].
* A load the ROM does before a call but uses after it is a local (`int v = p->unk4;
  StateMachine_Post(...); PUSH(v);`) [BB].
* `int mapId = f(scene, 1)->id; if (mapId == g(self)->map)` for a field loaded before the second call
  (0x020FC0E4) [BC]. A call compared with a field (`bl f; ldr [self]; cmp`) needs `int cur = f(); if
  (self->id != cur)` [AC].
* A global stored, then passed again after a call (`g = f(); h(g, k() - g)`): the ROM reloads it only
  when the call result is a separate statement (`u32 hi = k(); h(g, hi - g);`, 0x020BF1F8) [AB].
* A field loaded *before* a virtual call whose result it is combined with, but spilled below all named
  locals: a small inline accessor (stack_frames.md) [L].
* Loads the original hoists before a call usually were separate local variables (seen in 1.2,
  libraries.md).

## Operand order

* `int r = f(); x = r + t;` for the ROM's `add r0, r0, rX` (`f() + t` and `t + f()` both swap it) [AC].
* `Rand_UpTo(300) + t` with `t` from an if/else chain over virtual calls gave `add r1, t, r0` in both
  operand orders; the ROM's `add r1, r0, t` is the chain written as a nested ternary inside the sum
  (`Rand_UpTo(300) + (a > 800 ? 1500 : a > 600 ? 1200 : ...)`, the call-heavy operand is evaluated
  first) (0x020CCCF0) [FA].
* `u8 i = (c ? 0 : 10) + (m == 2 ? 5 : 0)` gave `add r2, r0, r2`; `int b = c ? 0 : 10; u8 i = b + (m ==
  2 ? 5 : 0);` the ROM's `add r2, r2, r0` (0x020D3B8C). `dy + y` (dy declared before the record pointer)
  for `add r2, r5, r4` in 0x020CACB4 [FA].
* `s16 count = self->f; int a = count * t[i];` loads the multiplicand first [X].
* `(map->vofs << 16) + map->hofs` loads `vofs` first and still gives `add r1, hofs, vofs, lsl #16`;
  `map->hofs + (map->vofs << 16)` loads hofs first (0x020E40C4) [XR].
* `(u16)(a >> 8) + (u16)(b >> 8)` operand order decides load order (and whether two loads merge into
  `ldmib`) [AD].
* Mine-floor/map comparisons: `int m = global->map; if (m != other)` gives `cmp m, other` whatever the
  operand order of `!=` [AD]. `u16 v = f(); if (v == data_X)` for the `cmp r0, r1` order against a const
  u16 global [AE]. `cmp today, birthday` needed `u8 today = ...;` before the comparison [BA].
* **Stores to disjoint offsets of one base are reordered** [BG] (0x020A30A0): mwcc moved a `strb` to
  GameData+0x5238 written after nine record copies up into them, so the ROM order of a store block is
  not the source order; moving one store changed the schedule of the whole block (draft at 62 of 1053
  lines, all scheduling, unsolved.md).

## Fillers one slot early or late: earlier code of the same block [CD]

* When the ROM fills load stalls with constant/address materialisations one slot earlier (or later)
  than the draft while every instruction and filler register agrees, look *above* the stalls: calls do
  not end mwcc's scheduling region, so the code before the stretch (in 0x020A30A0: thirteen calls,
  two view constructors, Item copies, five more calls and the view destructors) is part of the same
  block, and one IR instruction more or less there moves where the fillers land (not linearly: one
  extra instruction before Item copy 7 gave the ROM's schedule, two or one before copy 4
  overshot). Deleting code *after* the block or a copy inside it does not move the first filler.
* The missing instruction was the compiler-made destructor call: `{ ScopedRucksackView rv;
  ScopedStorageView sv; ... }` with **out-of-line** destructors (include/game/inventory.h; the ROM's
  empty 0x020202D4 / 0x02046EF0 renamed to their D1 names) instead of explicit
  `_ZN17ScopedStorageViewD1Ev(&sv); _ZN18ScopedRucksackViewD1Ev(&rv);` calls - same code, ROM schedule (43 -> 0 lines). An
  inline destructor that calls the function, an unused return value or a block scope alone do not
  do it. Try it wherever views/objects with empty destructors end right before a mis-scheduled block.

## How mwcc schedules (reverse-engineered from mwccarm.exe) [M9]

Scheduler.c / SchedulerARM9.c of mwccarm 2.0/sp1p5 (decompiled with Ghidra; tools/sched/ has a
validated model, the patched compilers and the analysis scripts):
* **Two list-scheduling passes per basic block** (a block ends at a branch or label; calls do not
  end it, they are barriers inside it): **pass 1 before register allocation** on virtual registers
  (frame addresses `add rX, sp, #N` are still pseudo-ops with latency 2, stack accesses not yet
  expanded) and **pass 2 after RA** (real registers, so register reuse adds WAR/WAW edges).
  `python tools/sched/patch.py` builds compilers with one pass removed: `--cc=<abs>/build/sched/cc_nopost`
  (pass 1 + RA only) shows the order pass 2 starts from, cc_nopre / cc_none the other cases,
  cc_nopress pass 1 without its register-pressure mode.
* **DAG**: built from the last instruction backwards. A def -> later use/def edge has the def's
  latency only when the register is the instruction's *first operand* (ldm/stm: the base register;
  the register-list defs get latency 0); use -> later def edges have latency 0. Memory: store ->
  later aliasing load/store and load -> later aliasing store carry the earlier instruction's latency;
  `ldm`/`stm` alias every access to the same stack object (offsets ignored), single `ldr`/`str` compare
  offsets, accesses through other pointers alias the stack objects. Latencies (ARM9 table): ldr 2,
  ldrb/ldrh/ldrsb/ldrsh 3, ALU 1 (register-shifted operand 2), mul 3, long multiplies 6, ldm/stm =
  number of registers (2 for one), which also block the issue slot that many cycles.
* **Selection** (cycle by cycle, one instruction per cycle): height = longest latency path to the block
  end, ALAP = critical path - height. Take the first ready instruction *in input order*; a later ready
  one replaces it if it is critical (cycle >= its ALAP) and the current one is not, or if it would
  free more successors (successors whose last unscheduled predecessor it is), or frees as many and
  is higher; pass 1 then prefers the lower class (1 stores and other no-def instructions, 2 defs with
  register uses, 3 loads, 4 constants / literal loads). Full ties keep the input order, so **pass 2's
  ties fall back to pass 1's output order**, and pass 1's to the instruction-selection order.
* **Pass-1 register-pressure mode**: while the number of live values reaches the number of
  allocatable registers, pass 1 instead takes the ready instruction with the lowest pressure score
  (16, minus 2 per register it uses for the last time, plus 1 per new value it defines that is still
  used; ties: input order). In big blocks the live count oscillates around the threshold, so the
  order alternates between "the store that frees a register" and "the highest instruction"; one value
  more or less live anywhere in the block (also a pass-through value not used in it) changes picks.
* Consequences: the [CD] "fillers one slot early or late" are ALAP shifts (the block's critical path
  changed) or a pressure pick; a schedule-only near-miss can be analysed by compiling with
  cc_nopost: if `tools/sched/model.py` turns the ROM-like pass-1 order into the ROM, the difference is
  in pass 1 (input order, liveness), otherwise in pass 2 (registers / dependencies).
* **Redundant masks are pass-1 nodes** [DR]: in 0x02124320 the ROM computed `step * 2` (`lsl r1, r3,
  #1`) before the `self->rec` reload of the following `== 0x30` test; 130+ index spellings gave the
  other order. cc_nopost already had our order (pass 1; cc_nopress too, so no pressure pick), and the
  pass-1 model (with `br_lat=2`, below) reproduces it: the reload chain `ldr; ldrb; cmp; bne` has
  height 8, the index chain `lsl; and; lsl; lsr; ldrsh` 7. `Wave((u8)((u8)(step * 2) & 0xff))` - a
  second, redundant `and #0xff` - lengthens the index chain to 8 in pass 1 (tie -> lower class wins:
  the `lsl`), and the peephole merges the two `and`s after pass 1, so the final instructions are
  unchanged: MATCH. Whenever cc_nopost shows the ROM's instruction set in the wrong order and the
  ROM-first instruction heads a chain that is one cycle short, try a redundant cast/mask on that
  chain (`(u8)(x & 0xff)` of a u8 value, `(u16)` of a u16): mwcc's front end keeps such double
  conversions, the back end removes them only after pass 1. (Pointers/constants: `x | 0`, `& ~0`,
  double stores are folded by the front end - no effect on the message-9 blocks, see unsolved.md.)
* Pass-1 model knob [DR]: `br_lat=2` (latency of the block-ending branch, i.e. cmp height 3) makes
  `tools/sched/pass1.py`-style runs reproduce the cc_nopost order of 0x02124320's blocks after a
  call (with the default 1 the model puts the `ldrsh`es before the `cmp`); it does not change any of
  383 pass-2 block pairs (five files), so it is a pass-1 detail.
* **Function-local statics do not alias** [DR] (0x0210A004 / 0x0210A1D0, helper analysis): the ROM
  materialises a constant (`mov r2, #0x180`) *before* the `strb` that resets a .bss counter, ours
  after it. cc_none already has the constant after the store, and the pass-1 model can only move it
  if the store does not alias the following `self->` stores. In mwcc's scheduler a store to any
  global aliases every pointer store (extern or defined globals, file-scope `static`, block-scope
  `extern`, namespace views, `restrict`/`this`, other types all alias), two different globals do not
  alias each other, and a **function-local `static`** aliases nothing (mwcc even hoists the
  `self` store above it). So `g_Player_Reset_0 + 0x1A / + 0x1C` are function-local statics (`static u8
  count; count = 0; ... count++;`); with a `static PlayerBss` stand-in both functions MATCH, but the
  file must own that .bss first (data pass). Symptom to look for: a constant or `self` store
  scheduled across a .bss store in the ROM but not in the draft.
  [PD] Confirmed after the data pass: 0x0210A004 and 0x0210A1D0 MATCH with `static u8 count;` in
  the function, 0x0210CF28 with four statics (`static s8 high; static s32 startX, startY; static
  int frames;` - the ROM keeps `frames` in r4 across the `_s32_div_f` calls, the global form reloads
  it; real calls do reload statics). In 0x020E58DC the natural loop `for (i = 0; i < w; i++,
  self->x++)` over static `w`/`h` gives what the [CT]/[XL] draft needed a reload-in-increment trick
  for. Layout and how to find them: globals_data.md [PD].
* **One more live value in pass 1 without changing the registers** [N2]: an early-created,
  late-stored 2-use local (`u32 w = v;` early, then `f = w; f = (int)w;` after the stores that must
  come first) - its load does not move, its live range raises the pass-1 live count where needed.
  Solved the whole message 9/10 family (state_messages.md [N2]).
* **Pressure-mode tie broken by selection order** [N2] (0x020C7330): when cc_nopress gives the ROM
  and the near-miss is two independent loads in the other order, pass 1 is in pressure mode and the
  tie falls back to the selection order: put the load that must come first into a *volatile named
  local in a nested block* (`if (...) { int id = *(volatile int *)&a->id; if (!FA_REC(id).bit) ...
  }`); a plain local, the inline `*(volatile T *)` cast or another index spelling do not move it.
* **Zeroing order decides the store order in pressure mode** [NS2] (_ZN2vt10FieldScene10CallNativeEi case
  0x3E): seven call results live across the block keep pass 1 in pressure mode for the whole block (each
  call's r0-r3 definitions count as new live values). There the pick is the lowest score, ties in input
  order; a store that is the last use of its value scores 14, the zero stores 16. The `strb`s of
  PlayerArg depend only on the zero word they overlap (`p[2]`, +8): with `p[2] = 0` first in the
  constructor (the TalkArg habit `p[2], p[0], p[1]`) pass 1 makes the bytes ready at once and picks them
  before the halfword stores; with `p[0]; p[1]; p[2];` the halfwords and `p[3]` come first, and pass 2
  hoists `str [r1, #8]` back to the front (it frees three successors) but keeps the bytes last - the
  ROM. When stores filling an object are mis-ordered against its word-wise zeroing, permute the zeroing
  order. (Did not help: temporary vs named, s8/s16/`const int &` parameters, volatile, byte pointers,
  fewer live values.)
* **Pass-1 pressure accounting, from mwccarm.exe** [PU2] (helper SCH): pressure mode is on while live >= limit (FUN_004fea00); limit = free registers (14: r0-r12,
  lr); the count starts at the size of the block's **whole live-in set (pass-through values included,
  they never die)** - this corrects the [N2] note below, whose model offset p0 covered it - and is kept
  per register number, physical ones included: every argument `mov` into r0-r3 and every call clobber
  (r2/r3 of a 2-argument call, r1..r3 of a 1-argument call) adds 1 when that register is used again
  later in the block. Patched compilers whose count starts at -K measure how far a block is from the ROM's pick: Player_Update case 0's
  `Player_ShowToolIcon` arguments (ROM loads first: `ldr r1; ldr r2; ldr r3; add r0; add r1`, which
  cc_nopress gives) need K=8 - more than any one-value change; probably a pass-1 block boundary
  before the call in the ROM (open, unsolved.md).
* Pass-through values do not count for the pass-1 pressure [N2]: 16 extra values live across the
  0x020C8114 loop left its latch order unchanged (only values used in the block count, as the model
  assumes).
* Model accuracy: pass 2 reproduces 226 of 233 non-trivial block pairs of six files (misses: flag
  setting cmp/tst), pass 1 (`tools/sched/pass1.py`, `modes.py`) reproduces the 0x02048BCC menu
  blocks with a fitted pressure offset `p0=-12` (live minus available at block entry).

## The 100-pcode block split [SH2]

* **mwcc splits a basic block every 100 pcodes**: CodeGenStmts.c FUN_004ffc90 starts a new pcode
  block (a label) before a statement once the current block holds *more than 100* pcodes (counted at
  instruction selection: every constant `mov`, copy, result copy... that later passes remove still
  counts). The split is a scheduling barrier for pass 1 and for the post-RA peephole; the branch
  optimiser merges fallthrough blocks again (FUN_00502290, only when both together have < 100
  pcodes) *after* the peephole and before pass 2, so pass 2 may interleave across it (the merge also
  runs once right after instruction selection, which is why a plain label has no effect).
  Symptom: a constant materialised in a load's latency slot in the draft but after the store in the
  ROM (`ldr r0, =vt; str r0, [r4, #0x30]; mvn r0, #0xf` vs ours `ldr r1; mvn r0; str r1`), or an
  argument schedule one slot off in a long straight-line constructor, with cc_none already right:
  the ROM's split lies one statement elsewhere.
* Measure it: `python tools/sched/blocklimit.py profile FILE.cpp FUNC LO HI` (compilers with the
  limit patched to T; the first block's count at a statement start is T+1 where the split moves past
  it) and `blocks FILE FUNC [T]`. Then look for a code-neutral source change of the needed size.
* What costs a pcode that leaves no trace: a call whose result is a *class pointer* (`ButtonSpriteView
  *UiButtonSprite_ConstructAt(...)`, `TextWindow *f(...)`) gets a result copy even when unused; int /
  void* results did not change the count. Chained `a = b = 0`, explicit vs inline-member bodies,
  method-call syntax, redundant casts: no change.
* Shop constructors 0x45/0x46/0x47/0x49/0x4D/0x4E (cursor touch-area order): the ROM split falls
  right after the cursor's `touch.vtable` store; the button member constructors called through void
  views (`namespace shopctor { extern "C" void UiButtonSprite_Construct(void *); ... }` in
  game/ShopState.h, two result copies fewer) put it there: 0x45, 0x46, 0x47 MATCH. 0x4D (no language
  branch, so its head block splits twice) also needs its second split before
  `TextRenderer_SetArea1Chr` (ROM `lsl r1, r4; add r0; lsr r1, r1`): four calls seen as returning their
  object (`namespace shop4dret`, +4 pcodes; any 4 of the 5 candidates work; the callees return
  nothing, the original form is unknown): MATCH. The matched 0x4A/0x44 have more code in that block
  (ConsMsg_Init, four flag stores), which moves their split before the vptr store - our order there.
* **Long straight-line FileObj sequences** [MID] (helper MID-A, 0x0208F53C/0x020910D8/0x020945B4/0x02095D38
  MATCH): `const char *p = X; FileObj f; f.Open(p);` (named) and the inline-constructor form `PathFile(X)`
  schedule differently because they move where the 100-pcode block splits fall ([SH2]); the Starts matched
  with per-file patterns (N = named local, P = inline constructor): A/D NPNPPP, C NPNPPPPNP, B one reopened
  FileObj with FileObj_Close.
* **A `state[i]` load before the store of a global "last sprite"** [MID] (0x020907F0 draft): the global is
  a function-local `static s16 s_last = -1;` (statics alias nothing, [DR]).
* [FIN] more splits placed this way: the card table constructor 0x02054608 (helper FD: argument
  schedule one slot off and a constant 2 kept in r4 copied with `mov r1, r4` - both the split; +5
  pcodes in the first block (the five member constructors and all six ConsObj_Construct calls through
  a class-pointer view `namespace ctview { extern "C" ConsObj *ConsObj_Construct(...); }`), +3 in
  the third (three `TextRenderer *TextRenderer_Print(...)` results)); the title constructor
  0x0212CB6C (helper FT: the NitroSDK form `REG_POWCNT = (u16)((REG_POWCNT & ~0x8000) | (sel << 15))`
  of an inline GX_SetDispSelect(0) instead of `&= ~0x8000` is +1 pcode and fixed the whole BG-register
  schedule; the inline NitroSDK `MI_CpuClear16(dest, size)` wrapping `MIi_CpuClear16(0, dest, size)`,
  used four times, is +14 and fixed the state/hook/event store registers). A split can be checked
  directly with fmatch on a plain compiler copy: `blocklimit.py make T --from tools/mwccarm/2.0/sp1p5
  --out cc_x` then `fmatch --cc=<abs>/build/sched/cc_x`.
* **Post-RA head merge** [FIN] (helper FC; mwccarm FUN_00503200 / FUN_00502ee0, "HEAD TAIL MERGE",
  called twice from FUN_00503c10): for each block with two single-predecessor successors one call
  hoists the leading instruction if it is identical in both successors (any opcode, stores too) and
  one more identical instruction movable to the block top - only a constant, address or copy (lda,
  ldconst, mov imm, add rX, sp, #, mov copy; FUN_00501000), never a load; it cascades up a compare
  chain. Symptom: constants hoisted into a chain head that the ROM leaves in the leaves: the pass-1
  leaf order decides which instructions are "leading" (0x0205C660 text chains, unsolved.md).
* **Head merge, exact rule** [CE2] (decompiled FUN_00502ee0 / 00502e00 / 00502970 in build/ra/mwcc_c
  via tools/ra/ghidra/run_mwcc.ps1; checked with `tools/sched/hmpatch.py NAME hm1|hm2|hm post`): per call
  and per block with two single-predecessor successors, **phase 1 hoists exactly one** leading
  instruction (the hoisted pcode's `next` is re-pointed at the parent's branch, which ends the loop)
  and **phase 2 exactly one** more: the first instruction *in the first successor's order* that is
  movable (lda / constant / frame add / copy, no earlier instruction of its block uses or defines its
  target and none defines its sources) and has an identical, movable twin in the other successor.
  Identical = same opcode and operands; symbol operands (`ldr rX, =text`) never compare equal, so
  text literals are never hoisted. Stores are hoisted like any leading instruction. Two calls, and
  inside one call a hoisted constant cascades all the way up a compare chain (blocks are walked so
  the deeper ones come first): 0x0205C660's `mov r3, #1` of the text calls ends up after the
  animal test. Large frame addresses are already split (`add r0, sp, #0x600; add r0, r0, #N`), so the
  first half is identical in both leaves. Hence our text leaves (pass 1 + RA: `ldr owner; mov r3,
  #1; add sp; add N; ldr r1, =t; mov r2, #2; str r3, [sp]`) lose owner + `mov r3` (call 1) and `add sp`
  + `mov r2` (call 2); the ROM keeps `mov r2`, which needs the pass-1 order `ldr owner; add sp ...;
  mov r3 ... mov r2` (call 1: owner + `add sp`, call 2: no identical head, `mov r3`). Tests: `useret`,
  `void`/`int` returns, varargs, 36 prototype type combinations, ctor/temporary/`SendMsg` forms,
  text in 2-use locals or `const &` parameters, a member-function caller, `const` self, pressure
  mode forced on (`press1`, `live=1..14`): the pass-1 leaf order never changes - the stack argument's
  constant (`mov r3, #1` for c, reused for b) is always picked right after the owner load (it frees
  the `str` of the stack argument). Only owner forms that change the code moved it (owner from a
  global: `add r0, sp` second; owner read after InitText through a reference). Test bed:
  a four-way text chain, probe.py with the nohm/nopost compiler.

## Placing the 100-pcode block split without changing the code [MID2]

* **A pointer local to a member** (`UiTouchArea *t = &ptr->touch; t->vtable = ...; t->x = ...`,
  `Array<u16, 2048> *a = &p->arr; f(a); *(void **)a = vt;`, `u8 **data = &p->data; *data = NULL; *data =
  _Znam(n);`) gives byte-identical code but adds one pcode per use site (the dead address copy): the
  finest knob for moving a [SH2] block split by 1-5 pcodes. IngredientMenu twins 0x02044374 / 0x02044B8C
  MATCH (+4 before the BG1CNT writes; helper MID2-A), Credits 0x02029FA8 (split now at the ROM's place).
  Class-pointer return views (`pickret::`, `crret::`, `tsview::`) add one pcode per call (views of
  SizeBase_Construct, ConsObj_Construct, ConsMsg_Init, UiButtonSprite_ConstructAt(2),
  CellSprite_SetAnimation); a view of ArrayU16x768_Construct adds nothing. Measure with
  `blocklimit.py make T` compilers (`fmatch --cc=<abs>/build/sched/cc_..._T`): find the T that matches
  the region, then add T-100 pcodes in front.
* **A constant in a callee-saved register** (`mov r5, #0xaa` kept for a later stack argument) or a field
  read hoisted between ldm/stm copies is also a block split in the wrong place (TalkState_Construct
  0x0200C1A0 MATCH, helper MID2-B: +6 / +4 pcodes from views of the button and CellSprite calls).
* **A constructor argument read after the other member stores** of a stack temporary: the constructor
  takes it by `const T &` and reads it in its init list (TouchRect height `*(u16 *)(s_WindowMode3_Update_0 +
  0x6C)`, WindowMode4_Update 0x02024D9C / WindowMode3_Update 0x02024980 MATCH; a local `TouchRectH` copy of
  the class with its own Contains*, since casting `this` to TouchRect folds `&x` wrongly).
* Same symptom, still open: a literal-pool address load and a stack-argument store swapped by pass 2
  while cc_nopost has the ROM order (Map_SetupObjects 0x020ED640: ROM `mov r5, #0x78` before `ldr r2,
  =s_TreePatches_Map2`; MineGrid_Setup: ROM `ldr r0, =g_MineGrid` before `str r1, [sp, #8]`). The model
  (sched/model.py) explains the first only if the ROM's literal load has no alias edge to the stack
  store; declared types of the symbol (u8/char/s16/u32/const/2-D) and argument temporaries change nothing.
* **Arguments loaded before a call in the argument list** [FP] (0x020FAC64): the ROM's
  `f(icon, unk3C, GetPosConst(self)->dir, self->x, self->y)` loads x/y before the call; plain locals are
  forward-substituted, a 5-parameter inline wrapper keeps the order.
* **Predicated early return** [FP] (0x020F8C00): `movne; addeq sp; strhne; popeq` is `if (v !=
  K) { f = 0; } else { return; }`.

## Round 14 notes [PU3]

* **A spill reload that pass 2 hoists above the stack-argument stores in ours but not in the ROM = the
  ROM's spilled value is a named narrow local** [PU3] (Player_Update case 14 0x7178, from
  the decompiled mwccarm: the dependence functions FUN_004ff0e0 / FUN_004ff140 call may_alias
  FUN_00559ba0 on the pcodes' alias records, not on sp offsets). A spilled *named* local keeps its own
  object as the spill home (xSpill.c FUN_00592a10; temporaries get a fresh int temp), so an `s16`/`u8`
  local is reloaded with a 4-byte `ldr` from a 2-byte object; make_alias (FUN_00559450) gives an access
  past the object's end the worst-case alias set, and that orders the reload after every outgoing-
  argument / pointer store (the ROM's empty cycle before `str r0, [sp, #0x10]` shows the edge). A
  spilled int or temporary aliases none of them and is hoisted. Keeping the short local its own node
  while using it in arithmetic: `int q = size / 100; s16 m = q;` and `(s16)q * 100` in the arithmetic
  (q is forward-substituted, no live range); with `s16 m = (s16)(...); ... m * 100` m coalesces into
  the int @ temp of `(int)m` (helper RA's "merges into the CSE temp"); a copy from an int that already
  holds `(s16)(...)` adds a second lsl/asr pair.
* **Block structure before pass 1, from mwccarm** [PU3] (Player_Update case 0, still open): the IR
  statements are expression / label / goto / if-goto / switch / return / asm (CodeGenStmts.c
  FUN_005002d0); FUN_004ffc90 starts a new pcode block before a statement only when the current one
  holds > 100 pcodes; a label starts one only if the current block is not empty (FUN_004f8700). The
  only merge before pass 1 is FUN_00502290 right after instruction selection: a block is merged into
  its fallthrough predecessor when that has exactly this one successor (no branch or a `b` to it), the
  block has one predecessor, neither is entry/exit/switch-dispatch (flags 0x111 / 0x112), the byte at
  +0x2c (set only by inline-asm labels) is equal and both together hold < 100 pcodes. So a code-free
  boundary in pass 1 needs a branch that a back-end pass between selection and pass 1 removes (local
  CSE, LICM, coalescing, the target-independent peephole) - no source form found yet. Small 100-limit
  splits (blocklimit T=3..20) are merged back and change nothing there; inline `asm` statements switch
  the function's optimisation off; `if (c) A; else if (c) A; else A;` is merged by the front end (no
  boundary), but its condition load becomes the argument and moves first (an input-order knob for
  pressure-mode blocks: `x3` / `d3`).
* Pressure mode can rule an order out: an instruction that last-uses a vreg and defines one used later
  scores 15 (16 - 2 + 1) and is taken as soon as it is ready, before any 17-score load. When the ROM
  issues another load first although that instruction was ready, the ROM block was not in pressure
  mode there - look for fewer live values (a block boundary), not for another input order [PU3].
## Round 14 notes [TL]

* **The "second TextStyle copy" family is a block split** (DvdList_ShowEntries 0x0200FC74,
  ReadingList_OpenEntry 0x02008118 MATCH; was unsolved [MID]): the ROM loads word 0, stores
  it at once and then loads words 1..3 because mwcc's 100-pcode block split falls between them. Find
  the split with `tools/sched/blocklimit.py blocks`, then add 1-2 pcodes with class-pointer return views
  of TextRenderer_UseArea0/UseArea1 (`dlview::`, `rlview::`), as [MID2]. The same views moved the split
  in MusicChannel_Construct 0x0204DC10 (`ConsObj_Construct` returning a class pointer).
* MineGrid_Setup (literal address load vs stack-argument store, open): `model.py` on the 0x150 block
  predicts neither order (it puts `ldr =g_MineGrid` before `mov r1, #0xf2`); ours behaves as if the
  literal load aliased the stack-argument stores. Seven spellings of the `obj` read (pointer local, byte
  offset, inline parameter, `*volatile`, `*const *`, typed extern): no change.
* MinRef/MaxRef-style clamps whose ROM stores the bound constant after the field load: an inline taking
  lo/hi by value and passing their addresses (`MavClamp2(const int &v, int lo, int hi)`), not `int lo;
  int hi;` locals (MapAreaView_Construct 0x020040F4).

## Round 15 notes [DR3]

* **Most "pass-1 order" near-misses of the round-14 tail were 100-pcode block splits** ([SH2]). Check first:
  `python tools/sched/tscan.py SRC ADDR [--as FILE] [T1 T2 STEP]` (fmatch with `blocklimit.py make T` compilers); if
  some T matches, the ROM's split sits elsewhere and 1-15 extra (or fewer) pcodes before it fix it. The knob
  is a class-pointer return view (`namespace v { extern "C" Cls *Callee(...); }`, called `v::Callee(...)`)
  on calls before the split; constructors and SDK calls (MIi_CpuClearFast, DC_FlushRange) take it too.
  Symptoms seen: a literal hoisted / a constant `mov` sitting a few slots later in the ROM
  (BuildPlacement_Construct 0x02009F88, +9..15 pcodes, 8 views), touch-area constants in other registers
  (DvdList_Construct 0x0200ED68, +3..11, 3 views), the last two instructions swapped where cc_nopress gives
  the ROM but `hmpatch live=K` does not (BgChar_LoadSolid 0x0202598C, +2), a register-argument copy on the
  wrong side of a split (ContestEntry_SetRowIcons 0x02060844, 2 views), and a spelling that removes one pcode
  (`(1 - lang) * -9`, rsb/mvn/mul) rescheduling the whole following block (AnimalTutorialMenu_Construct
  0x02050E10, 1 view). `blocklimit.py blocks/profile` shows where the split falls.
* **A callee declared with too few parameters adds pass-1 pressure**: a tiny block's order differs and
  cc_nopress gives the ROM - the ROM passes r1 through to a vtable function taking `(self, scene)`; with a
  1-argument prototype r1..r3 become call clobbers that count as live values. Declare the real parameters
  (WholeMap_Draw 0x0202D250, `MenuTabState_Draw(self, scene)`).
* **A BOOL term computed in its own statement first**: `int b = !m->unk1 ? 0 : 1; int base = i % 3; base *=
  2; base += b;` schedules the `i % 3` smull chain before the bitfield test as in the ROM; the inline `?:` or
  a later `b` puts the test first (Maker_DrawAll 0x020F27A4).
* ConsoleScreenGame*_PenAt pixel test (0x02097598 and its A/B/C twins, open): the post-RA pass makes our
  `asr y; lsl row; bic y; bic x` from pass 1's `asr y; bic x; lsl; bic y`, the ROM has `asr y; bic y; bic x;
  lsl`. The front end canonicalises the index sum (all 12 orders/groupings give two results), the bit shift
  is copy-propagated behind the load in every spelling (local, inline, `sh` local, named index: worse),
  `% 8` forms are worse, block limits T=20..100 identical. Left as draft (61.4 %).
## Round 15 UI [NU]

* [SH2] split moved with views, measured first (HSprite_RulesScreenInit 0x02062D94, HSprite_DaysScreenInit
  0x02063D58, SpriteMapScreen_Init 0x02065F40, all MATCH): copy the sp1p5 compiler, patch the limit
  with `blocklimit.setlimit`, sweep T with fmatch `--cc`, then add/remove T-100 pcodes with views:
  `UiButtonSprite_ConstructAt` declared void (-1 pcode in the head block), `TextRenderer *
  TextRenderer_Print(...)` (+1 per print), class-pointer results of TextWindow_Construct /
  TextRenderer_Construct / ConsObj_Construct (+1 each). A `void *` result never counts.
* BirthdayState_Construct 0x020059F4 (draft 99.5 %): a pressure-mode SetArea1Chr argument (cc_nopress
  gives the ROM order) fixed by three member-constructor views returning their object (T = 94..97 in
  the sweep). Left: the ConsBg_Load argument schedule (ROM `ldr r1,=g_VramFreeOffset; mov r3,#4; ldr
  r1,[r1]; str r2,[sp]`, ours stores [sp] first; already so in pass 1; not pressure, not the split).
* A member of type `U16Buf<N>` / `Array<u16, N>` also emits the inline Array constructor (2 real
  pcodes) and so moves every later 100-pcode split (SellMenu60::SellMenu60 0x0206FC2C): removing such stray
  code can cost more than it saves; an out-of-line Array constructor call gives the ROM's call shape
  but not its splits.
* Tile-store value computed before the width load and the Data() vcall (HSprite_TeamScreenInit
  0x02060F7C): pass it as a parameter of an inline function (`static inline void SetTile(self, int x,
  int y, u16 v) { int w = self->window.screen.width; ((u16 *)self->window.screen.Buf()->Data() + y *
  w)[x] = v; }`) - arguments are evaluated before the body; a macro or a `u16 v_ = v;` copy loads the
  width first (84 -> 90 %).
## Round 15 notes [NE]

* **Early return as an else arm = a pass-1 block boundary** [NE] (FarmAnimal_ListBuy 0x020C9750 MATCH,
  helper FB): `if (id != -1) { Destruct; Construct; } else { return -1; }` instead of `if (id == -1)
  return -1; Destruct; Construct;` - same final code, but the code after the if starts a new pass-1 block
  that no longer carries A's live values / call clobbers. Symptom: a pressure pick that
  `hmpatch.py NAME live=K` compilers fix only for K <= -4 (a whole block's worth fewer live values, not
  one), while a full 100-pcode split (blocklimit) overshoots to the cc_nopress order. The matched twin
  0x020C9574 switches at the same K.
* **Loop latch `add ptr; cmp id; b` = increments duplicated in a `continue` path** [NE] (0x020C8114
  MATCH, helper FB): `while (id <= 0x52) { if (map != pos[id].map) { id++; an++; continue; } an->f(a);
  id++; an++; }` (also for/do-while/goto and if/else forms with both copies). In pass 1 each increment
  copy is its own block ending in a branch to the `cmp` block, so the cmp is never scheduled first; the
  post-RA tail merge joins the copies. `hmpatch.py X hm` shows the duplicates (0xa4 vs 0x90 bytes). The
  ROM's other `add; cmp; b` latch (float2str) is probably the same form.
* **A narrow named local moves its spill reload in pass 2** [NE] (farm K1 0x020CA050 / K2 0x020CD85C,
  HumanNpc_SelectSchedule): a reload of a spilled local that the ROM hoists one store higher means the
  ROM's local is narrow (`s8 pdir`, not `int`): the reload from a 1-byte home gets the worst-case alias
  set and becomes critical; an int spill aliases nothing and stays behind. In SelectSchedule `u8 hasAny;
  u8 found; s8 flag;` instead of BOOL/int fixed a load moved above a predicated spill store, a peephole
  `movs` forwarding instead of the ROM's reload, spill-store order and the prologue's id load.
* **Pass 2 skips the function's last block** [NE] (decompiled FUN_004ff8c0): a block is
  scheduled only with > 1 pcode and `(flags & 0x11b) == 0` (1 entry, 2 exit, 8 done, 0x10 switch
  dispatch, 0x100 literal pool); the last block is merged into the exit block and keeps its exact
  pass-1 order. A pass-2 testbed must not put the block last (identical code gives the ROM order last
  and ours elsewhere). FUN_00503700 ("AFTER BRANCH TO EPILOGUE") deletes a block's final `b exit` before
  pass 2, so mid-function epilogue copies are added at emission: end model.py blocks at the last call.
* **Pass-2 alias test FUN_00559a20** [NE] (helper MO): alias records are kind 0/1 (one object; kind 1
  with offset/size) or 2 (an object set). Two records of different objects both in the worst-case set
  (DAT_0063bb40: every non-local object plus any object accessed past its size, FUN_00559450) alias when
  one is a pointer-target dummy (FUN_00558f10); kind 2 vs object = set membership, 2 x 2 = intersection,
  1 x 1 = same object with overlapping offsets (FUN_00559790). So whether a global load is ordered after
  an outgoing-argument store depends on function-wide set membership (open for Map_SetupObjects /
  MineGrid_Setup: which record the argument stores get).
* **Which head-merge call hoists** [NE] (Warp_PlaceFarmBuildingDoor 0x020EAFC8): the ROM
  keeps an identical leading `add` in both arms (`addne; movne; movne` / `add; mov; mov`); the draft is
  MATCH with only the *first* post-RA head-merge call removed (`hmpatch.py X hm1`, before if-conversion).
  The merge (FUN_00503200 / 00502ee0 / 00502970) needs parent and both successors of equal block weight
  (+0x24, loop weight of the first statement), single predecessors, no switch flag and no pcode flags
  0x189/0x800 - a source form that breaks one of these is still open.
* A 2-use local computed before an if (`int y2 = y * 2;` used in both arms) is placed in the head block
  before RA without any head merge; a 1-use local moves to its use [NE] (0x020EB078 draft).
## Round 16 UI [UX]

* **A 4-byte spilled local instead of a u16 one** [UX] (MusicPlayer_Construct 0x0204E20C draft 99.2 %): the
  reload of `tile` sat above the outgoing-argument store `str r0, [sp]` in ours, after it in the ROM.
  `u32 tile = (u16)(a + b);` (and `tile = Sprite_GetEndTile(...)`) instead of `u16 tile` fixed it - the
  opposite direction of [PU3]/[NE] (there the ROM's local was the narrow one): when a spill reload is on
  the wrong side of an outgoing-argument store, try the other width of the spilled local.
* **A shared induction variable with three pointer spellings** [UX] (same function): `base + i * 32` used by
  three calls, ROM re-adds the base each time to one `i * 32` IV. `(u8 *)&e[0].obj + i * 32`,
  `&((u8 *)&e[0].obj)[i * 32]` and `(const u8 *)&e[0].obj + i * 32` (a const-qualified base) keep the three
  sums apart but share the IV; `(u32)i`, `i << 5`, `char *`/`s8 *` bases, reordered operands lose it.
* **Pressure mode visible only in one block** [UX] (CalendarState_Construct loop 2, open): the ROM starts the
  `d % 10` smull chain before the stores of the previous sprite; ours stores first. cc_nopress gives the
  ROM's order there while the rest of the function needs pressure mode - the ROM has fewer live values in
  that block (tscan flat).
* Hoisted text base three slots early (WindowMode2_Draw 0x02023734 draft 98.3 %, helper UXB): already in
  cc_none / cc_nopost, tscan flat; `row += 1; row %= 3;` (two statements) fixed the `(row + 1)` registers.

## Round 16: block formation and pass-1 pressure, from mwccarm [GX]

* **Pass-1 live count, exact** (FUN_004fe910 update, FUN_004fea30 score; decompiled build/ra/mwcc_c): every
  register number (vregs and physical r0-r3, r12, lr) has a counter = its remaining uses in the block
  (+1 if live-out). Scheduling an instruction decrements the counter of each use and lowers `live` by 1
  only when a counter reaches 0; **each def raises `live` by 1 while that register still has a use
  later in the block** - repeated defs of the same register accumulate. So every argument `mov`/`ldr`
  into r0-r3 and every call clobber (a call defines the argument registers it does *not* pass: `=r2,
  =r3` for 2 arguments, `=r1..r3` for 1, none for 4; void calls do not define r0) stays counted until
  the last use of that register in the block. A run of calls followed by a 4-argument call is therefore
  deep in pressure mode (Player_Update case 0: SetAnim/SetAction/SetNextAction/LoadToolPalette leave
  ~16 phantom values before ShowToolIcon), and only a new block resets it. Clobbers follow the actual
  arguments, not the prototype (`...` / extra declared parameters change nothing).
* **A split right after a call survives the fallthrough merge**: FUN_00502290's test FUN_004f8b80
  refuses a predecessor whose last pcode has flag 8 (seen on calls) or 0x180, independent of the size
  rule. In the case-0 testbed a 100-pcode split with the limit patched to T <= 16 falls before
  `Player_ShowToolIcon`, is not merged back (merge limit unpatched) and gives the ROM's code byte for
  byte. So [PU3]'s "small splits are
  merged back" holds only for splits that follow a non-call pcode.
* **What can change the CFG before pass 1** (CodeGen.c driver FUN_00471850): after instruction
  selection and the merge only loop detection (LoopDetection.c FUN_005061a0: preheaders FUN_00505960,
  single-exit blocks FUN_00506010/00505e60) and a loop transform (FUN_00508ff0) add blocks; DCE
  (FUN_00509d00), local CSE (FUN_00505100), LICM (FUN_00509cb0), coalescing (FUN_0050b610) and the
  target-independent peephole (FUN_0050ba40) only delete or rewrite pcodes. Branches are removed, empty
  or unreachable blocks deleted and fallthrough blocks merged only in FUN_00503c10 after RA (FUN_005028a0
  empty/unreachable blocks, FUN_00503340 branch to next, FUN_005034b0 inversion/predication/threading,
  FUN_00503200 head/tail merge); none of them reorders blocks, so the final layout is the selection
  layout. A label starts a block only if a goto/branch survives the front end, which drops unused
  labels, `goto next`, unreachable statements (`return; goto L;`, `if (0) goto L`, `L: if (0) goto L`),
  constant conditions (`switch (0)`, `switch (K)`, `if (K)` with `static const int K`), one-trip loops,
  constant-tested inline early returns and empty `asm {}` / `asm("")` statements (they add no pcode).
* Consequence for straight-line code: a code-free pass-1 boundary is either a real 100-pcode split
  (the block must hold > 100 pcodes at selection - pcodes that later passes delete count: class-pointer
  return views +1 per call, inline wrappers and pointer locals 0 here) or a loop-inserted block. Case 0's
  arm holds 17 at selection, so the ROM's boundary needs ~84 vanishing pcodes there or a different
  source structure (unsolved.md).
* An `else` arm that ends in a jump ([NE]) or a re-test of the same condition does give the ROM's pass-1
  order, but the layout stays the selection layout: `if (id != -1) { A } else { NUL; goto out; } B` keeps
  `b B` and loses the ROM's predicated `moveq; streq; beq` (FUN_005034b0 predicates only the block right
  after the conditional branch) - check the whole listing, not only the order [GX].
* **Head merge on a compare chain: only the bottom pair matters, and its two leaves may differ** [GX]
  (ContestEntry_Update 0x0205C660): of a chain `if (l == 2) A else if (l == 3) B else if (l ==
  1) C else D`, only the leaves of the last compare (C, D) are head-merged; when after the first call's
  hoists (owner load, `mov r3, #1`) *one* of the two leaves starts with anything but the shared `add r0,
  sp, #0x600` half, the second call's phase 1 fails and its phase 2 hoists that `add` instead of `mov r2`
  - the ROM's `cmp; ldr r5; add r0, sp, #0x600; bne` with `mov r2` left in both leaves. All four ROM pairs
  with a shared add-sp half (0x30BC, 0x3310, 0x3480, 0x35E4) keep `mov r2`. A change to one leaf only is
  enough (the else leaf with `(u32)text + 4`: 82 -> 40 lines; with the owner as `StateMachine *const &`:
  28 lines but the owner is reloaded) - the code-neutral form is still open. Global compiler patches
  (press1, live=K) change both leaves alike and hide this.
## Round 16 notes [EX]

* **`(void *)((u32)self + K)` call argument** [EX] (MapAreaView_Dtor 0x02004654): instead of `(u8 *)self
  + K` it moves the address computation behind the preceding vtable store in pass 1.
* **Stack-parameter byte load scheduled too early** [EX] (Field_FellTree 0x020B3594, open): pass 1 puts
  the 5th-parameter `ldrb flag` at cycle 1, the ROM after `str [t]`; pass 2 cannot move stack loads
  above pointer stores (they alias), so the position is pass 1's. volatile / casts / a `u8 f = flag`
  copy / store orders: no change; not pressure (cc_nopress same), not a split (tscan flat).
* **Head merge conditions (decompiled)** [EX] (Warp_PlaceFarmBuildingDoor 0x020EAFC8 draft:
  MATCH with `hmpatch.py hm1`): FUN_00503c10 runs FUN_005028a0,
  FUN_00502290 (fall-through merge), FUN_00503200 (head merge #1), FUN_00503060 (if-conversion),
  branch optimisation, FUN_00503200 again; only #1 matters for if-converted arms. #1 merges
  (FUN_00502ee0) when the parent has no block flag 0x180 (0x100 literal pool, 0x80 inline asm), a
  non-zero pcode count, exactly two successors with one predecessor each, and equal weights (+0x24 =
  the value at statement +8 of the first pcode-emitting statement; labels never set it - probably loop
  depth). It hoists leading equal pairs (FUN_00502970: flags 0x189 = not equal, 0x80 = volatile memory
  operand, 0x100 = pc operand; memory operands always differ; flag 0x800 = flags-setting pcode whose
  flags are used later). For a register/immediate `add` only an extra predecessor or a different weight
  can block it; goto layouts, `if (1)` blocks and constant spellings are normalised away; so are do-while(0) / for(;;){...break;} / while(1) arm bodies, arm statement orders and inline helpers (by-reference setters, `WarpY(y)`) in either arm.
* **SconMap_Init end block: pressure mode only at the block start** [EX] (0x020E4598, helper EXA, `#if 0`
  88.9 %): forced pass-1 pressure (`hmpatch.py press1`) reproduces the head of the last block (2/1
  constants in r2/r1, both strb right after the strh) but interleaves the 7 literal loads the ROM issues
  together; `live=K` for K=2..12 never gives the whole block; not a split (tscan flat); volatile
  serialisation of the stores: worse. Next: which extra live value at the block start causes it.
* Map_SetupObjects 0x020ED640 [EX]: in the 2-line diff only the `s_TreePatches_Map2` literal load moves above
  `mov r5, #0x78` (the stack argument's value); the `s_TreeCells_Map2` literal right after it stays put, so
  whatever makes pass 2 treat the first literal as critical is specific to that symbol / argument.
* **Pass 2 skipped in the ROM, not an alias question** [EX] (helper EXB; Map_SetupObjects 0x020ED640,
  MineGrid_Setup): the ROM's order of the literal load / stack-argument block is exactly the cc_nopost
  order, and model.py with `glob_alias=True` reproduces ours, so the ROM block was never pass-2
  scheduled. FUN_004ff8c0 skips blocks with < 2 pcodes or flags & 0x11b (1 entry, 2 exit, 8 done, 0x10
  switch, 0x100 literal pool). Testbeds: the same call block in isolation gets the ROM order as the
  entry block, followed by another call, or as an arm falling through to a join (or the function's last
  block); our order whenever the arm ends with `return;` / `goto end;` or is the first arm of an if/else.
  Open: which flag the ROM's mid-function return block had. Dependence code: FUN_004ff1f0 ->
  FUN_004ff0e0 / FUN_004ff140 (pcode flag 0x20002 load, 0x40004 store) -> FUN_00559a20 on the alias
  records (+0x1c); make_alias FUN_00559450 puts every non-local object except const scalars in the
  worst-case set.
## Round 17: dead floating-point locals place a 100-pcode split anywhere [GY]

* **The front end keeps dead `float`/`double` assignments; the back end deletes them before pass 1, but
  they count for the 100-pcode split** ([SH2]). `double d = 0.0;` = 4 pcodes at instruction selection,
  `float f = 0.0f;` = 2 (also `1.5`, copies `g = f`, `long double`; constants of any value, block-scoped or
  in one declaration, in an inline body - all the same). Every integer/pointer/struct/inline/BOOL/long
  long dead form tried (~50) is removed by the front end, and
  `#pragma opt_dead_assignments off` (which also keeps integer ones) changes the rest of a big
  function. So N dead doubles before a statement move a split by 4N pcodes with no code change: a
  code-free pass-1 block boundary at any statement of any block, which no other source form gives
  ([PU3]/[GX] searched ~100). Frame and registers are untouched (the locals die before RA). Use an
  inline helper so the call site stays readable:
  `static inline void PU_SplitBlock(void) { double d0 = 0.0, ..., d20 = 0.0; }` (21 = 84 pcodes).
* Player_Update 0x020FEB68 **MATCH** with it: `PU_SplitBlock();` before `Player_LoadToolPalette` in
  case 0 (the arm holds 17 pcodes, 17 + 84 > 100 -> split before ShowToolIcon, whose arguments then
  leave pressure mode, [GX]). Count needed = what `blocklimit.py`/`tscan.py` says: find T where the
  patched compiler matches, then add ceil((101 - T') / 4) doubles in front, T' = pcodes before the
  wanted split. Calibrate on a testbed (20 doubles no, 21 yes).
* **Asymmetric head-merge leaves** (ContestEntry_Update 0x0205C660, [GX] "Head merge on a compare
  chain"): 25 dead doubles at the start of the depth-3 text-post inline (`CE_PostTextS`, after the
  owner parameter copy: owner `ldr` + 100 dead pcodes, split before InitText) on the *final-else* leaf
  of each chain give that leaf the pass-1 order `[ldr owner] | [add sp; mov r3; ...]`, so the second
  head-merge call hoists `add r0, sp` instead of `mov r2, #2` - 82 -> 4 lines, size equal. On the
  `lang == 1` leaf (the fall-through successor) or after InitText it changes nothing. A pass-1 *order*
  change of one statement's arguments is reachable this way: splitting off the statement before it.
* Candidates elsewhere (not tried, other workers' files): every open note that says "a block boundary,
  not one value" or "`live=K` with K <= -3": Maker_DrawAll 0x020F27A4 chain block, SconMap_Init
  0x020E4598 end block, CalendarState_Construct loop 2, FarmAnimal-style pressure picks; and [SH2]
  splits that views cannot move far enough (views give +1 per call, doubles +4 per local anywhere).
## Round 17 UI [VX]

* **Loop-invariant values written inside the loop** [VX] (MusicPlayer_Construct 0x0204E20C MATCH): the ROM stored the
  spilled `c1` two slots after `mov sb, #0; add r8, r6, #0x3ac` (the j init and a hoisted field address) - its
  pass-2 input had c1 created after them. `c0 = chr; c1 = chr + 1;` written *inside* the j loop body (LICM
  hoists them into the preheader behind the loop init and the other hoists) gives that order; assigned
  before the loop (any statement order, `int j` placement, `chr++`, `c1 = c0 + 1`) they stay first. Try it when
  a preheader's own statements are scheduled ahead of loop-init / hoisted-address instructions in ours only.
* **Three different spellings of one address keep three values** [VX] (WindowMode2_BuildText
  0x020233F4 MATCH): the ROM recomputes the text address `self + 0x16F4` per use group; arms `WIN_TEXT(self)`,
  Size/Begin `(IArray<u8> *)&((u8 *)self)[0x16F4]`, Expand `(IArray<u8> *)((u32)self + 0x16F4)` (any three
  pairwise-different spellings) instead of one named `base`, whose CSE temp got the wrong number.
* **Strength-reduction pragma region decides the preheader order** [VX] (WindowMode2_Draw 0x02023734
  MATCH): with SR on, the front end hoists `self + 0x16F4` into an early preheader and the back end hoists the
  field addresses into a later one (IRO log), so the text base came three slots early; moving
  `#pragma opt_strength_reduction off` up to cover Draw too (`opt_loop_invariants off` also works) fixed it.
* **Redundant second vptr store in a stack buffer ctor** [VX] (helper VXA; SellMenu60::SellMenu60 0x0206FC2C,
  StoreMenu61::StoreMenu61 0x0201AFEC drafts): a ByteBuf/HeapArray whose `data = NULL` store comes first in the ROM:
  `vtable = vt; data = NULL; vtable = vt; count = n;` (the duplicate costs no code, the zero constant is still
  created after vt); writing `data = NULL` first swaps the vt/zero registers.
* **Two GameClockObj temporaries: store order vs slots** [VX] (CalendarState_Construct draft): the clock
  of the first call as a temporary bound to an inline's `const T &` parameter, the other a named local inside an
  inline (`CalToday() { GameClockObj c; return c->GetDay() + 1; }`): ROM slots and vptr store order; function-scope
  named clocks give the order but the wrong slots, temporaries the slots but the wrong order.
* **Moving a split by exactly 1-2 pcodes** [VX] (helper VXA): +1 = a pointer local with two uses (`void **tv_ =
  &p->touch.vtable; *tv_ = ...` used twice; a 1-use local is substituted), -1 per call = a void-result view of a
  callee declared returning a class pointer. 26 dead doubles ([GY]) right before a call statement fix an argument
  copy pass 2 should put in a load slot, not a computation selected too early (StoreMenu61::StoreMenu61 glyphs1).
* **Dead-double split before the first statement = stack parameter loaded before the r1-r3 copies** [VX]
  (TitleScene_LoadSpriteGfx 0x0212E99C draft, prologue now exact): `{ double d0 = 0.0, ..., d25 = 0.0; }` as the first statement
  ends the entry block before the first call (regalloc.md [EX] group (b)); later blocks then start from a
  different live-in set, check them.
## Round 17 notes [FX]

* **"Pass 2 skipped" blocks were block splits: the dead-double split ([GY]) solves them** [FX].
  Map_SetupObjects 0x020ED640, MineGrid_Setup 0x020F6798 and SconMap_Init 0x020E4598 (all "the ROM block
  is exactly the cc_nopost order", [EX]) MATCH with N dead doubles in an inline helper: Map_SetupObjects
  22 before the `MapExtra_Init` that follows `Map_PutPatchList` (24 overshoots), MineGrid_Setup 18-21
  between its two `Map_SetAttrRect` calls (22+ no), SconMap_Init 22 before `OS_EnableIrqMask` in the
  last block (also 20-26 before the hook stores). A split *right after a call* survives the fallthrough
  merge ([GX]), so pass 2 sees two blocks and the short block before the call keeps pass 1's order
  (the literal load no longer has the rest of the block's critical path behind it). Symptom to look
  for: pass 2 moves a literal / argument instruction across a stack-argument store that cc_nopost has
  in the ROM order, or model.py says the ROM block would be rescheduled by pass 2.
* **Stack-parameter load placed by pass 1** [FX] (Field_FellTree 0x020B3594 MATCH, was 84.6 % [EX]):
  24 dead doubles at the start of the `size == 1` arm (after `const DropDef *def = ...;`, before the
  first tile store) - the split moves the 5th-parameter `ldrb flag` to the ROM's place. Analysis by
  helper FXA: pass 1 treats stack-parameter loads as non-aliasing with
  pointer stores unless the parameter's address is taken, pass 2 always aliases them, so the load's
  position is pass 1's; at cycle 1 it won by "frees more successors" (it frees the `cmp`).
* **Sweep the split with a script first**: insert a dead-double block (16, 20, 22, 24,
  26 doubles) before every statement line of a range and
  score each copy; the final source gets an
  inline helper (`Map_SplitBlock()` etc.). A pass-1 order near-miss that no position fixes is not a
  block question (Tint_Calc 0x020C0510: 75 positions/counts, none better).
* **Head merge blocked by a split inside one arm** [FX] (Warp_PlaceFarmBuildingDoor 0x020EAFC8, 12 ->
  2 lines): `src = 0x49; <26 dead doubles>; wy = y + 8; w = 2;` in one arm makes that arm's pass-1
  order start with the constant, so the first head-merge call finds no identical leading pair and the
  `add wy` stays in both arms; but that arm keeps `mov src` before the `add` (ROM: `add` first in both).
* **Predicated arm = the arm written second** [FX] (Prowler_Update): the ROM's `ldreq; moveq;
  strbeq; beq join` before the other arm comes from `if (x != -1) { big arm } else { store }`; written
  first (`if (x == -1) { store } else ...`) it stays `bne; ...; b`.
* Pass-1 order in a block: a block-local pointer for `field = p; other = p + n` gives the ROM's
  store-then-add order (ScriptVM_Load 0x0212BD68, helper FXB).
## Round 18 notes [JX]

* **Head-merge call 1 walks the else leaf first; only two leaf orders are reachable** [JX] (ContestEntry_Update 0x0205C660 2-way pairs, still 4 lines): with the
  call-1-only compiler (`hmpatch hm2 post`) call 1 hoists O (owner load) and Ma (`add r0, sp, #0x400`),
  i.e. phase 2 takes the first movable instruction in the *branch-target (else)* leaf's order. Pass-1
  leaf orders from source are only `O R3 M T R2 S` (no split) and `O | M R3 T R2 S` ([GY] split after the
  owner copy); (then, else) = (A,A)/(B,A) hoists `O R3 | Ma R2` (8 lines), (A,B)/(B,B) `O Ma | R3` (4). The
  ROM (`O R3 Ma`, `mov r2` left in both) needs a leaf `O R3 X M` (X = text lda, stack store or R2) or `O T
  R3 M`: R3 wins cycle 1 by unlocking S, M beats S/R2 by height and T (same class) by input order, and the
  call's input order is fixed (stack argument, r0, r1, r2); address constants are propagated through every
  local/reference/arithmetic spelling, dead double loads vanish before the pcode CSE, and pressure mode
  would need ~11 extra live values (`live=11`). Open: a pass-1-only node in one leaf (text in a vreg plus a
  copy, or an r0 use before M). Pitfall: fmatch's warning line contains "MATCHING.md" - score scripts must
  test the line *starting* with MATCH/DIFF.
* **Keep the head merge off an instruction the ROM leaves in both arms: give it a decoy** [JX] (Warp_PlaceFarmBuildingDoor 0x020EAFC8 / Warp_PlaceFarmDoor 0x020EB078 MATCH): write another computation
  into *both* arms so that it is the leading pair; head-merge call 1 hoists exactly that one (phase 1, one
  pair per call) and the instruction the ROM keeps is no longer leading; phase 2 cannot take it either
  (a register `add` is not in the movable class, the arm constants differ). 0x020EAFC8: `wx = x + 4;` in
  both arms (hoisted right after the `cmp`) keeps `add r6, r1, #8` (wy) in both; 0x020EB078: `y * 2 + 6`
  in both arms (the shared `lsl` is hoisted) keeps `add r7`. No dead doubles needed in 0x020EAFC8 (the
  [FX] 26-double arm split is obsolete).
* **Split after the last computation before a call** [JX] (0x020EB078): 25+ dead doubles between `wx = x2
  + 3` and the `Warp_Get(1, idx)` call keep that add in its own pass-1 block ahead of the argument moves,
  so x2 dies before r1 is written and takes r1 (ROM `add r6, r1, #3; mov r1, r5`; also the predicated
  arm's `movne` order). 20 doubles: 5 lines, 23-24: 7, 25-32: MATCH. Declarations `int idx, wx, wy;`.
* **An if whose arm is one assignment becomes a ternary: assign the default twice** [JX] (Tint_Calc 0x020C0510, 67.8 -> 96.6 %): `u32 to = t1 & 0xff; if (...) to = 100;` is turned into the `?:`
  result (IRO_DoECONDTransformations) and selected after the compare; `to = (u32)(int)to;` keeps the first
  assignment a statement, and 22 dead doubles before the `if` (any N >= 21) stop pass 1 from sinking it
  below the `cmp`. A u16 conversion written at the use (`to - (u16)lo0`, lo0 a u32) keeps its `lsl` out of
  that block; a 2-use pointer local (`u16 *tbl`) before a twice-assigned `i1 = idx + 1` numbers idx+1
  after the table load (ROM idx r0 / idx+1 r5).
## Round 18 UI [HX]

* **Stack parameter loaded first in the ROM, last in ours = a byte parameter read as a word** [HX]
  (Icon_Load 0x020189C8, Icon_Load256 0x02018AB8, TitleScene_LoadSpriteGfx 0x0212E99C MATCH; was "stack parameter
  coloured last", regalloc.md [MID2]/[DR3]): declare the 5th parameter `u8 mainScreen` and read it once at
  the top as `int ms = *(int *)&mainScreen;` (the ROM's `ldr r4, [sp, #0x68]` + `cmp r4, #0`, no
  masking). The 4-byte access past the 1-byte stack object gets the worst-case alias set (make_alias,
  [PU3]), so pass 1 keeps the load ahead of the inline FileObj vptr store instead of sinking it below; the
  dead-double entry split of [VX] is then unnecessary (and wrong: it changes the next block). Registers:
  `ms` declared *after* the pointer locals (`u8 *pltt; u8 *copy; u8 *chr; int ms;`) gave Icon_Load's r4;
  in TitleScene_LoadSpriteGfx the plain `int ms = ...;` first. Callers keep an int prototype: the icon file renames
  the header's declaration around the include (`#define Icon_Load256 Icon_Load256_IntDecl`). A plain
  `const int *` address-taken read, `volatile`, or `u32` / int reads do not move the load.
* **Declared size of a global changes pass-1 aliasing** [HX] (TextPrinter_DrawChar8 0x0202F56C
  MATCH, 31 lines -> 0): `s_TextPrinter_DrawChar8_2[0]` loaded early, `[1]` after the stack stores in the ROM;
  `extern const u32 s_TextPrinter_DrawChar8_2[1];` makes the `[1]` read an access past the declared object (worst-case
  alias set), so it stays behind the stack-object stores; with `[]` it is hoisted. Check the declared size
  whenever one global load is scheduled too early against stack / argument stores.
* **Stack-object member stores interleaved with loads = a constructor taking `const T &`** [HX] (DrawChar8 / DrawChar16 0x0202F84C MATCH): `PrintRect(const u32 &x, const u32 &y, const u32 &w, const u32
  &h)`; the members are initialised from references, and a load through a pointer (`(const u32
  &)screen->width`) aliases the earlier stack stores. `const PrintRect &area = PrintRect(...);` (a const
  reference bound to a temporary) gives sp-folded addresses in the first block and a callee-saved
  register later, as in the ROM; a named object folds everywhere.
* **Inline-wrapper argument order** [HX] (StoreMenu61::StoreMenu61 draft): a reused shift temp the
  ROM computes *after* a vcall argument: `static inline void Upload(const void *p, u32 ofs, u32 sz) {
  GXS_LoadBG1Char(p, ofs, sz); }` - the inline's arguments are evaluated before the body's call, vcall first.
* **Measuring a pressure gap with live=K** [HX] (CalendarState_Construct loop 2): scan
  `hmpatch.py NAME live=K` for K = 0..-20 on the block; K <= -11 (or -5 after a dead-double split) means
  several missing live values, not one block boundary. Hoisted-then-rematerialised constants (`--` vregs
  in the preheader of `probe.py --dump --pcode`) are code-free live values.
* Dead floats are a 2-pcode knob (`{ float f0 = 0.0f; }`), doubles 4 - mix them for small split moves;
  forcing a split also moves the next natural split, sometimes into the middle of an inline [HX] (HXB).
## Round 19 notes [KX]

* **Global load issued before an outgoing stack-argument store = a const read; cast the const away for a
  later re-read** [KX] (BirthdayState_Construct 0x020059F4 MATCH, was 99.5 % for three rounds): ROM `ldr r1,
  =g_VramFreeOffset; mov r3, #4; ldr r1, [r1]; str r2, [sp]` (ConsBg_Load's tile address from the next free BG
  character). A writable global's load aliases the stack-argument store and stays behind it; a const scalar
  is not in the worst-case alias set ([PU3] make_alias). With the view declared `const u32` the address
  argument is right, but the second read after several calls (`tile = g_VramFreeOffset >> 5`) must be reloaded:
  a plain const read is CSE'd across the calls, a second non-const namespace view is a different object and
  adds a second literal-pool word for the same symbol; `*(u32 *)&view` (const cast away, same object) reloads
  with the shared pool word. Same class (DramaState::DramaState 0x0204FDD4 MATCH): `extern const
  char *const s_DramaTitleTexts[];` lets the text-table load leave the stack store `mov r2, #0; str r2, [sp]`
  alone (with `const char *[]` the round-18 draft needed two volatile reads to imitate it). The opposite of
  [FX] (0x0203B164 needs the table non-const to keep the load *behind* the store).
* **`cmp; lsl; movne` in an if-converted block = the computation sits in the test block after the compare**
  [KX] (Tint_Calc 0x020C0510 MATCH, was 96.6 % [JX]): an instruction whose uses are all in later blocks has
  height 1 in pass 1 and is scheduled after the `cmp` (height 2-3); if-conversion then appends the predicated
  arm. So the u16 conversion used after the `if` was written as a twice-assigned local *in the test block*
  (after the [GY] split that starts it): `Tint_SplitBlock(); u32 l16 = (u16)lo0; l16 = (u32)(int)l16; if (...)
  to = 100; ... (to - l16)`. Its operand had to stay in the block before the split: `lo0` twice-assigned too
  (`u32 lo0 = t0 & 0xff; lo0 = (u32)(int)lo0;`), otherwise its `and` was selected at its first use behind the
  split and the earlier block's pass-1 heights (and the idx / idx+1 registers) changed.
* **Vptr store address computed before the next vtable literal = the member is polymorphic** [KX] (StoreMenu61::StoreMenu61 0x0201AFEC +0x540, SellMenu60::SellMenu60): ROM `ldr r1, vt1; add r0, r8, #0xc000; str r1;
  ldr r1, vt2` (the next member's address selected before its vtable). A shadow class with a non-inline,
  never-defined virtual destructor (`vt::IArrayU8b { virtual ~IArrayU8b(); }`, `vt::ArrayU8x92 : IArrayU8b {
  virtual ~ArrayU8x92(); u8 m[92]; }`) lets the compiler store the vptr itself; ~22 hand-written store forms
  could not. Needs a `_ZTV...` symbol at the vtable (here `_ZTVN2vt10ArrayU8x92E` 0x02177EF8). A template
  member (`Array<u8, 92>`, `U16Buf<N>`) gives the same code but emits weak vtable data (.data warning) and
  an extra inline-ctor vptr store; a raw struct plus any member with a virtual/user destructor keeps the
  this-based adds apart across calls (regalloc.md [HX]).
* **`ldrsb` / `mov rX, rY; and rX, rX, #0xff` copies kept in the ROM, folded to `mov rX, rX` in ours = a
  peephole-time block boundary** [KX] (CardListMenu_Update 0x020330D4, 98.6 % with a hack): the
  post-RA peephole's def table is per pcode block, so it forwards a reload / folds a mask only when the
  rematerialised zero def is in the same block. A [GY] split inside the message copy constructor (`b5 = t.b5;
  <26 doubles>; value = v; b4 = t.b4; ...`, in a private copy of StateMsgArg) gives the ROM's message bytes;
  the split then swaps two spill slots (solved, see [FM] at the end).
* Pass 1 sinks a frame-address `add rX, sp` below three critical stores when a call follows in the same
  block, also without pressure mode [KX] (StoreMenu61::StoreMenu61 glyphs1 +0x6D4): the ROM's early
  `add` means a block end before the `_Znam` call (22 dead doubles there give it but break the code after).
## Round 20 notes [LX]

* **Dead-float split before a member's constructor call, not before its vptr store** [LX] (SellMenu60::SellMenu60 0x0206FC2C button8370, 19 -> 16 adiff lines): ROM `ldr r0, =vt; str r0, [r5, #0x30]; mov r0, #0`
  (ours `mov r0` in the load slot) = the [SH2] split right after the touch vptr store. T=96/97 fix it (but break
  0x124-0x158), T=100 is otherwise clean: one `double` (+4) with the [VX] `tv_` pointer local, or three floats without
  it, placed *before* `UiButtonSprite_Construct(p)` in that member's ctor; the same count between the call and the vptr
  store breaks the following stores (23 lines). Try both sides of the nearest call.
* **Pass-2 alias records, from mwccarm** [LX] (SellMenu/StoreMenu61::StoreMenu61 TextPrinter slot, solved in [MX]): the dependence
  test FUN_004ff0e0/140 -> FUN_00559a20 compares only the pcodes' alias records (+0x1c). A load/store pcode without a
  record gets the worst-case set DAT_0063bb40 (kind 2) in FUN_00598a40; make_alias (FUN_00559450) returns the
  worst-case set itself for an access past its object's size and adds the whole object to it; kind 1 vs kind 2 =
  membership (children of a member object count, closure FUN_00559850); two different objects otherwise alias only if
  both are in the worst-case set and one is a pointer-parameter dummy (FUN_00558f10, made for incoming pointer
  parameters in FUN_004fba30). AddressModePropagation (FUN_00512c30) gives a frame `add rX, sp, #obj` the record
  (obj, off, 1) and copies records into the folded memory pcodes. model.py on the whole Sell block (from the join after
  the UiPos calls, not from the `_Znam` call: the block's cycle count / ALAP matter) reproduces our order and gives the
  ROM's `str r0, [sp]` before `add r1, r4, #0x24c` only with an alias edge from the outgoing store to the later `ldr r3,
  [sp, #glyph+8]`; in StorageMenu the same edge in pass 1 would explain the ROM's r0 for the style literal. A
  past-end volatile access to the glyph object, volatile / u32 / pointer / reference / cast spellings of the reload, an
  8-byte glyph type (frame shrinks, object moves): no change - so the reload must itself be in the worst-case set or
  the outgoing store must carry another record.
## Round 21 notes [MX]

* **Memory dependences, the complete rule (decompiled, both scheduling passes)** [MX]: the DAG code (FUN_004ff1f0 ->
  FUN_004ff0e0 load / FUN_004ff140 store) adds an edge only when may_alias (FUN_00559a20) of the two pcodes' alias
  records (+0x1c) is true - sp offsets are never compared. Records: kind 0 = a whole object, kind 1 = (object,
  offset, size) (made a child of the whole-object record), kind 2 = a set. may_alias: set x set = intersection, set x
  object record = membership (FUN_00559850 closes every set over the children of its member objects), kind 1 x kind 1
  = same object with overlapping bytes, kind 0 x kind 1 = same object; two *different* objects alias only if both are
  in the worst-case set DAT_0063bb40 and one is the dummy of an incoming pointer parameter (FUN_00558f10).
  Which record a pcode gets (FUN_00598a40 per scheduling pass): a memory operand naming an object gets make_alias
  (FUN_00559450); **a load/store without an object - every outgoing stack-argument store** (CodeGenCalls FUN_0053b860:
  `FUN_004f8370(0x3f, reg, 13, off)`, a bare `str reg, [sp, #off]`), **spill code** - gets the worst-case set itself; a
  load/store through a register gets the union of the records of that register's reaching definitions (FUN_00598750),
  and any definition without a record (call result, loaded pointer, spill reload) makes it the worst-case set.
  The worst-case set holds: every non-local object except const scalars (make_alias: datatype != local and not
  FUN_00558df0); any object accessed past its declared size (make_alias returns the set itself for that access); any
  local whose address escapes (FUN_00598660 -> FUN_005985f0: the address register is stored to memory as a value, or a
  non-memory pcode that defines a physical register r0-r15 uses it, e.g. a `mov r1, vAddr` argument copy; an
  `add r0, sp, #obj` selected straight into the argument register is no escape by itself).
  So an outgoing-argument store aliases every writable global, every escaped local and every pointer access; it is
  ordered after an earlier load of a writable global with the load's latency (2 cycles) and before a later one, and
  outgoing stores keep their order among themselves (set x set); it is independent of const scalars and non-escaped
  locals.
* **TextPrinter `str r0, [sp]` slot = the chr global is const** [MX] (SellMenu60::SellMenu60 0x0206FC2C and
  StoreMenu61::StoreMenu61 0x0201AFEC MATCH, open since round 15): ROM `ldr r5, [r1]` (chr = s_CookConfirm_Redraw_0) immediately
  followed by the style argument `str r0, [sp]`; ours put `add r1, r4, #0x24c` between them because the writable-global
  load gave the outgoing store a 2-cycle edge, so it was not ready in the next cycle. `extern "C" const u32
  s_CookConfirm_Redraw_0;` removes the edge; the store then wins the cycle by height (its edge to the later `ldr r3, [sp,
  #glyph+8]` - glyphs is an escaped local - was always there; the [LX] "missing edge" analysis had modelled globals as
  never aliasing stack stores, `model.py` default `glob_alias=False`). StorageMenu needed the const read kept in a
  named node: `u32 chr = s_CookConfirm_Redraw_0; chr = (u32)(int)chr;` (a plain const read is substituted into each use and
  rotates r5/r6/r7); the same const also fixed its glyphs1 `add r6, sp, #0xb8` position. Rule: **a global load issued
  right before (or together with) an outgoing stack-argument store in the ROM = the global is const** (as [KX]
  BirthdayState); a global load kept *behind* the store = writable ([FX] 0x0203B164). model.py knows
  neither rule (stack x stack by offset, globals never alias stack): add the edges by hand when modelling such a block.
* **Pass-1 pressure accounting confirmed** [MX] (decompiled): live starts at the size of the block's live-in
  bitset (FUN_004fe750 from the per-block scheduler FUN_004ff750; liveness FUN_004f7e50; sp/pc excluded), limit 14
  (FUN_004fe3d0), FUN_004fe910 updates, FUN_004fea30 score = 16 - (1 + e) per dying use + e per still-used def with
  e = max(1, live - limit), lowest wins, ties in input order (FUN_004ff590). Both back-end LICM calls run *before* pass
  1 (0x471de3 after local CSE: addresses; 0x471baa after pcode expansion: constants), so hoisted values are live-in.
* **A pressure-mode block ordered by its input order: a block-local base pointer** [MX] (CalendarState_Construct 0x02008D2C MATCH, was 96.8 % for six rounds with "needs live=-11"): loop 2 stays in
  pressure mode in the ROM too; the ROM order (the `self + off` add and the `d % 10` smull chain before the previous
  sprite's stores) comes from ties broken by input order. Writing each sprite's three pos stores through `{
  CalendarState *e = CAL_AT(self, off); CAL_SPR(&e->days[0].a)->pos.x = ...; ...y...; ...unkC...; }` selects `self +
  off` before the value (loop 1: its vreg is also numbered first, the ROM's r1/r0). A pointer to the sprite itself
  folds the whole offset (`stmib`, worse). When `live=K` scans say "many values missing", check whether the picks
  are ties first.
## Round 23 notes [OX]

* **Post-RA peephole: store forwarding and mask fold, exact** [OX] (CardListMenu_Update 0x020330D4): the ARM-level patterns are LAB_0058d730 (load
  after a store) and LAB_0058d500 (`and rd, rs, #0xff`), not the iLDBD/iSTBD bodies at 0x586200/0x586320.
  Forwarding: skips loads/stores with pcode flag 0x80; walks back in the *same block* only, stops at a call (flag
  8); FUN_0058cea0 finds a store of the same size/address, FUN_0050b800 checks the stored register is not
  redefined in between; FUN_0058d190 asks the value-range analysis FUN_00589d70 whether the stored value fits the
  load: yes -> `_mov`; no -> ldr becomes `_mov`, ldrb becomes `and #255`, ldrsb/ldrh/ldrsh stay loads. Mask fold:
  `and` -> `_mov` when FUN_00589d70 reports "zero-extended byte" for rs's reaching def. FUN_00589d70 follows the
  reaching-def pointers of FUN_0050b6d0 (reset at every block start: a def in another block = unknown) through
  `mov #imm` (0..255 known), register moves, `_mov` (va 0x589dbb), and/orr/ldrb/ldrsb/ldrh/ldrsh/shifts. A
  compiler that does not follow `_mov` (patch `589dbb=0f840f050000`) gives
  CardListMenu_Update variant s1 MATCH - in the ROM the copy chains `_mov r2, r3` / `_mov r1, r3` (made by the
  post-RA CSE from rematerialised zeros) ended at an r3 def the analysis could not see.
* **Address-mode propagation sinks an argument add into the call's `mov r0`** [OX] (UnwindStack): FUN_005134f0 -> FUN_00591870 (call at 0x471bca; callbacks 0x511f60 / 0x512570 /
  0x512c30) folds `add vq, p, #1 ... mov r0, vq` into `add r0, p, #1` at the use and deletes the original, so a
  local computed early (`q = (u8 *)p + 1;`) is selected late again. It is blocked only if p is redefined between
  the add and the move, or the add does not reach the use on every path. Pass 1 then still puts a competing `and`
  first through the "frees more successors" comparison (FUN_004ff560, compare at 0x4ff6c2 / 0x4ff6c6), not a
  cycle-1 tie as [NX] assumed; tools/sched/model.py predicts the add first here (model gap).
* **Which optimizer switches mwcc 2.0 honours** [PX] (round 24 sweep, unsolved.md [PX]): `#pragma peephole off`
  (= `-flag no-peephole`) is accepted but changes nothing on ARM (5 functions, incl. CardListMenu_Update whose
  diff is a post-RA peephole fold) - the peephole cannot be switched off from source; `#pragma scheduling` is an
  illegal pragma (the scheduler cannot be switched off either; use tools/sched/patch.py compilers to look); the
  `-opt nocse/noprop/nolifetimes/...` sub-options after `-O4,p` are ignored, the pragma forms work
  (`-flag no-opt_common_subs` = `#pragma opt_common_subs off`); `opt_usedef_mem_limit` / `opt_defuse_mem_limit`
  (any value 1..100000) change nothing. Pragmas that do change code at -O4: opt_common_subs, opt_propagation,
  opt_lifetimes, opt_dead_code, opt_dead_assignments, opt_strength_reduction(_strict), opt_rotateloops,
  opt_prelinearize, opt_treetransformation, opt_arithtransformation, opt_rebuildconditionals,
  opt_generateconditionalassignments, opt_scalarizeliveranges, opt_decomposeaggregates, opt_unpromotetypes,
  opt_foldconstants, opt_repositioncode, optimization_level, optimize_for_size and the inline_* limits.
  Check a new pragma with `-w on,illpragmas` (fmatch builds with `-w off`, which hides "illegal #pragma").
## The last four functions [FM]

* **A zero that mwcc learns late: `(int)((u64)x << 32)`** [FM] (CardListMenu_Update 0x020330D4 MATCH, UnwindStack 0x02146514
  MATCH). IRO keeps the shift; pcode expansion (FUN_00511080) turns the low word into the constant 0, and the read of x
  is dead from then on. So x has a use during IRO and instruction selection, but not in the output. It leaves no trace
  only where the 0 meets a constant 0 that is there anyway: stored next to other zeros (`b4 = a`) or compared
  (`flag != LATE_ZERO(x)` for `flag != 0`). In an `add`, `orr`, `eor` or `sub` an `#0` operand stays visible.
* **Swapping two spill slots** [FM] (CardListMenu_Update): slots follow the numbers of the split-off base adds, which are
  given out block by block, backwards inside a block. A late-dead read of a field at self+0x2xxx *after* the load at
  self+0x3xxx in the same block numbers the 0x2000 base first. A read before that load gives the other order.
* **13 dead doubles are enough there** (13 to 33 work): the number only has to move the 100-pcode split to the right
  statement.
