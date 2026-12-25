# Addressing: records, element pointers, folded and unfolded offsets

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches except the four listed in [unsolved.md](unsolved.md).

Symptom: an address computed as base + offset where mwcc folds it (or the reverse), index and base
registers swapped, an `mla` + `add #k` form lost, or a pointer copy (`mov r1, r4`) missing.

## Record index vs GameData pointer registers (volatile id through an inline)

* Record setters of `{vptr, id}` accessor objects where the ROM loads the id into ip/r3 and the GameData
  pointer into r0 (`ldr ip,[r0,#4]; ldr r0,[lit]; add r0,r0,#..; add r3,r0,#..; sub r2,ip,#K; mla
  r3,r2,..,r3`) only matched with the id read first through a volatile read: `int id = *(volatile int
  *)&self->id; Rec *rec = &gd->arr[id - K];` (inline `RecOf(self)`); ~30 plain forms (locals,
  references, inlines, casts, member functions, pointer arithmetic, other compilers/flags) all gave the
  swapped allocation. Clamping setters: clamp before or after RecOf depending on where the ROM's `cmp`
  sits. The NpcRef setters 0x020AFBA4.. have the same shape [T].
* **Index above the GameData pointer** (`ldr r0, =gd; ldr r2, <index>; ldr r1, [r0]; sub r0, r2, #K; add
  r0, r1, r0, lsl #N`, every plain form gives the index the lower register): read the index through a
  volatile access *passed into an inline record accessor* - `Rec61A8(*(volatile int *)&id)->unk2` with
  `inline Unk61A8Rec *Rec61A8(int id) { return &((Unk61A8Rec *)gd->mineCreatureRecs)[id - 0xb3]; }` (0x0210E904),
  `BRecV(*(volatile u8 *)&warp->map)` (0x02110888; also an inline returning the volatile read). The
  volatile read written directly in the subscript does not do it [AD]. Same for an entity position
  record: `PL_EntityPos(*(volatile int *)&self->data->unk18)->map` (`inline EntityPos
  *PL_EntityPos(int id)`, 0x0210D2CC: `ldr r0, [gd]; ldr r2, [data, #0x18]; add r0, r0, r2, lsl #3`);
  only the read needed it, the later store through the same index is plain [NM].
* Long runs of stores into `GameData` records indexed by `self->id - 0x34` (`ldr ip, [self, #4]; ldr r0,
  [gd]; sub ip, ip, #K; mla r0, ip, r2, r0` with id and index in one register): pass the id read through
  a volatile access into an inline accessor (`PetById(*(volatile int *)&self->id).field = 0;`, also
  `PetLove(*(volatile int *)&self->id)` for a record base kept by `Unk5E64::Six`); the plain macro/inline
  forms put the id in r0 and the GameData pointer in lr [BC].
* A record pointer whose id/base registers came out swapped matched with `int id = self->id; ...; Rec
  *rec = RecOfId(id);` (inline taking the id, 0x020DDF9C) [X].

## Recomputed index for a read and a write [BC]

The batch S unsolved item 3 shape (`mla` for the load, `sub; mla` again for the store, id loaded once):
`int id = self->id; s16 v = pets->Six(id - 0x34) + 1; if (v > 1000) v = 1000; pets->Six((u32)id - 0x34) =
v;` - the `(u32)` makes the second index a different expression, so mwcc does not CSE it (0x020FA504).
(0x0208DA1C, the original case, is still listed in unsolved.md.)

## Unfolded `id - K` and record bases

* An `id - K` that the ROM keeps unfolded after `id = idx + C` (`add #0xb; sub #3`) needs the id unsigned
  (`struct BuildingRef { u32 id; ... &arr[id - 3] }`, `entityPos[(u32)(i + 0x37)]`) [V]. `add rX, i,
  #0x37; sub rY, rX, #0x37` kept unfolded: `u32 id = i + 0x37; rec = &animals[id - 0x37]` [AC].
