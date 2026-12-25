# Items, struct copies, by-value objects, aggregate initializers

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches except the four listed in [unsolved.md](unsolved.md).

Symptom: halfword copies in the wrong order, block copies (`ldm/stm`) where the ROM copies member-wise
(or the reverse), stack copies of items passed to calls, constant halves loaded from .rodata.

## Copy-construction vs assignment

* Copy-*construction* of a small struct from a global (`Item a = s_EmptyItem;`, a member initializer)
  is a block copy by halfwords (`ldrh/strh` pairs, through a stack temporary), *assignment* (`a = b;`)
  copies member-wise (`ldrsh`/`ldrsb`).
* A member-wise copy of a POD needs a user copy constructor or field-by-field init (a plain POD copy
  becomes `ldm/stm`). Struct copies through a by-value setter with a user-written copy constructor
  reproduce global→stack→field copies.
* Struct copy of a function's by-value result into a member as `add rX, sp; ldr; ldr; str; str` is
  copy-*construction* in a constructor init list (`: file(FileObj_PathToId(path))`); the vptr store before
  it came from a base class whose constructor stores it (`struct VtPtr`, cpp_classes.md, 0x020C0F30) [AB].
* `MapTile tile;` declared at the top and assigned later gives the ROM's triple stack copy [AE].
* Both source fields loaded before the first store into a stack Item (`ldrsh id; ldrsb variant; ...;
  strh id; ...; strb variant; strb count`): build the new value in a second local and assign it (`Item
  add; add.id = item->id; add.variant = item->variant; add.unk3 = n; slot = add;`); direct field stores
  and an inline setter re-load after each store (0x020B9EE8, 0x020BA018, 0x020BA148) [EB].
* A 0x20 / 0x1C byte block copy (`ldm/stm` 4+4 / 4+3) of a struct with nested members is a flat
  `struct { u32 w[8]; }` assignment: the nested-member struct copies member-wise (0x020251C4, 0x02025220,
  0x02022B9C) [EB].
* **Dead stack copy of a payload, words forwarded from registers** [NS2] (helper H9D, _ZN2vt10FieldScene10CallNativeEi
  case 0x9D): nested temporaries `self->arg = NsStateArg2(2, NsSub4(a2, a3, k, v));` where the outer
  constructor *assigns* the payload in its body through a pointer cast: `NsStateArg2(int k, const NsSub4
  &s) : unk0(k) { sub = *(const StateArgSub *)&s; }` (NsSub4 has an init-list constructor). The cast keeps
  the inner temporary in memory (its stores dead and scheduled late, below the outer temporary) while the
  copy into `sub` is forwarded from the registers. Copy-constructing it in the init list, or assigning
  the same type, scalarises the inner temporary away; compound literals are accepted by mwcc but give
  other code. Init-list copy-construction is what 0x9E's `NScreenStateArg(4, NScreenArg(a1))` needs
  instead (the scalar forwarded, the array tail copied with ldm).

## Item copied high halfword first

* A 4-byte Item copied high halfword first (`ldrh [+2]` before `ldrh [+0]`) matched as an explicit
  two-halfword copy (`hi` then `lo`) [O].
* A table Item copied *high halfword first* (`ldrh [#2]; ldrh [#0]; strh hi; strh lo`) matched with an
  inline `CopyItem(&item, &tbl[n])` that assigns `((u16 *)dst)[1]` then `[0]` (no declaration form of
  `Item item = tbl[n]` does it) [Q]. One that resists the CopyItem idiom matched with two volatile
  halfword reads (0x0209E51C) [T].
* An Item returned in r0 and copied to a local whose variant byte is stored later from the copy's
  halfword register: read `u16 hi = *(u16 *)&item.variant;` right after the copy (0x020E78C8) [X].
* An Item returned in r0 that the ROM stores to a stack temporary by halfwords and then copies to
  *two* more stack slots (`strh r0, [sp]; ... strh lo, [sp, #8]; strh hi, [sp, #6]; strh hi, [sp,
  #0xa]; strh lo, [sp, #4]`, then member-wise `*out = ...` or `.id` from `[sp, #8]`): `Item it =
  Item(obj.Data()->vfunc54(-1));` - the explicit functional cast adds the second copy;
  `Item it = call()` gives one copy (0x020C78EC, 0x020D25BC) [LO].

## Items passed by value [X]

Shipment_ShipItem: a class with a user copy constructor copying two halfwords is passed as a pointer to a
stack copy; to get the built item *below* the argument copy, build it in an inline function and return
it through a reference (`ItemArg &r = item; return r;` - a plain `return item;` is NRVO'd and the copy
disappears).

## Aggregate initializers and templates in the TU's .rodata

