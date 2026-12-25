# Globals, tables and data declarations

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches except the four listed in [unsolved.md](unsolved.md).

Symptom: loads of a global or a table in the wrong place (hoisted, sunk, reloaded or kept), a copy from
static data scheduled wrongly, or a literal pool that addresses a section start. Rules for owning data
and the data pass: core MATCHING.md. Item templates in .rodata: items_structs.md.

## `const` globals

* A global read once and then kept in a callee-saved register across calls, or loaded only inside a loop
  guard, is often a `const` global (`extern "C" const u32 data_...;`): mwcc may then reuse the value after
  calls and treats it as loop-invariant (0x02010C70: first character slot, fill tile). Without `const`
  the same source gives a local variable's scheduling.
* A stack argument stored *last* after a global load (`ldr =g; mov r2,#0; ldr [g]; ...; str r2,[sp]`)
  needs the global `const` (`extern const u32 g_VramFreeOffset;`), later reloads after calls are written
  `*(u32 *)&g_VramFreeOffset` (same as ListMenuBase_InitGauge) [N]. A `(g_VramFreeOffset >> 5)` reused after calls is the
  const global written twice (no local) [R] (but see regalloc.md, 0x020733E0, for the r8 case).
* The TextPrinter character global must be `const` (`extern const u32 g_MenuTextFirstChr;`) for the ROM's load
  order [O].
* Tables read *before* earlier stores to `self` (hoisted loads) need `extern const` (`const s16
  s_ConsoleGameD_Init_0[]`) [S]; table loads scheduled above earlier stores need `extern void *const
  s_HeadSignCells[]` [AD].
* The opposite: a const table copied into a local struct inside a loop (`Int4 t = s_AnimalListKindIcons;`) is
  hoisted out of the loop unless the extern is non-const [M] (same for item templates, items_structs.md).
* A table byte reloaded after a store through a tile/record pointer (ROM `ldrb [rX, #6]` twice) is read
  through a *pointer variable* (`const CropDef *def = (const CropDef *)data_02154222;`): accessed by the
  global symbol, mwcc CSEs it across the store [V].
* Find/remove loops over a u8 count global read the global in every test (`i < g_ChosenMapCount`,
  `list[g_ChosenMapCount] = x`), an `int n = count` local allocates differently [W].

## The declared size of a global steers scheduling [W]

A field-wise copy of a rectangle out of static data (`WinRect(s_WindowMode_DefaultVfunc14_1.clearAll)`, `TouchRect(d.x,
d.y, d.w, d.h)`) comes out like the ROM (data address loaded before the vptr, strict load/store pairs)
only when the extern object is declared `2 * offset + 4` bytes long (offset = position of the copied
fields in the object; sometimes +8 works too): 0x02022A7C (rect at 0x10, size 0x24), 0x02022AD4 (0x20,
0x44), 0x0202C194 (0x14, 0x2C: `WholeMapData` got a 0x10-byte tail). Any other size gives hoisted loads or
the vptr first, whatever the source shape. So when a copy from a global schedules wrongly, scan the
declared size (tail padding) before rewriting the code. This also solves the {vptr, x, y, w, h}
rectangle copied from a global in state messages (ROM loads the global's address first, then strict
load/store pairs). The 30 touch rectangles of 0x02012BA8 need one namespace view per rectangle with
declared size 2*offset+4 [BE].

Not only copies [NM]: Tint_SetSubEnabled (0x020BFFD4) stores `tint[0] = 0` into g_PalState and
`g_Pal_Init_1[0] = 0`; the ROM's `mov r2, #0` before `ldr r0, =g_Pal_Init_1` came only with a view
of g_PalState declared exactly 0x1E bytes, i.e. ending with the last field the function touches
(`curTint` at 0x1C; the view must have no 4-aligned member or its size rounds up to 0x20, which
fails; every size from 0x20 to 0x60 gave the other order). So for any schedule-only diff around
stores to a global, scan the declared size of that global too: 2*offset+4, offset+8 and "end of the
last used field". (Tried without success: the PlayerBss .bss object of 0x0210A004, the wave table of
0x02124320, the message template and vtable symbol of 0x02048BCC, the tables of 0x0208CC18.)

[XR] The sconmap shutdown 0x020E4A34 (hook stores, then `flags = 0` and `REG_DISPSTAT &= ~0x20`):
the ROM materialises the zero and the DISPSTAT address only after the three hook stores; every
statement form, volatile casts, inlines and the optimisation pragmas hoisted them above. A view of
g_SconMap declared exactly 0x1C bytes (`SconMapShutdownView`, ending with `bg2Ofs`, the last
field the function touches) matched at once; 0x20..0xE0 did not. The same trick did not fix the init
0x020E4598 (unsolved.md).

