# Control flow: branch layout, predication, BOOLs, range tests

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches except the four listed in [unsolved.md](unsolved.md).

Symptom: blocks in another order, predicated where the ROM branches (or vice versa), BOOL values
materialised differently, compare chains vs range tests. Switch statements: switches.md.

## Block order

* `if (a != c1 && a != c2 ...) {A} else {B}` puts B after the `beq` [R].
* `if (kind == 0x14) {A} else {B}` gave the ROM's predicated B (`ldrne/movne/andne/bne`) before A [V].
* `if (a) { big } else { call }` puts the small block last [X]. `if (!(attr & 0x10)) { big } else { x =
  self->x; y = self->y; }` puts the small block after the big one like the ROM; a failing bounds test
  placed first likewise (`if (out of range) {...} else if (...)`) [BC].
* Position setters matched with `if (!unkA) { ... } else { ... }` (an early `return` in the first arm
  gives a branch instead of the ROM's predicated block) [X].
* `if (id != K) { y += 4; } else { ...; y += 4; }` gives `addne; bne` [M].
* In "move, scroll, undo" code put the undo first [AB].
* Saturating subtract `if (c.extra <= b.count) c.extra = 0; else c.extra -= b.count;`: the ROM's
  `strble` before `strbgt` needs the `<=` test first; the `>` form swaps them (0x020E104C) [XL].
* `x += 1; if (h >= 9) return; y += 2;` gives the ROM's `addhs sp / pophs` early exit; `if (h < 9) y
  += 2;` gives predicated `ldrblo/addlo/strblo` instead (0x020E5B38) [XL].
* Two identical calls after `if (c) id = 0x40; else id = 0x3f;` that the ROM keeps separate are written
  with the call and `return` in both branches [AE].
* `if (i >= 84) break; continue;` vs `if (i < 84) continue; break;` flips the branch sense depending on
  inline depth [Y].
* **Order of the instructions inside one predicated block** [XN]: `moveq r0, #2; strbeq r0, [..]; moveq
  r6, r4` (the store before the register copy) where `if (f() == 0) { self->unk1D = 2; prio = 1; anim =
  prio; }` gave `moveq; moveq; strbeq` in every statement order and local type: the ROM's if-converted
  block is the *else* arm of the inverted test, `if (f() != 0) { prio = 1; } else { self->unk1D = 2;
  anim = prio; }` (0x020D545C, the `prio = 1` second def still stops the constant propagation). Try the
  inverted test with an (even near-empty) other arm whenever a predicated run has the right instructions
  in another order.

## Returns, early exits, shared epilogues

* `int r = f(); if (r != 0) return r;` for `bl f; cmp r0, #0; popne` early returns of the value.
* Nested `if (a) { if (b) return TRUE; ... } return FALSE;` gives the shared `return FALSE` block at the
  end where early `if (!a) return FALSE;` gives `moveq/popeq` [V].
* `if (f()) { *out = v; return TRUE; } return FALSE;` keeps the ROM's non-predicated tail where `if
  (!f()) return FALSE; *out = v; return TRUE;` gets predicated (FarmAnimal_ListCanMilkFacing & co.) [AC]; but `if
  (!f()) return FALSE; *p = v; return TRUE;` gives the `ldrne/moveq/movne/strhne` tail [V]; `if (cap >=
  n) { ...; return TRUE; } *id = -1; return FALSE;` gave the predicated early `mvnlt/strlt/poplt` block
  (0x020C943C) [AC].
* Failure exits sharing one `mov r0, #0` epilogue are nested ifs around the body (`if (*px != self->x ||
  ...) { ... } return FALSE;`), early returns get predicated [X].
* `if (!handled) {...} return handled;` gives the `bne` to the shared epilogue [Q].
* `if (t != 0) { t--; return 0; } return 0;` keeps the branch [X].
* The ROM's non-predicated success exit at the very end came from `goto ok;` (0x0210FD6C; with a
  GameData sub-struct pointer local reassigned after every call `p = GameData_8E40();`, kept in one
  register for a shared failure path) [AD].
* A path that returns with a garbage r0 (`popeq` without `mov r0`) is a non-void function falling off
  its end (0x0205226c; mwcc accepts it silently) [O].
* Early-returning duplicated blocks (quit button / quit key) are macros (`CONSOLE_GAME_C_QUIT`); a BOOL
  inline adds a flag [S].
* `if (x == 0) x = 0; else {...}` gives `moveq r0, #0; strbeq` [W].

