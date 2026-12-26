# Stack slots, inline depth and huge functions

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Symptom: `sp, #N` offsets differ, the frame size differs, or a huge function will not inline like the
ROM. Message slots: state_messages.md.

## Slot groups (the general rule)

* **Stack slots of a huge function come in groups**, each in source order (highest address first) [BA]:
  12-byte named objects (number buffers, item views, SpriteRef/AnimalRef accessors), then the other named
  locals, then the *temporaries*, then the locals of inline functions. So a misplaced slot says which
  kind of object it was: the clock of `get_year` is a temporary (`GameClockObj()->GetYear()`),
  `NpcRef(id).GetFriendship()` and a Date returned by value are temporaries, the storage views of a
  switch are temporaries of a struct with an inline ctor / dtor calling the original functions
  (`ItemView162_Add(StorageView1(), &item, n)` with a `const ItemViewObj &` parameter) while the rucksack
  view of the same switch is a named local, and the id copies of the InRange calls are the by-value
  parameter of a small inline (`IsVillager(int id) { return InRange_IntE(id, lo, hi); }`). Check the
  frame size first (it matched at once here), then compare the slots per case (scripts listing `sp, #N` per case help).
* **Stack slot order of a big function** (from the 0x91C-byte frame of _ZN2vt10FieldScene10CallNativeEi) [BB]: named locals
  of the function body come first (highest addresses, source order), then temporaries of class type,
  then the locals of inline functions by inline depth (all depth-1 locals in source order, then depth 2,
  ...). The original's type-only `StateMachine_Post` messages are depth 1, the `StateMsgArg` temporaries
  of the 0x31.. menu messages depth 2, and the out-of-line constructed text messages (StateMsg_InitText +
  StateMsg D1 StateMsg_Dtor) are deeper still (matched their offsets only through a two-level inline
  `PostTextMsg -> PostTextMsg2 { TextMsg msg(...); }`); multi-word messages (`{vt, type, a, b}`) and the
  AnimalRef/SpriteRef accessors are plain named locals. Offsets of the lowest groups match even when the
  upper part of the frame is still wrong (allocation starts at the bottom).
