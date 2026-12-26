# C++ classes: link behaviour, vtables, constructors, destructors, statics

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Symptom: extra/missing functions or vtables, wrong function order, vptr stores, stack objects whose
`this` does not stay in a register, static-initialiser code. (This was the "C++ pitfalls" section.)

## Link: dead-stripping and weak dedup

* **The link dead-strips like the original** (`-dead` + FORCE_ACTIVE of every original symbol, see
  `tools/lcf_keep.py`): extra functions nobody calls - e.g. the C2/D0/D2 variants mwcc emits for every
  out-of-line constructor/destructor - are dropped, so real constructors/destructors are fine
  (`NpcRef::NpcRef(int)` matches). fmatch only warns about extra functions that something *calls*, and
  about functions emitted in a different order than the original. Keep definitions in address order.
* **Inline functions, vtables and template instances are deduplicated like in the original link.** mwcc
  emits them in every file that uses them (ELF binding 13); `tools/weak_fix.py` gives the original copy
  (asm baseline or delinked data) the same binding, and mwld keeps the first copy in link order - the
  original one. So real classes with inline virtual functions are fine. Requirements: the original copy
  must carry the same linker name - rename it (`tools/rename.py func_XXXX _ZN5ClockD1Ev`) and add vtable
  symbols at the vtable start (`tools/rename.py --add "_ZTV5Clock kind:data(any) addr:0x0218aa28"`; dsd's
  `data_` symbol sits 8 bytes later, after the {0, 0} header). This also covers a vtable emitted *strong*
  because your file defines the class's key function: the delinked original copy wins.
  **Correction [TH]: this holds for functions only - weak vtables (data) are not deduplicated** (tested:
  an extra weak copy shifts all later data; see "Multiple inheritance thunks").
* D1/D0 of a class whose key function a file defines are written as `extern "C"` functions with the
  mangled names (no second vtable, map_anim_020ebe58.cpp) [X].
* Explicit-vptr destructor variants: the deleting D0 calls the empty `IArray` base destructor
  (Base_EmptyDtor) out of line, the D1 does not (Font D1 0x020BEA1C vs D0 0x020BE2C0); the base
  "singleton" class has C/D2/D1/D0 as separate weak copies at the TU end (0x020BE9C0..0x020BEA74) [BD].
* Templates: State 0x4C keeps a U16Buf<1536> (32 x 48): its Array<u16, 1536> methods are explicit
  specializations exactly as in src/credits_02029fa8.cpp (renamed to the mangled names) [U].

## Function placement in the TU

* **Inline virtual functions are emitted right after the first function that calls them virtually** [AC]:
  the `bx lr` stubs between the list functions (FarmAnimal_BaseUpdate = Entity slot 8 after FarmAnimal_ListUpdate,
  FarmAnimal_BaseAnimate = MovingEntity slot 0xC, the base D1 FarmAnimal_Destroy after FarmAnimal_ListDestruct) are inline
  virtuals of a class body; implicitly defined destructors and inline accessors of the derived classes
  come at the end of the TU. Written as plain functions in address order.
* Define stand-in structs with inline bodies in the .cpp: an inline body in a header gets emitted out of
  line and fmatch then pairs the `// 0x` comments with the wrong functions [M].
* Out-of-line inlines of huge functions: stack_frames.md.

## Stand-in structs with a user-declared empty destructor

* Local objects with an inline constructor that calls something (`HeapArray<T> buf(n)`: stores via sp,
  then `bl alloc` and `str r0, [rX, #8]` with `add rX, sp, #N` computed before the stores): give the
  stand-in struct a base class with a user-declared empty inline destructor (`struct VtBase { void
  *vtable; ~VtBase() {} };`) - plain structs get every store folded to sp.
* A {vptr, u16} day stamp that the ROM keeps on the stack (`str vt, [sp]; strh`, later `ldrh`) matched as
  a local struct with a user-declared empty destructor (`DayStampVar`) [M].
* A dead `{vptr, u16}` temporary that keeps only its 8-byte stack slot also matches with a
  non-polymorphic struct with a user-declared empty destructor (no weak vtable/destructor warnings,
  Animal_SetBirthday) [T].