## BOOL values

* `movne #1 / moveq #0 / cmp` comes from BOOL ternary inlines.
* [PU] `cmp a,#x; cmpne a,#y; cmpne a,#z; moveq r,#0; movne r,#1` = `if (a == x || a == y || a == z) f =
  FALSE; else f = TRUE;` (the `?:`, `!(...)` and `&&` forms give a bitmask test) (Player_UpdateAction).
* [PU] `r = c1 ? 1 : flag0; if (r) { ...; r = c2 ? flag1 : 0; }` with conditional clock temporaries
  (constructed-flag register, both destroyed after) = the expression statement `(t = HOUR() == 0) &&
  (t = MINUTE() == 0);`; `t = a && b` initialises t to 0 first, `t = (a ? TRUE : FALSE) && b` keeps a
  in its own temp (Player_Update head).
* [PU] `(u8)(self->action + 0xf0) <= 4` gives `add #0xf0; and #0xff; cmp #4; bhi` (`- 0x10` gives
  `sub`); `ble F; bge F; ble F; blt S; F:` = `if (a <= 0 || a >= w || b <= 0 || b >= h) {F} else {S}`
  (Player_UpdateAction).
* A BOOL helper that ends in `movne rN, #1` with rN zeroed *before* the calls is an inline `BOOL res =
  FALSE; if (a && b) res = TRUE; return res;` [L].
* `x = f(); if (!x) return FALSE; return TRUE;` gives `moveq #0; movne #1` (a ternary gives `movne;
  moveq`); a dead final `cmp r0, #0` after a BOOL normalisation came from `if (ok) return ok; return
  ok;` (0x020C09BC) [AB].
* `BOOL idle = Find() == 0; return idle;` gives the ROM's double compare [Z].
* A materialised BOOL (`BOOL skip = v == 0; if (skip) skip = season == 3;`) in 0x020B2010 [V].
* Materialised `&&`/`||` (`cmp; movXX #1; movYY #0; cmp r0, #0`) is `BOOL t = c1 ? TRUE : FALSE; if (!t)
  t = c2 ? TRUE : FALSE; if (t)`, written in the function body (an inline moves its clock temporaries one
  level deeper) [BA].
* `cond = x == 0x1e ? TRUE : cond;` gives branch + predicated `moveq` where an `if` was fully predicated [AD].
* A long `a || b || ...` chain gets one BOOL temp per `||` (initialised to 1 up front, spilled when
  registers run out); adding `&& !x` to it or writing `else if (a == 1 && b < 30)` adds another temp:
  nest the ifs instead [Q].
* A rotated loop with materialised BOOL tests is `u32 i = 0; if (In(&v, i)) do { ... } while (In(&v,
  i));` with a `? TRUE : FALSE` inline [AE].
* A byte toggle `teq #1; movne #1; moveq #0` stored through a separately computed address is `u8 &p =
  s->paused; p = (p ^ 1) ? 1 : 0;` [BA].

## Compare chains, range tests, bitmasks

* `x == 0 || x == 1` on a u8 becomes `x <= 1` unless written as `switch (x) { case 0: case 1: ... }` [L];
  `k == 1 || k == 2` on a call result kept as `cmp #1; cmpne #2` only as `switch (k) { case 1: case 2:
  ... }` [V].
* A reference-returning accessor prevents the `x == 2 || x == 3` range-check rewrite.
* An `x == 0xc || x == 7 || ...` chain kept as `cmp/cmpne` only when written in the `if` itself; the same
  chain in an inline BOOL helper becomes a bitmask test (`sub; cmp; bhi; lsl; tst #0x53`) [R]. The `add
  #0xfb; and #0xff; cmp #0xe; bhi; tst r0, r2, lsl r3` bitmask is an inline `return a == 5 || a == 6 ||
  ...;` passed directly as an argument (`Entity_Animate(self, PL_ActionForcesAnim(self->action))`); `BOOL
  r = FALSE; if (...) r = TRUE;` gives a `cmpne` chain instead [AE].
* `cmp #2; cmpne #0; ...ne (else value); bne; <then>` is `if (v == 2 || v == 0) A; else B;` [W].
* `cmp #3; beq L3; cmp #2; beq L2; cmp #1; ldrne/ldreq` (blocks for 3 and 2 at the end) came from `s !=
  3 ? (s != 2 ? (s != 1 ? a : b) : c) : d`.