* **The exact group order, measured** [NS] (small test switches with tools/ra/probe.py, then the whole
  0x91C frame of _ZN2vt10FieldScene10CallNativeEi reproduced offset for offset), from the top of the frame down:
  1. function-scope named locals (declared before the `switch`), declaration order;
  2. all other named locals of the function itself, declaration order - case blocks and nested
     `{ }` / `if` blocks make no difference;
  3. temporaries of the function itself, in creation order (`f(Outer(5, Inner(a)))`: the outer
     temporary is created first, i.e. above the inner one; a conditional temporary `c ? T(a).f() :
     0` keeps its place and adds a "constructed" flag register);
  4. depth-1 inline locals, named and temporaries **mixed** in source order; 5. depth 2; 6. depth 3 ...;
  7. at the very bottom (above the outgoing-argument words) the **small objects** (4..8 bytes seen:
     Items, a GameClockObj, NpcRef, `int` out-parameters, a 6-byte record) in their own groups in
     the same order (small named, small temporaries, small inline locals), then spill slots.
  So a misplaced object says which kind it was. _ZN2vt10FieldScene10CallNativeEi: four named objects at the top (0xEF,
  0xF0 buffers, 0xF3, 0xF7 AnimalRefs), then *every* other message/accessor/argument of the cases as
  temporaries in source order (0xDB's conditional SpriteRef temporary is among them), then the depth-1
  posts, the depth-2 menu template copies, and the text messages and 0x3E's PlayerArg at depth 3.
  Changing one object's kind or depth moves every slot above it, and through the two-instruction `add
  rX, sp, #0x800; add rX, rX, #N` addresses and the spill costs it moves registers everywhere.
* **[NS2] confirmed on the whole function** (_ZN2vt10FieldScene10CallNativeEi MATCH): the four top objects were not
  function-scope locals but the *only named* stack objects (case locals of 0xEF/0xF0/0xF3/0xF7); all
  other case objects were temporaries. Since named locals (any scope) come first in declaration order
  and temporaries follow in creation order, "named objects before 0xDB, temporaries after" and "four
  named, everything else temporary" give the same frame - the code decided: a stack object initialised by
  an **inline constructor keeps `this` in a register across a call inside the constructor** (`add r5, sp,
  #N` before the stores, `str r0, [r5, #8]` after `new[]`), which a function-scope object filled by an
  inline `Init()` member, a free inline taking the pointer, or `*(T *)&obj = T(n)` never do (sp offsets
  folded); placement new on the function-scope object keeps the register but adds a `cmp rX, #0` null
  check. So `this`-in-register after a call in a constructed object = a block-local object with a
  constructor, and the frame then tells which other objects must be temporaries.
* `&T(args)` (address of a temporary) is accepted by mwcc and gives the same code as a named local
  passed by address; passing the temporary to an inline `const T &` parameter computes its address one
  slot earlier [NS].
* **Stack slots follow inline depth** (confirmed on 0x1C30 bytes of frame, 0x0205C660) [BE]: outer-function
  temporaries first (23 `AnimalVar(id).Data()->vfuncXX()` temporaries, incl. the conditional ones of
  `a() == 2 || b() == 1` with their r7 "constructed" flag), then depth-1 inline locals (menu messages,
  `StateMachine_Post(sm, 2)` queries) in source order, then depth-2 locals (the WindowMode3Data copies
  inside the menu constructor), then depth-3 locals. The text messages only landed below the d copies
  when built three inline levels deep (`CE_PostText1 -> 2 -> CE_PostText`): a misplaced slot group means
  a wrong inline depth.
* NpcRef temporaries built inside inline helpers get stack slots after all direct locals [AD]; an hour
  test via an inline `u32 PL_Hour()`: the clock temporaries get their stack slots below the DeadClock [AE].

## Temporaries vs named locals, small objects

* A stack object whose address stays in a register (`add r5, sp, #0x10` used as `this` after a call) came
  from a *temporary* (`TouchAreaRect(x, y, w, h).Contains(p)`), not a named local; inside the inline, the
  stack slots of reference temporaries follow the declaration order of named locals (`int bottom; int
  right;` put `right` at the higher address) [J].
* A field loaded *before* a virtual call whose result it is combined with, but spilled to a stack slot
  below all named locals, comes from a small inline accessor (`(Data() + y * Width())[x]` with `int
  Width() const { return width; }`): the inlined call becomes a temporary evaluated ahead of the
  expression [L]. Inline parameters get their spill slots in declaration order, so the parameter order of
  a helper inline shows in the slots (`SetTile(x, y, palette, chr)`) [L].
* Two stack `AnimalObj`s get their slots in declaration order (declare the one used later first) [AC].
* A byte local per branch for an out-parameter gets one stack slot per branch in source order
  (0x020E2664) [X].
* `MapTile tile;` declared at the top and assigned later gives the ROM's triple stack copy [AE].
* Reusing one loop counter `i` for several loops changes the spill-slot order of the other temporaries
  (1.2, libraries.md); `level[row][x]` vs `lv[row * 17 + x]` only changed the spill-slot order of the
  CSE temps [BD].
* Address-taken parameters spill r0-r3 (`push {r0-r3}`): calls_args.md.
* Stack temporaries kept across an inline (`IsValidPos(pos)` around a rucksack view) became the rotated
  loop condition [O].
* Switch cases with by-value copies [EB]: the ROM's slots were case 8/1/0 temporaries at the bottom in
  reverse source order, cases 9/10 above them in source order: the 9/10 copies are named block locals
  (`case 9: { WinU32x8 d = ...; f(&window, (const Data &)d); return 0; }`), the others temporaries
  (0x0202533C).
* A loop body's local object below a temporary of the enclosing function (HeapArray<u8> at sp+4 under a
  TextStyle temporary at sp+0x10) is a local of an inline helper called in the loop (0x02023E3C,
  0x02023FD8); a block-scope local of the function itself lands above the temporaries.
