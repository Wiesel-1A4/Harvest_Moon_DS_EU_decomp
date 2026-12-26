# Calls and arguments

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Symptom: argument registers or the order of argument computations around a `bl` differ, or a register
"seems not to be set". Tags in brackets name the batch.

## Evaluation order: right to left

* Call arguments are evaluated right to left: a temporary passed as `const T&` is built first and its
  address lands in a callee-saved register.
* Arguments right of a conditional argument are evaluated first (`f(a, cond ? x : y, b)` loads `b`
  before the branches); when the original loads them after, cache them in locals before the call.
* Shifts the ROM computes before a call in the argument list (`f(GetMap(), a >> 12, b >> 12)`) need
  locals (`int ty = b >> 12; int tx = a >> 12;`) [X]. An argument loaded before a call in the argument
  list needs locals in ROM order (`int anim = self->unk3C; int dir = Entity_GetPosConst(self)->dir; f(self,
  dir, anim);`) [AE]. `int dir = f(self)->dir; g(self, dir, 0, 0);` fixed the argument scheduling where
  `g(self, f(self)->dir, 0, 0)` did not (0x02113418) [AD].
* `MTX_Scale22_(&m, f(), f())` evaluates the right argument first; the ROM needed `fx32 sy = f(); fx32 sx
  = f(); MTX_Scale22_(&m, sx, sy);` [S].
* Direct-call arguments the ROM evaluates right to left (Size() before At(0)) were a local computed
  first (`u32 bytes = a->Size(); DC_FlushRange(&a->At(0), bytes);`); the same expression as an inline
  member's arguments (FileObj::Read) is already right to left [AB]. `memset(a->Begin(), c, a->Size())`
  needed `int n = a->Size();` first (Size is called before Begin in the ROM) [BA].
* Day of year `season * 30 + day` computed day first: an inline taking the two values as arguments
  (`DayOfYear2(c->GetSeason(), c->GetDay())`); any operand order of the plain expression evaluates the
  multiplication first [BA]. `f(Tint_Hour(clock), Tint_Minute(clock))` evaluates the minute first like
  the ROM (loops_arith.md) [BD].
* An inline setter taking a call result (`SetX(&spr[i], f())`) evaluates the call before the address [T].
* Loads of `self->x` / `self->y` the ROM does before the `GetMap()` of the first argument
  (`Warp_Find(self->GetMap(), x, dy + y, NULL)`) need `s32 y = self->y; s32 x = self->x;` first
  (0x020CACB4) [FA].

## Registers that seem unset

* **A register an argument seems not to set is a real parameter** [AE] - `ldr r1, [self, #0x3c]` used
  for a compare and then left in r1 for `bl Player_BobHeldItem` means `Player_BobHeldItem(&self->unk98,
  self->unk3C)`; check the callee's first instructions for `cmp r1` before fighting the allocator (also
  `Entity_SetHeight(self->unkF8, 0x1400)`, `FarmAnimal_ListReturnToFarm(obj, id)`).
* **A register the ROM never touches in a loop is a pass-through argument**: FarmAnimal_ListGiveBirth left r1 alone
  because it forwards its second parameter to Barn_ReleaseAnimal(id, out) [AC].
* A tail call whose r0 is a stored constant means the callee takes that argument [Z].
* **A value that must stay live for no visible reason may be a hidden argument** [PU] (0x0210C148
  MATCH): sim.py `--add` reproduced the ROM only with held.id live through a later block; the callee
  `Field_PutDownItem` takes a 4th parameter (`mov r6, r3` in its prologue) and held.id already sat in
  r3, so passing it costs no instruction: `Field_PutDownItem(map, x, y, d->held.id)`.
* **A map loaded before two argument calls** [PU] (Player_Update): `ldr rM, [self, #0x204]` *before*
  `bl Player_PosToCell` x2 and `bl Map_GetAttr` = a small inline `PU_Attr(Map *map, s32 x, s32 y) {
  return Map_GetAttr(map, Player_PosToCell(x), Player_PosToCell(y)); }` (inline parameters are bound
  first); the direct call evaluates the two calls first and loads `self->map` last.