* Range tests: `(u32)(id - lo) <= n` for `sub; cmp; bhi` [Q]; only as `(u32)(k - 0x13) <= 3` with
  `result = 1; if (...) result = 2;` [V]; `(u32)(level + 1) > 1` for the `add; cmp #1; bls` test [AB];
  a u16 range check `add #0xff; add #0xff00; lsl; lsr; cmp #1; bhi` is `(u16)(sel + 0xffff) <= 1`
  (`(u16)(sel - 1)` gives `sub`) [W]; `(u16)(id + 0xffdf) <= 1` [AD]; a `sub #3; lsl/asr; lsl/lsr; cmp
  #6; bhi` range test is `if ((u16)(s16)(e->text - 3) <= 6)` (a `switch` gives a jump table) [U].
* Touch-rectangle chains (`cmp x,#l; blt; cmp x,#r; bge; cmp y,#0; blt ...` with `y >= 0` kept) come
  from a macro with `(int)` casts of u16 locals, x read before an outer `if (x >= 0x20)` (`blo`) and y as
  the first statement inside it (0x02066924 draft) [W].
* Thresholds `max / 20 >= st` and `max / 2 >= st`: operand order decides whether the shifted value is
  materialised for the second compare (loops_arith.md) [AE].
* Table selection: `if (c) v = A[i]; else v = B[i];` and `c ? A[i] : B[i]` / `(c ? A : B)[i]` give three
  different codes - try all three (0x020DFA98, 0x020DEAF4: `amount = count * A[i]` written per branch) [X].

## Returns, shared epilogues and `||` tests in huge functions [GI] (0x0205C660)

* One `mov r0, #0` for a predicated zero store *and* the return value (`mov r0, #0; addeq r1, ...;
  strbeq r0, [r1, #N]; ... pop`): `if (!f()) { self->flag = 0; return 0; } return 0;` - the zero
  store and the return are in one block; with one `return 0` after the `if` (ours: `moveq r1, #0`
  plus a separate `mov r0, #0`) they are not.
* `cmp r0, #a; cmpne r0, #b; beq far` with the matching code placed after the other branch: `if (x !=
  a && x != b) { ...; return 0; } matching code;`. Written as `if (x == a || x == b)` mwcc turned the
  pair of consecutive constants into a range test (`sub; cmp #1; bhi`).
* A `beq` to a plain `mov r0, #0; add sp, ...; pop` at the very end (first instruction `mov r0`, not
  the `add sp`), while the last block shares only the epilogue: the early `return 0` was the end of
  an enclosing `if (sel != -1) { ... } return 0;`; a nested `return 0` inside an `if` that has an
  `else` became a branch to the shared epilogue after its own last store (`if (shop) { ...;
  cursor.selected = -1; } else { switch ... cursor.selected = -1; } return 0;`).
* `mov r5, r0` after a virtual call on a temporary, its destructor, then `cmp r5, #3; bne`: the
  result was a named int compared after the full expression (`} else { int k =
  AnimalVar(id).Data()->vfunc0C(); if (k == 3) {...} ... }`); the condition with the temporary
  inside (`else if (AnimalVar(id).Data()->vfunc0C() == 3)`) materialises a bool before the
  destructor (`moveq r5, #1; movne r5, #0`). The `a() == 2 || a() == 1` pairs keep the condition form.
* Predicated decrement [FIN] (0x02056FD8): ROM `cmp; subne/addne/strbne; bne join` then the `== 0`
  body: `if (x == 0) {...} else { x--; }`; `if (x != 0) x--; else {...}` gives an unpredicated `beq`.

## Dead code the ROM keeps

* A dead `cmp` (language byte loaded and compared, no branch) came from identical if/else arms that mwcc
  merges only after code generation (`if (l == 0) A; else if (l == 0) A; else A;` matched the tail of
  0x02060844, which stays asm for other register differences) [P].
