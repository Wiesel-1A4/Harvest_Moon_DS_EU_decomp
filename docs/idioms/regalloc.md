# Register allocation and register order

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Symptom: every instruction matches but registers are swapped / callee-saved registers permuted. Tags
in brackets name the batch that found the idiom. See also addressing.md (index vs GameData pointer
registers), calls_args.md (argument registers), state_messages.md (message registers).

## How mwcc allocates registers (reverse-engineered from mwccarm.exe) [RA]

Coloring.c / InterferenceGraph.c / Registers.c of mwccarm 2.0/sp1p5, decompiled with Ghidra
(`powershell -File tools\ra\ghidra\run_mwcc.ps1` -> build/ra/mwcc_c/<va>.c, strings.txt,
callgraph.txt). The model below reproduces the dumped colouring order and every register of all
functions tried (the helper's 567 attempts in the 12 largest files, and the 3975-node
_ZN2vt10FieldScene10CallNativeEi draft including its spill round).

* **Pipeline** (CodeGen.c FUN_00471850): instruction selection -> pcode CSE / loop-invariant code
  motion -> copy coalescing (FUN_0050b610) -> peephole -> scheduling pass 1 -> stack expansion ->
  colouring FUN_00513ca0: repeat { build the interference graph + coalesce (FUN_0050b5e0),
  simplify (FUN_00513590), select (FUN_00513930); if a node got no register: insert spill code,
  retry } -> peephole -> scheduling pass 2. The graph is built on the **pass-1 order**
  (cc_nopost listing), the numbering comes from the **selection order** (cc_none listing).
* **Numbering** (= creation order): 0..15 are r0..r15 (precoloured); virtual registers start at 16:
  the parameters first (argument order); then every register-eligible object of the function's
  local list, which is built by prepending: first the front end's compiler temporaries (`@N` in
  the dump: CSE temps, induction variables, split definitions of a local - the **newest gets the
  lowest number**), then the named locals in **reverse declaration order** (the first declared
  local gets the highest local number); then the temporaries of instruction selection in
  selection order; then values created by back-end passes (the pcode CSE gives a global address
  used twice in a block a new vreg - `lda` of g_ToolAction in 0x020E58DC is v120 while its
  neighbours are v34..v41 - spill code, ...). One node per variable (no live-range splitting).
  Locals assigned once and used once are forward-substituted by the front end: they are
  temporaries created at the use, not variables; a named local assigned in several places keeps
  its own number for one definition only, the others become `@` temps. Node flag 0x40 marks
  values modified in a loop.
* **Interference**: per block, backwards from the live-out set; a def interferes with everything
  live after it except the source of a copy; values live across a call interfere with the real
  nodes r0-r3, r12, r14.
* **Coalescing** (FUN_0050ad60): a copy whose source and destination do not interfere is deleted
  and the two nodes merge into the **lower** number (a temp copied into a named local takes the
  local's number; a parameter that never crosses a call merges with r0..r3).
* **Simplify**: K = 14 (r0-r12, r14). Sweep the nodes in ascending number; a node whose current
  degree (neighbours still in the graph, real registers included) is < K is removed and pushed;
  sweeps repeat while one removed something. When stuck, the node with the smallest cost/degree is
  pushed (ties: the highest number) and the sweeps resume.
* **Select**: pop (last pushed first); a node takes the lowest-numbered register that no coloured
  neighbour holds among r0-r3, r12, r14 and the callee-saved registers opened so far; when there is
  none, the next callee-saved register (r4, r5, ... r11) is opened and it retries. So an opened r4
  beats r12/lr, and callee-saved registers are always opened in order.
* **Consequences**: colouring order = descending number (most recently created first: back-end
  values, then selection temporaries, then named locals (first declared first), then the front
  end's `@` temps (oldest first), then parameters), except nodes whose degree is still >= 14 at
  their turn in the first sweep - they are pushed later and coloured *before* everything else.
  That explains "first declared local = lowest callee-saved register" (highest local number),
  temps kept across calls taking r4 before the named locals ([BD], [SC]), and `this` (number 16,
  degree in the hundreds in a huge function): it is pushed in the first sweep in which its degree
  drops below 14, and nodes with higher numbers still alive then (the last high-pressure case) are
  pushed after it and take r4.. first (_ZN2vt10FieldScene10CallNativeEi: three values of one case, `this` r7).
  [NS] There the cure was not a spill or creation-order trick: writing the missing case 0xEF (one
  more high-pressure loop block) put `this` in r4 at once, and with the frame laid out like the ROM's
  (stack_frames.md [NS]) the spills of 0x33/0x34 came out as in the ROM by themselves. In a huge
  function, finish every block and the frame first; register differences of single cases usually
  follow.
  Turning a named local into a spelled-out expression (a CSE `@` temp) moves it later in the
  colouring order; a named local moves it earlier (0x020D845C: dropping the named `base` 90.3 ->
  91.4 %).
* **Order of the front end's @ temps** (from the optimizer's own IR log: `python tools/ra/irolog.py`
  builds build/ra/cc_irolog, `probe.py x.cpp --cc=<abs>/build/ra/cc_irolog` writes x.log next to
  the source, `tools/ra/irotemps.py x.log FUNC` says which pass made each @N; ~1 MB per small
  function, use cut-down files). The @ counter only grows, so newer = higher @ = **lower** vreg:
  1. front-end temps, in source statement order, already there after IRO_BuildflowGraph: inline
     function results, `||` / `&&` / `?:` results, labels;
  2. loop-invariant hoists (IRO_MoveInvariantExpressions);
  3. IRO_CommonSubs: walking the blocks in list order, a temp is made at the *first redundant*
     occurrence of an expression (not its first computation); expressions that only become common
     after another replacement come later still;
  4. IRO_SplitLifetimes, after the whole pass loop: every further lifetime of a reassigned named
     variable gets a fresh temp (variables in order of their first definition, the later lifetimes
     of one variable in reverse order; the first lifetime keeps the named object). These are newer
     than all CSE temps.
  To make value A older than B, create it in an earlier phase or give it an earlier first redundant
  use; to make a value the newest, make it a later lifetime of a reused named variable. 0x020D845C
  MATCH: the `id` loop reuses the head loop's `u16 k` (moved to function scope), so the first/id
  value becomes a split-lifetime temp newer than the team*12 CSE temp, as the ROM's registers
  require (fresh `id`: an older CSE-phase temp). Coalescing keeps the lower number, so a split temp
  merged with an older temp takes the older number.
  5. **Ternary results are newest of all**: the result temp of a `?:` (also inside an inline such as
     `GetPixelX() { return unkA ? x >> 8 : Entity_GetPosConst(this)->x; }`) is created after the
     optimizer (it never appears in the IRO log), so it gets a lower number than every @ temp and
     named local and is coloured *later*. An if/else whose arms are single assignments is turned
     back into a ternary (IRO_DoECONDTransformations); **two statements in one arm** (`if (unkA) {
     ty = y; ty >>= 8; } else ty = Entity_GetPosConst(this)->y;`) keep it a named variable - same
     code, older node. 0x020D1F68 MATCH (ty before the `||` flag temps), 0x020E3664 MATCH (cx/cy
     written that way plus declarations `tool, px, py, cx, cy, dir`). Large TUs: empty the other
     functions' bodies (tools/ra/cutdown.py) to get a manageable IRO log.
* **A parameter in the ROM's first callee-saved register = a liveness problem** [RA]: `self` /
  `scene` have the lowest numbers, so they are coloured first only when they are pushed *last*,
  i.e. their degree must still be >= 14 when the other long-lived values leave the graph.
  `tools/ra/trace.py X.bin FUNC ATTEMPT` shows the end of simplify: if the parameter is removed in
  the same final sweep as the locals (ascending order, so it goes first and is coloured last), no
  creation-order trick helps - one more value must be live with it in the last high-pressure
  block (0x020FCF10: model reproduces the ROM only with self numbered above the locals; all 720
  declaration orders of its locals: 0 hits). Same signature in 0x020DE400 and func_021192d0.
* **PCode dump**: `probe.py ... --dump --pcode` (or `--who v37,v38`) prints the function's
  instructions at colouring time with `vN(rM)` operands, the compiler's own opcode names (table at
  0x5e774c of mwccarm.exe: `iADD`, `ldr%s`, `_mov%s` ...), `@obj` stack/global operands and block
  labels - the way to map a node number to the value it holds.
* **Tools** (tools/ra/): `probe.py FILE.cpp [FUNC] [--cc=DIR] [--dump [--nbrs] --keep=X.bin]`
  compiles a test file and prints the disassembly; `patch_ra.py` builds build/ra/cc_dump, a
  compiler that appends the colouring of every function (nodes in colouring order, numbers,
  neighbours, costs, local names) to ra_dump.bin; `dump.py` prints it; `sim.py X.bin FUNC
  [--move vA=N] [--drop vN] [--cut vA-vB]` re-runs simplify + select on the dumped graph (it
  checks the model first) and shows which registers change if a value were created elsewhere, did
  not exist or did not interfere. `draft.py SRC ADDR OUT` writes a copy with a function's `#if 0`
  draft switched on (for fmatch --as / probe). Workflow: dump the draft, find the differing values
  (registers + neighbours), let sim.py tell which creation order gives the ROM's registers, then
  look for a source form that creates the values in that order.
* **Volatile named local to fix a creation order** [RA]: `u8 t = *(volatile u8 *)&self->timer;
  u8 full = tbl[self->level]; if (t == full)` creates the timer load at its own statement (a
  volatile read is not forward-substituted), i.e. before the table address; the plain forms
  (`self->timer == full`, a plain `t` local, assignment in the condition) all create the table
  address first. 0x020E58DC 93.4 -> 96.0 %, 0x020E5B38 98.4 -> 99.1 %; 0x020D7C98 MATCH with
  `int u = *(volatile s8 *)&job->unk4;` before `int i = (s16)(job->team * 12);` (declared first;
  after `i` it changes nothing); 0x0203B2D4 MATCH with `u16 chr = self->baseChr + 0x294; int lang =
  *(volatile u8 *)&g_GameData->language;` (here declared second: chr r4 / lang r5 across a call -
  the volatile read pins lang's creation *after* chr's). Try it whenever two values near each other
  have swapped registers (scratch or callee-saved): the lower register belongs to the value
  coloured first = created last; a volatile read in a named local fixes where its load is created.
  The volatile load itself is not moved by the scheduler relative to other memory accesses, so
  check the schedule too.
