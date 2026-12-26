# Loops and arithmetic

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Symptom: loop shape (rotation, induction pointers, hoisting) or arithmetic idioms (`smulbb`, `mul` vs
`rsb`, shifts, magic-number division) differ. Basics (magic numbers, signed fix-ups, loop rotation) are
in the core MATCHING.md.

## Strength reduction and hoisting

* **Loop strength reduction off** [BD]: when the ROM recomputes array indices in every iteration (`add r0,
  x, #1; add r5, r0, row9; ldrsb [base, r5]`) where mwcc -O4 turns them into pointer increments, the code
  was compiled with `#pragma opt_strength_reduction off` (... `reset`). The font module needs it TU-wide
  (every font function matches with it; the sound code 0x020C07F0 needs it on), so it is probably a
  per-TU option. With it off, induction variables the ROM keeps (`shift += 4`, a column counter `x` next
  to the loop counter `i`) must be explicit source variables, and index expressions used several times
  must be named locals (`right = (x + 1) + row * 9; below = x + (row + 1) * 9;`), otherwise mwcc folds
  them into `[p, #1]` / `[p, #9]` offsets of one address. (NitroSDK: `#pragma optimization_level 2`,
  libraries.md.)
* **mwcc hoists a loop-invariant assignment one loop level only** [BD]: to get the ROM's `add r6, sp,
  #0x3c` inside the outer loop, write `lv = &level[0][0];` as the first statement of the *inner* loop
  (written in the outer loop it moves to the function entry).
* Write loop-invariant code inside the loop and let mwcc hoist it. A const table copied into a local
  inside a loop is hoisted unless non-const (globals_data.md) [M].
* A hoisted loop test on a bitfield matched only when the field is re-read in every test
  (`rec->a.k2.mask & k`) [AC].
* `#pragma opt_strength_reduction off` / `reset` around one function matched a glyph-tile loop that
  recomputes `i + base` each iteration (0x02023AE4, the 8x16 sibling 0x02023C28 matches either way) [EB].

## Induction variables and loop forms

* `for (...; r++, y += 2)` orders the increments like the ROM [M]; the order of the increments in a `for`
  header orders the IV `add`s [T].
* `self->cards[i * 2 + n]` (i outer, n inner counter) gives the `self + k` induction pointer with `k += 2`
  in the outer loop; a hand-written `k` does not [P].
* Loops over the 0xCC-byte objects with a pointer register need an explicit `FarmAnimalAny *p =
  self->animals; ... p++` (indexing reloads `self->animals` after each virtual call) [AC].
* Copy loops between two `IArray<Item>`s through virtual Begin/End: `const Item *end;` declared before
  `Item *d = dst->Begin(); end = src->End();` (0x0210F3F8) [AD].
* Rotated loops: stack temporaries kept across an inline became the rotated loop condition [O]; rotated
  BOOL-test loops (control_flow.md) [AE]; rotated table loops (globals_data.md) [R].
* **Top-tested loops** (`cmp; bge exit` at the top, `b top` at the bottom) that mwcc rotates in every
  `for`/`while` form: `for (;;) { if (i >= 16) break; ... }` (a goto loop gives the same); also for
  loops whose body is one long `if ... else if ... else break` chain (0x020E104C) [XL].
* `i + 1` computed before the stores of an inlined record update: a function-level `int id;` and
  `id = i + 0xb3; i++; Spawn(self, id, ...)` at every site; `Spawn(self, i++ + 0xb3, ...)` computes it
  after the stores and puts `i` into a later callee-saved register (0x020E104C) [XL].
* A loop whose bound is re-read every iteration (`u8 w = D.w; for (i = 0; i < w; i++, self->x++, w =
  D.w)`): putting the body's last statement `self->x++` into the `for` increment *after* `i++`
  swapped the `i + 1` / `x + 1` scratch registers to the ROM's (0x020E58DC 86.8 -> 93.4 %,
  0x020E5B38) [XL].
* Zero-initialised arrays as unrolled zero loops: items_structs.md [P].
* A repeated record update is an inline called three times, not a loop (stack_frames.md) [V].
* An `and rX, rX, #0xff` hoisted in front of a loop that stores rX with `strb` is an `int` local
  assigned before the loop (`int prio = 1; ... self->unk1D = prio;` inside it); a `u8` local has
  no `and` (0x020D25BC) [LO].

## Multiplication, negation, sign