* A dead `popge; popne` came from `if (x < 0 && x == 0)` [S].
* **`streq/strne` pairs = an if/else with a store in each arm** [MID] (0x02049E2C MATCH): `*text2 = k ==
  0 ? A : B;` gives `ldreq; ldrne; str` (one store); the ROM's `ldreq; streq; ldrne; strne` is `if (k ==
  0) *text2 = A; else *text2 = B;`. Long per-language threshold chains like this one are best generated
  from the asm (data symbols per branch) with a small script.
* **A validity flag set, then compared** [MID] (0x020B6380 MATCH): `BOOL valid = FALSE; if (magic == K) {
  u16 crc = SVC_GetCRC16(...); if (hdr.crc == crc) valid = TRUE; }`.

## Round 13 notes [MID2]

* `cmp; beq; cmp; beq; cmp; moveq; b` separate blocks for slot 0/1/2 = `switch (slot) { case 0: bank = 3;
  ... }` (0x02045FA4, 0x02028BB0); a switch nested in the else branch gives the `cmp 0 / beq; cmp 1 / beq;
  cmp 2 / moveq` tree (0x0200D5BC, 0x02071C3C); `cmp #0x3a; cmpne #0x3b` = `case 0x3a: case 0x3b:`, an
  if-chain gives the `sub; cmp #1; bhi` range test (0x0200D5BC).
* A BOOL flag set with `cmp; movne rX, #1` and no materialised `&&` value = nested ifs `if (A) { if (B)
  ok = TRUE; }` (0x0201C368, 0x0201C9C8); `cmp i, n; movlo/movhs; cmp r0, #0; addne to, i, #K; bne` =
  `BOOL found = i < view->Size(); if (found) to = i + K; else ...` written out (an inline returning
  `found` tests it twice) (0x0201C368).
* **Decision trees from the asm** [FP] (0x020C32BC / 0x020C473C / 0x020C5BC4 MATCH, 5 KB each): a tree of
  `if (check) { *dir = k; return; }` tests is generated, not typed: a script executes
  the asm symbolically, builds the decision graph and structures it (the join of an if/else = the first node
  reachable from both arms; mwcc does not tail-merge, so shared code means an if/else in the source). Each
  check is spelled out as statements - `attr = Map_GetAttr(map, X, Y); t = attr & 0xf0; if (!(attr & a)
  && t != b && t != c)` with `u8 attr, t` at the top (an inline returning BOOL materialises it, a
  comma-expression macro computes `t` after the test and adds spill slots). A `strb` not followed by the
  epilogue (`mov r0, #1; strb; mov r0, #0; add sp; strb; pop`) is a missing `return` in the source
  (`*dir = 1;` falling through to `*dir = 0; return;`).

## Round 14 notes [TL]

* The dead language `cmp`: identical if / else-if / else arms holding only the x/y stores, with the
  common store after them (ContestEntry_SetRowIcons 0x02060844 draft, helper H2).
* A `cmp; cmpne` chain on a bitfield is `switch (kind) { case 3: case 4: case 5: ... }`; the predicated
  else-arm first comes from `if (big) {...} else {...}` (Field_ClearObject 0x020B55E4, helper H2).
* `mov r0, #0` before `popeq` and a later `add r0, r0, #0xc`: `u32 pos = 0;` declared before `if (!file)
  return 0;` shares r0 with the return value (ScriptVM_Load 0x0212BD68 draft, helper H2).
* A field set by a ternary whose ROM computes the address in both predicated arms: the store written in
  both if/else arms (TextWindow_InitFrame 0x0202E6F4, helper H1).
* A switch whose cases end in per-language `if (...) { t = X; break; }` chains without a final break
  falls into the next case (ReadingList_RebuildPage 0x02007C60, helper H1).

* One merged store of a field set in both arms (`moveq r1, #10; ldreq r4, =A; beq L; ldr r1, [f]; ldr
  r4, =B; add r1, r1, #1; L: str r1, [f]`, SpriteInfoChannel_Update 0x0204CB00 case 8 [NU]): write the
  if/else with the *fall-through* arm first, `if (call()) { f++; t = B; } else { f = 10; t = A; }`;
  `if (!call()) { f = 10; ... } else { f++; ... }` gives two stores, an `int s` merged value or an `int *`
  base gives other code.

## Round 16 UI [UX]

* **Two identical if/else arms in the ROM** [UX] (func_020384F4 0x020384F4 MATCH, helper UXB): identical
  source arms are merged by the front end; spell one index differently (`tbl[(u32)self->kind - 1]` in one
  arm) to keep both, and test `kind != 4` for the ROM's `beq`.
* **Duplicated loop-head test after a refill** [EX] (UnwindStack draft 0x02146514, helper EXB): `if (ptr == 0)
  { refill(...); if (ptr == 0) continue; }` gives the ROM's `ldr; cmp; beq top` copy after the refill
  call; a plain `continue;` gives `b top`.