* **Placing a value's creation point with a local** [RA]: "named locals in reverse declaration
  order" holds only for real variables. A local assigned *once* but used twice is not
  forward-substituted, yet gets no node of its own (its named node stays empty, degree 0): its
  value is the selection temp created **at its definition**. So where you define it decides when
  the value is created. A redundant second store with a *different* cast keeps the local alive and
  costs no code (the front end drops the duplicate store; two identical stores are CSE'd and bring
  back a u16 truncation; any non-store second use - `if (tm) {}`, `(void)tm`, `tm += 0` - is
  substituted away): 0x020E58DC / 0x020E5B38 MATCH with `g_ToolAction.y = self->y; int tm = full -
  0x22; self->shake.amount = 0x20; self->shake.timer = tm; self->shake.timer = (s16)tm;` (the
  subtraction is created before the 0x20 constant but still scheduled after it). Constants never
  get a back-end vreg (a second `0x20` in the block reuses the first), and the scheduler never
  reorders stores, so the store order of the source stays fixed.

* **Stack parameter read first** [N2]: a compare of an incoming *stack* parameter with a loaded
  field (`if (map != GameData_FBC()->map)`) always creates the field load first and the parameter
  load last (both operand orders, `m` local before/after, CSE'd second read, `(int)(u32)map`, `map &
  -1`, `-(-map)` - all folded). `int mp = *(volatile int *)&map;` as its own statement right before
  `m = GameData_FBC()->map;` creates the parameter load first: 0x0210F530 MATCH (the ROM's map r4 /
  m r0). It did not help the entry-order case 0x0212E99C (stack-parameter load vs the r1-r3 copies).
* **A parameter copied into a first-declared local is not renumbered** [N2]: `T *s = self;` used
  everywhere instead of `self` is copy-propagated away (the dump still shows `[self]` v16), so it
  cannot make a parameter's creation order later (0x020FCF10).
* **Repeated expression instead of a named local; non-const `gd` assigned in the block** [N2]
  (0x020647E8, helper MS): the ROM rotation sel r4 / gd r6 / name r7 (ROM r7 / r4 / r6) needed `gd`
  numbered below the name values (`sim.py --move v30=69`). `strcmp(tbl[sel].name, a)` written at
  every use (no `name` local: the repeated expression becomes front-end CSE temps, older than block
  locals or split lifetimes) plus `GameData *gd;` declared at the function top after `s8 sel;` and
  assigned `gd = g_GameData;` in the block (not `GameData *const gd = ...`): MATCH, together with the
  message-10 form of state_messages.md [N2]. `*const gd` with the expression names: 81.1 %.
* **`sim.py --add vA-vB`** [N2]: adds an interference edge (vB may be a real register) - "what if vA
  were live where vB is". 0x0210C148: `--add v56-v92 --add v56-v91 --add v56-v58` (held.id live
  through the following `unk63C` test block) gives the ROM's registers (unsolved.md).

* **A function-level flag used in several big branches is coloured before the parameters** [GD]
  (0x02012BA8 MATCH): ROM ret r4 / scene r5 / self r6, ours ret r4 / sel r5 / scene r6 / self r7.
  `trace.py` showed the one `BOOL sel` (interfering with all six language blocks) still at degree >=
  14 in sweep 2, so it was pushed late and coloured first; `sim.py --move v511=900` gave the ROM.
  Declaring `BOOL sel = FALSE;` inside the per-language macro (one block local per branch) fixed every
  remaining register.
* **A back-end address created too early** [GI] (0x0205C660 draft): the shared `self + sel * 4 +
  0x3000` (base of three `ldr [rX, #0x528]` of `ids[sel]`, v2602) must take r1 and the g_GameData
  literal / the price increment r2; `sim.py --move v2602=2605` (created after the division's magic
  constant v2603 and the umull v2604) gives exactly the ROM's registers. The large-offset split
  vregs are numbered before the division expansion's in our compile; no source form found yet.
  **Solved [FIN]** (helper FC): back-end vregs (large-offset adds, a division's ldconst/umull, an
  `mla` constant) are created walking each block *backwards* in instruction-selection order, so the
  value selected first gets the highest number. Operand order, `tenth`/`inc` locals and reassigned
  locals change nothing; a volatile named local pins its load to its own, earlier-selected statement:
  `{ int id = *(volatile int *)&self->ids[sel]; price += price / 10 * CE_VarR(id); }` - the whole
  price block as in the ROM (the RunScript calls still reload `ids[sel]` through the shared address).
* Card table [FIN] (0x02058C04): target/cur/n in the wrong registers = reuse the `found`
  variable for the chosen card (`found = history[idx]` / `found = Rand_UpTo(13)`): its second
  lifetime is the newest split temp (target r2 / cur r0 / n r1); the rank loops want the rank computed
  in place in named locals (no inline), declared `rank, i, j, r2` after `found, idx, cur, n`.

* **[PU2] Player_Update's global registers** (sim.py on the whole 32 KB function):
  - uninitialised locals of the cases are live from function entry and decide the head's registers
    (dir r6 / anim r5 / `t` r4): the per-case position locals (case 0's two `x, y` blocks, case 1's
    `fx, fy`, case 3's `tx`/`ty`) are **one function-scope `s32 x; s32 y;`** (case 3's `ty` is `x`!) and
    case 0's first `side` is function scope, declared `int dir; s8 side; int action; int anim; s32 x;
    s32 y; BOOL t;` (all orders scripted: only dir/side first, then anim, x, y give the ROM);
  - case 15's loop: a `GameData *gd` local set in the condition (`(gd = g_GameData)->unkFBC`, used as
    `&gd->shipment` in the body) and the Item template copied through a non-const cast
    (`*(Item *)&s_EmptyItem`): the front end then does not hoist the template's field loads (they
    become back-end values numbered above `dir`, as the ROM needs);
  - case 14: `int m; int dm; s16 cm; u32 count; int rank; int fish; int f;` declared first and
    assigned later, `dm = (s16)(...)` an int: a plain `s16 dm = ...` merges into a conversion CSE temp
    whose number no declaration order moves (the reason dm/fish stayed swapped).
* **`x + big constant` used twice, the low part kept in a register = a local** [PU2] (Player_Update
  case 14): ROM `add fp, fish, #5; add r0, fp, #0xe00; bl GameFlag_Test; ... add r0, fp, #0xe00; bl
  GameFlag_Set` - mwcc keeps the CSE'd `fish + 0xe05` as base + split offset. `GameFlag_Test(fish +
  0xe05)` / `GameFlag_Set(fish + 0xe05)` spelled out recompute both halves; `int f;` assigned in the
  condition (`count >= N && (f = fish + 0xe05, !GameFlag_Test(f))`, then `GameFlag_Set(f)`) gives the
  ROM (and moves the spills there).

## Declaration order

* **A ternary-inline result must be older than the loop counter** [PU] (0x02109774 MATCH, was 70 %): a
  u16 loop counter living across calls got r10 instead of r4 because `GetMap()` (a `?:` inline) made
  the newest temp. Fix: a named `int map;` set by an if/else with two statements in one arm (`EntityPos
  *p = Entity_GetPosConst(e); map = p->map;`), declared after `u32 w; u32 h;` at the top of the loop
  body. Found with `sim.py --move` (a brute-force search over the moves).

* `-O4,p` allocates in declaration/first-use order: declare locals at the top in the order their
  registers are used.
* Loop counters vs accumulators: declaring the counter first (`int id; int n = 0; for (id = ...`)
  swaps their callee-saved registers [M]. Explicit countdown loops (`for (k = 12; k > 0; k--)`): the
  declaration order of `i`/`k` picks their registers [Y]. Register order of loop locals follows
  declaration order (`int dx; int dy;` before `bestDy/best/id`, 0x02109BC4) [AE]. Declaring `x, y`
  before `px, py` gave the ROM's register order in 0x020FA33C [BC].
* Two counters stepped together: declaration order `int f; int script;` picks the registers, the init
  order in the `for` header the `mov` order (0x02113DD0) [AD].
* Bresenham line helpers matched with `int err; int dx; int dy; int sx = 1; int sy = 1;` declared
  first (loop counters spill to the stack) [S].
* An uninitialised local declared between two call-result locals can fix the callee-saved order [Q].
* Uninitialised variables reaching an unreachable switch default are live from function entry and take
  callee-saved registers - declaring them at the top fixed the giant 0x02115174 [AD].
* A value kept across calls that must get a *later* register: declare it *after* the other locals at
  the top and assign it at its first use (0x020733E0: the money redraw's `g_VramFreeOffset >> 5` kept in r8
  is `int idx; s8 sel; u32 chr;` with chr last; declared first, or as the const global written twice,
  it gets r4) [U].
* A named pointer local gets its callee-saved register in declaration order; the compiler temp for an
  array base always takes the first one [BD]. Declaring `u16 *pal;` first and assigning it separately
  mattered in the palette blends (loops_arith.md) [BD].
* `MapRect *const end = Field_RectsEnd(map);` put `end` into the ROM's register where every plain
  declaration order failed (0x020B4054/0x020B4814) [V].
* A GameData pointer local that came out in the wrong callee-saved register (r5 instead of r4, swapped
  with a value local) matched as `GameData *const gd = g_GameData;` (0x021226C8) [BD].
* A function-level `u8 i` shared by several loops vs loop-local `for (u8 i ...)` swaps the callee-saved
  registers of the counter and the element pointer [BC]. Function-scope locals (not block-local) for
  macro-repeated loops [AB].
* Two consecutive loops whose second counter is never initialised in the ROM (`mov r9, r0` copies
  the first loop's 0 before it, and the second loop starts with `cmp r9, #0xc`) share **one**
  counter variable: `int i;` at the top, `for (i = 0; i < 0x33; i++) ...; for (i = 0; i < 0x54;
  i++) ...` fixed the r8/r9 swap of counter and element pointer in 0x020A30A0 (loop-local `i` / `j`,
  or `int i; int j;` at the top, keep it; `u32` / `s16` counters are worse) [CD].
* **Declared before, assigned after** [XN]: two s8 loads (`job->maps[job->unk4]` and `job->team * 12`)
  where the ROM gives the first-loaded value the lower register: `int map; int i = job->team * 12; map
  = job->maps[job->unk4];` (map *declared* before i, *assigned* after it; also `job->unk1E = map =
  ...`). Declaring and assigning map first, or declaring i first, keeps the swap (0x020D82F0 matched,
  0x020D845C tail). Separating declaration and assignment is worth a try whenever every declaration
  order of two locals fails.
* A call result the ROM keeps unextended (`mov r5, r0` after `bl`) and later bumps with `add; lsl; asr`
  in the same register is an `int` written `res = (s8)(res + 1)`; an `s8 res` extends after the call
  (0x020D845C draft) [XN].
* Finding the block that decides a `self` register [XN]: compile cut-down bodies and read only the
  `mov rX, r0` copy of self (replace
  one block at a time with nothing and fmatch). In 0x020FCF10 self only moves to the ROM's r4 when the
  final walk/collision block (8 callee-saved values live at once) is removed.
* `list[n] = i; n++;` vs `list[n++] = i` swaps two callee-saved registers [X]. `out[m++] = in[k]` style
  copies can fix address-order differences.
* A local initialised *before* a call lives in a callee-saved register: `int r = -1;` written after the
  `Pop()` kept the map_param result in r1 [BA].
* A fresh local per `self->job` reload (instead of reassigning one variable) fixed 0x020D7944 [Y];
  wrapping a loop in an inline helper moved `self` from r8 to r4 (0x020D8EC8) [Y].
* In an `inline` function the *declaration* order of its locals (not the order of assignment) decides
  which inlined copy gets which register (see libraries.md, MakeWaveData).
* `int n = count >= 12 ? 12 : count;` and `int n = count; if (n >= 12) n = 12;` give the same
  instructions but different callee-saved order (the ternary's value is created later: loop counter r6,
  induction variable r7, bound r8 as in the ROM) (0x020102FC) [EB].
* `int tile = col * 2 + row * 0x3C;` vs `row * 0x3C + col * 2`: same code, the operand order picks the
  scratch registers of the multiply (0x02023AE4) [EB].

* **Loop-hoisted bases vs `self`** [SC] (measurements on the shop goods loop): mwcc colours a
  loop-invariant address it hoists (`self->icons`, `self + 0x54` partial sums) *before* the named
  counters only while `self` is spilled; once `self` is live in a callee-saved register across the
  code before the loop, the hoisted base gets the last free register and the named locals follow
  declaration order. ROM loops with "bases first, counters, entry pointer, outer counter last" and
  `self` in a register (0x02081078, 0x02074B74): solved in [SH] below.
* `smulbb` vs `mul` for `u8 i * 0x18` is decided by the value range (an `and #0xff` of i just
  before), not by the declared type: casts, `int`/`u32` counters with `(u8)` / `& 0xff` increments
  all keep `smulbb` [SC].

* **The shop goods-list loop, solved with the allocator model** [SH] (0x0207C708, 0x02077B48 MATCH,
  0x02081078 98.8 %). The loop nodes are stuck in
  simplify (degree >= 14) until one is pushed by cost/degree, then the rest go in one ascending
  sweep - so the ROM order "icons base, y, icon, n, icon*0x1c, entry, self, i" means: (1) the
  hoisted icons base has the highest number and is *not* the stuck pick, the counter `i` (cost 40)
  is; (2) the entry pointer is numbered *below* the `icon*0x1c` CSE temp. `sim.py --cost vN=C`
  (new option) shows it: with the base's cost 33 (two uses) it is the cheapest node and is pushed
  first = coloured last. Source facts:
  - the base gets its third use (cost 49) only when `&icons[k].pos` is computed as base + k*0x1c + 4
    (the ROM's SetVisible argument) and `base + k` is *not* CSE'd between the three calls. That is
    the real-class constructor (cpp_classes.md [SC]) with the icon array a member stand-in that has
    a user-declared **empty destructor** (`struct ShopIcons4B { IconRaw icons[17]; ~ShopIcons4B() {}
    ShopIcons4B() { __cxa_vec_ctor(...); } };`), the three calls through the member
    (`(IconSpriteView *)&icons.icons[icon]`, `->SetVisible(1)`) and the field stores through
    `S->icons[icon]` (S = the old C struct view of `this`). Without the destructor, in a C function,
    or with a cast view, mwcc shares `&icons[k]` (extra spill slot). Put the destructor on the
    member, not on the element type (that emits a weak element D1 fmatch warns about).
  - the entry is no named pointer (a named local is numbered above every @ temp) but the spelled-out
    `table[i].field`: a CSE temp created after the `icon*0x1c` one. The table must be declared
    **non-const** (`extern ShopEntry data_...[]`), or its field loads are CSE'd across the calls (the
    ROM reloads `e->icon.id` after the Print).
  - a u8 counter whose `(int)` conversion is used twice gets merged into that CSE temp (`typcon(y)`,
    low number, coloured late): `int y` with `y = (u8)(y + 2)` updates keeps it a named node
    (0x02074B74 MATCH). H1 (0x44): spill slots are assigned in node order, a value that must get the
    lowest slot is better a CSE temp (`(g_VramFreeOffset >> 5)` spelled twice of a const global) than a
    named `chr`. H2 (0x42/0x43/0x4A): with chr, n and i spilled to sp+8/+0xc/+0x10, declare `u8 y, i,
    icon, n;` and then `u32 chr;` at the top of the body (assigned later), and zero the counters in
    the order of the ROM's zero stores.
* **A scratch-register rotation in front of a call can be a wrong argument** [DR]: 0x0212EAF4 (98.0 %
  for two rounds, ~100 store-order / inline / zero-local forms) had self+0x3400 / zero / self+0x1000
  / -1 in r2/r0/r1/r3 instead of the ROM's r1/r3/r0/r2 before `bl CharaGfx_Get`; the ROM's last
  instruction before the call is `mov r0, #2; strh r0, [r1, #0x1a]` - r0 is the argument. The draft
  called `CharaGfx_Get(0)` (as in case 7), so the zero was forced into r0; `CharaGfx_Get(2)`
  matched at once. Before fighting the allocator, write down what r0..r3 hold at every `bl` of the
  differing block in the ROM.
* **Colouring order** [DR] (helper analysis with cut-down test functions, 0x020E5B38 / 0x020D845C):
  mwcc colours the most recently created virtual register first, each getting the lowest free
  register (r0, r1, r2, r3, ip, lr, then callee-saved); named locals and long-lived values are
  coloured late, per-block literal reloads early. So which of two scratch values gets the lower
  register follows the instruction-selection order (cc_none listing), not the schedule: when cc_none
  already shows the ROM's instructions with swapped registers, the scheduler tools cannot help -
  only a different IR creation order can (incomplete: a named `team` local in 0x020D845C was coloured
  early - explained by [RA]: named locals are numbered above the front end's `@` temps). Selection order is canonical: assignments inside a condition are hoisted ahead of the
  compare, single-use locals and inline parameters are substituted at their use.
* **A counter in the first callee-saved register, before the parameters = an inline's result** [MID]
  (0x0203AD54 MATCH): the ROM coloured the helper count (r4) before self/x/y (r7/r6/r5); as a named
  local (any declaration position) it came after them. `sim.py --move vN=19.5` (numbered among the
  newest front-end temps, below every named local) gave the ROM; the source form is the count loop as
  an inline function `static inline int CountInRange(const int *ids, int n, const int &lo, const int
  &hi)` whose result is assigned to the local - `const int &` so that lo/hi are loaded at the loop like
  the ROM (by value they are copied before the call). Reusing a dead parameter (`msg = 0; ... msg++`)
  also gave the right colours but adds a copy of the incoming register.
* **A value kept in a callee-saved register for a later use = a named local** [MID] (0x0203A9E0 MATCH):
  `int y2 = y + 3;` used by two calls (ROM: `add r4, r5, #3` once, `stm sp, {r4, r5}` with the
  format in r5); `y += 3` and the repeated `y + 3` let mwcc keep y and recompute.

## Callee-saved permutations

* Solved by generating all declaration orders with a script (`int i;` and `AnimalRec *rec;` declared at
  the top, FarmAnimal_ListSelectAt) and feeding them to tools/variants.py [AC].
* Repeated field reads in 0x020A7A30 matched further by permuting the read order of the bitfields
  (scripted permutations + variants.py: 94.7% -> 99.5%) [V]; the last swap went away with `u8`
  locals for the bit values (scheduling.md "Local types") [NM].
* Open cases: unsolved.md (0x020B4394, 0x020B2974, 0x020FCF10, 0x02074B74, the `this` register of
  _ZN2vt10FieldScene10CallNativeEi).

## Breaking or forcing CSE

* An array element used in a computation and then reloaded for the call arguments (`ldr r3, [r1,
  #0x528]` again in each branch, address register shared): the computation read it through an inline
  taking `const int &` (or `const int *`): `price += price / 10 * CE_VarR(self->ids[sel]);` with
  `CE_VarR(const int &id) { return g_GameData->animals[id - 0x37].unk4_9; }`, then `self->ids[sel]`
  in the calls (0x0205C660 draft; a volatile read of the argument gives the same) [GI].

* A field read twice where mwcc would CSE it (`if (x < 2) { if (++x >= 2) ...` reloading `x`): read the
  second time through `*(volatile u8 *)&self->x` (0x0202818C). A byte field read twice where mwcc
  reuses the first read (`unkA` before the inline `GetMap()`): first read through
  `*(volatile u8 *)&self->unkA` [X].
* Reads through a `const T *c = m;` alias are not CSE'd with later reads through `m` (the ROM's reloads
  in the mover step 0x020C0BDC); cheaper than volatile casts [AB].
* The ROM recomputing `scene + 0x35C8` for a second call needed two different spellings
  (`(u8 *)scene + 0x35c8`, then `&((u8 *)scene)[0x35c8]`); the same spelling twice is CSE'd [U].
  Same trick for a record index: `pets->Six((u32)id - 0x34)` (addressing.md, 0x020FA504) [BC].
* mwcc forwards stored values (`self->f = x; if (self->f == 6)` gives the `and #0xff` copy).
* A stamp field read once and kept in a callee-saved register across the clock calls got the ROM's
  (lower) register only when read again *inside* the validity test (`if (d.days != 0xffff) { u16 days =
  d.days; ... }`) [BA].
* `x = a; if (..) {..}` vs computing `x` after the `if` decides whether a loaded value is coalesced with
  a variable (seen in 1.2, libraries.md).
* A call duplicated into both arms of a test (0x020E7388's default case: `if (charge <= 4) { if (unk2
  == 0) return; f(self->item, ...); } else { ... f(self->item, ...); }`) reloads `self->item` in each
  arm in the ROM only with `*(volatile int *)&self->item` in both calls; plain reads keep the entry
  test's load in a register, which also moves the entry load from r2 to r3 [CT].
* **An entry test value kept alive across the whole function** [XL]: `if (self->item == 0x35) {...}`
  at the top and a later `f(self, self->item, ...)` with no store in between (a switch default) makes
  mwcc keep the loaded `item` in a low scratch register through every path, shifting all other
  temporaries one register up (level r2 instead of r1, switch value r3 instead of r2). The ROM
  reloads it: `f(self, *(volatile int *)&self->item, ...)` in the late call (0x020E5B38, 84 -> 98 %).
  Symptom: a whole function's scratch registers off by one where nothing visible occupies the lower one.
* Index arithmetic of an inline parameter is folded (`Rec(i + 0xb3)` with `[id - 0xb3]` gives `[i]`);
  the ROM's `add r3, i, #0xb3; sub r0, r3, #0xb3` came back with a cast index `[(u32)(id - 0xb3)]`
  and a `u16` parameter (0x020E104C draft, unsolved.md) [CT].

## Bit tests, self-ternaries and spilled constants [CD]

Worked out on the console colour counters 0x02089800 / 0x02092B58 (matched):
* **Repeated bit tests as expressions, not named BOOLs**: six `int bN = f & bit;` locals got r1..r6
  in order; writing every test as the expression `(f & bit)` (head, masks and if-chains alike)
  gives the CSE'd values the ROM's non-sequential registers (r2, r4, r6, r3, r5, r1 for bits
  1..0x20). Try it whenever named condition locals come out in r1, r2, r3... and the ROM's order
  looks scrambled.
* **`ldr rX, [sp, #k]` before each of several stores of the same zero** (`str r2, [sp, #0x38];
  str r2, [cnt0]; ldr r2, [sp, #0x38]; str r2, [cnt1]; ...`): the stored variable is a spilled
  local whose constant is *not* propagated because its next assignment is a self-ternary: `v1 = 0;
  cnt[0..5] = v1; v1 = (f & 1) ? 1 : v1;`. `if (f & 1) v1 = 1;` (or `|=`, `+=`) propagates the 0 into
  the stores; volatile reloads too often, an address-taken local (`int *p = &v1` used later)
  reloads like the ROM but sits at the top of the frame.
* **Spill slots in declaration order**: fifteen values that are always spilled got contiguous slots
  in declaration order (v1 highest, at the bottom of the frame below the other spills) only as
  ternaries `vN = cond ? N : 0`; `if (c) vN = N; else vN = 0;` scatters them. Loop counters
  declared at the top (`s16 x, k, y;`, order matters: k before x swapped their slots) also get
  their slots in declaration order.
* Pointer setup before a field load (`u32 *dst = ...; u32 *src = ...; int f = self->flags;`) put
  `self + 0xD000` / `self + 0xB4` in the ROM's r4 / r3.
* If/else polarity of an arm chain is visible only once the registers align: the last pair of each
  mask chain was `if (f & bit) A else B`, not `if (!b) B else A` (the draft's adiff hid it).

## Scratch registers from the expression form [CT]

* `(u32)(pal << 28) >> 16` instead of `(u16)(pal << 12)` (both `lsl #28` + `orr ..., lsr #16`) swapped
  the scratch registers of the palette value and a virtual-call vtable load in a loop (r2/r3,
  0x02037060, 91 % -> 100 %).

## Const views for CSE across calls [W]

`Recipe_ResetAll` / `Recipe_Learn` (recipe book) build a BitRef on `&gd->recipes.known` and use
`&gd->recipes` again after the BitRef scope, kept in a callee-saved register allocated *after* the
BitRef temporaries. That is `namespace constgd { extern "C" GameData *const g_GameData; }`, the
BitRef made from `&constgd::g_GameData->recipes.known` and `RecipeBook *book =
&constgd::g_GameData->recipes;` declared after the BitRef block (CSE'd with the first address, but
the variable is created later); a `book` local computed up front takes the first callee-saved register.
A file-level `const` broke other functions of the file (they reload the global), hence the view
(globals_data.md "Per-function views").

## Locals with two or more uses / constants

* mwcc forward-substitutes a local that is assigned once and used once (folded into its use), but keeps
  a local with two or more uses as a variable; its virtual register is then created earlier, and mwcc
  colours virtual registers in creation order. "Constant materialised too early = local with 2+ uses"
  (worked out for StateMachine_PostText, state_messages.md).
* A constant 1 kept in one register for stores, message bytes and the return value is the plain literal
  `1` everywhere (only an `and rX, rY, #0xff` copy needs an `int one = 1;` local) [W].
* A constant kept in a callee-saved register and copied with `and rX, rY, #0xff` (`mov r4, #1 ... moveq
  r6, r4 ... and r11, r4, #0xff; strb r11` in a loop): mwcc propagates a local assigned once (`int one =
  1`, `u8 p = one` and an inline with a `u8` parameter all fold to `#1`); a *second* assignment of the
  same constant stops the propagation: `int prio = 1; if (c) { self->unk1D = 2; prio = 1; anim = prio;
  } ... self->unk1D = prio;` (0x020D545C [FA]; matched [XN] with the inverted test, control_flow.md
  "Order of the instructions inside one predicated block").
* **The "first-frame" test** [R, solved in U]: batch R found `active = 1; if (!started) { started = 1;
  return 0; }` allocating the constant/loaded byte to r1/r2 the other way round (0x020733E0, 0x0207A270);
  solved: the next call is `TextWindow_Update(&window, 1)`. In full: `self->active = 1; if (!self->started) { self->started = 1;
  return 0; }` allocates the constant 1 to r1 (and the loaded byte to r2) when the next call is
  `TextWindow_Update(&self->window, 1)` - its second argument reuses the 1 already in r1, so look at the call
  after a block when a constant lands in an unexpected argument register (the ROM shows no `mov r1, #1`
  before `bl TextWindow_Update`; with `mov r1, #0` it is `(window, 0)` and the constant goes to r2). That
  matched 0x020733E0, 0x0207A270, 0x02081760 and 0x020808BC.
* When the branches of a language chain repeat the same computation (date math, `day + 1 >= 10 ? "%2d"
  : "%d"`), write every branch the same way: one branch in another form changes the registers of all of
  them (0x02042650) [N].

## Huge functions

* `this` in a huge switch: clues and status in switches.md ("_ZN2vt10FieldScene10CallNativeEi").
* In a graph-colouring allocator a huge-degree value gets r4 only if it is simplified last; more
  simultaneously live values than the original push it early [BF, switches.md].
* **Parameters behind locals** [BG] (0x0203FD50 draft): ROM row r4, chr r5, type r6, self r7, c2 r8,
  c0 r9; every natural declaration order gave the parameters r4/r5. tools/variants.py over all orders
  of the locals declared at the function top found it once the ROM's shared r5 was one variable
  (`chr` reused for the second name row and every later text row): `int row; u16 chr; u16 c2; u16 c0;`.
* **Locals live across the whole function first** [MID] (helper MID-B: 0x020B2144, 0x020F37EC, 0x020F4BAC
  MATCH): when the first callee-saved registers are off, declare the locals that live through the whole
  function first, in the reverse of the ROM's register order.
* **A loop counter reused as a size** [MID] (0x020B4394 MATCH): reuse the same named local instead of a new
  one.

## Round 13 notes [MID2]

* **Call result compared to a parameter: `cmp r0, kind` (ROM) vs `cmp kind, r0`** = the result in a named
  local first: `int k = Item_GetKindById(p->id); if (k != kind) continue;` (Inventory_FindKindSlot 0x020B8DFC
  MATCH; both operand orders, casts, `!(a == b)`, `- kind != 0` keep `cmp kind, r0`).
* **The second address of a record pair numbered too late** (sim.py: the `pos + i` of `.y` must be
  created before the `.x` load): a twice-assigned pointer `EntityPos *e = pos; e += i; ... pos[i].x ...
  e->y` (SpriteWork_WorkerJobProducts 0x020DBDF8 MATCH; `&pos[i]`, `pos + i` and named x/y temporaries keep the
  order). Same shape as [MID] addressing.md "`(gd + 0xFDC) + i * 8`".
* **Touch-loop width in the last callee-saved register**: `const u16 w = (... > 2 ? 1 : 2) * 0x70;`
  (0x02024D9C; ROM i r6, rect r7, hit r8, w r9).
* Quotient/ones and y swapped: declare `int ones;` before `y`, assign it after `tens` (0x020460E4);
  bank / loop counter swapped: `bank = holdTimer >= 2 ? 2 : 1;` (0x02028BB0); item loop: a named
  `int id = item.id;` with `int j;` declared before it (0x02044374); ROM y < 2x < x counters: explicit
  `for (x = 0, c = 0; ...; x++, c += 2)` with `y + c`, declared y, c, x (0x0200C1A0) [helpers MID2-A/B].
* **CSE of a load into a later call's argument** (ROM reloads `icon.id/variant` with `ldmib` for the
  call): read the test through `static inline int RbIconId(const int &id) { return id; }` (ShopMenu_RebuildList
  0x0206F8B8 MATCH).
* Open: a 5th (stack) parameter coloured last while the ROM gives it the first callee-saved register
  and loads it before the r1-r3 copies (Icon_Load 0x020189C8 / Icon_Load256 0x02018AB8 ~60 %, title
  TitleScene_LoadSpriteGfx 95.3 %): sim.py wants the parameter's node numbered after the first Pal_GetObj result
  (`--move v20=27.5`); named copies of the parameters, an early `mainScreen ? :` local: no change.
* **A stack parameter in the first callee-saved register** [FP] (0x020C8FD0 MATCH): the 5th parameter
  `y1` (ROM r4, loaded after `self->animals`) needs `int ymax; int i; FarmAnimalAny *an = self->animals;
  ymax = *(volatile int *)&y1;` (declared first, read after the element pointer); a plain copy is
  propagated, the volatile read declared and assigned first loads it before `an`. Two values used twice
  each in a compare chain (`ex`, `ey` in r2/r1): `int ex = v[1] >> 4;` (shift in the local) instead of
  `int ex = v[1];` + `ex >> 4` (the ROM still folds the shift into `cmp rX, rY, asr #4`).
* **A map from an inline ternary that must be coloured first** [FP] (0x020C9CB8 MATCH): `int map =
  self->GetMap();` is the ternary's result temp (newest, coloured late); `int map; if (self->unkA) { map =
  self->unkC; } else { const EntityPos *p = Entity_GetPosConst(self); map = p->map; }` (two statements in
  the else arm) keeps it a named variable and gives the ROM's kind/map r4, scene r5 (the [RA] rule 5).
* **One counter per case instead of one per function** [FP] (0x020CD85C draft): a function-scope `int k`
  used in two cases is one node live across the switch: it took a callee-saved register, so `pdir` was
  not spilled and the frame was 4 bytes short; declaring `int k;` inside each case (ROM: r11 in case 0,
  r10 in case 4) gives the ROM's frame and spills.

## Round 14 notes [PU3]

* **A value that must be numbered above the first local while its load stays where it is** [PU3]
  (Player_Update case 15 0x71DC: the Item template's id/variant/unk3 loads hoisted into the
  loop preheader got fp/r5 swapped). trace.py: at the stuck simplify point all three had cost 17 and the
  same degree, ties go to the highest node number, so the ROM needs id > variant > unk3; sim.py: any
  number above `dir` (the first declared local) works, any below breaks the function. Named locals
  declared in the case are numbered below `dir`, selection temps follow the load order. Fix: named
  locals at function scope declared *before* the first local (`s16 tid; s8 tvar; s8 tu3;` before `int
  dir = ...`; first declared = highest number), assigned in the loop from the non-const view before the
  call that blocks forward substitution (`tid = (*(Item *)&s_EmptyItem).id; ...` then the field
  stores); the back end still hoists the three loads in source order. Reversed declaration order: no
  fix; plain `s_EmptyItem.id`: the front end hoists into @ temps (289 lines off).
* **A frame slot holding a CSE'd member address** [CE2] (MusicPlayer_Construct 0x0204E20C
  draft, frame 0x50 -> 0x4C): `self + K` used by two distant calls was CSE'd and spilled; spell the
  uses differently (`&((IArray<u16> *)((u8 *)self + 0x1db0))->At(0)` for the MIi_CpuCopyFast
  destination, `&self->screen.arr.At(0)` for TextWindow_FillFrame).
* **Only `i * 32` as induction variable, the base re-added at each use** [CE2] (same draft): give every
  pointer argument a different spelling of `base + i * 32` (`(T *)((u8 *)&e[0].obj + i * 32)`,
  `(T *)&((u8 *)&e[0].obj)[i * 32]`, `... + (u32)i * 32`); one spelling twice is CSE'd into a pointer
  IV, and the `(u32)i` spelling still loses the IV in the third use (open).
* **Two accessor temporaries constructed before either call** [CE2] (CalendarState_Construct 0x02008D2C
  draft): pass both as `const T &` arguments of an inline helper (`CalFirstCol(GameClockObj(),
  GameClockObj())` returning `t->GetTime() / 36000 % 7 - (u32)d->GetDay() % 7`).
## Round 14 notes [TL]

* A loop counter that takes the higher callee-saved register because a value temp is coloured first:
  reuse the finished first loop's counter for the value (`i = list[j].valueA; ... i = list[j].valueB;`),
  which makes it a split lifetime, the newest temp (Cooking_AddExtraValues 0x0204B158).
* A re-read of a field right after its compare: `*(volatile int *)&self->selected != -1` in the
  compare (StorageMenu_PutIntoRucksack 0x0201EB64).
* A `u32` value passed to a `const int &` parameter gets a stack temporary while the variable stays in a
  register (0x02121E44).
* A member built through pointer locals (`f = &self->frame; a = &f->arr;`) keeps the base in a
  callee-saved register for its vptr stores (TextWindow_Construct 0x0202E334); arrays of a
  derived state as real struct members (an inline returning base + offset keeps that base live,
  0x02050E10).
* A named local's registers vs a selection temp (WindowMode2_BuildText 0x020233F4, open): the Size()
  result live across the Begin() call is a selection temp (v42) and is coloured before the named
  `base` (v25), so it takes r6 and base r7 (ROM r7 / r6); declaration orders, a reused `size`/`n`,
  inline Size/memset helpers, multi-def forms of `sz`: no change.

## Round 15 notes [DR3]

* **`int` loop counter used as an array index -> typcon @temp**: the IRO log shows `typcon(i)` as a CSE
  temp numbered after the other CSE temps; it carries the loop, so `i` gets the later callee-saved
  register. `long i` (same size, no typcon) gives the ROM's order (TouchFx_ParticlesSpawn 0x02098A00, 82.6 ->
  96.5 %; the rest was an inline `SetX8(spr, FxSM_Make32(x, 0))` taking the call result first).
* `add rD, sum, reloaded-spill` operand order: `int t2 = (a2 & ~0x3ff) + tile; oam[2] = t2 + prio;` (the
  one-expression form puts the reloaded `prio` first; SpriteMgr_AddCellOams 0x021259F8 draft).
* A frame object's address kept in a callee-saved register across a call (ROM `str r0, [r4, #8]; mov r0,
  r4` after `_Znam`): reach the object through a cast reference, `HeapU32Buf2 b2(n); HeapU32Buf &buf =
  *(HeapU32Buf *)&b2;` with the allocation as an inline on `buf`; a named object, a reference to it or a
  pointer local all fold to `sp` (BgChar_LoadSolid 0x0202598C).
* **The wrong value spilled** (the ROM keeps a CSE temp in a register and spills a parameter): compare
  cost/degree in the RA dump of the spill attempt, test with `sim.py --attempt 1 --cost vN=C`; moving a use
  of the spill candidate later (`u32 x1 = x + 1;` after the first `Set(x, ...)`) lowered x's cost by 2 and
  flipped the choice (TextRenderer_DrawFrameBox 0x0202DB34). A loop counter in two registers (`add rA, #1; ...; mov rB,
  rA`, rB used after the loop) is `u32 last = s; for (i = s; i < e; ) { f(last); last = ++i; } f(last);`.
  A script running every declaration order of the named locals through `sim.py --move` rules a
  declaration-order fix in or out before compiling permutations.
* Diagnostics: `sim.py --add vA-vB` finds the one interference edge that gives the ROM's colouring;
  `cc_press1` / `hmpatch live=K` reproducing the ROM registers means the ROM's block was in pass-1 pressure
  mode (Icon_Load 0x020189C8: K=10, so not a one-value effect - open).
## Round 15 UI [NU]

* Two tile loops in a row (HSprite_DaysScreenInit 0x02063D58): reassign the column variable (`col =
  0x13;`, its second definition becomes an @ temp) but give the second loop a new counter (`j`); a fresh
  `col2` or a reused `i` give other registers. Same for the team screen (col reused, new `j2`).
* One register per branch for the loop variables of an if/else (0x02060F7C): separate counter/column
  variables per branch (`k`/`x`, `k2`/`x2`); reusing one variable makes the second definitions @ temps.
* A field tested twice in one register but reloaded for a call argument (0x02060F7C): two locals,
  `kind0 = tbl[i].kind; if (kind0 != -1) { ...; kind = tbl[i].kind; f(kind); if (kind == 0) ... else
  if (kind0 == 2) ... }`.
* A list count assigned only inside the language branches but read after them is live from function
  entry and holds a callee-saved register for the whole function: leave it uninitialised like the ROM
  (0x02063D58).
* `self` one callee-saved register too high in a big update with many branch-assigned locals
  (StorageMenu_Update 0x0201CF64, draft): declare those locals up front in the right order (`second,
  dir, col, first, row`: 202 -> 70 adiff lines); splitting the expressions does nothing.
* Width and language kept in r8/r10 across each Data() call (BirthdayState_Construct 0x020059F4):
  read both before each call; reassign `lang` but give the second width read its own named local.
* `movs r0, rN` before a NULL test (SpriteWork_Init 0x020D6BD8): the test is on a reread copy that is
  the call argument: `self->workers[i] = w; p = self->workers[i]; if (p == NULL) { OS_Terminate();
  break; } SpriteWork_WorkerReset(p);`.
## Round 15 notes [NE]

Parameter / long-lived-local rotations solved this round. Common rule: when `sim.py --move` says a
value must be numbered elsewhere, but no declaration order does it, the ROM usually has **one more
node live in the last high-pressure block** (or one node numbered between two others). A parameter can
never become a newer node (every named copy is coalesced back into it), so add or move *other* nodes.

* **A loop counter reset in each branch = an extra split-lifetime node that keeps `self` coloured
  first** [NE] (pet updates 0x020F8C00, 0x020FAC64, 0x020FCF10 MATCH, helper PET2): ROM self r4, ours
  r9; trace.py had self leaving in the final ascending sweep with the case-0 locals. Writing `if (day) {
  i = 0; do {...} } else { i = 0; do {...} }` (the same `u8 i`) instead of one `i = 0;` before the `if`
  makes the second loop's `i` an IRO_SplitLifetimes temp: a new node interfering with self/map/x/y/sum/r
  (it shares i's register), so self keeps degree >= 14, is pushed last and coloured first. The post-RA
  head merge folds the two `mov #0` back into one (same code). Small register spots that came with it:
  `int md = Entity_GetPos(self)->dir; if (md != pd)` for the ROM's `cmp r0, r5`; a named `int k =
  self->id;` used in two tests; `*(volatile int *)&self->id` named reads.
* **A case-local declared at function scope between two long-lived locals** [NE] (farm K1 0x020CA050,
  K2 0x020CD85C MATCH, helpers K1/K2): K2's ROM px/py (r4/r5) above scene/self/hour/rec; px/py left
  simplify in the same final sweep as rec/hour. Case 0's `u8 i` declared at function scope right after
  `AnimalRec *rec = ...;` (before px/py; assigned only in case 0 - `i = b + ...`, case 4 keeps its own
  block-local `u8 i`) gets a node number between px and rec: still in the graph at px/py's turn, so
  their degree stays >= 14 and they are coloured first. `sim.py --move vI=N.5` finds the position (K2:
  `--move v87=93.5`); K1 needed `u8 r; u8 i;` right after `int hour;`.
* **A table pointer that must be coloured after a value derived from it** [NE] (HumanNpc_SelectSchedule
  0x020F3E60 MATCH, helper SS): ROM table r2 / CSE'd `table[0].route` r1, ours reversed (CSE makes the
  table temp first). A reused pointer local reassigned in the loop condition: `v = self->schedule->table;
  if (v == NULL) ...; for (j...) v[j]...; for (; (v = self->schedule->table)[i].route != NULL; i++)`, with
  `v` reassigned later as `&table[i]` - a split-lifetime temp, newest of all. In the same function: the
  first loop wants its own counter `j` (reusing `i` made a split temp with flag 0x80 "never spill" that
  could not be the stuck pick), and `i = 0; sel = 0;` before the loop instead of `sel = 0; for (i = 0;`
  (i was a copy of sel's spilled zero and inherited its flags).
* **A parameter coloured first because a short-lived CSE temp stays in the graph** [NE] (sprite jobs
  0x020DE400, 0x020DF568 MATCH): ROM scene r4 / self r5. The needed extra neighbour was the
  GameData CSE temp, live into the cases only if the switch head keeps base, `off`, `id` live: `int off =
  (id - 0x37) * 0x18; AnimalRec *animals = gd->animals; switch (((AnimalRec *)((u8 *)animals +
  off))->kind)` with the cases reading through `AnimalRec *b = &animals[id - 0x37];` (the ROM's `mul`,
  `ldr r1, [ip, r2]`, per-case `add r2, ip, r2`). A named head pointer or `gd->animals + off` hoists one
  add (4 bytes short) and keeps the old registers. Check with trace.py which short temps die before
  the last sweep, not only the named locals.
* Table-pointer ternary vs if/else [NE] (0x020DE400): `u8 t; if (self->id == 0x53) t = tblA[k]; else t =
  tblB[k];` instead of `(c ? tblA : tblB)[k]` - merged into one `ldrb` either way, but the scratch
  registers follow the ROM; an address-taken `s8 size` computed as `u8 t0` the same way, then `s8 size =
  t0;`. `int pid = *(volatile s16 *)&self->unk60;` before `Entity_SetMap(self, PosOf(pid)->map)` fixed
  the id/GameData r1/r2 swap ([RA] volatile named local).
* `int t = self->unk62;` passed to an `s16` parameter gives the ROM's `lsl/asr` re-extension of a
  reloaded field (0x020DF568).
## Round 16 UI [UX]

* **A u8 local replaced by a CSE'd `(int)x` temp** [UX] (HSprite_TeamScreenInit 0x02060F7C MATCH): the RA dump
  showed the named `u8 row` with degree 0 and its value in `@1603` = `typcon(row)` (IRO log, IRO_CommonSubs),
  so the spill got a temporary's slot (bottom of the spill area) instead of row's own home (top). Passing
  row to an int parameter is the conversion; a view of the callee with a `u8 y` parameter
  (`tmview::TextRenderer_Print(..., int x, u8 y, ...)`) needs none, the typcon temp disappears and row
  spills to its named home like in the ROM. Symptom: spill slots right except one value at the wrong end of
  the spill area, the named node of that local empty in `probe.py --dump`.
* Two values swapped right after a store pair (`self->enabled[i] = 0; row = row - 4;`, ROM address r1 /
  row-4 r2): swap the statements - the value selected later gets the higher number, is coloured first and
  takes the lower register (0x02060F7C).
* **Flags as `u8`, not BOOL** [UX] (Save_ReadSlotInfos 0x020B67EC MATCH, helper UXA): the ROM initialises
  `error` and the loop counters by reloading spilled locals instead of copying one shared constant temp:
  `u8 used0, used1, error, found, found2` (all five; three of them: 9 lines) - the narrow-local rule [NE].
* **Split-lifetime order follows the first definitions** [UX] (CalendarState_Construct 0x02008D2C draft): two
  loops reusing `off` and `py8` (second lifetimes = split temps) had off/py8 swapped; `i = 0; off = 0; py8 =
  0x3800; for (; i < 9; ...)` (off defined before py8) gives the ROM's registers (the split temps are made
  "in order of the variables' first definition").
* Declare-before / assign-after for a register pair [UX] (MapAreaView_Destroy 0x02004654 MATCH, helper UXB):
  `int v; S16Pos *pos = g_GameData->unk7818; v = self->unk1EB4 >> 8;` gives pos r5 / v r6 (sim.py had
  "pos created after v").
* `hi` as the CSE temp of `(u8)c` [UX] (WindowText_Expand 0x02022FBC MATCH, helper UXB): `char c; while ((c = *s)
  != 0) { u8 lo = s[1]; ... (u8)c ... }` with no `hi` local - the conversion temp is created between the
  `&title` hoist and lo's temp, as sim.py wanted (was 96.4 %).
* Name buffer CSE'd across a call: two spellings, `(u8 *)self + 0xC13C` and `&((u8 *)self)[0xC13C]`; a call
  argument re-read through `int s = *(volatile int *)&self->selected;` before the test; `row = cursor / 3;`
  before `col = cursor % 3;` for the product register (StorageMenu_Update 0x0201CF64 draft 6 lines, helper UXA).
* Two different chr/pal sizes swapped: declare them `u32` (StoreMenu61::StoreMenu61 draft, helper UXA).
* Stack rectangles whose addresses the ROM keeps in callee-saved registers (TextPrinter_DrawChar8 0x0202F56C
  draft, 99 -> 57 lines, helper UXB): build them as a second struct type and use them through cast
  references (`PrintRectB o0(...); PrintRect &o = *(PrintRect *)&o0;`, the BgChar_LoadSolid [DR3] form);
  `*(TileSeq *)&s0` as the GenerateR argument gave End()'s register.
* ShopState48::ShopState48 0x0206E630 (draft 41.7 %, helper UXA): `UiPos_SetVisible(&icons[icon].pos,
  1)` as a call instead of the inline fixed the frame (0x4C); `u8 icon` declared first.

## Round 16 notes [EX]

* **PenAt pixel test: reassigned shift local is selected first** [EX] (all 8 Console*Game*_PenAt, e.g.
  0x02097598, helper EXA): `s16 bit = x - (x & ~7); bit = bit << 2; s16 row = (y >> 3) << 8; s16 col = x &
  ~7; s16 line = y - (y & ~7); if ((chr[col + row + line] >> bit) & 0xf)`. The s16 locals make selection
  emit all three index operands before the two adds; the *reassignment* `bit = bit << 2` (not `bit <<= 2`,
  not an inline `(s16)(bit << 2)`) makes the shift chain selected first, so its `lsl #18` vreg is numbered
  highest, coloured first and gets r3 (`sim.py --move v56=70` on the cc_dump predicted it). This was a
  register-allocation difference, not pass 1: the pass-2 model with the ROM's registers turns our pass-1
  order into the ROM's. Loop twins (0x02092510, 0x02089148): `s16 c = x & ~7;` first, then the reassigned
  `b`, then `r`, `l` (scored over 104 declaration orders).
* **Callee-saved rotation when simplify gets stuck** [EX] (Field_TrySpawnBigCrop 0x020B2974, helper EXA):
  when trace.py shows a few nodes pushed only in the last sweep, the rotation of the callee-saved
  registers depends on where a local is numbered relative to those late nodes; find the number with
  `sim.py --move` (`v39=33.5`, x just below y) and move the declaration (`x` declared last, `cur` before
  `n`).
* **s16 named local -> int fixes a swap** [EX] (MapAreaView_Dtor 0x02004654 / DeletingDtor, helper EXB):
  an s16 value lives in a conversion selection temp numbered above the inline's pointer local and is
  coloured first; `int v;` declared before `pos` and assigned after it follows the declaration order.
* Known cures without a source form [EX]: Field_GrazeGrass 0x020B3BBC (`sim.py --move v29=21.5 --move
  v30=21.7`: bx/by must be front-end temps newer than @2310), SconMap_FlipStrip 0x020E4DDC (`--move
  v17=21.5`: `r` numbered between x and y), Prowler_Update 0x0211FB10 (permsim: py < px < the switch-head
  `self->save` temp < anim < map), PictureIcon_CopyRemapped (pal must be numbered below hi/lo, but it is the stack
  load's selection temp).
* **Stack-parameter entry order is a selection-order question** [EX] (helper EXA; TitleScene_LoadSpriteGfx 0x0212E99C,
  Icon_Load 0x020189C8): cc_none shows mwcc's parameter setup selects the r1-r3 copies first and the
  incoming stack-parameter load after them; pass 1 then only hoists loads the first call needs
  (`ldr r0, [self, #4]` for `_ZdaPv(self->data)`). The ROM's entries (`mov r8, r0; ldr r0, [r8, #4]; ldr r4,
  [sp, #0x80]; mov r7, r1; ...`, Icon_Load's stack load first of all) follow if the stack load were
  selected before the copies. Probes: a 5th parameter used only as a call argument is never given a
  register (re-read `[sp, #N]` at each use); one used by the *first* call is loaded right after the r0
  copy, before the r1-r3 copies. Tried on 0x0212E99C without change: the [FP] volatile-copy recipe
  (BOOL/int), a plain copy, a volatile read first, a self-assignment (1.1 %: parameter goes to memory).
  Scan of all entries (helper EXA): 42 functions load a stack
  parameter before some r1-r3 copy, 36 of them already C, in two groups: (a) the parameter is used at
  once (compare, address, argument of the first call: Field_FillAreaWithObjects, TextRenderer_PutTileChar,
  Map_PutPatchList, ...); (b) the entry block has no call and ends at a loop label - FarmAnimal_ListHearBellAt
  (`for (i < 28) FarmAnimal_ListGet(self, i)->vfunc6C(a, b, c, d);`): cc_none puts the load last, both
  scheduling passes hoist it first (0x020C8FD0 [FP] is the same group). Rule in 2.0/sp1p5: a
  register-allocated 5th parameter is loaded after the copies whenever the entry block contains the
  first call and it is not that call's argument (five probe shapes); the ROMs of 0x0212E99C and Icon_Load
  behave like group (b) although they call at once - shape still unknown (tscan T=2..12: no change).
* **`next = p + 4;` keeps p + 4 alive across a call** [EX] (UnwindStack draft): the ROM computes the pointer
  past an inline 4-byte read into its own register before the destructor call; `p += 4;` afterwards
  keeps p and adds later.
* **A flag computed before a call needs a redundant second assignment** [EX] (UnwindStack draft): `reg =
  action & 0x20; reg = (unsigned char)reg;` keeps `and r4, r7, #0x20` before the decoder call; a single
  assignment (also register/const/bool/u8/ternary/inline-argument forms) is forward-substituted into a
  `tst r7` after the call ([RA] "keep a local alive").
## Round 17 UI [VX]

* **Compare operand order decides whether a shifted CSE value lives in a register** [VX] (WholeMap_PlaceMarker
  0x0202D0C8 MATCH): ROM `cmp x, r3, lsl #3; lsl r4, r3, #3; ... sub r4, x, r4` (mapX * 8 computed once and kept
  for the subtraction) is `a->mapX * 8 <= x && x - a->mapX * 8 < ...`; `x >= a->mapX * 8` folds the shift into both
  uses (46.9 -> 82.7 %). Then the colouring order i r0 / y r1 / record r2: y written as a named variable
  (`if (p->unkA) { y = p->y; y >>= 8; } else y = Entity_GetPosConst(p)->y;` instead of the GetPixelY ternary,
  [RA] item 5) and the area loop's counter declared *before* y (`u32 i; int y; ... for (i = 0; ...)`: first
  declared = highest number = coloured first). Read the dump order (probe.py --dump) and place each value by
  its kind: ternary temps last, named locals by declaration order.
* **Second coalescing run** [VX] (decompiled 00471850.c): FUN_0050b610 runs twice before pass 1; the
  first (DAT_0063a0b4 = 1) merges only vreg-vreg copies, the second also merges vregs into the physical argument
  registers - a value loaded straight into an argument register (`ldr r1, [..]`) is decided there, on the selection
  order, so block boundaries cannot change it (StorageMenu_Update case 1, open). A global load kept behind a member
  store in ours only: declare the global `const` (CalendarState firstWeekday, helper VXB).
## Round 17 notes [FX]

* **Assign a value twice to keep it where it is written** [FX] (SpriteGfx_RepackCells 0x02127510,
  SpriteMgr_AddCellOams 0x021259F8 MATCH): `u32 sh = a2 << 22; sh = (u32)(int)sh;` before the store that must
  follow it, `u32 h = (u32)a0 >> 13; h = (u32)(int)h;` - the value gets its own node at that statement
  (one more overlap / a later creation point), same code.
* **u32 arithmetic for a second address** [FX] (0x021259F8): `o = (u16 *)((u32)cells + off + 2);` builds
  a new add at its own statement instead of reusing the earlier load's `cells + off` (sim.py: that add
  must be created after the x/y loads).
* **Unaligned struct copy as an explicit loop** [FX] (ScriptVM_Load 0x0212BD68 MATCH, helper FXB): mwcc's
  struct-move expansion creates the source pointer first; `do { u8 a = s[0]; u8 b = s[1]; s += 2; d[0] =
  a; d[1] = b; d += 2; } while (--k != 0);` with named `u32 k`, `s`, `d` gives the same code and the
  declaration order (`k2, s2, d2, k1, s1, d1`) then sets the registers.
* **Split lifetime through a finished counter, spelled out** [FX] (WildAnimalList_Spawn 0x02122988 MATCH, helper
  FXB): the season must be the newest node: `i = GameClockObj()->GetTime() / 1080000 % 4;` reusing the
  finished loop counter (the GetSeason() inline's result temp is older); each loop of a switch case gets
  its own counter (`j`, `j2`), sharing one swaps counter and address registers.
* **A reused loop counter's split temp numbered wrongly** [FX] (Field_GrazeGrass 0x020B3BBC MATCH, helper
  FXA): the second loop gets its own counter `j`, declared with `i` *before* bx/by (`int i; int j; int bx
  = ...;`); declared after them nothing changes. This is the `sim.py --move` cure of [EX].
* **Post-decrement store: write it as two statements** [FX] (SconMap_FlipStrip 0x020E4DDC MATCH, helper
  FXA): `*r-- = b` gets a serialize temp (IRO_SerializeAllAssignments) into which r's copy coalesces, so no
  declaration order moves r; `*r = b; r--;` plus `int y; u16 *r; int x;` gives the ROM.
* **Stack parameter in a loop: `#pragma opt_loop_invariants off`** [FX] (PictureIcon_CopyRemapped 0x02001F74 MATCH,
  helper FXA): with a hoisted invariant over the 5th parameter (`palOffset << 4`) the back end loads it
  in the preheader as a value numbered above every local; with the pragma around the function the
  parameter stays a register-allocated parameter loaded at entry (`u32 i; u8 hi; u8 lo; u16 v;`,
  `palOffset << 4` written in both arms). Worth a try on other "stack parameter coloured first/last" cases.
* A named pointer assigned from a field load (`p = self->f`) is forward-substituted (node empty, degree 0),
  so declaration tricks do not reach it; only values that cannot be re-evaluated (call results) keep a
  named node (Prowler_Update, helper FXB).
## Round 18 notes [JX]

* **Outer loop counter one callee-saved register off: `long i`** [JX] (BuildingListMenu_DrawAnimals 0x02032990 MATCH,
  helper JXB): the RA dump showed the named `int i` empty and its value in the `typcon(i)` @temp, coloured
  after `row`; `long i` (same size, no typcon, the [DR3] rule) gives the ROM's i r4 / count r5 / c r6 /
  row r7. Check the dump for an empty named counter before permuting declarations.
* **Zeroing through the array's address register = aggregate initialiser** [JX] (same function): the ROM's
  `add r3, sp, #0xc; str r5, [r3]; str r5, [r3, #4]` (r3 reused by the loop) is `int count[2] = {0, 0};`
  (`{0}` too); element stores, chained zeros, pointer forms and a zeroing loop fold to `[sp, #0xc]`.
* **A single-definition named local only gets its own node when live across a call or with two reaching
  definitions** [JX] (helper JXB): otherwise it takes its defining
  selection temp's number, also with `register` / `opt_lifetimes off`. Prowler_Update (74.1 %, open): in
  sweep 2 six callee-saved candidates sit at degree 14 and only v76 (the switch-head `self->save` load)
  can leave, after anim/map; exhaustive sim.py searches (single/double moves, edge cuts, extra node) find
  only "v76 numbered 58.5-59.5" or "anim numbered above v76" (anim is uninitialised-live from entry, so
  its edge stays) - with no control-flow merge between the switch head and case 3 no source form gives
  `save` a node.
* UnwindStack 0x02146514 (94.6 %, 30 lines; solved, see [FM] at the end) [JX]: all differences are p (v161) and the switch index:
  p must be coloured after the index / catcher reloads (sim `--add v161-r0`, or FXC's 11 flag-temp edge
  cuts). Selection order puts the twice-assigned `reg` statement's `and rF, r7, #K` before the call argument
  `add r0, p, #1`; IRO forward-substitutes every `p + 1` local/`p++`/comma form into the call, so the `and`
  stays first; the press1 compiler gets the add first but p then lands in r1.
* **Spill cost of a counter decides the callee-saved rotation; a [GY] split inside a loop adds 16** [JX]
  (shops 0x49 / 0x4E, then 99.7 %, solved in loops_arith.md [FM]): with 26 dead doubles before the do-while test the `mul` comes out
  (split between `and i` and the test) but i's cost rises 40 -> 56 (a new weight-8 block where i is
  upward-exposed used), so n (44/60) is pushed before i (56/59) and i/icon/n rotate (95.0 %). `sim.py
  --cost v86=44` (any cost <= 44) gives the ROM; raising n's cost does not. Every loop form (do/while/for/
  `for(;;)`+break/goto with the split) gives weight 8 - how to get the ROM's weight-1 test block (FIN
  oracle): loops_arith.md [FM].