* `price -= price * pct / 100` (s16 pct) gives `smulbb`, `price = price - ...` gives `mul` [Y].
* `d *= -1` on an s8 field keeps the ROM's `sub rX, rZero, #1; mul` (a constant -1 kept in a register), `d
  = d * -1` gives `rsb` (0x0210F144) [AD]. Medals are paid as `AddMedals(e->price * -1)` (`mul`, not
  `rsb`) [U].
* `s16 sign = 0; if (v < 0) { sign = -0x8000; v *= -1; }` - the constant assignment before the `smulbb`
  gives `mvn r2, #0` for the -1 (after it, mwcc derives -1 from the zero register) [AB].
* `cond ? (s8)-1 : (s8)0` gives the `-(s8)cond` sign extension before `rsb` [V].
* `int base = (type - 1) * 3 + 0xfc; out->id = base + stage;` (named local) fixed the add order where the
  one-line sum did not (0x020F2414) [BC].
* **`mul` where the draft gets `smulbb`: a block boundary at peephole time** [SH2] (0x02081078 /
  0x020801E4 loop test, helper sm; solved, see [FM] at the end). smulbb is the post-RA peephole FUN_0058aab0 (registered for
  `mul`): both operands' defs must be range-known *in the same pcode block* (FUN_0050b6d0 resets the
  def table per block; `and #0xff` is known only if its source def is, `add rX, rY, #imm` from the
  immediate). The post-RA peephole runs before the branch optimiser merges fallthrough blocks
  (FUN_00502290, scheduling.md [SH2]), so a boundary that existed then leaves no trace except the
  `mul`. A patched compiler that splits only before the loop test gives `mul`, but raises i's spill
  cost 40 -> 56 (FUN_00592340: 2 x upward-exposed use regions x loop weight + defs - copies), which
  rotates i/icon/n; with the cost at 40 (`sim.py --cost v34=40`) the ROM registers come back. So the
  ROM's boundary lay between `add r0, i, #1` and `and i, r0, #0xff` and survived the early merge
  (>= 101 pcodes before it, or a second predecessor). No source form found (labels, `continue`,
  inline copy helpers, member-wise copies, temporaries for i + 1, duplicated tails, index casts).
  [FIN] correction (helper FS): an `and #0xff` (or any immediate <= 0x7f) definition is *always*
  range-known (FUN_00589d20), so the boundary lies between `and i` and the `mul`, not between add
  and and. A new pcode block takes the loop weight (1 or 8) of the statement that starts it, and the
  spill cost uses that weight; a weight-1 split before the test + no early merge gives MATCH
  (unsolved.md).
* **Byte-offset counter next to the index** [FIN] (0x0212CB6C star loop, helper FT): the ROM keeps
  `add sl, sl, #0x34` beside `i`, recomputes `add r0, r4, sl` before every field store and hoists
  `self + 0x4a8`; the draft made pointer induction variables. Fix: `#pragma opt_common_subs off` +
  `#pragma opt_strength_reduction off` before the function (`reset` after), an explicit `off +=
  sizeof(T)` before `i++` in the `for` header, fields as `((TitleScene *)((u8 *)self +
  off))->objs498[0].f`, the anim pointer as `self->objs498[0].obj.anim + off`. With CSE off, a
  repeated `j * 8` must be a named local (`int t = j * 8;`) (fixed an r0/r1 swap).
  [CE2] Same in CalendarState_Construct 0x02008D2C (loop 1 identical): `int i; int off;
  for (i = 0, off = 0; ...; off += sizeof(T), i++)` with both pragmas; a shifted row value kept as
  its own IV needs an explicit variable (`py8` from 0x3800, `py8 += 0x1800;` before `py += 0x18;` on
  the row wrap, `py8 = py << 8;` before the second loop).
* u8 range test `add #0xec; and #0xff; cmp #3` = `(u8)(j + 0xec) <= 3`; a `cmp #8; bhi` loop test
  = `j <= 8` (0x0212CB6C) [FIN]. On s8 values, `sub; lsl; asr; and #0xff; cmp; bhi` = `(u8)(s8)(x -
  lo) <= n` (`x >= lo && x <= hi` stays two compares) (0x02058C04) [FIN].
* Path arrays [FIN] (0x02058C04): untruncated `strb` on downward steps = `a[n] = cur - k; n++; cur
  -= k;` (upward steps `cur += k; a[n] = cur; n++;`); address/increment temporaries swapped = `a[n] =
  v; n++;` instead of `a[n++] = v`.

## Division, modulo, shifts, narrowing