* Aggregate initializers `{id, variant, 1}` load the constant half from a template in the TU's .rodata
  (s_ItemFromFound_0 + 0/+2/+4): write `((u16 *)&item)[1] = s_ItemFromFound_0[k];` with a non-const extern (a
  const one is hoisted out of the loop) [X].
* **Aggregate initializers with a constant field** (`Item item = {id, variant, 1};`, also a compound
  literal `&(Item){...}`, which mwcc accepts in C++) copy the constant half from a template in the TU's
  .rodata (`ldr =sec; ldrh [#0xf6]`, offsets above 0xFF from `sec+0x100`), with the object's address
  computed into a register *before* the stores (`add r2, sp, #N` ... `mov r0, r2`) [BA]. Without owning
  the .rodata: a temporary of a struct that copy-constructs its base from the template field of a view of
  the section-start symbol, `struct CopyItem : Item { CopyItem(const Item &t, int id, int v) : Item(t) {
  this->id = id; variant = v; } };` passed as `&(const Item &)CopyItem(s_ScriptRunner_CallNative_0.tmpl7D, id, v)` -
  identical code and slot group; field stores of the template half, a member-wise `*this = t`,
  reference/pointer helpers and by-value argument classes all gave the address after the stores or the
  stores through the register. `Item item = CopyItem(...)` gives the ROM's temporary + halfword copy into
  a named item.
* An item built from a template in the TU's .rodata (`ldrh [=sec, #0xfe]` + a second literal `sec +
  0x100`, ldrh offsets stop at 0xFF) is `Item item = tmpl; item.id = x;` with the template declared as a
  field of a view struct of the section-start symbol (0x0210E8B4) [AD].
* `Item item = {0};` for zeroing stores through a pointer register [BB].
* **Items built in stack slots below a copy** [FX] (0x020B97C4): `{src.id, src.variant, n}` items at the
  lowest slots (below a named item and its source) are locals of small static inline helpers that
  build and pass them (`SetSlot1(item, rest)` with `Item t; t.id = ...; Player_SetHeldItem(&t);`); the
  aggregate with the constant 99 (only the high half from the .rodata template, `ldrh [=s_SetSlot1Full_0,
  #6]`, then `strh id; strb variant`) as `((u16 *)&t)[1] = ((const u16 *)&s_SetSlot1Full_0)[3];` before the
  field stores. The one copied by halfwords into a named item is `Item t = MakeItem(item, n);` with
  `Item &r = add; return r;` in the inline.
* **Chain of halfword copies through two temporaries** (`strh [sp]` from one of two calls, then
  `[sp] -> [sp+8], [sp+4]`, a third call straight into `[sp+4]`, then `[sp+4] -> item`): a nested
  conditional of dereferenced call results, `Item cur = slot != 2 ? (slot != 1 ? *f0() : *f1()) :
  *f2();` - the `!=` conditions give the ROM's branch layout (else-arms first) (0x020B90B4) [FX].
* An early exit repeated after every step (`cmp r4, #0; beq end` to one shared epilogue `sub r0, amount,
  rest`) is `if (rest == 0) goto end;` - `return amount - rest;` gives a predicated epilogue per exit
  (0x020B97C4, 0x020B9BC8) [FX].

## Zeroing and small unions

* A `str rZ, [sp]; strh rZ, [sp, #4]` zeroing of a 6-byte block is a union with a u32 (`attr01 = 0;
  attr2 = 0`, NitroSDK GXOamAttr style) [J].
* A local `s8 used[52] = {0};` gives the unrolled countdown zero loop (`mov r0, #13; strb x4; add #4;
  subs; bne`), a 13-byte `= {0}` array 13 single `strb`s; an explicit `for` loop does not [P].
* `StateMsgArg` / TalkArg zeroing: state_messages.md.
* **Header copied out of a .rodata template through a stack copy** [BG] (0x020A30A0 draft): `ldm/stm`
  of 0x20 bytes to the stack, then field by field into GameData+0xC (bytes alternate `ldrb/strb`, the
  {u16, u16} pairs and the last two bytes load both halves first): `Header h = tbl.header;
  *(Header *)&gd->playerBirthday = h;` - the implicit member-wise operator= of a struct with nested
  2-byte-aligned pair structs (`struct HPair { u16 a, b; }`). Field assignments, `HPair(h.x)` casts
  (adds a temporary) and explicit two-local copies all alternate.
* A table pair copied as `strh` to a stack temporary + `ldrsh` back + `strh` into the record (nine
  times, one slot each) is `dst = S16Pos(tbl[i])` or a by-value inline parameter `SetPair(&dst[i],
  tbl[i])` (the latter puts the temporaries one inline level deeper) [BG].
* **A depth-1 Item local below the by-value copy** [MID] (0x020DBDF8 draft 99.2 %): build the Item in an
  inline helper (SW_ShipItem3) so it gets the inline's stack depth.