* `arr[(u32)i]` keeps one shared `i*size` when two arrays are indexed by the same `i` [T].
* **`(gd + base) + i * 8` then `[#field]`** (`add #0x3dc; add #0xc00; add r0, r0, rI, lsl #3; ldrsb
  [#4]`) where inline, member, cast and pointer forms fold base + field (`add rI, lsl #3; add #0xf00;
  ldrsb [#0xe0]`; batch X unsolved: 0x020DECC8, 0x020EB1C4, 0x020EB8BC). Forms that keep it unfolded:
  * `FarmBuildingRec *b = Buildings(); b += map - 0x41;` (a pointer assigned twice stays a real
    variable) gives the unfolded `(gd + base) + i * 8; ldrb [#field]` form [AD];
  * an inline *member function returning a reference* (`add #0x170; add #0x6000; add idx, lsl #3; ldrb
    [#1]` from `PL_Farm()->Get(id).type`, `FarmBuildingRec &Get(int id) { return recs[id - 0x41]; }`;
    all cast/pointer forms fold - worth trying on the batch X cases 0x020DECC8 / 0x020EB1C4) [AE];
  * an inline *member* `gd->Rec(n)->f` keeps `base + i * 8` unfolded [BB].
  * **solved for the batch X cases** [LO]: 0x020EB8BC with `FarmBuildingRec *b = (FarmBuildingRec
    *)gd->farmBuildings; b += map - 0x41;` in the switch case; 0x020DECC8 with an inline `EntityPos *p =
    gd->entityPos; p = (EntityPos *)((u8 *)p + id * 8); return p;` - the byte-offset form makes its
    `id * 8` a value mwcc CSEs with the later `PosOf(id)` uses (`lsl r6, id, #3` computed once, as in
    the ROM; `p += id` gives the unfolded address but no shared `id * 8`). The member-reference form
    (`PosTab()->Get(id).map`) still folded here.
* **Unfolded record address with the base in the lower register** (`add #0x2ac; add r2, #0x5c00;
  sub r3, id, #0x37; mla r2, r3, r0, r2` where the twice-assigned pointer gives base r3 / index r2):
  reassign the index inside the inline - `inline AnimalRec *FaRecAt(int id) { AnimalRec *rec =
  gd->animals; id -= 0x37; rec += id; return rec; }`, called once per field
  (`map->id == FaRecAt(self->id)->b.values[0] && FaRecAt(self->id)->b.flag0`; a `rec` local
  swaps the registers again). 0x020D1E70, 0x020D497C [LO].
* A constant record index whose base the ROM keeps (`add #0x264; add #0x5c00; ldrsh [#0xc]` where `C(0)`
  folds to `add #0x5e00; ldrsh [#0x70]`): `int i = 0; ... C(i)` (0x020F81E0) [BC].
* `dst = base; dst += offset` kept `base + offset` after a call where `base + offset` in the argument
  list did not [L].
* `x + (y - 6) + 3` is folded unless the sum is a named local first [J].

## Block base kept for a constant record field [TH-PDP]

Symptom (Player_ThrowHeldItem 0x0210D4C0): the ROM keeps the block base for a constant-index record field,
`add #0x264; add #0x5c00; ldrb [#0x2f]` (GameData+0x5E93 = `sub5E64.recs[1].unk17`), where the draft folds it
to `add #0x5000; ldrb [#0xe93]`. Fix: a local view with a member returning a *reference*, re-read in every
test of the if/else chain:
`struct PL_Pets { Unk5E64Rec recs[3]; u8 &B17(int i) { return recs[i].unk17; } };` and
`((PL_Pets *)&g_GameData->sub5E64)->B17(1) < 0x34` … `< 0x100`. Reading it once into a local, a member
returning by value, a local index, a twice-assigned pointer, `u8 *` / `rec += 1` forms all fold (12 tried).

## Element pointers vs indexing

* `&array[i - 3].field` keeps the `mla` base + `add #4` only through an inline taking the element pointer
  (`DrawIcon(&icons[i - 3])`) [J]. Sprite helpers taking the element pointer (`Sprite_SetAnim(&spr[i], a)`
  -> `SpriteAnim_Play(spr->unk14, a, 0)`) keep the `mla; add #0x14` form [P].
* A table row picked by index for `MI_CpuCopy8`: `data + idx * 0x14` on the `char[]` symbol gives the
  ROM's `mul` by 0x14; a cast to a 2-byte struct pointer (`(MineSpawn *)data + idx * 10`) gives
  `* 10, lsl #1` (0x020E104C) [XL].
* Inline index helpers: an `int id` parameter with `[(u32)(id - 0xb3)]` keeps the unfolded `add #0xb3;
  sub #0xb3`; a `u16` parameter truncates `id` for other uses the ROM does not truncate (0x020E104C) [XL].
* Unrolled code addressing `arr[k].field` with folded constant offsets needs a macro (an inline taking
  `k` leaves `base + k * size` unfolded) [O].
* A `mov r1, r4` copy of an element pointer before two stores is an inline *member* function on the
  element (`((EffectSprite *)&arr[i])->SetY(y)`, 0x0211021C; a static inline folds the copy) [AD].