* `Font_DrawChar16(..., &WinColors(1, 2, 3, 4))`: an aggregate the ROM keeps at the bottom of the
  frame, under the named 2x2 buffer, is a temporary with a constructor, not a named local (0x02023AE4)
  [EB].
* A by-value class argument whose passed copy the ROM keeps *above* the named int locals (built copy
  below them) is a named local (`ItemArg arg = MakeItem(...)`) passed through a namespace view of the
  callee taking `const ItemArg &`; with the by-value prototype mwcc always adds a temporary copy below
  the named locals (0x020DE400 draft) [XL].
* Address-taken out-parameter pairs (`&x, &y`) sharing one slot pair across several branches are one
  pair declared before the branches, not one per branch block (0x020DE400) [XL].
* Wrapping code in an inline helper lets its locals share slots with other inline scopes (frame 0x5C
  -> 0x34 in 0x020DE400) [XL].

## Macros vs inlines

* A rebuild repeated inside one function is a macro (each copy gets its own stack slots and scheduling)
  [U]; function-scope locals (not block-local) for macro-repeated loops [AB].
* A three-times repeated record update in a switch case was not a loop (mwcc does not unroll it) but an
  inline called three times (0x020A5508 `ClearBuilding(12..14)`) [V].
* The explicit-local text post can be wrapped in a `do {} while (0)` macro without adding inline depth [W].

## mwcc stops inlining in a huge function

* In a 32 KB function (Player_Update) mwcc stopped inlining: its small inlines are emitted out of line
  right after it (0x02106B50..0x02106BF4, written here as plain functions) [AE].
* inline_max_total_size [BE]: in 0x0205C660 the text message's constructor and destructor were left out of
  line - `bl StateMsg_InitText` (weak copy of the inline text-message ctor, emitted right after the function
  and also used by the 25 KB _ZN2vt10FieldScene10CallNativeEi) and `bl StateMsg_Dtor` (empty StateMsg D1). Call them
  explicitly from a helper (`CEMsgBuf msg; StateMsg_InitText(&msg, text, 2, 1, 1); StateMachine_Message(sm,
  &msg); StateMsg_Dtor(&msg);`) instead of relying on the budget.
* `#pragma inline_max_total_size(N)` [NS]: when a huge draft leaves an inline out of line that the
  ROM inlines (`bl _ZN11MenuRowsMsgC1...` in _ZN2vt10FieldScene10CallNativeEi once its last case was written), raise the
  budget before the function and call the ROM's out-of-line copies explicitly; the ROM's own cut
  (here only the text-message constructor StateMsg_InitText) is then reproduced by hand.
* Out-of-line inline after a huge caller counted by dsd as part of it: `tools/split_func.py` (core
  MATCHING.md).
* Drafts + generators of the huge functions 0x0205C660 (contest entry Update) and 0x02012BA8 (diary
  Update): status in unsolved.md. [GI]: the diary matched (state_messages.md
  "Message slot groups of the diary"); the contest draft is the master in its `#if 0` block.
* **volatile locals** [BG]: 15 `volatile int` colour values got one contiguous block in declaration
  order at the *top* of the frame (above every spill slot) and a reload at every use; non-volatile
  spilled locals get their slots in an allocator order that is neither declaration nor first use
  (0x02089800: ROM v1..v15 contiguous at the *bottom*, below the spills; `int c[15]` and a local
  struct are scalarised and behave like plain locals). Solved [CD]: the values are plain spilled
  locals assigned by ternaries (`vN = c ? N : 0`), whose spill slots follow declaration order
  (regalloc.md "Bit tests, self-ternaries").