* Shop_CalcBuyLimits takes (stock, icon, variant, price, 0): a call whose `r3`/`[sp]` seem unset reuses the
  price and the `[sp] = 0` of an earlier money test [R]. `Shop_CalcBuyLimits(..., 1)` = limits in medals
  (state 0x4B), 0 = money [U].
* A constant in an unexpected argument register may be reused by the *next* call (the first-frame test,
  regalloc.md) [U].
* A value read into a register before a virtual call and then stored (`ldr r5, [sp]` before `blx
  Offset`) is an inline helper's by-value parameter (`HeapArray_Alloc(table, count)`) [AB].

## Declared types of the callee

* A prototype with a narrower parameter (`u16`) adds `lsl/lsr` in the callers: when the ROM callers do
  not narrow, the parameter is `int` (ConsObj_Load, Icon_LoadGraphic; callers that do narrow cast, e.g.
  `ConsObj::NextTileSlot()`) [N].
* A callee-side `and #0xff` of an argument the caller already narrowed (`(u8)idx` passed to two calls,
  recomputed for each) comes from a `u8` parameter in the *callee's* prototype; an explicit `(u8)` cast at
  the call site is CSE'd into one register. `(u16)param` stored into a bitfield keeps the `lsl/lsr` pair
  (an `int` parameter with the cast; a `u16` parameter not) [V].
* **The declared return type of a callee schedules the caller**: changing a local `void
  FileObj_Seek(...)` (FileObj seek) to `BOOL` moved instructions in its callers (0x021266EC); keep the
  users' own declarations when centralising prototypes [AB].
* **The callee's declared parameter type schedules the caller's argument**: the callers
  0x020BFD78/0x020BFDE0 compute `tint & 0xff` before the argument moves only when they see the amount as
  `u16` while the definition needs `u32` - a namespace view (`namespace palblend { extern "C" void
  Pal_Blend(u16 amount, ...); }`) gives each side its type [BD].
* `NpcRef::GetAffection` returns `int` (callers compare signed: `bge/movlt`) [Q]. A `smulbb` of a call
  result means the callee returns s16 [W].
* `__cxa_vec_ctor` (0x02147414, array construction) must be declared returning `void *` [L];
  `__register_global_object` too (cpp_classes.md) [BC].
* A by-value 8-byte struct parameter is passed in r2/r3, not through a pointer [EB]: when the ROM's
  caller copies a block to the stack and passes its address, the callee takes `const T &` and the caller
  makes the copy (a temporary `T(*(const T *)src)` or a named local, see stack_frames.md) (0x02022824,
  0x0202533C).
* Placement constructions of polymorphic modes whose constructors are still C functions [EB]:
  `struct NewWindowMode2 { NewWindowMode2(BottomWindow *o, const WinU32x2 &t) { WindowMode2_Construct((WindowMode2
  *)this, o, t); } };` and `new (self->mode) NewWindowMode2(self, WinU32x2(...))` give the ROM's `adds
  r0, rX, #off; popeq` null test per case and the stack copy (0x02022824).
* **A `bool` parameter passed on unconverted** [SH2] (0x0206D55C Shop_Buy, helper sb): the ROM passes
  the incoming r3 straight to `Shop_CalcBuyLimits(..., bool)`; with an `int` parameter mwcc converts it
  (89 %). Declared `int Shop_Buy(ShopStock *, Item item, u32 price, bool medals)` (game/ShopState.h).
  Same function: `cmp r8, r1; bls` on an `ldrsb` count is `(u32)count > self->specialCap` with `s8
  count` (a `u32 count` local permutes all callee-saved registers), and a ROM that predicates only the
  first arm (`strbls; movls; bls skip`) was `if (rest > cap) { a; b; } else { c; d; }` - `rest <= cap`
  with swapped arms, `cap >= rest`, goto and do/while(0) forms predicate both arms. MATCH.

## Reference and variadic parameters