## Round 18 UI [HX]

* **Real constructor of a class with a destructible member: `this`-based addresses are not CSE'd by the
  front end** [HX] (0x0206E630 MATCH as `ShopState48::ShopState48`, was
  63.6 %): the ROM recomputes `add rX, base, off` per use of a loop element (`add r0, r4, r8` /
  `add r0, r4, r8; add r0, #4` / `add r1, r4, r8`) where a free function with the inline SetVisible CSEs
  the whole element address into one temp (5 instructions shorter, other spills). Writing it as a real
  constructor whose member class has `~ShopIcons48() {}` gives the ROM shape (testbed: member with destructor = ROM, without = CSE). Pointer casts / view structs do not.
  DramaState::DramaState 0x0204FDD4 the same way: 65 -> 87 %.
* **Spill-slot order of named locals** [HX] (0x0206E630): `u8 i; u8 n;` declared before an earlier-assigned
  `u32 chr = ...;` (assigned 0 later) put chr in the lowest slot as in the ROM.
* **Two callee-saved values swapped (a reference local vs a call result kept across the next call)** [HX]
  (DrawChar8): declare the call-result local first and assign it later (`u16 *end; TileSeq
  &seq = ...; end = buf->End();`) - named locals are numbered in reverse declaration order.
* **A local coloured before `this`** [HX] (0x0204FDD4): `sim.py --cut text-vN` on its
  interference list shows which temps it must stop overlapping; a volatile read in a named local placed
  before it (`int lang = *(volatile u8 *)&g_GameData->language;`) pins those loads earlier in selection.