* Memory locals vs spill slots [CD]: address-taken locals (a used `int *p = &v`), arrays and
  volatile locals always sit at the top of the frame (in an inline: ascending), spill slots below;
  locals at the bottom of a frame in declaration order are spill slots, not memory objects.
* A clock temporary that the ROM keeps at the lowest slot, below nine inline-parameter copies, was
  two inline levels deep (`ResetClock() -> SetClockTime(...) { GameClockObj()->Set(MakeTime(...)); }`)
  (0x020A30A0 draft) [BG].
* Out-parameter temporaries [BG] (0x0203FD50): `Player_GetBirthday(&tmp)` writing one byte, called once
  per use with its own byte slot, is a temporary of `struct BirthdayTmp { u8 day; BirthdayTmp() {
  Player_GetBirthday(this); } u32 Season() const { return (u32)day / 30; } }` - the inline accessor makes
  mwcc compute the value right after each construction (a plain `.day / 30` defers the load); a
  user-declared destructor reorders all constructions to the front of the full expression.
* [PU] Three clock temporaries in source order at sp+0x38/0x34/0x30 = the hour test spelled out in
  the function (`GameClockObj()->GetTime() / 1500 % 24 == 5`); through a `PL_Hour()` inline its clock
  fell to the lowest slot. A MapTile triple copy below an address-taken case-block `int index;` needs
  `MapTile tile;` declared without initialiser in the later block (Player_UpdateAction).
* [PU] Player_Update (mwcc stopped inlining): its clock is `PuClock() { VtPureVirtualBase_SetVtable(&vtable); vtable
  = vtbl_ClockVar; } ~PuClock() { ReadingList_ReturnSelf(this); }` and its posts `PuMsg(type) {
  Player_InitStateMsg(...); } ~PuMsg() { StateMsg_Dtor(this); }` inside an inline `PU_Post(sm, type)`
  (sm loaded before the constructor; each post its own 0x28-byte depth-1 slot in source order).
* **[PU2] Player_Update's whole 0x5B8 frame** (all offsets as in the ROM after these, measured with a
  difflib-aligned `sp`-offset map of the fmatch listing):
  - the whole function needs `#pragma inline_max_total_size(100000)` (with the default budget mwcc left
    PuMsg / PuClock out of line, `bl _ZN5PuMsgC1Ei`);
  - **all 32 posts one form**: the inline `PU_Post(sm, type)` (depth 1). The helpers' named-local macro
    forms (`{ StateMachine *sm = ...; Msg msg; Player_InitStateMsg(&msg, t); ... }`) put their messages
    at the top of the frame (named locals) instead of in the source-ordered message group;
  - the outdoor test's clock is a **depth-0 temporary in an `if` condition** (`#define PU_IS_OUTSIDE(s)
    (PuClock(), Map_IsIndoors(PU_MAP(s)) ? FALSE : TRUE)` in a nested `if`, no `&&`: the value is
    computed, the clock destroyed, then tested - the ROM's `moveq r4; movne r4; dtor; cmp r4`); as an
    inline with a `PuClock clock;` local it fell below the hour tests' clocks; the hour tests stay
    depth-0 temporaries (`(t = PU_HOUR() == h) && (t = PU_MINUTE() == m)`; inside an inline the minute
    clock took the higher slot);
  - case 9's 0x10-byte PlayerArg10 temporary built inside an inline (`PA_SetArg10(&sa2, k)`): ROM slot
    among the depth-1 messages; as a depth-0 temporary it sat above them;
  - case-local `StateArg`s (case 9) and case 3's 0x18-byte object are named locals (top of the frame).
* [PU2] **Spill slots are handed out in ascending node number from the bottom** (sp+0x14 first, above
  the outgoing arguments): the ROM's order case 18's attr < `action` < case 14's `m` < case 3's attr
  came from making `action` an inline's result (`static inline int PU_Action(Player *p) { return
  p->action; }`, a front-end @ temp numbered between the CSE temps and the named locals) and case 14's
  `m` a named int (`int m; ... m = (s16)(GetSize() / 100);` - an `s16 m = ...` merges into the s16
  conversion CSE temp) (helper RA).
* **`add rX, sp, #N; ldrb rY, [rX]` after a call = a class returned by value** [CD] (0x0203FD50,
  matched): a small *non-POD* class (`struct Birthday { u8 day; Birthday() {} ... };` - any
  user-declared constructor) returned by value comes back through a hidden pointer (`add r0, sp, #N;
  bl f`), and mwcc reads the result through a rematerialised address register instead of folding
  it into `[sp, #N]` - but only for some reads (in a full expression with two such calls, the later
  read was unfolded, the earlier one folded, exactly as in the ROM). So `Player_GetBirthday` is
  `extern "C" Birthday Player_GetBirthday(void);` used as `Player_GetBirthday().Season()`, not an out-parameter
  filled by an inline constructor (that folds every read, whatever the accessor: reference, volatile,
  bitfield, by-value copy, `Self()`, null-checked pointer). A 1-byte POD would be returned in r0
  (`and rX, r0, #0xff`). The same unfolded form with two word loads is a by-value struct copied
  into a member (RomArchiveCtor 0x020C0F30, FSFileID).