* `f(const u32 &id, ...)` called with an `int` gives the ROM's `str rX, [sp, #N]; add r0, sp, #N` copy
  with the value kept in a register (InRange_IntE, "is entity in list"); with `const int &` the variable
  itself is addressed and lives on the stack [BB].
* An inline item builder taking the found id by `const s16 &` (`FoundItemRef(self, found)`, the id is
  a stack local filled by the previous call) moved the item temporary's `add rX, sp, #6` ahead of the
  record address and gave the ROM's zero/bitfield registers in 0x020DF31C; the by-value `s16` / `int`
  versions (the matched sibling 0x020DFE0C uses one) or a named item local did not [XR].
* Address-taken parameters (`InRange(pos, lo, hi)` with references) make mwcc spill all of r0-r3 (`push
  {r0-r3}`) [J]. A `push {r0-r3}` plus `add rX, sp, #N` of a u16 parameter is its address passed on
  (`InRange_U16(&code, &r->first, &r->last)`) [BD].
* Constants passed to a `const int &` parameter (an out-of-line `const int &Max(const int &a, const int
  &b) { return a > b ? a : b; }`) are one 4-byte .data object per call site (s_ShadowRight8_Level3..): pass the
  extern `const int data_X` objects until the data pass [BD].
* `TextRenderer_Print` (TextRenderer draw) and `TextPrinter_Printf` (TextPrinter draw) are printf-like variadic
  functions: declare them with `...`, a fixed prototype changes the register allocation of the constant
  stack arguments (src/phone_menu_0202acc8.cpp).
* Varargs definitions: `include/stdarg.h` (MSL style `va_start` = `bic #3; add #4`) [L].

## Which field is passed

* The quantity purchase (`ListCursor_UpdateQuantity`) passes the entry's `icon.id`, not `unkC` (unkC is only
  tested): passing the tested field makes mwcc keep its address in a register [U].

## Inline parameters and the call order [MID]

* An inline whose argument is an expression over a call result (`IsValidIndex(view, q - items->Begin())`)
  evaluates the argument (the subtraction) before the calls in its body; the ROM's `Begin(); Size();
  sub; cmp` order needs the expression inside the inline (`IsValidPos(view, q)` computing `q -
  view->items->Begin()` itself). Its `bool` result is still materialised (`movhi/movls; cmp`), which
  identifies an inline predicate (0x020B8DFC draft). A `find_if` loop whose predicate field is re-read
  each iteration (`ldr r1, [sl]`) takes the predicate by `const P &` and is written `while (first !=
  last && !pred(*first)) ++first;` (the `for`/`break` and `return first` forms rotate the loop).

* `mov r1, #0` before TextWindow_Construct is a real second parameter `(TextWindow *self, int main)`
  (FarmAssetsMenu_Construct 0x02039BBC MATCH) [MID2].
* **Operand order of a compare of two calls** [FP] (0x020C473C): `labs(dy) > labs(dx)` evaluates labs(dy)
  first, `labs(dx) < labs(dy)` gives `cmp dx, dy; bge`; the ROM's `labs(dx)` first + `cmp dy, dx; ble` is
  `long ax = labs(dx); long ay = labs(dy); if (ay > ax)`.
* **A value kept in r2 across a whole range test with no visible use = the callee's third parameter** [OX]
  (Prowler_Update 0x0211FB10 MATCH after 4 rounds of register-numbering analysis): ROM `ldrsh r2, [self, #0x7c]`
  before a `-1` test, r2 untouched through four compare blocks, then `ldr r0, [self, #0x70]; mov r1, scene; bl
  FarmAnimal_ListAttack` - the index was the call's third argument (`FarmAnimal_ListAttack(FarmAnimalList *, int, int id)` reads
  r2), coalesced into physical r2 (no r2 def in between), so `mov r2, r2` vanished. sim.py had asked for exactly
  that: `--add tx-idx --add ty-idx` + idx coloured before x. Before any numbering study of a value that "lives
  too long", check every callee after its last visible use for an argument register the source does not set
  (`python tools/func.py CALLEE`: first instructions read r2/r3).