**The mechanism, and per-object sizes with one pool word [GD]** (0x02012BA8 MATCH, helper GD of round
GI): the scheduler's alias test (Alias.c FUN_00559450 / FUN_00559a20, from the Ghidra export in
build/ra/mwcc_c) gives a load at in-object offset o of an object of declared size S the "may alias
everything" set when S < 2 * o + access size - hence `2 * offset + 4` - and such a load then aliases
every address-taken stack object (the TouchRect temporary being built), so it cannot move above the
preceding stores. The diary's 30 rectangle copies needed x in bounds (loaded before the vptr store)
but y, w, h out of bounds (loaded after the stores) - no single declared size gives that, and 30
namespace views give 30 literal-pool words. Objects **defined in the file before the function** are
addressed from the section start (one pool word `.data`, `.data + 0x100` for offsets >= 0x100, as in
the ROM) while every access keeps its own object's size: the rectangles became alternating 4-byte
{x, y} and 12-byte {w, h of the previous rectangle, x, y, w, h} objects (w, h read past the end of
the 4-byte ones). Not the original layout, but the same bytes and code. With a second `.data`
section in the file (dp_tail) declare that one `abs32 RWX` (cpp_classes.md [GI]), or the section
relocations point into it after the link.

## Per-function views of one global [W]

mwcc accepts `extern "C"` redeclarations of the same symbol with *different types* in different
namespaces (`namespace view20 { extern "C" RectView<0x20> s_WindowMode_DefaultVfunc14_1; }` next to the file-level
`extern BottomWindowStatics s_WindowMode_DefaultVfunc14_1;`), and each use gets the type it names. Use it when two functions need
different declared sizes (bottom_window_0202258c.cpp) or one function needs a `const` global while the others need
the plain one (`namespace constgd`, regalloc.md). More uses:
* base/value registers swapped on a .bss global were fixed by a namespace view with a struct type
  (`namespace pl_throw { extern "C" PL_Unk022bc0cc g_Player_Reset_0; }`, every access of the function
  through the view) [AE];
* separate static arrays of one .bss are addressed from the section start only where they are indexed
  with constants - declare them as separate externs (a struct blocks load hoisting) and give the init
  function a `namespace` struct view [AB];
* a function prototype seen with different parameter types by caller and callee (`namespace palblend`,
  calls_args.md) [BD].
* A `const` namespace view of the BG character counter (`namespace u059c { extern "C" const u32
  g_VramFreeOffset; }`) matched three functions at once [EB]: the counter read once and reused across four
  virtual calls (0x020065F0), and a value computed from it as the last argument of a call right after a
  field store (0x02006808, 0x020066D0: the plain `*(u32 *)g_VramFreeOffset` load is scheduled after the
  store and the literal-pool load moves; with the const view both land where the ROM has them).

## Section-start addressing and split dsd symbols