* A dead `str vt, [sp, #4]` of the game clock's vptr: `struct ClockVar { void *vtable; ClockVar() :
  vtable(vtbl_ClockVar) {} ~ClockVar() {} };` (a real `Clock` local also matches but emits a weak
  `_ZN5ClockD1Ev` that fmatch reports as out-of-order) [V].
* A dead object whose vptr store the ROM keeps (constructed, never used) is a local struct with a
  user-declared empty destructor (`DeadClock`, 0x021215B4; using the real class emits a weak D1 and an
  order warning) [Z]. A dead Clock vptr store inside a map test is a DeadClock inside the inline
  (`PL_IsOutside(Entity *e) { DeadClock c; return Map_IsIndoors(e->GetMap()) ? FALSE : TRUE; }`, the clock
  store lands between `ldrb [#0xa]` and the branch) [AE].
* A Date built on the stack needs a base class with an empty destructor so `this` stays in a register [Y].
* Stack item views alive for a whole purchase (destructor calls at every return) are small wrapper
  structs with inline ctor/dtor (Shop46RucksackView / Shop46StorageView) [U]; the storage views of a
  switch as temporaries: stack_frames.md [BA]. Out-of-line instead: `ScopedRucksackView` /
  `ScopedStorageView` (game/inventory.h) declare the empty destructors 0x020202D4 / 0x02046EF0 (now
  `_ZN18ScopedRucksackViewD1Ev` / `_ZN17ScopedStorageViewD1Ev`, still callable explicitly through
  their `extern "C"` declarations); needed where the implicit call changes the schedule
  (0x020A30A0, scheduling.md) [CD].
* Stack accessor objects with an inner polymorphic member (`SpriteRef_Init`, `AnimalRef_Init`) are a plain
  struct {vtable, vtable, id} plus a cast `Data()` to a class with the virtual slots - a real member with
  a virtual destructor makes mwcc call it [M]. But virtual calls on a member object of a stack accessor
  need a real class (`ref.Data()->v10()`, `add r0, sp, #N+4; ldr r1, [r0]`); a function-pointer cast
  through the vtable folds the address (`ldr r1, [sp, #N+4]`) [BB].
* `cond ? SpriteRefT(id).Data()->v10() : 0` (a class temporary with constructor/destructor in a
  conditional) gives the ROM's `mov rF, #0 ... mov rF, #1 ... cmp rF, #0; beq` conditional destruction
  after the full expression (0xDB) [BB].

## Vptr stores, construction, virtual calls

* Derived classes built by calling the base constructor function and storing the vptrs by hand (`*(void
  **)p = data_X;`, both vptr stores of a two-level placement construction survive, 0x020E246C); a vtable
  slot-0 call is `p->~T()` [X]. `Entity` is 0x40 bytes (sprite with the MapSprite layout at 0x10,
  `Entity_Sprite/Entity_Anim` casts) [X]. `MapSprite::Oam()` is the OAM view of the anim state (mode 1 of
  SpriteMgr_Add) [Z].
* In placement-new constructions of the per-kind accessor classes only the base and the final vptr stores
  survive (write those two) [T].
* Placement new adds a null check (don't use it for member copies) [L]: `new (p) T` always adds `cmp p,
  #0` (rucksack ctor 0x020272C4 stays asm for that reason). Member arrays built by a real C++ constructor
  give a `do { } while (p < end)` loop without a null check.
* A member `__cxa_vec_ctor` with the member address computed first only matched as a macro with a pointer
  local [BA]. `__cxa_vec_ctor` (0x02147414) must be declared returning `void *` [L].
* The vptr store before a by-value-result copy in an init list came from a base class whose constructor
  stores it (`struct VtPtr { void *vtable; VtPtr(void *v) : vtable(v) {} };`, 0x020C0F30 renamed
  `_ZN14RomArchiveCtorC1EPKc`; items_structs.md) [AB].
* A virtual call on a local object is a direct `bl` - the ROM's `blx` needs a pointer call [Q]; casting a
  member to a view class keeps `blx` (no devirtualisation) [BA].
* **operator new/delete are real** [AB]: 0x020BF270 `_Znwm` (size_t is `unsigned long` in mwcc, not
  `_Znwj`), 0x020BF27C `_Znam`, 0x020BF288 `_ZdlPv`, 0x020BF294 `_ZdaPv`; `new T(...)` gives the `bl _Znwm;
  cmp r0, #0; beq` shape. A C++ `operator new` definition and an `extern "C" void _Znwm(void);`
  declaration (for asm blocks) coexist in one file.
* `new T(arg)` with a stand-in struct whose inline constructor calls the C constructor gives `bl _Znwm;
  cmp r0, #0; beq; ...; bl ctor` with the result discarded; `delete p` of a class with a virtual
  destructor gives the slot-1 deleting-destructor call [BC].
* **Compiler vptr initialisation of a polymorphic member** [CE2] (CreditsState::CreditsState
  0x02029FA8 MATCH): a member HeapArray init as `add r1, self, #0x4000; ldr r2, =vt; mov r0, #n; str r2,
  [r1, #off]` (address before the vtable literal, the count materialised before the vptr store,
  count/data through a separate `this` register r5) has no C spelling - mwcc always selects a store's
  value before its address. It is the constructor's own vptr store of a member whose class derives
  from a polymorphic base with a virtual destructor: write a real constructor with a member init list
  (`CreditsState(StateMachine *o) : CreditsHead(o), glyphMain(0x2000), glyphSub(0x2000) {...}`) and a
  shadow `vt::HeapArrayU8 : vt::IArrayU8` whose destructors are declared virtual, non-inline and never
  defined (no vtable or data emitted; the reference is `_ZTVN2vt11HeapArrayU8E+8`, a symbol added at
  the vtable header and split out of the owning file's table). The base's dropped vptr store keeps its
  address computation in front; the virtual destructor keeps the member's `this` in a register.
  ~25 hand-written vptr-store spellings and every block-split limit failed. Likely the same for other
  constructors with HeapArray members.

## Constructors emitted twice (C1/C2) [CT]

* mwcc emits every out-of-line constructor twice and adjacently, **C2 (base object) first, then C1**
  (same code without virtual bases); the copy nobody calls is dead-stripped at link.
* Two byte-identical ROM constructors with *another function between them* (0x02035FCC, the member D1
  0x020362C0, 0x020362C4) are two constructor overloads with the same body: from the first only C1
  survives (called by `new` in the state factory StateMachine_CreateState), from the second only C2 (called by
  the derived screens CookRecipe_Construct / CookConfirm_Construct). src/recipe_screen_02035fcc.cpp: `RecipeScreen(StateMachine
  *, int)` and `RecipeScreen(StateMachine *, int, BOOL)` (the unused third parameter only gives the
  second one its own mangled name); symbols renamed to `_ZN12RecipeScreenC1EP12StateMachinei` /
  `_ZN12RecipeScreenC2EP12StateMachineii`.
* A real constructor in a file that does not own its data: the class itself has no virtual functions
  (no compiler vtable); the base is a raw stand-in (`void *vtable; u8 rest[...]`) whose inline
  constructor calls the C base constructor and stores the vptr; the members are stand-ins with inline
  constructors doing the original stores (`u8 raw[0x40]` + the button stores, `{vptr, chr, pal}` with
  an init list, a `__cxa_vec_ctor` call for the icon array). A member of a class with a vtable (or with
  such a member: MenuState's U16Buf / Array) makes mwcc emit its implicit constructor and weak vtables.
  A **member array** of an element type with an inline constructor gives the compiler's `do { } while
  (p < end)` loop without the placement-new null test (the 93.7 % draft as a C function -> 100 %).
* **A stack argument of the base constructor is an init-list temporary** [SC]: the shop screens'
  TalkArg (`arg.unk0 = 1; arg.sub = TalkArgSub(...)`, ROM slots arg sp+0x24 above the TalkArgSub
  temporary sp+0x14) only keeps those slots in a real constructor as `ShopBase49(owner,
  TalkArg49())` with `struct TalkArg49 : TalkArg { TalkArg49() { unk0 = 1; sub = TalkArgSub(...); }
  };` and the base taking `const TalkArg &`; a named `TalkArg arg` inside the inline base
  constructor lands *below* the sub temporary (inline locals come after temporaries). Member stand-ins
  for the shop layout (cells, close/cursor buttons, name buffer, icon array via `__cxa_vec_ctor`,
  window, text) and `nextState(next)` in the init list then give the C draft's code exactly
  (0x02081078 `#if 0`). The cursor's final vptr store must go through the member pointer
  (`*(void **)p = ...` inside its constructor), the close button's through `this`.
* **Member constructors called without a result** [SH2]: the button stand-ins call
  `shopctor::UiButtonSprite_Construct` / `shopctor::UiButtonSprite_ConstructAt` (void views of the
  pointer-returning extern "C" ctors, game/ShopState.h) with the close button's InitBases body written
  out: no result-copy pcode, which moves the 100-pcode block split to where the ROM has it
  (scheduling.md [SH2]; 0x45/0x46/0x47/0x4D MATCH, 0x49/0x4E drafts).

## Multiple inheritance thunks

* (Both done since, see the [TH] entries below.) The two this-adjusting thunks of src/item_msg_archive_020ac9a0.cpp (would need the real multiple-inheritance
  class) [V] and the five `ldr ip, =-8; add r0, r0, ip; b` thunks of the secondary (ScriptRunner) vtable
  stay asm (real multiple inheritance would emit the vtables and mangled thunk names) [BA].
* The thunk shape itself is reproducible [EB]: `struct A { virtual ~A() {} int pad[6]; }; struct B {
  virtual ~B() {} }; struct C : A, B { virtual ~C(); }; C::~C() {}` gives the ROM's D1 (`bx lr`), D0
  (`bl _ZdlPv`) and the two weak 0x10-byte thunks `_ZThn28_N1CD0Ev` / `_ZThn28_N1CD1Ev` (`ldr ip, =-0x1C;
  add r0, r0, ip; b`), D0 thunk first, as at the end of src/ui_sprite_02018c90.cpp. But it emits the class
  vtables (fmatch: "object defines data"), so the thunks (22 in the early files: unk_02018c90 x8,
  unk_0202258c x6, unk_0200dbb4 x4, unk_020059f4 x2, unk_02004070 x2) wait for each TU's vtable data
  pass with the real class hierarchy.
* **Thunks + vtables done: vtable shadows** [TH] (`include/game/VtShadow.h` has the rules, examples
  in unk_02018c90 (8 thunks, 10 vtables), unk_02004070, title_0212cb6c, unk_020ac9a0, field_scene):
  declaration-only classes whose virtual functions are all `inline` and never defined, so a header
  emits nothing; the slot functions stay extern "C" functions renamed to the mangled names
  (`rename.py`; it skips `ns::func_X` uses in DP2 namespace views - fix those by hand). A vtable is
  emitted strong by defining one key function as a real method (`void vt::TitleScene::vfunc0C()
  { ::TitleScene *self = (::TitleScene *)this; ... }`, codegen unchanged), or weak by a construction
  in a never-called `static void EmitVtables(void *p) { new (p) X; }` (dead-stripped at link;
  undefined references in it are fine; an abstract class: construct a `Ref` subclass that declares the
  pure slots without defining them). Shadows of classes that have a real declaration go into
  `namespace vt`; real classes (ScriptRunner) can be bases when nothing constructs them.
* **mwcc emission order** [TH]: a TU's vtables come after all its other shared .data objects (statics,
  function-local statics, arrays - whatever their source position), in **reverse order of the class
  definitions**; template static members after the vtables; char arrays/strings are own sections
  after the shared .data. A class template instance counts as defined where it is first instantiated
  (`sizeof(Singleton<T>)` before an include moves it). So the hybrid works when every object after the
  first compiler vtable is a vtable too (autoall arrays for the rest, defined before). Thunks come after
  all functions, per class in vtable order: the D0 thunk first, then the other thunked slots in reverse
  slot order, the D1 thunk last; with a *template* secondary base (CRTP `Singleton<T>`) D1 first.
  Overriders of secondary-base functions are appended to the primary vtable in declaration order.
* **mwld does not deduplicate weak (binding 13) data** [TH]: weak functions are deduplicated, weak
  vtables are not (the ROM has up to 15 identical copies of a vtable, one per TU that uses the class),
  so each TU must emit exactly the copies its data range has: a real class in a shared header must not
  get a weak vtable in a TU that does not own its data (the extra copy shifts the ROM). symbols.txt can
  name one copy only (others keep `data_` names; dmatch ignores weak `_ZTV` copies).
* Functions after a TU's thunks belong to another TU (field_scene's sprite helpers became
  src/field_scene_sprites_02119194.cpp) [TH]. (Done since [T2]: unk_0200dbb4's thunks belonged to
  background_0200c190's TU, which now runs to 0x0200ED68; unk_020059f4 / unk_0202258c own their
  data with the section method below.)
* **Compiler vtables anywhere in the data: one .data section per vtable group** [T2]. A compiler
  vtable goes to the end of the .data section that is *current where its class is defined*, and
  mwcc can open more .data sections: `#pragma define_section NAME ".data" ".bss" abs32 RW` once,
  then `#pragma section NAME begin` ... `#pragma section NAME end` around a class definition and/or
  data definitions (or `__declspec(NAME)` on one definition). Each section is a separate ELF
  `.data` section, created where its first object is emitted (a section holding only vtables is
  created at the end of the TU), and laid out in creation order like the string sections, so the
  link (`file.o(.data)`) and dmatch place it in order. Recipe: autoall the data, delete the
  compiler-emitted vtables from the block, and wrap the objects that follow each compiler vtable
  up to the next one in their own section; define each shadow class inside the section of the
  objects in front of its vtable. Used for diary_0201072c (8 vtables + `__declspec(dp_tail)`
  copies after them), background_0200c190 (3 sections), unk_0202258c (3), unk_020059f4 (2). The
  text is unaffected (`.text` stays per function).
  [GI] Caveat: mwcc writes only **one** `.data` section symbol per object (the last section of that
  name with the same attributes), so code that addresses objects section-relative (`ldr rX, =.data
  + N`, globals_data.md [GD]) points into the wrong section after the link. Declare the extra
  section `abs32 RWX` (`#pragma define_section dp_tail ".data" ".bss" abs32 RWX`): it gets its own
  section symbol, links as before and the relocations stay on the shared section (diary_0201072c).
* **u16 buffer shadows** [T2]: `U16BUF_SHADOW(NAME, BASE)` in game/U16Buf.h (primary part
  vt::U16BufBase = ScreenBuf slots named Ptr/Ptr const/Data/Data const/ByteSize, because a
  derived `At(int)` would also override the array base's `At(int)` and turn the secondary slots
  into thunks; secondary base `Array<u16, N>` or `HeapArray<u16>` at +0xC). Key function Ptr(int)
  written as a method (`u16 *vt::U16Buf22::Ptr(int i) { ::U16Buf<22> *self = (::U16Buf<22> *)this;
  return &self->arr.At(i); }`, codegen unchanged); D1 thunk first (template secondary base); the
  thunks of all shadows come in class definition order, the vtables of one section in reverse
  definition order. Folding `_ZTV…+8` / `+0x2c` symbols: rename.py rewrites `extern char X[];`
  lines and `dcd`; the C uses (`U16BUF_CONSTRUCT_(…, data_0217656c, data_02176590)` macro
  arguments, `vtable = data_02175c84;`) are edited by hand. Mangling check: an Array<u16, 32>
  member is `_ZN5ArrayItLi32EE5BeginEv` (template args close with `E`, then the nested name).
* Where such vtable copies come from [T2]: mwcc emits the deferred objects of a TU in rounds:
  class vtables (reverse definition order; a class template instance counts where it is
  instantiated, interleaved with normal classes), then implicitly instantiated template static
  members (reverse instantiation order), then the function-local statics of inline functions
  generated out of line at the end; a vtable first needed inside such a late inline function
  comes after its static (tested: `{1, 0, N}` static + `new (this) TD<N>` in an inline virtual of a
  template gives static, then `_ZTV2TDILi1EE`). That matches the `{1, 0, 0}` word before the last
  BufRect-like vtable (02006df0/02006ef8/02006b78) in every TU that copies these classes; not
  rebuilt that way (the section method places it as plain data).
* TU markers [T2]: the `{4, 2}` words after diary's strings (0x021773B0) and at the end of
  unk_02017f48 (0x021774DC) and unk_0202258c (0x02179534) are most likely the const-ref
  temporaries that start the *next* TU's .data (field_state_base_0202533c starts with them);
  diary defines its pair as part of a `char s_EmptyString[12]` (char arrays are own sections, so
  they can follow the strings).

* **Round 3 [T3]** (credits_02029fa8 U16Buf2048, medal_shop_0207b178 U16Buf1536, wholemap_0202bb00
  U16Buf9/U16Buf6, unk_02030aec, unk_02020200): the U16Buf ones are the plain [T2] recipe (one
  shadow, its vtable last in the shared .data, the vtable copies after it in one extra section).
  Mangling: `_ZN2vt7U16Buf6D1Ev` (length 7 for one digit). Add a range symbol at the {0, 0} header
  in front of the first copy after the compiler vtables (`rename.py --add`), so the extra section
  starts there. `tools/thunks/sec_edit.py` WRAP stop strings match the first occurrence, which
  can be an `extern char X[];` declaration in the dp_def block: give the definition line
  (`char data_X[] = "...`). A shadow does not emit its Array<u16, N> base's vtable (nothing
  constructs or destroys the base), so that copy stays plain data.
* **Intermediate base vtables are weak copies of an inline class** [T3]: the constructor
  0x02030AEC stores an intermediate vptr pair (D1/D0 at the end of the TU, other copies at
  0x0217CF14) between the base and UiIconButton vptrs: `UiIconButtonBase : UiIconSprite,
  UiTouchBase` (game/UiSprite.h) owns Draw/Update/slot 4, UiIconButton only overrides D1/D0/VFunc10
  (functions renamed `_ZN16UiIconButtonBase4DrawEv` ...). Emitted by `new (p) UiIconButtonBase` in
  EmitVtables; the inline UiTouchBase constructor also emits the weak UiTouchBase copy that follows
  in the ROM (reverse definition order; code references still bind to the first copy, unk_02004070).
  To keep a construction from emitting the vtables of deeper bases, give that base a **declared,
  never-defined constructor** (`UiIconSprite();`, `UiButtonBase();`): the implicit constructor of
  the derived class calls it instead of inlining the chain. Only for bases no EmitVtables constructs.
* **Thunks without vtable data: dead-stripped vtables** [T3]. mwcc emits thunks only together
  with a vtable (tested: defining the destructors of a class whose key function is elsewhere, or
  explicit specializations of a template's destructor, emits neither). unk_02020200 is the tail of
  a TU (weak copies of U16Buf<4>, Array<u8, 92>, a menu button's D1/D0, the thunks) with no data:
  its vtable copies were dropped by the original link's dead-stripping. Reproduced by emitting the
  shadow vtables (`_ZTVN2vt7U16Buf4E` by the key function Ptr(int), `_ZTVN2vt12UiMenuButtonE` weak
  by EmitVtables) **without** adding their names to symbols.txt: not FORCE_ACTIVE, nothing
  references them, mwld drops them; the thunks stay (renamed, so forced). fmatch warns "object
  defines data", the build is OK. Thunk order there: UiMenuButton thunks (D0 first) at 0x020207E0,
  then U16Buf4 (D1 first).
* rename.py does not rewrite namespace-qualified uses (`vtfn::func_X` in unk_02032e24's written-out
  vtables): grep for `::func_X` after renaming slot functions [T3].

## Function-local statics

* Function-local static objects (guard word + `__register_global_object(obj, dtor, node)` per element,
  0x020E0120) can be written out by hand against the original data symbols [X].
* **Hand-written function-local statics need `void *__register_global_object(void *obj, void *dtor, void
  *node)`** [BC]: with a `void` return the `mov r0, rObj` / `ldr r1, =dtor` / `ldr r2, =node` order before
  each registration came out swapped in every 8th element; the `void *` return type matched the
  52-element HumanNpc table 0x020F2954 at once (worth retrying on the batch AC `FA_STATIC_INIT`
  functions). A real `static T arr[52] = {T(1), ...}` gives the same code but its .bss (guard, 12-byte
  nodes, objects) is laid out in a compiler-chosen node order that differs from the ROM's, so keep the
  hand-written form against the original symbols.
* A function-local `static T arr[84] = {T(0x53), ...}` reproduces a run of constructions + registrations
  (0x020D6BD8, needs the .bss data pass) [Y].
* Run-time initialised function-local statics (guard word in .bss, value in .data) are written by hand
  (`FA_STATIC_INIT`); the register allocation around them is not solved yet (0x020C7330/0x020C7544/
  0x020C774C stay asm until the TU's data pass makes them real statics) [AC]. They register nothing,
  so the `void *__register_global_object` fix does not apply; the open part is the guard block
  order (unsolved.md) [LO].
* Game-clock date temporaries (`ldr r1, =vtbl_ClockVar; str r1, [sp, #0x10]; str r1, [sp, #0xc];
  str r1, [sp, #8]` then three GetTime calls, and a day stamp whose `days` is stored, reloaded with
  `ldrh` and passed on, `str =vtbl_DayStamp, [sp]` after it): stack structs with a user-declared
  empty destructor - `struct FaClock { void *vtable; FaClock() : vtable(vtbl_ClockVar) {} ~FaClock()
  {} TimeBase *operator->() ...}` and the same for the day stamp - in
  `func_0209df78(id, FaDayStamp(FaClock()->GetYear(), FaClock()->GetSeason(), FaClock()->GetDay()).days)`
  (src/unk/unk_020c32bc.cpp, 0x020C9574) [LO].

## Layout: tail padding

Tail padding (unification pass): mwcc reuses the tail padding of a base class that has a base class
itself, a user-declared constructor/destructor or virtual functions for the members of a derived class
(tested; a plain struct keeps it), like the original polymorphic classes. So `ListMenuBase` ends with its
last real member (u8 at 0x382C, sizeof 0x3830) and `TextListMenu::iconIds` (s16) lands at 0x382E,
`PlayerRecordMenu`'s u8 members at 0x382D; an explicit `pad[3]` at the end of the base would push them to
0x3830.

## Exceptions

C++ runtime functions compiled with exceptions on stay asm: libraries.md.
* **Save streams** [MID] (0x020B5CE4 MATCH): an inline constructor that keeps `this` in a register needs a
  base with an empty user destructor (`struct SaveVtBase { void *vtable; ~SaveVtBase() {} };`, chain
  SaveVtBase -> SaveHeapBuf / SaveStreamBase -> SaveStreamLocal).
## Round 16 UI [UX]

* **Rucksack constructor 0x020272C4 is a real constructor, not placement new** [UX] (RkMenu2::RkMenu2
  MATCH as `_ZN7RkMenu2C1EP12StateMachine`, helper UXA; the old "Cannot be written in C++" note was
  wrong): base struct whose inline ctor calls `MenuTabState_Construct(this, owner, 2, 2)` and stores the
  vptr, the init list, member stand-ins in member order (page-up vptr stores through this/this/this,
  page-down this/this/p - which stores go through the member pointer and which through `this` must be
  read off the ROM per member), the slots a member array of an element type with a default-argument
  inline ctor (`do {} while (p < end)` without a null test), then the body. The same pattern gives
  StoreMenu61::StoreMenu61 0x0201AFEC 96.8 % (`StoreMenu61`); there the four storage views
  *are* `new (storage) View` (the ROM's `adds r0; beq` null test).
* Real-ctor form did not help DramaState::DramaState (58 vs 51 lines, helper UXA).