* Unsigned `% 120 / 30` date math came from small inline accessors (`Year()/Season()/Day()` casting to
  u32) evaluated into locals before the call [M].
* Unsigned `x % 4` compiled to `bic`/`subs` matched as `x - x / 4 * 4` [S]. `int idx = area; idx %= 10;`
  for the ROM's smull registers [X].
* Thresholds `max / 20 >= st` and `max / 2 >= st` (u8 `max`: `/ 2` gives `lsr`, `>> 1` gives `asr`) [AE].
* A signed `/16` of a u16 field matched as `(s32)(u32)field / 16`.
* `(u16)(x * 0x1000)` and `(u16)(x << 12)` allocate registers differently.
* mwcc folds `(u16)(x >> n)` into `lsl #(16-n); lsr #16`: an `lsl #4; lsr #16` argument is `x >> 12`
  passed to a u16 parameter; `lsr` instead of `asr` on a halfword value means the local is `u32`
  (0x020BFD78) [AB].
* A `ldrb` of an s8 field with the `add #0x6000; ldrb [#0x1a9]` offset split is `(u8)rec.kind` [X].
* `(u8)(f() & 0xb)` gives `and #0xb; tst #0xff` [X].
* `x = (int)f` with `-fp soft` is `bl _ffix` (real float parameters) [AB].

## Clock and date helpers

* Game-clock hour/minute as inline helpers taking the stack clock (`static inline u32
  Tint_Hour(GameClockObj &c) { return c->GetTime() / 1500 % 24; }`) fixed the r4/r5 swap of 0x020C0220;
  `f(Tint_Hour(clock), Tint_Minute(clock))` evaluates the minute first like the ROM [BD].
* An hour test via an inline `u32 PL_Hour()` (unsigned `blo/bhs`) [AE]. Day of year: calls_args.md [BA].

## Palette blends (0x020BFB64, 0x020BFCB4, by a helper) [BD]

The three 5-bit channel chains only colour like the ROM in natural r, g, b order with `x += (f * (t - x))
>> 8;` (`x = x + ...` colours differently) and with the redundant cast `s16 r = (u16)(c & 0x1f);`;
permutations of other orders plateau at 30-40%. A factor computed into the parameter itself (`amount =
(amount << 8) / 100;`, u32 parameter) gives the `umull` in r0; the "to" channels are named `u8` locals.
Declaring `u16 *pal;` first and assigning it separately also mattered. The callers need a namespace view
of the prototype (calls_args.md).
* **In-loop field updates through hoisted full addresses** [MID] (0x02023734 draft): the ROM's
  preheader `add rX, self, #off; add rX, rX, #0x1000` for fields updated inside a loop (while other
  fields of the same object use `[self+0x1000, #imm]`) come from compound assignments (`self->y += 2;`)
  and, for a non-compound update, a reference local: `u32 &row = self->row; row = (row + 1) % 3;`.

* **"Unrolled" loops are written out** [MID2] (SpriteWork_DoWorkHours 0x020D8050 MATCH; mwcc 2.0 never unrolls,
  `#pragma opt_unroll_loops on` changes nothing useful): twelve `ids[k] = id; vals[k] =
  SpriteRecOf((u32)(ids[k] + 0x53))->value2; id = ids[k] + 1;` steps (a macro) give the ROM's `add #1`
  chain and the unfolded `add #0x53; sub #0x53` (the `(u32)` keeps the record index unfolded,
  addressing.md [V]); `id + k`, `ids[k - 1] + 1` and `id++` forms fold or reschedule.
* [PU2] `add r0, r0, #0xff; and r0, r0, #0xff; cmp r0, #3` after a call returning u8 (no mask before the
  `cmp r0, #0`): `u8 r = f(); if (r != 0) { if ((u8)(r + 0xff) <= 3)` with `u8 f(...)` declared (an int
  prototype adds `ands r0, r0, #0xff`, `(u8)(r - 1)` gives `sub r0, r0, #1`) (Player_Update case 11).

## Round 14 notes [TL]

* **Operand order of a sum with a loaded value**: `c[k] = c[k] + amount` / `amount + c[k]` on a `u32`
  element always gives `add r0, r0(loaded), r1`; the ROM's `add r0, r1(amount), r0` came from an
  *int* sum, `c[k] = amount + (int)c[k]` (GameCounter32_Add 0x020BC094; the unfolded `(gd + 0x75b0) +
  i * 4; [#0x22c]` base is a twice-assigned `u32 *c = (u32 *)&gd->sub75B0; c += i;`).