* Static tables of the original TU are addressed from the .rodata section start (`ldr =s_ShopGoodsTable;
  ldrb [#0xdbc]`, halfwords from `s_ShopGoodsTable + 0xd00` = dsd's `s_shop_0206a694_0`): index the section-start
  symbol (`extern const Item s_ShopGoodsTable[]; s_ShopGoodsTable[61]`), mwcc splits the offsets the same way [Q].
* A TU-static table at .rodata+0xF4 read in a rotated loop (`ldr =section; ldrsh [#0xf4]` for the entry
  test, `ldr =section+0xf4` for the body and the bottom test) matched as an explicit `if
  (sec.items[0].text != -1) do { ... } while (data_<+0xf4>[i].text != -1);` with both symbols declared; a
  pointer variable or the struct member alone gives one of the two forms only [R].
* A table read at +0/+2/+4 through three dsd symbols (s_ConsoleRankLimits/da/dc) is one array of an 8-byte
  struct (`s_ConsoleRankLimits[kind].rank2`); fmatch resolves `sym+2` to the split symbol [S].
* A typed extern table indexed as `tbl[i].field` gives `ldr =tbl+off; ldr [r, i, lsl #4]` (fmatch
  resolves the literal to dsd's offset symbol, no need to declare it; 0x02062088) [W].
* A string/data address that appears twice in one literal pool is two different symbols at the same
  address (e.g. end of one font = start of the next, 0x0202E4EC): unsolved, stays asm [L]. [FX]: write
  the first one as an offset from the *next* symbol (`GXS_LoadBG1Char(s_RucksackBg1Chars, 0x20,
  (s_CardListCells - 0x20) - s_RucksackBg1Chars); Pal_LoadBg(s_TabPalette2, 0x20, s_CardListCells -
  s_TabPalette2, 0)`): mwcc keeps two pool words and fmatch resolves `s_CardListCells+-0x20` to
  s_TabPalette2 (0x02035FCC / 0x020362C4, matched and built [CT]).
* Linker-script symbols (`ARM9_CTOR_START`, ...) can be referenced from C (libraries.md).
* Interleaved per-language tables that dsd split per element (x of season s at s_BirthdaySeasonX + 8 * s,
  width 4 bytes later, each its own `data_` symbol) [EB]: declare every split symbol as its own
  `const T sym[][4]` and index `[lang][0]`; fmatch compares relocations by name, so `s_BirthdaySeasonX[lang][1]`
  (reloc `s_BirthdaySeasonX+0x8`) does not match `s_BirthdayState_HandleTouch_1`. A width read as `ldr rX, [rB, lr]` with
  `lsl lr, lang, #5` computed first is a byte offset, `*(const int *)((const u8 *)tbl + lang * 32)`;
  `tbl[lang][0]` gives the scaled `[rB, lang, lsl #5]` form (0x02006424).
* **Split symbol vs member path changes alias analysis** [XR]: the sconmap frame hook 0x020E40C4 walks
  the strips with `SconMapStrip *s = g_SconMap.strips;` (dsd split the member as g_SconMapStrips,
  the literal is still resolved to it): through the split symbol mwcc knows the strip flag stores
  cannot touch `g_SconMap.animMask` and hoists its `ldrb` above `strh flags` (one more
  callee-saved register); through the containing object it keeps the ROM's store/load order.
* **Constant-index records as a section-start struct view** [SH2] (0x0206D8D4 Shop_IsSpecialGoodsAvailable,
  helper sb): a loop hoisting the fields of one fixed record (`ldr =sec; ldr =sec+0xd00; ldrh [#0xbe];
  ldrb [#0xdbc]`) with the two base registers swapped and the hoisted values in other registers: a
  namespace view of the section-start symbol as a padded struct, `namespace sgv { extern "C" const
  SpecialRodata s_ShopGoodsTable; }` with `struct SpecialRodata { u8 pad[0xdbc]; DateRange r89, r8a; }`,
  read as `sgv::s_ShopGoodsTable.r89.d0` (mwcc splits `sec+0xd00` itself). The hand-split form (byte array
  at 0xdbc plus `*(const u16 *)(s_shop_0206a694_0 + 0xbe)`): 75.9 %. The records follow the 17 entries of
  s_DvdSaleDates_15 - probably one-entry statics read with a constant index. MATCH.

## Data pass: layout of the defined data [DP]

* **Const scalars/tables the code loads from memory**: an initialised `const` seen before its users is
  folded into an immediate (`mov r3, #0x5800`). Keep the `extern "C" const u32 X;` declaration at the
  top and put the definition `extern "C" const u32 X = 0x5800;` **after the functions** (0x02127E84,
  pedometer_020bb5cc.cpp, tool_level_020bb490.cpp). Data defined after the last function also keeps its source
  order; data defined before the first function is reordered (below).
* **Constants passed to `const T &` parameters** (Clamp/Min/Max/IsBetween) are anonymous .data
  temporaries in call order: write the literal (`Clamp<int>(value, 0, 2)`), the code is unchanged
  (rucksack_level_020bb3f8.cpp, game_vars_020a0db4.cpp).
* **Order of objects emitted before the first function**: the statics defined before the first
  function and the first function's temporaries form one batch; with n equal-size objects created in
  the order x0..x(n-1), mwcc emits x(n-2), ..., x1, x0, x(n-1) (reverse, except the last one stays last;
  larger objects sort after smaller ones). Objects created later come in creation order. The same
  fixed position permutation holds for .bss globals (fade_020bc9d8.cpp): compile once, read the order
  (ELF dump of the section symbols), define them in the inverse order.
* **Unreferenced words at the start of a TU's .data** (the per-TU marker 0xFFFF0000 followed by small
  values 0/1/2/4/0x33.., docs/tu_split.md) are **const-ref temporaries of an unused static function**:
  mwcc drops the function's code but keeps its temporaries, and they form the first batch, so the real
  first function's temporaries stay in call order. `static void TuRef(const int &v); static void
  Unused() { TuRef(1); TuRef(0); TuRef((int)0xFFFF0000); TuRef(0x33); }` (declaration only) emits
  {0xFFFF0000, 0, 1, 0x33} (order rule above: list x(n-2)..x0 first, then x(n-1)) (game_vars_020a0db4.cpp).
  Plain statics (`static int s = (int)0xFFFF0000;`, zeros under `#pragma explicit_zero_data on`, which
  puts explicit zero initialisers in .data) also work when the first function has no temporaries
  (rucksack_level_020bb3f8.cpp, basket_020b8c20.cpp, unk_02124ebc.cpp).