## Round 19 notes [KX]

* **Loop counter assigned in every case of a switch = split-lifetime temp coloured first; assign a separate
  start value instead** [KX] (HSprite_GiveScreenBuildList 0x02022244 MATCH): `switch (type) { case 0x54: id =
  0x53; end = 0x5f; break; ... } for (; id < end; id++)` made the loop's id an `@` temp (IRO_SplitLifetimes)
  with degree 80, pushed late and coloured first (r4, self pushed to r5). `s16 start;` set in the cases and
  `for (id = start; id < end; id++)` makes the counter the named node (start coalesces into it), coloured in
  declaration order (`u8 n; s16 id; s16 y;` -> ROM n r7 / id r8 / y r9); `sim.py --move` of the @ temp
  between n and y predicted it. The spill slots of `end` / `gd` follow their declaration order
  (`GameData *gd; int end;` first); the case-arm order `mov end; mov start; str end` wanted `start = ...;
  end = ...;` after the per-case field store.
## Round 20 notes [LX]

* **One load into a callee-saved register plus `mov rArg, rX` = the field read twice, the second time through a
  `u32 *` view** [LX] (StorageMenu_Update 0x0201CF64 MATCH, was adiff 6 for four rounds): ROM `ldr r4,
  [self, #sel]; mvn r1, #0; cmp r4, r1; mov r2, r0; mov r1, r4` before the calls. `int s = self->selected; int x =
  (int)*(u32 *)&self->selected;` with the test on `s` and the calls taking `x`: the second coalescing run (physical
  registers, before pass 1) merges the *argument* load `x` into r1, so `s` stays its own node (r4) and the -1 takes r1;
  after RA the identical second load becomes `mov r1, r4`. Any int-typed second spelling (`*(int *)&`, raw offset, `*&`,
  `(&x)[0]`) is merged into one load by the front end; ~50 forms of distinct -1 constants / s types / scopes changed
  nothing. Try it whenever ours loads a value straight into an argument register and the ROM loads it into a
  callee-saved register and copies it.