* **Loads in the reverse order of the add operands** (`ldrsb b; ldrsb a; add r1, a, b`): mwcc loads
  the left operand of a plain sum first and no cast / temporary / inline accessor changes that; the ROM
  computed the sum twice - in the test and again in a compound assignment: `if (a.unk3 + b.unk3 <= 99) {
  a.unk3 += b.unk3; ...}` (the CSE of the test gives exactly the ROM's order; a `volatile s8` read of
  b in a named local works too). StorageMenu_SwapItems 0x0201C9C8 (was 99.7 %, ~50 forms).
* A per-iteration recomputed record address in a loop: `#pragma opt_strength_reduction off/reset`
  around the function with the loop indexing `t[j]` directly, no pointer local (Drop_ScatterLarge
  0x020B541C).
* A count clamped with `n = a < 12 ? a : 12` (not `if (n >= 12) n = 12`) puts n in a later callee-saved
  register (ReadingList_DrawLines 0x020086D8); `int` instead of `u32` loop counters bring
  back the ROM's spill of the outer counter (0x0205BE0C).
* `(1 - lang) * -9` is `rsb #1; mvn #8; mul` (AnimalTutorialMenu_Construct 0x02050E10 draft; written
  that way the whole block reschedules, open).

* Byte-offset counter beside the index plus a post-incremented byte array (`add r7, #0x30` next to i,
  `add r0, sb, r7` per store, `strb [r8], #1`; SpriteMapScreen_Init 0x02065F40 [NU]):
  `#pragma opt_strength_reduction off` + `opt_common_subs off` around the function, `for (i = 0, off =
  0; i < 10; off += sizeof(T), i++)` (off first) and an explicit `u8 *p` with `*p++ = 0xff`.

## Round 16 UI [UX]

* TextWindow_FillFrame 0x0202E87C MATCH (helper UXB): `#pragma opt_strength_reduction off` / `reset`
  around the function with explicit byte-offset counters in the clear loops (`for (i = 8, n = 0x200; i <
  0x18; i++, n += 0x40)`); `int bytes = arr.Size() * 2;` named before the clear (Size() called before
  At(0)); the loop bound assigned in the condition and reused after the loop (`i < (n = self->rows -
  1)`); kinds 6/8 with block locals `u8 *q; int j;` (q declared first) instead of one shared p/i.
## Round 20 notes [LX]

* **`mov rX, rParam` before a `% 10` chain = an in-place `value %= 10;`** [LX] (ClockHud_PutTwoDigits 0x02121F50
  MATCH, was 19.4 %): the tens umull reads the parameter, the `%` umull and the final `sub` read a copy, because the
  old value must survive while `value` is redefined. `int tens = DigitTile() + value / 10; value %= 10; if (...) ...;
  dst[0] = tens; dst[1] = value + DigitTile();` - the `%=` in the same block right after the `/ 10` statement (both share
  one magic literal; later placements load it twice). `u32 v = value` copies are propagated away, `ones = value % 10`
  gives no copy. `% 10` lowers to `smull`/`umull` for the `* 10`; an explicit `d - q * 10` gives `mul` (helper LXE).
## The last four functions [FM]

* **`mul` in a loop test and the counter still in its register: a test block of weight 1** [FM] (0x02081078 / 0x020801E4
  MATCH): the statement weights are 8^depth, and the depth comes from natural loops (FUN_0054de60, right before the IR
  is linearised). A test that can also be reached without passing the loop head is not part of the natural loop, and
  if the body has a back edge of its own it stays at weight 8. In source: `if (never) goto test; do { do { body } while
  (never); <dead doubles> test:; } while (cond);`. The `never` branches must survive until the linearisation and be gone
  before instruction selection:
  - `i > 255` with a u8 i under `#pragma opt_optimizecontrolflow off` does exactly that;
  - constants (`0`, `sizeof(int) == 5`) go too early even then;
  - conditions such as `LATE_ZERO(x)`, `i + 3 == 0` or `this == 0` leave a compare and a branch behind (about 3,000
    forms tried).
  Without the pragma every natural loop form gives weight 8 (1,560 random forms checked with a dump of the block weights).
* **A two-part or `? true : false` test in a `while` / `for`** [FM] is not rotated: the loop is entered with a jump to the
  test at the bottom, the test block has two predecessors, and `mul` stays because of that. In `do ... while` it is
  folded to a plain test.