* An unreferenced zero word *after* the temporaries: a static defined after the functions under
  `#pragma explicit_zero_data on` (rucksack_level_020bb3f8.cpp).
* A string also referenced by another file of the same original TU (split later): a non-const global
  `char data_XXXXXXXX[] = " ";` (own section in .data like a literal; a `const` array goes to .rodata)
  (list_cursor_0206a03c.cpp + shop_0206a694.cpp).
* A path literal loaded too early (into a callee-saved register before FileObj_Init) where the ROM
  loads it at the Open call: a `static char s_Path[] = "...";` array instead of the literal
  (face_020264f8.cpp; the opposite case is plowarea_del above).
* A table at an odd address after a few unreferenced bytes (dsd split it there): one array from the
  section start indexed as `(tbl + 3)[i]` (scripted_program_02052ddc.cpp, fold the dsd symbol).
* Aggregate template in .rodata copied and then mostly overwritten: write the aggregate initializer
  with the non-constant fields (`WindowMode4Data d = {t1, 4, {{t2, t3, t4, t5}}, flag};`), mwcc emits
  the template (0x0211F4F4).
* A table the code needs declared non-const (scheduling) but that lives in .rodata: define it const in
  a namespace view, `namespace def { extern "C" const T tbl[4] = {...}; }` (weather_020bc40c.cpp).
* A hand-stored vptr with the vtable in this file's .data: either the real class (a local polymorphic
  class with the virtual destructor as key function, D1/D0 renamed to the mangled names,
  unk_02001fcc.cpp) or the vtable written out as `void *vt[] = {NULL, NULL, D1, D0};` with the code
  using `vt + 2` (unk_02124ebc.cpp).
* `rename.py --fold` only finds an enclosing symbol that exists: add the new start symbol first
  (`--add`), or fix the `to:` lines in relocs.txt; fold also rewrites relocs.txt, commit it.
* dsd needs a symbol at the end of a file's data range (the last symbol's extent ends at the next
  symbol): add one with `rename.py --add` when the next object has none (0x0218AC8C).

## Data pass round 2: generic definitions [DP2]

* **Any C++ file (strings, pointer tables, vtables, struct tables mixed)**: define every dsd object of
  the ranges after the functions, in address order, under its dsd name, inside a namespace view
  `namespace dp_def { extern "C" { ... } }` (`tools/datapass/autoall.py`). The code keeps its own
  declarations (char[], struct tables, const views), so its codegen does not change; pointers come from
  relocs.txt (`(void *)fn`, `(void *)((char *)sym + off)`). After the last function mwcc keeps source
  order; strings (char arrays) are their own sections at their position. 75 files of round 2.
* Objects that must follow compiler-emitted vtables (or any shared .data object): put them into a
  second `.data` section, `#pragma define_section NAME ".data" ".bss" abs32 RW` + `#pragma section
  NAME begin/end` around the definitions (or `__declspec(NAME)`); the section is created where its
  first object is defined (cpp_classes.md [T2]).
* A `const` inside a braced `extern "C" { }` block has internal linkage (the link then misses the
  symbol): write `extern const T x[] = {...};` there.
* A `u8` array is a char array, i.e. its own section (4-aligned by the LCF): a byte table that sits at an
  odd address or right after another object is in the shared section - wrap it in a struct
  (`struct DpBytes31 { u8 b[31]; };`) (farm_building_020a5184.cpp, player_mine_02113dd0.cpp).
* Strings: accented letters and Shift-JIS bytes are text, game control codes (0x01-0x1F) occur inside
  real text; strings of 1-2 characters and an all-zero word (`""`) are strings only next to a real
  string, otherwise small ints (item_class_020a8ce8.cpp, sprite_station_02053920.cpp).
* dsd sees addresses in byte tables: relocs.txt entries inside an unaligned s8 table are false
  (fishing_020e9264.cpp); ignore them.