* **Spill slots follow node numbers; large-offset base adds are numbered in a backwards walk per block** [LX] (helper
  LXA, CardListMenu_Update 0x020330D4, still 4 lines): the `add t, self, #0xN000` split off a large offset is numbered
  after all selection temps in a walk over the blocks in layout order, *backwards inside each block* (later
  instruction = lower vreg); spill slots are handed out by ascending vreg, not by colouring order (a node coloured first
  by its higher cost still got the higher slot). A block boundary ([GY] / 100-pcode split) between two such uses
  therefore swaps their slots - the KD split that fixes the message bytes puts sm (self+0x3000) and windowEnabled
  (self+0x2000) in different blocks.
## Round 21 notes [MX]

* **Spill cost, exact** [MX] (FUN_00592340, called by simplify FUN_00513590 before the stuck pick): per pcode block with
  weight w (+0x24, or 1 with DAT_0063d6de), walking the block backwards with a live set: every def adds w to D; at
  each call (operand flag 4) every value in the live set adds w to U and the set is cleared; at the block top every
  value still in the set adds w to U (upward-exposed). Copies (pcode flag 0x10) add 1 (unweighted) to C for both
  sides. cost = 2U + D - C (rematerialisable nodes: U - D; flag 0x8000: 2U - 1); the stuck pick is the lowest
  cost/degree. So one more block in which a value is live-in, or one more call it lives across, costs 2w.