## Round 13 notes [MID2]

* **A 16-byte argument copy at the bottom of the frame, below the by-value copies of its accessors** (none
  elided): a POD struct read through by-value accessors each called on its own inline copy,
  `TsCharL(TsSub(arg->sub)), TsExprL(TsSub(arg->sub))` with `TsSub(const T &s) { return s; }`
  (TalkState_Construct 0x0200C1A0 MATCH); an inline taking the struct by value elides the last copy.
* A day stamp kept on the stack (strh/reload) only as a function-scope local with an empty destructor;
  inside a `{}` block mwcc removes it (CalendarState_Construct 0x02008D2C draft).
* Per-call stack copies of a position before each `InRange(const int &)` call come from small inlines
  taking `int pos` by value (`StIsEquipPos(pos)`); passing the parameter itself makes it address-taken
  (`push {r0-r3}`) (0x0201C9C8).

## Round 15 notes [DR3]

* **Spill-slot order = descending vreg number**: named locals first (first declared = highest address),
  then @temps, then parameters. `*p++` is split by IRO_SerializeAllAssignments into an @temp holding the old
  p, and that temp is spilled instead of p: write `x = *p; p++;` / `*w = v; w++;` so the named variable keeps
  its slot; declare the spilled locals in ROM slot order (SpriteGfx_RepackCells 0x02127510, SpriteMgr_AddCellOams).
* A spilled int local used in u32 arithmetic: `typcon(prio)` is hoisted as a loop-invariant @temp and gets
  a temp slot; make the operand types agree. One counter reused for two loops: IRO_SplitLifetimes turns one
  of them into an @temp (temp slot) - use separate counters (SpriteMgr_AddCellOams).
* A message-argument object that must sit below an address-taken named local declared later: pass it
  as a temporary, `f(&Arg(v))`, not as a named local (StorageMenu_Update 0x0201CF64 [NU]).
* Message 5 with {1, 0} (SpriteMapScreen_Init 0x02065F40, 0x02060F7C [NU]): `{ StateMsg msg(5);
  msg.arg.value = 1; *(u32 *)&msg.arg.b4 = 0; StateMachine_Message(self->owner, &msg); }` in a nested
  block puts its slot above the TalkArgSub temporary; a `u32 *p; p[0] = ..; p[1] = ..` form gives an
  `stm` and keeps the 0 across the call.

* **Clamp slot order** [EX] (MapAreaView_Update 0x02004D18): an all-by-value inline `Clamp(int lo, int v,
  int hi)` gives ascending slots hi, v, lo; `(const int &v, lo, hi)` does not.