* A global object with an inline constructor makes the TU's static initialiser: `MapIcons
  g_MapIcons;` emits `__sinit_<file>` in .init and its pointer in .ctor; with the .init/.ctor
  ranges copied, dmatch compares both (fmatch skips .init functions) (unk_020c1570.cpp).
* C library .bss (`tools/datapass/autobss_c.py`): the file's `extern T x;` becomes `T x;` after the
  functions; an anonymous `extern struct {...} x;` gets a tag first; a sizing compile finds dsd symbols
  inside a declared object (fold them) and unreferenced room after it (`s_unkXXXXXXXX` arrays);
  order.py (now for any symbols.txt name) fixes the emission order (`extern T x[];` needs its size).
* tu_split ranges were wrong at three library boundaries (an object straddling two files): the whole
  `OSi_IrqCallbackInfo[8]` is os_irqTable.c's (os_interrupt.c owns no data), snd_util.c starts at
  SNDi_DecibelSquareTable 0x02173A58 (fx_atan.c is only FX_AtanTable_), card_common.c owns cardi_common
  and cardi_thread_stack (card_rom.c starts at cardi_rom_base 0x022C17E0); docs/tu_split_delinks.txt
  is corrected.
* Two `""` literals of one TU are pooled into one: the 2-byte one in MSL printf was `L""`
  (MSL_Common_printf.c).
* Unsolved: in C an uninitialised `const` goes to .rodata, so a `const` view of a .bss table that the
  scheduling needs (MSL_ARM_abort_exit.c `__atexit_funcs`) cannot be defined in the file; defining the
  .bss before the functions or as separate statics does not restore the load-before-store order
  either. MSL_Common_mbstring.c (C locale): the original has two size-sorted batches of strings and
  word objects (`""`, `"%T"`, `"AM|PM"`, ctype/collate/time tables; then `"%m/%d/%y"`,
  `_current_locale`, longer strings) - one shared .data section in our compile, not matched yet.
  (Both solved since, [DA] below.)

## Data pass round 3: the skipped files [DA]

* Most of the round-2 skips needed nothing new: main, unk_020013a0 (Scene / EmptyScene /
  SceneManager vtables, "code references `_ZTV5Scene` implicitly"), npc_020af8fc, game_clock_020bb238
  (`_ZTV5Clock`) went through plain autoall. A vtable whose key function is not defined *as a method*
  in the file (slot functions written as `extern "C"` functions with the mangled names) is not
  emitted by mwcc, so the dp_def block may define it as an array under its `_ZTV…` name, and the
  code's implicit `_ZTV…+8` references bind to it. main only needed a range-start symbol
  (`rename.py --add data_02174680`: autoall stops with "range does not start with a symbol").
* **A vtable the file does emit (key function defined as a method) must not also be in the dp_def
  block**: autoall's `u32 _ZTV3Map[]` next to the compiler's `_ZTV3Map` (`Map::~Map()` defined in
  map_020ec5b4.cpp) gives an *internal compiler error, ELFgen.c line 513*. Drop the array and the
  `_ZTV…+8` dsd object, keep the objects in front of the vtable in the default .data (the compiler
  vtable goes last there) and put the ones after it into a second section [T2]; `rename.py --add`
  the next object's start, then `--fold` the vt+8 symbol.
* **dsd member symbols of a struct (no fold needed)**: the 0x54-byte input state of
  sys/input_020bea98 is referenced as 8 member symbols (g_MenuTabState_Construct_0 .. data_021c0eca) from ~40
  files, hundreds of C uses (`volatile u16`, `char[]`, asm `dcd`). Folding would rewrite all of them
  and risks the split-symbol vs member-path codegen change above [XR]. Instead the dp_def block
  defines every dsd symbol as its own .bss object in address order (`DpBytes1 g_TouchFlags;
  DpBytes3 g_MenuTabState_Construct_0; u16 g_KeysHeld[1]; ...`): same bytes, same symbols; the file's own code
  keeps `extern InputState g_TouchFlags;`.
* **Objects straddling two files' ranges** (found by a struct access that runs past the range end):
  give the whole object to one file and drop the other file's line in docs/tu_split_delinks.txt (and
  delinks.txt). The item table s_ItemTable (405 x 12 bytes): unk_020ab208 owns 0x02152e00..; the
  dish-list / item-list state g_CookSession is one 0x30-byte object (`recipe` at +8 = dsd's
  g_RecipeShown, items at +0x10 = g_Cooking_SetIngredientList_0): unk_02042d0c owns .bss 0x021bf928-0x021bf958;
  player_0210e8b4's word 0x021576b8 is the end of the item template at s_Player_OnNewDay_0+0xFE, so it
  belongs to player_020fe49c's .rodata (0x021575b8-0x021576bc). The files left without data own
  none (their tu_split entry has only .text).
* A real `DayStamp` temporary (`DayStamp(y, s, d).days`) emits weak DayStamp D1/D0 and a vtable
  that the original TU does not have (fmatch warns): a non-polymorphic stand-in `struct DayStampTmp
  { void *vtable; u16 days; DayStampTmp(int, int, int) : days(...) {} ~DayStampTmp() {} };` keeps
  the stack slot and the code (entity_0209917c.cpp, same as [T]).
* **C .bss with explicit `= 0` initialisers** (MSL_ARM_abort_exit.c): variables written `int x = 0;`
  (as in the MSL source) form one .bss group that mwcc addresses from its start (one pool word, fields
  at +0..+0xC: dsd's data_022c1b20); without `= 0` each gets its own pool word. That is what the
  "addressed relative to their section" structs of other C files stand for. Separate objects instead
  of a struct view also tell mwcc that `__atexit_funcs` and `__atexit_curr_func` do not alias, so
  `__exit` loads the table before the store - no `const` needed (an uninitialised `const` in C always
  goes to .rodata; `define_section`/`__declspec` do not move it, `extern const` + non-const
  definition is a redeclaration error). Definition order found by brute force (permutation rule
  above). `__cs[9]` (OSMutex, 0xD8 bytes) straddled into MSL_Common_signal.c's range (signal.c had
  defined `__cs[7]` = data_022c1d20 and 0x18 unnamed bytes): abort_exit now owns .bss
  0x022c1b20-0x022c1d50, data_022c1d20 folded, signal.c uses `&__cs[region]`.
* **MSL_Common_mbstring.c (C locale)**: every object after the functions in address order under its
  dsd name; strings as named char arrays (own sections; as literals inside the `_loc_tim_C`
  initializer they come in field order), the `""` at the range start under `#pragma
  explicit_zero_data on`, and `_current_locale` (between "%m/%d/%y" and "%I:%M:%S %p") in a second
  .data section (`__declspec(mb_data2)`, [T2]): the "two size-sorted batches" were just section
  creation order.
* Helpers can check private copies: `fmatch.py` / `dmatch.py COPY --as src/file.cpp` (ranges and
  "owns data" are looked up under the given repo path), so a full ROM build never sees a half-done
  data pass.

## Function-local statics in a TU's .bss [PD]

* **Recognise them**: mwcc addresses a TU's statics (file-scope `static` and function-local) from
  the section start, `ldr rX, =<.bss start>; strb rY, [rX, #off]`, so dsd shows one .bss symbol at
  the section start that several functions load, *each with its own offsets*. `python
  tools/datapass/statics.py [SYM...]` lists function -> offsets per .bss symbol (`--all` for every
  symbol; by default only symbols with exclusive offsets in a function that is still asm). In
  player_020fe49c (g_Player_Reset_0, 0x64 bytes) every offset belonged to one function, in function
  order: Reset +0x00, Player_Update +0x18, Mount +0x1A, Dismount +0x1C, UpdateWalk +0x1D, UpdateRun
  +0x1E, LiftHeldItem +0x1F..+0x2B, LiftCarriedEntity +0x2C/+0x30, ThrowHeldItem +0x34..+0x4C,
  ThrowCarriedEntity +0x50..+0x60. Same shape: unk_020e50b4's g_ToolAction (0x020E58DC +0x01..+0x0B,
  0x020E5B38 +0x0C..+0x47, 0x020E6B60 +0x48..+0x4D) and unk_020c32bc's guard words g_FarmAnimal_1.