* **Spill slots and large-offset vregs** [MX] (confirms [LX]): FUN_00511080 (pcode expansion, after
  load/store expansion, before the second LICM/CSE) numbers the `add t, base, #hi` vregs walking blocks in layout
  order, each block backwards; duplicates merged later keep the lowest number. Spill objects are created by
  FUN_00592a10 for spilled nodes in ascending number with a running frame offset (FUN_004fc8a0), so the lower node
  gets the lower sp offset - cost and degree play no part.
* **A const global read that must keep its own node: assign it twice** [MX] (StoreMenu61::StoreMenu61 0x0201AFEC):
  `u32 chr = s_CookConfirm_Redraw_0; chr = (u32)(int)chr;` with the global const - a plain const read is substituted into every
  use (the value becomes a later back-end node and the callee-saved rotation changes).
## Round 22 notes [NX]

* **Why a single-def local from a load has no node of its own** [NX]: the
  local CSE right after instruction selection (FUN_00505100(0), CodeGen call at 0x471a78) is value numbering over
  *extended basic blocks* (FUN_00505020: a block, then recursively its successors with a single predecessor;
  FUN_00504d50 rewrites a use of vLocal to the copy source if the source is virtual and its value number is
  unchanged), and the dead-code pass FUN_00509d00 (0x471af4) then deletes the dead `mov vLocal, vT`. The value
  keeps the selection temp's number. The local keeps its own (named, declaration-order) node only if a use lies
  in a block with 2+ predecessors (outside the def's EBB: tb/t2.cpp a2/a3, a BOOL-materialised condition), a
  second def reaches a use, or the copy source is physical (call results: `mov v, r0`). Compilers without either
  pass (a copy with that call NOPed) give the named node at once - use them to test it.
* **Two uninitialised variables do not interfere** [NX] (Prowler_Update 0x0211FB10, 74.1 -> 97.8 %): interference
  is only recorded at defs, so two variables that are both live from function entry (uninitialised on some path)
  can share one register. One `anim` used in two switch cases was one node interfering with the switch-head temp;
  one variable per case (`int anim; int anim3;` declared at function scope after `map`, before `save, px, py`)
  gives two nodes, both in r9 as in the ROM, and the ROM's rotation px r4 / py r5 / scene r6 / self r7 / map r8.
  Running all number orders of the node set through sim.py found the order; block-scope
  declarations inside the cases also split the node but number it below px/py (wrong rotation).
* **Division / remainder vregs** [NX] (TextSlot_SetDate 0x0204F33C MATCH):
  `x / K`, `x % K` stay iDIVI / iREMI pseudo-ops until pcode expansion FUN_00511080 (blocks in layout order, each
  walked backwards, so a later division in a block gets lower numbers). iDIVI (FUN_0058eee0) creates [copy if dst
  == src], magic, smull lo, sign; iREMI (FUN_0058fb30) creates [copy vC = src if dst == src], the division,
  ldconst K, smull hi then lo, `sub dst, vC, lo`. dst == src only for an in-place `day %= 10` on the variable
  itself (ROM signature: `mov rC, rDay` before the magic load plus its own `lsr #31`); `int d = day; d %= 10` is
  propagated back to `day % 10`. Two selection temps tens/ones follow statement order (`int tens = day / 10; int
  ones = day % 10;`).
* **int counters against u32 bounds: typcon temps** [NX] (TextRenderer_DrawFrameBox 0x0202DB34 MATCH): an `int` counter compared with a u32 bound and passed as a u32 argument is
  carried by a typcon(i) CSE temp; mwcc keeps both i and the temp (`add r4, #1 ... mov r6, r4` - the [DR3]
  "counter in two registers" is this, not `last = ++i`). Plain `for (i = x + 1; i < x + w - 1; i++)` loops with
  `int i, j` and u32 parameters gave the ROM. Also: IRO_SplitLifetimes never splits a parameter (`y++` / `y = y +
  1` keep one node; a parameter copy is propagated away first); it takes variables in order of their first
  *definition*; @-temp bands, oldest (highest vreg) first: BuildflowGraph / inline temps, LICM temps, CSE temps
  (typcon of int locals included), split temps.
* UnwindStack 0x02146514 (then still 94.6 %, solved in [FM]): IRO_ExpressionPropagation
  FUN_00568650 propagates a non-copy RHS only if the variable has exactly one use in the flow node and no use in
  another node; IRO_PropagateSelfAssignments FUN_00569e90 pushes `p++` into every use it alone reaches; comma /
  embedded assignments in call arguments become separate statements before the call. The ROM needs the call
  argument `add r0, p, #1` selected before the flag `and` (pass 1 ties at cycle 1 and keeps input order,
  FUN_004ff750 / FUN_004ff590); no zero-cost source form found.
## Round 23 notes [OX]

* **An edge sim.py asks for = a hidden use: check call arguments first** [OX] (Prowler_Update MATCH): the 9 lines
  were idx r2 / x r3 / tx r5 / ty r4; `sim.py --add v142-v134 --add v138-v134 --move v134=143.5 --move v138=142.5`
  (idx live past both loads and coloured before x; ty before tx) reproduced the ROM, and the "hidden use" was the
  index passed as FarmAnimal_ListAttack's third argument (calls_args.md [OX]). The remaining tx/ty swap (ty must be
  numbered above tx): our selection created ty at its statement and tx inside the first compare (tx forward-
  substituted); `int tx = *(volatile s16 *)&...x;` (or a redundant `tx = (s16)tx;` after ty's statement) creates
  tx's load at its statement, before ty's - all three MATCH; plain/s16/ty-first/declaration-order forms change
  nothing.
* **opt_lifetimes off merges split lifetimes into one node** [OX] (UnwindStack): `#pragma
  opt_lifetimes off` around a function joins the per-case flag variables into one node (and unrelated reused
  variables too) - a quick probe whether a register difference comes from IRO_SplitLifetimes.
## The last four functions [FM]

* **Keep `p + 1` in front of a flag** [FM] (UnwindStack 0x02146514 MATCH): the pointer p had 20 neighbours because it was
  alive in 11 flag computations, so it was coloured before the switch index. IRO forwards a single-use `q = p + 1` into
  the call, and the address-mode propagation (FUN_005134f0) moves the add into the call's `mov r0` - but only if it can
  replace *all* uses, and it replaces them only in adds, moves, loads and stores. A second use in another operation
  that dies afterwards keeps the add: `char *args = p + 1; long *first = (long *)&x; reg = ...; p = Decode(args, first);
  if (reg != LATE_ZERO(args - (char *)first))`. The cast in `(long *)&x` is needed (the plain address is propagated);
  without `first` the two argument instructions come out in the other order. Seven of the 11 flags are enough
  (13 neighbours or fewer).