* `self->cards[i * 2 + n]` induction pointer: loops_arith.md [P].
* Shop goods-list rebuild in the buy functions (matched 0x0207F978, 0x02082A60, 0x0207E174, by a helper)
  [U]: loop counters declared `u8 y, i, icon, n` in that order; the icon block writes `&self->icons[icon]`
  for the calls, `self->icons[icon].pos.x/.y/.unkC` for the fields and shows the sprite with the
  UiDrawable inline `self->icons[icon].SetVisible(1)` (not `UiPos_SetVisible(&...pos, 1)`); where the ROM
  keeps the element pointer in a callee-saved register (0x4B) it is a local `IconSpriteView *ic;` declared
  before the entry pointer in the loop body, used for the calls and SetVisible while the fields still go
  through `self->icons[icon]`. The same helper then matched the batch R buys 0x020762BC, 0x0207789C,
  0x02078AF0, 0x0207A75C. `Icon_LoadGraphic(&icons[k], p->icon.id, p->icon.variant, ...)` gives the
  `ldmib`. (The constructors' copy of the loop: unsolved.md.)
* Tile walks as `t = r->tiles + skip; tend = r->tiles + w * h; idx = t - r->tiles` (a `tiles` local
  breaks it); `x -= r->x0; y -= r->y0;` in the tile lookup 0x020B519C [V].
* `end` computed from `begin` (`add r8, r7, #0xf0`) needs `T *s = arr; T *end = s + 10;` [BA].

* **Entity positions through a pointer** [FA]: `EntityPos *pl = g_GameData->entityPos; px = pl->x;
  py = pl->y;` gives the ROM's mixed form: x folded from gd (`add #0xf00; ldrsh [#0xdc]`) and y from the
  materialised pointer (`add #0x3dc; add #0xc00` in a callee-saved register; `ldrsh [#2]`); a `gd` local
  or `gd->entityPos[0].x` swaps or folds the registers. For another entry, `EntityPos *e =
  g_GameData->entityPos; EntityPos *p = e + 0xaf;` keeps `e` and gives `add #0x500; ldrsh [#0x78]`
  (x) / `add #0x178; add #0x400; ldrsh [#2]` (y); `&gd->entityPos[0xaf]`, `gd->entityPos + 0xaf`,
  `p += 0xaf` and inline accessors all fold to `add #0x1100; ldrsh [#0x7a]` (0x020D3B8C, 0x020CD098).
* A constant record kept as `(gd + base)[#field]` (`add #0x1ec; add #0x6000; ldrh [#0x30]`):
  `Unk61ECRec *b = g_GameData->unk61EC; b[12].flag` (direct `gd->unk61EC[12]` folds to `add #0x6200;
  ldrh [#0x1c]`) (0x020D4AF4) [FA].
* Virtual call on the screen's entry array [FIN] (0x02054608): `screen.arr.At(0)` folds to `ldr r2,
  [r0, #0xc]!`; the ROM's `add r0, r5, #0xdb0; add r0, #0x1000; ldr r2, [r0]` needs the array address
  taken directly: `((IArray<u16> *)&self->base[0x1DB0 - 0xC])->At(0)`.

## Member pointers, sub-struct references, `ldmib`

* Stores through a member pointer (`ConsoleObj *o = &self->obj30;`) or `AnimalRec *a = &...` fold the
  offsets like the ROM [S]. Members built by inline constructors (vptr stores through `self` or the
  member) matched with every store through one `T *p = &self->member;` (src/diary_0201072c.cpp
  U16BUF_CONSTRUCT).
* `obj.SetStyle(style)` (by-value struct parameter) on a text layer reached through a cast pointer
  addresses the fields from that pointer; a typed member access (`self->text.SetStyle(...)`) folds the
  offsets into `self` [N].
* `ldmib` for two adjacent int arguments came from a reference to a sub-struct (`const ShopIcon &ic =
  e->icon`) [Q].
* Bitfield resets of an anonymous inner struct go through a pointer of a named type (`AnimalRecK12 *t =
  (AnimalRecK12 *)&rec->a; t->flag0 = 0; ...`), direct `rec->a.x = 0` stores add a strb/ldrb pair [AC].
* Constant VRAM/register rows come out as base+offset only through a pointer local or a NitroSDK-style
  inline (`SetWnd0`) [Z].
* SpriteRef views whose `Data()` is `(u8 *)this + 4` keep `this` in a register [AD]; a `Data()` returning
  `(u8 *)this + 4` gave `ldr r1, [r0, #4]!` in batch BA; repeated `ref.Data()->` virtual calls with `add
  r4, sp, #N` kept for `add r0, r4, #4` came from a pointer local to the stack object (`ScriptSpriteRef
  *p = &ref; p->Data()->...`) [BA].
* Pointer arithmetic forms: `ptr + (count * 8 + 4)` for `lsl #3; add #4; add rX, base, rY` (`ptr + count *
  8 + 4` folds differently); `tbl[tool * 7 + level][variant]` on an `s8 [][2]` for `rsb; add; add base,
  lsl #1; ldrsb [variant, rX]` [BD].
* `&((UiButton *)self->button1694)->pos` keeps `add r0, self, #base; add r0, r0, #4`; the ROM's single
  folded `add r0, self, #base+4` is `(UiPos *)(self->button1694 + 4)` (0x020234E0) [EB].
* The same byte offset written as a member-array path (`self->unk23C9 + 3`, `self->text`) instead of
  `(u8 *)self + 0x23CC` swapped two scratch registers in an inline destructor body (0x02005FC4) [EB].
* A struct view whose member array is the base of the address (`&RecipeSlots(self)->views[i].item` for
  the call, `views[i].item.id = ...` field stores) gives the ROM's mix of one strength-reduced pointer
  for the call argument and `self + i * 8` addressing for the stores; a whole-struct `views[i].item =
  item` adds a second induction pointer (0x02036F94) [EB].
* **Offsets into an untyped member array fold, a cast member path does not** [MID] (0x020049AC MATCH):
  `Fishing_Draw(scene->player + 0x248)` gives the ROM's `add r0, r4, #0xc; add r0, r0, #0x800` (0x80C in
  one constant); `&((Player *)scene->player)->fishing` adds 0x5C4 and 0x248 separately.
* **`(gd + 0xFDC) + i * 8` kept unfolded** [MID] (helper MID-B, 0x020DCF58 MATCH): a twice-assigned
  pointer in an inline (`EntityPos *p = gd->entityPos; p += i; return p;`); one extra reload of a field
  between two uses: `int i = *(volatile s16 *)&self->unk60;`.
* **Console game D result** [MID] (0x0208DA1C MATCH, was unsolved): `int id = self->arg;` declared before
  `pets`, the write through `pets->Six((u32)id - 0x34)`; the animal record through a `static inline
  AnimalRec &AnimalAt(AnimalRec *, int)` with a second `id2 = self->arg` and `(u32)id2 - 0x37`; a ldrsh
  of a u16 field: `*(s16 *)&self->unk04EC`.
* **Second record field store with the base in the other register** [FP] (0x020D6A14 MATCH):
  `FA_REC(self->id).unk0_3 = age; FaRecAt(*(volatile int *)&self->id)->a.k1.unk0 = k;` - the volatile
  id read swaps gd/id (gd reloaded into r2, id ip) like the ROM; a plain FaRecAt, a `rec` local or
  `&gd->animals[id - 0x37]` keep the swapped registers. A `u8` parameter for the 2-bit field drops the
  `and #0xff`.

## Round 14 notes [TL]

* **`self + 0x2f4` kept in a callee-saved register, `add #0x1400` at every use** (the address 0x16F4
  split into two immediates, WindowMode2_BuildText 0x020233F4 draft): `(IArray<u8> *)((u8 *)self +
  0x16F4)` is CSE'd into one register by the front end; a member-array path of a local view
  (`struct W2View { u8 pad[0x16F4]; u8 text[0x84]; }`, `(IArray<u8> *)((W2View *)self)->text`) is
  not, and a named `u8 *base = (u8 *)self + 0x2F4;` with `(IArray<u8> *)(base + 0x1400)` gives the
  ROM's per-use adds.
* `(self + K) + i * size` as `mul` + `ldr [base, off]` instead of `mla`: a twice-assigned byte-offset
  pointer, `int *pn = &cmds[0].nextState; pn = (int *)((u8 *)pn + i * 12);` (AnimalRecordMenu_Update
  0x020380F0, helper H2).
* A second `screen.arr.At(0)` in a hand-written variant of a matched constructor: write it as
  `((IArray<u16> *)((u8 *)self + 0x1DB0))->At(0)`, otherwise mwcc keeps `&screen.arr` in a callee-saved
  register across the calls (FarmTutorialMenu_Construct 0x02051854, helper H2). Member addresses used
  twice in different spellings so they are not CSE'd: MapAreaView_Construct 0x020040F4 (helper H1).

## Round 15 notes [DR3]

* Table index `(a >> 13) * 4 + (b >> 14)` folds the `lsr #14` into the add; the ROM's `lsr; lsr; add rX, b',
  a', lsl #2` is `((u32)a >> 13 << 2) + ((u32)b >> 14)` (u32 casts, else asr) (0x02127510, 0x021259F8).
* An index the ROM computes before an if-block whose table load comes after it: a named local before the if
  (0x021259F8, +9.6 %).
* `mov rK, #10; mla r1, w, rK, data` after a Data() vcall (BirthdayState_Construct 0x020059F4 [NU], same
  as MedalShop 0x0207B178): a byte-offset store `*(u16 *)((u8 *)buf.Buf()->Data() + w * 10 + (i + x) *
  2) = v`; `(Data() + 5 * w)[x]` and ScreenBuf::Set strength-reduce to `add r, w, w, lsl #2`.
* Width read straight from the member (`ldr [self+0x2000, #0x5ec]`, `this` rebuilt in the loop;
  0x02063D58, 0x02065F40 [NU]): `int w = self->window.screen.width; ((u16 *)...Data() + y * w)[x] = v;`
  instead of the ScreenBuf::Set / At(x, y) inlines that read `this->width`.
* **A field tested and then returned, the ROM reloads it** [NE] (MapArea_GetId 0x020EB1C4 draft, helper ME):
  `int id = ((volatile MapArea *)tbl)[i].id; if (id == 0x283 || id == 0x284) {...} return tbl[i].id;`
  (the volatile cast on the *base*) keeps the test load out of the return's CSE, so the return reloads and
  the range test's registers follow the ROM. `*(volatile int *)&tbl[i].id` is rewritten to `a + 8` from the
  loop's `a = &tbl[i]` and keeps `a` in a callee-saved register instead. Left there: the volatile read is
  addressed `add; ldr [r0, #8]`, the ROM's from the CSE'd tbl+8 base.

## Round 16 notes [EX]

* **u8 buffer read as u32 words** [EX] (ConsoleScreenGameB_PenAt 0x02092510): the ROM computes `self +
  idx * 4` once and shares it between two member arrays' loads and a store: needs real `u32` member
  arrays (a view struct); `((u32 *)self->chr1530)[idx]` hoists the array base (`[base, idx, lsl #2]`).
* **Record address recomputed every iteration** [EX] (ConsoleGameD_PenAt 0x0208E5B8): spell
  `CGD_TARGET(self, i).field` at every use; a `CGDTarget *t` local is hoisted out of the loop.
* **Loop-written fields the ROM reads once before the loop** [EX] (ConsoleGameB_PenAt 0x02089148): plain
  locals set before the loop (`u8 got = self->unk899; u16 bx = self->unk8A0; ...`), kept in stack slots.
* `(s16)self->lastTouchX` on a u16 field gives `ldrsh` (0x0208E5B8).
* MapArea_GetId 0x020EB1C4 (MATCH [JX], see below; was open, 2 lines): a non-volatile `int id = tbl[i].id;` for the range test
  already gives the ROM's join reload `ldr r1, [r4, r8]` (CSE'd tbl+8 base); the return then needs a
  reload from the same base, but every non-CSE spelling (volatile, punned struct casts on the base,
  `MapArea *volatile`) is addressed `add r0, r7, r8; ldr [r0, #8]` (no tbl+8 reassociation);
  `*(volatile int *)&tbl[i].id` is rewritten to the loop's `&tbl[i]` and costs a callee-saved
  register. A `break` + return after the loop gives the ROM's dead trailing `pop` but CSEs the return.
## Round 18 notes [JX]

* **A field reloaded where we CSE it: read it through a union member of another type** [JX]
  (MapArea_GetId 0x020EB1C4 MATCH): IRO_CommonSubs compares the *load type*, so `union { int id; u32 uid;
  };` in the struct and the range test as `tbl[i].uid - 0x283 <= 1` (return `tbl[i].id`) keeps two loads,
  while the *address* tree is unchanged - both still use IRO's reassociated `(tbl + 8) + i*12` temp
  (`ldr [r4, r8]`). Casts on the base (`((MapArea *)tbl)[i]`, `(const/volatile MapArea *)`), on the
  address (`*(u32 *)&tbl[i].id`, `*(int *)&...`) or `(tbl + 8)`-style arithmetic avoid the CSE too but
  are re-derived from the loop's `&tbl[i]` (`add r0, r7, r8; ldr [r0, #8]`): the front end canonicalises
  the address before IRO reassociates it. Volatile reads on the path in between do not kill IRO's load
  availability. Try the union view wherever the ROM reloads a field next to a shared base.