* **Why it matters**: a function-local static is not aliased by pointer stores (a `self->` store or
  a constant can be scheduled across its store, a load of it is CSE'd across `self->x = ...`) and is
  not clobbered by the division helpers (`frames` kept in r4 across `_s32_div_f`); it *is* reloaded
  after real calls. A global, a file-scope `static`, a namespace view or a `static` struct of the
  whole .bss give the other schedule (scheduling.md [DR]). Matched only with the static form:
  0x0210A004, 0x0210A1D0, 0x0210CF28 (with the global form 17 %, the static 100 %).
* **Layout**: mwcc emits a function's local statics when it compiles the function, in declaration
  order (an unreferenced `static u8 unused;` is still emitted: the gap byte at +0x1B of the player
  .bss), after the objects defined before the first function and before the objects defined after
  the functions. Asm functions still reference the dsd symbol, so: define the part in front of the
  first converted static under the dsd name *before the first function* (`struct PlayerBssHead { u8
  b[0x1A]; }; namespace dp_bss { extern "C" { PlayerBssHead g_Player_Reset_0; } }` - a struct, not a
  u8 array), the statics in their functions, and the rest after the last static as one object in
  the dp_def block (`PlayerBssTail data_022bc100;`, start symbol added with `rename.py --add
  "data_022bc100 kind:bss addr:0x022bc100"`). The code keeps its `extern PlayerBss g_Player_Reset_0;`
  view for the asm-era accesses. Converting a matched C function's fields to statics left it
  matching (UpdateWalk/UpdateRun/LiftCarriedEntity), so convert every function in front of the
  first asm user.
* fmatch prints the compiled pool word as `.word -> .bss` (section symbol, accepted); adiff
  counts it as a differing line. A layout error shows as wrong `[rX, #off]` immediates only.

## Function-local statics with run-time guards [FA-PDP]

Symptom: a guard block `ldr g,[bss+o]; tst g,#1; bne …; ldr =.data; orr g,g,#1; mov r,#C; str r,[v];
str g,[bss+o]`, with the value object in .data holding zero contents (FarmAnimal_ListFindAt 0x020C774C).
Source form: a function-local static with a *dynamic* initialiser – one call to an inline is enough –
compiled under `#pragma explicit_zero_data on` … `reset`:
`static inline s32 FaHalfSize(s32 v) { return v; }` and `static s32 w = FaHalfSize(0x700);`. Without the
pragma mwcc puts value and guard together in .bss (shared base register, wrong block shape); with it the
value goes to .data and the block matches. These statics are emitted at the function's position in the
TU's data: objects that must precede them are defined before the first function (a
`namespace dp_head { extern "C" { … } }` block), the rest after the functions. 0x020C7330 and
0x020C7544 matched the same way [N2] (their statics and guards replaced the `g_FarmAnimal_1[8]` stand-in
of dp_head); their last diffs were a pass-1 pressure tie (scheduling.md [N2]) and a declaration order
(`s32 hh_ = hh;` between `bottom` and `top`, found with sim.py --move). FA_STATIC_INIT / FarmAnimalStatics in include/game/FarmAnimal.h are now unused.

## Strings and file paths

* A FileObj path held in a callee-saved register across `FileObj_Init` (Init) is a string literal in a
  local (`const char *path = "/map/plowarea_del.bin"; FileObj file; file.Open(path);`): then the file owns
  its .data (data pass, `tools/dmatch.py`), see src/plowarea_del_020b0378.cpp [V]. (With the extern data
  symbol it is folded into the Open call: unsolved.md, 0x020832DC.)
* Paths from the language table matched with `const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]]; FileObj
  f; f.Open(path);` [S].
* Constants passed to `const int &` parameters are .data objects per call site (calls_args.md) [BD].
* **One symbol in two literal-pool words** [BG] (0x020A30A0 draft): the header copy and the table
  reads of s_NewGameData use separate pool words (object symbol vs. probably the .rodata section
  start). Writing one of them as `(const T *)(data_<next> - sizeof(T))` gives the second word (fmatch
  resolves it to s_NewGameData) - use it for the *single-use* access: on the multi-use table reads
  mwcc treats the computed address as a CSE and keeps it in a callee-saved register.
* **A path literal kept in a callee-saved register across FileObj_Init needs the file's data pass** [MID]
  (helper MID-A, console_state_020832dc / console_screen_game_0208f15c, constructors 0x020832DC..0x02084DA4
  and 0x0208F53C..0x02095D38 MATCH): the .data objects in front of the literal go into a `namespace
  dp_head { extern "C" { ... } }` block before the first function (objects defined there are emitted
  sorted, so the 0x34-byte vtables C, D, B came out in that order), the literal is emitted with its
  function after them, the rest after the functions. (This is the 0x020832DC case listed in
  unsolved.md: solved.)

## Round 14 notes [TL]

* The [FX] two-symbols-at-one-address form (`(s_TabPalette - 0x460) - s_TabTiles`, end of font A =
  start of font B at 0x021928CC) solved TextWindow_Setup 0x0202E4EC (listed as "cannot be written"),
  TextWindow_InitFrame 0x0202E6F4, SubScreen_InitDisplay 0x020255CC, MainScreen_InitDisplay 0x02025750
  (helper H1) and the font loads of BuildPlacement_Construct 0x02009F88 (draft, helper H2).
* A table read in a fill loop that the ROM reloads every pass: a non-const extern (BlankScreen_Construct
  0x02006F2C, helper H1).
* Entity_GetName 0x020BA7C8 matches only with its `"??"` string literal (the extern data symbol
  rematerialises the address after the inline ConsMsg destructor, 75.6 %): needs the data pass of
  src/entity_name_020ba4b8.cpp (draft `#if 0` there).

## Round 15 notes [DR3]

* **Guarded function-local statics need their own TU's .data**: BuildPlacement_HandleInput 0x0200BEA0
  matches with real statics - `static u16 w = 0x18, h = 0x18;` and `static int speed = BpSpeedInit(0x1000);`
  (an inline call makes it dynamically initialised: the compiler's guard in .bss gives the ROM's `orr`
  before the 0x1000 constant), the function under `#pragma explicit_zero_data on` so `speed` stays in .data.
  The ROM addresses them section-relative (+0x10/+0x12/+0x14 of .data 0x02175450), so the TU had to own that
  .data: three tu_split files (build_placement_02009f88/0200a52c/0200bea0) were one TU - their .data
  (statics + vtables, then 0200a52c's strings) and .rodata ranges interleave - and are merged now. The
  0x10 bytes before w (`ffff0000 0 2 4`, a block that starts several TUs' .data) are defined *before the
  first function* so the shared .data section starts with them; the function's statics follow, the
  dp_def objects after the functions come next (TU-local weak TouchRect vtable copy, the BuildPlacement
  vtable). MapAreaView_Update 0x02004D18 has the same guard (`data_02174900 + 0x14`, guard g_MavClamp_0).
* **Section creation order**: a string literal used in a function gets its section when the function is
  compiled, the shared .data section when the first initialised variable is defined. Entity_GetName
  0x020BA7C8 (fallback literal = SJIS fullwidth `"\x81H" x 6` at 0x0218A83C, after the .data block):
  define the TU's first .data object before the function (`dp_def` block), then the literal lands after it.
* 84 function-local static constructions without the .bss data pass (SpriteWork_Init 0x020D6BD8 [NU]):
  written by hand ([BC] form): the guard as `struct { int unk0; u32 guard; }` at the .bss start, `void
  *__register_global_object`, the objects indexed from one symbol (`g_SpriteWorkers[k]`; fmatch accepts
  dsd's per-element symbols as `g_SpriteWorkers+0x78..`); the 168 lines were script-generated, they
  are plain C in the source.
## Round 16 UI [UX]

* **Guarded static whose guard sits at offset 0 of the TU's .bss** [UX] (MapAreaView_Update 0x02004D18 MATCH,
  helper UXB): the [DR3] recipe (`static` w/h + `speed = MavSpeedInit(0x200)` under `explicit_zero_data`);
  the file's .data split three ways (`data_02174900[]` in a `dp_head` block before the first function,
  the statics, then `data_02174918[]`); the TU's .bss holds only the guard, so its delinks range starts at
  0x021bf908 (g_SceneManager/904/905 belong to earlier objects - crt0 / scene manager use them).
* **A pooled `end - start` size whose start register is reused** [UX] (Rucksack ctor, helper UXA): spell the
  start as an offset of a *different* symbol, `Pal_LoadBg(s_RucksackBg1Chars + 0x300, 0x20, s_CardListCells -
  (s_RucksackBg1Chars + 0x300), 0)`; `c8 - (c8 - 0x20)` folds to 0x20. Twice-pooled addresses as neighbour
  offsets: `s_CardListCells - 0x20`, `s_TabTiles + 0x460` (StorageMenu_Construct).
* **Aggregate copies from .rodata inside a loop come from a non-const extern** [UX] (ContestEntry_BuildList
  0x02060ABC MATCH, helper UXB): with `const` the front end hoists the five `{const char *v[5]}` copies out
  of the loop (frame 0x10C instead of 0xA8). An s8 count the ROM reads/increments as a byte:
  `self->ids[*(u8 *)&self->n] = id; (*(u8 *)&self->n)++;` (plain `self->n++` gives ldrsb).

## Round 16 notes [EX]

* **NitroSDK file statics: define them before the first function** [EX] (libs/nitro gx.c, os_spinLock.c,
  os_thread.c): the "stays asm until the data pass" functions that read file statics through extern
  struct views matched with pret/ntrtwl's real definitions. In a C file, variables defined *before* the
  first function are addressed section-relative (`ldr r1, =section; ldr [r1, #off]`), definitions after
  the functions (with tentative declarations at the top) are addressed by symbol. Several 4-byte
  statics come out in reverse definition order (os_thread: ntrtwl's order IsThreadInitialized,
  SystemCallbackInSwitchThread, RescheduleCount, ThreadIdCount, StackForDestructor gives +0xc/+8/+4/+0/
  +0x10); a u16 static defined first sits in front of a u32 (sorted by size) - define it after the
  first function (gx.c `sIsDispOn`). gx.c's .data (GXi_DmaId, sIsDispOn) had been given to gx_load2d.c
  by the TU split; moved back.
* **A guarded static's guard addressed as its section start** [EX] (MapAreaView_Update 0x02004D18, helper
  EXB): the ROM addresses the guard as `g_MavClamp_0 + 0`; with other .bss objects defined in the TU it
  becomes `.bss + 8`. The objects in front (g_SceneManager/904/905) belong to earlier TUs: the TU's .bss
  range now starts at the guard and the 8 bytes before it are left to dsd (no TU owns them; the build
  is fine with such a gap).
* **Data layout of a function-local static in a TU with vtables** [EX] (console A PenAt, helper EXA): only
  the marker words go before the first function (dp_head); the function emits its static; after the
  functions the first vtable's {0, 0} header as `static u32 s_vtHeadD[2] = {0, 0};`, then the vtables in
  address order (D, C, B, A) - each old dsd vtable array ended with the next vtable's header.
