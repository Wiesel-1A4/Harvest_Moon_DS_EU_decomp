# Matching guide

How the assembly of this game was turned into C++ that compiles to the exact original bytes. The work is done except
for four functions ([STATUS.md](STATUS.md)); the method, the tools and the compiler rules also apply to other games built
with CodeWarrior for DS. This file is the core; the rules are in `docs/idioms/*.md` (index at the end) - read the topic
file that fits the diff you are looking at.

## Facts about this binary

* Harvest Moon DS (EU, `ABCP`), single ARM9 executable, no overlays, NITRO-SDK 3.0.
* Game code is **C++**, built with Metrowerks CodeWarrior for DS **2.0** (`mwccarm 2.0/sp1p5` matches;
  the 1.2 compilers produce clearly different code). C++ names use **Itanium mangling**
  (`_ZN6NpcRef13GetFriendshipEv`).
* Flags: see `CC_FLAGS` in `configure.py` (`-O4,p -proc arm946e -interworking -fp soft -inline noauto
  -Cpp_exceptions off -RTTI off ...`). Library files may override with a `// mwcc: <version> <flags>` line
  (see idioms/libraries.md).
* Global game state: `g_GameData` pointer at 0x021C0E20 (object of 0x8E64 bytes).

## Layout of the repo

| path | what |
|---|---|
| `config/eur/arm9/delinks.txt` | which address ranges each source file covers; `complete` = linked from source |
| `config/eur/arm9/symbols.txt` | every symbol (linker name, kind, address) |
| `config/eur/renames.txt` | log of renames (replayed at integration) |
| `src/**.cpp` | game sources; each file started as an **asm baseline** (one `asm` function per original function) |
| `include/` | shared headers (`types.h`: u8/s16/fx32/BOOL..., `game/GameData.h`: global state with offset checks) |
| `tools/` | the tools below (see each docstring) |
| `docs/tu_split*.{md,tsv,txt}` | how the files were split; full per-file data ranges for later data passes |
| `docs/idioms/` | matching idioms by problem (index below) |

## Workflow for one function

1. Look at it: `python tools/func.py 0x020af95c` – symbol, callers/callees, dsd asm, Ghidra pseudo-C
   (Ghidra's types and names are guesses; its control flow is usually right). `--list LO HI` lists a range.
2. In the source file, replace the `asm void func_XXXXXXXX(void) { ... }` block with C++.
   **Keep the `// 0xADDRESS` comment line directly above the definition** – fmatch uses it to pair the
   compiled function with the original.
3. `python tools/fmatch.py src/path/file.cpp 0x020af95c` – iterate until `MATCH 100.0%`.
   Lines marked `!` differ. `--versions` scores all compiler versions (only for compiler questions).
4. `python tools/build.py` – the whole ROM must still end with `OK (c7613da8...)`.
5. If a function resists matching after a solid effort, leave it as asm (`python tools/restore_asm.py FILE
   0xADDR`, or regenerate the block with `python tools/asm2c.py START END`), keep your best attempt in an
   `#if 0` draft, and move on.

### Tools (one line each; details in the docstrings)

* `func.py` – look at a function (above). `fmatch.py` – compile + compare (`-v` listings, `--versions`,
  `--cc 1.2/sp3 --extra=-O4,s`, the `=` is required). `build.py` – full ROM; on mismatch it prints the
  first function whose address moved (the code just before it changed size) and the first real differing
  words with their function and file.
* `python tools/variants.py src/file.cpp 0xADDR candidates.txt` (`[--marker VAR] [--keep N]`) – tries many versions of a
  marked region and scores them; feed it script-generated declaration-order / statement permutations
  (idioms/regalloc.md "Callee-saved permutations").
* `tools/adiff.py FMATCH_OUTPUT [ctx] [lo hi]` – difflib-aligned diff of an fmatch listing (pc offsets and branch
  targets normalised): the only usable score once the size differs (fmatch's offset-based % drops to ~3%);
  with `lo hi` it prints the aligned window.
* `restore_asm.py FILE 0xADDR` – puts a function's asm baseline back, keeping its declared signature. It
  re-adds `void f(void);` declarations for the callees, which clash ("illegal function overloading") with
  typed declarations already in the file: delete those lines (or `dropdecl.py`).
* `fixdecl.py FILE` – adds missing `void X(void);` / `extern char X[];` declarations for names the asm
  blocks reference; prints typed signatures of names defined later as C. `dropdecl.py FILE NAME...` –
  removes the baseline declarations of names that now have a typed declaration.
* `asm2c.py START END` – asm baseline block for a range. `asm2mnem.py FILE [0xADDR ...]` – hand-written
  library asm as mwcc inline asm with real mnemonics (idioms/libraries.md).
* `rename.py OLD NEW` / `--fold SYM` / `--add "NAME kind:... addr:0x..."` – renames (below).
* `dmatch.py src/file.cpp [-v]` – data-section matching for the data pass. dmatch and fmatch take
  `--as src/file.cpp` to check a private copy (e.g. `build/scratch/<helper>/file.cpp`) as that file.
* `switch_sim.py FUNC START VALREG LO HI BODY_LO BODY_HI [--default LABEL]` – case values per body label of
  a compare tree / jump table; `gen_native_switch.py` + `cmp_native_switch.py` – giant switch generator and
  per-case comparer (idioms/switches.md).
* `python tools/fold_tail.py SRC OWNER TAIL` – dsd split the dead epilogue after an infinite loop into its own symbol, so
  the function in front of it cannot report MATCH: folds the tail back into its owner (drops the tail from
  symbols.txt, adds its size to the owner's, moves its words into the owner's asm block). Done for
  0x02089148, 0x02092510, 0x02058C04 and UnwindStack (0x02146514); tails seen at 0x020896E8, 0x02092A40.
* `python tools/split_func.py SRC OWNER SPLIT` – the opposite: an inline function mwcc emitted out of line right after a
  huge caller, counted by dsd as part of it (only reached by `bl` from there), gets its own symbol and asm
  block (done for Script_PostText, the message-8 post helper after _ZN2vt10FieldScene10CallNativeEi).
* `tools/sched/` – mwcc's two scheduling passes: `patch.py` builds compilers without one pass
  (`fmatch --cc=<abs>/build/sched/cc_nopost` shows the pre-RA order), `model.py` simulates the post-RA
  pass on a block (idioms/scheduling.md "How mwcc schedules" [M9]); `blocklimit.py` measures mwcc's
  100-pcode block split (compilers with the limit patched; idioms/scheduling.md [SH2]); `hmpatch.py`
  compilers without the post-RA head merge / with pass-1 pressure forced (scheduling.md [CE2]);
  `tscan.py SRC ADDR` fmatches with block limits T=60..127 - run it first on any near-miss whose
  difference is an instruction order (most [TL] drafts were block splits, scheduling.md [DR3]).
* `tools/ra/` – mwcc's register allocator: `probe.py` (compile a test file, `--dump` with the
  patched build/ra/cc_dump from `patch_ra.py`: colouring order, node numbers, PCode), `sim.py`
  (what-if: which creation order gives the ROM's registers), `irolog.py` (optimizer IR log),
  `draft.py` (enable an `#if 0` draft in a copy) (idioms/regalloc.md "How mwcc allocates" [RA]).
* `progress.py`, `srcmeta.py`, `weak_fix.py`, `lcf_keep.py` – progress counting, source markers, weak
  binding and FORCE_ACTIVE (idioms/cpp_classes.md "Link").
* `pointer_check.py` – pointers that a table writes as plain numbers; `shift_check.py` – compares a build with moved
  code or data; `false_relocs.py` – removes relocations of values that only look like pointers.

## Names, linkage and renames

* The baseline is wrapped in `extern "C" { ... }` and declares every referenced function as
  `void func_XXXXXXXX(void);` and data as `extern char data_XXXXXXXX[];`. The asm blocks need those
  declarations (the inline assembler rejects undeclared names), so:
  * put `#include`s and type/class definitions **above** the top `extern "C" {`;
  * to give data a real type, **edit its declaration in place** (`extern char g_GameData[];` →
    `extern GameData *g_GameData;`) – never add a second, different declaration (the deliberate
    exception: namespace views, idioms/globals_data.md);
  * when a function becomes C++, **keep** its `void func_XXXXXXXX(void);` line while asm in the file
    still calls it; after `rename.py` it reads `void _ZN...(void);`, which is how asm reaches the method;
  * to write C++ between asm blocks, close and reopen the block: `}  // extern "C"` … `extern "C" {`.
* Writing a function as a C++ method or with a C++ (non-`extern "C"`) signature changes its linker name
  to the mangled name. Then run `python tools/rename.py func_XXXXXXXX <mangled name>` (fmatch prints the
  compiled name as `[compiled: ...]`): it updates symbols.txt, every reference in src/include, and logs
  the rename. Do the same to give data symbols real names (`python tools/rename.py data_021c0e20 g_GameData`).
* Don't give C++ methods `func_XXXXXXXX` names; renames of that symbol would rewrite them.
* Asm functions can be typed: `asm int f(int x) { nofralloc ... }` keeps C callers in the same file
  compiling (tools/restore_asm.py reuses a declared prototype).
* When you change a function's declaration (signature/linkage), change the matching asm definition in
  the same file too, or the two disagree and the build fails at link time.
* Unknown purpose? Keep `func_XXXXXXXX` / `unk_XX` names; don't invent names you can't justify.

## Data rules (important)

In this project every file owns its data now. The rules matter for a file that does not yet, for example in another
decompilation.

* A file owns its data only after its data pass (next section). Until then its string literals, tables,
  vtables and globals live in the original data (dsd's delinked objects), and the code must contain **no
  string literals, no `static`/global variable definitions, no const tables** - reference the original
  objects instead: `extern "C" const char s_Txt_ReadingList_RebuildPage_FR[];` (fmatch warns if the object defines data).
* `static` local helper functions are fine (they are code).

## Data pass (making a file own its data)

When all (or most) functions of a file are C/C++, its data can move into the source too:

1. The file's data ranges are in `docs/tu_split_delinks.txt` (from the TU analysis; `tools/dmatch.py`
   reads them from there until the file's delinks.txt entry has them).
2. Define the data in the source: string literals where the code uses them, statics/globals, const
   tables; vtables come from defining the class's key (first non-inline) virtual function in this file.
   Layout rules (mwcc 2.0): every string literal and every char array is its own section, other
   initialised variables share one 4-aligned `.data` section, consts go to `.rodata`, zero-init to
   `.bss`; data defined before the first function is emitted sorted by size; vtables start with an
   8-byte {0, 0} header.
3. `python tools/dmatch.py src/file.cpp` until every section says MATCH (`-v` shows the placement).
4. Symbols: give data symbols the names your code defines (`tools/rename.py data_XXXXXXXX name`), and
   fold dsd symbols that point inside your objects (e.g. the vtable+8 `data_` symbol) with
   `tools/rename.py --fold data_XXXXXXXX` – fix the C/C++ uses it prints (`_ZTVxxx + 8`).
5. Copy the data ranges into the file's entry in `config/eur/arm9/delinks.txt`; `python tools/build.py`
   must end OK.

Quick run (tools/datapass/, run from the repo root): `dview.py FILE` shows the ranges, dsd symbols, ROM
words and which files use each symbol; `lit.py FILE SYM...` turns `extern char` strings into literals;
`autodata.py` (unused-function marker words + written-out vtables), `autostr.py` (all-string .data) and
`autorodata.py` (int tables after the functions) generate a whole pass; `batch.py [--gen GEN] FILE...`
keeps the files that dmatch/fmatch pass; `finish.py FILE MSG...` copies the ranges, builds once and
commits per file. Missing steps in the list above: dsd needs a symbol at the end of the range (`rename.py
--add` one at the next object), and `--fold` rewrites relocs.txt (commit it). Layout idioms:
idioms/globals_data.md "Data pass: layout" [DP]. Round 2: `autoall.py` (any C++ file: every dsd object as
a namespace-view definition after the functions), `autobss_c.py` (C library .bss), `endsyms.py [--add]`
(range-end symbols); idioms/globals_data.md [DP2]. `typed.py FILE [SYM=TYPE...]`: writes the raw
tables of a pass with their real fields (types from the declarations and headers) and checks the result; afterwards
`python tools/pointer_check.py` must find no pointer written as a number. `statics.py [SYM]`: function-local statics in a
.bss (one dsd symbol, per-function offsets; idioms/globals_data.md [PD]).

Worked examples: `src/unk/unk_02001588.cpp` (class `SingletonBase`: its destructor defines D1/D0 and the
vtable at 0x02174728; `data_02174730` was folded into `_ZTV13SingletonBase+8`); src/plowarea_del_020b0378.cpp
(a FileObj path string literal, idioms/globals_data.md).

## mwcc matching tips (the ones that come up again and again)

* `-O4,p` allocates registers in declaration/first-use order; reorder locals, split or merge
  temporaries, and change expression order to steer it. Operand order of `==`/`+` can flip `cmp`/`add`
  operands. mwcc may evaluate the more complex operand of a binary expression first. Declare locals at
  the top in the order their registers are used (idioms/regalloc.md).
* Types matter: `u8`/`s16` parameters and returns add `and #0xff` / `lsl`+`asr` pairs; `int` vs `unsigned`
  picks `asr`/`lsr`, `smull`/`umull`, signed-division fix-ups (`add rX, rY, rY, lsr #31`).
* Division/modulo by constants compiles to `umull`/`smull` with magic numbers (0x88888889 = /30 or /15,
  0x66666667 = /5 (with asr #1), ...).
* `push {r3, ...}` with an unused r3 just keeps the stack 8-byte aligned – not a source construct.
* `switch` with dense cases becomes `addls pc, pc, rX, lsl #2` + a branch table; if/else chains don't.
* Loops: for/while/do-while and pre/post increment produce different shapes; mwcc often rotates loops
  (test at the bottom). Write loop-invariant code inside the loop and let mwcc hoist it.
* Inlining: only functions marked `inline` or defined inside a class body are inlined (`-inline noauto`).
  A repeated code pattern in several functions often means a small inline helper; a block repeated
  inside one function is often a macro. Inline member functions keep `this` unfolded.
* C++: `this` is r0; a virtual call is `ldr r1,[r0]; ldr r1,[r1,#4*index]; blx r1`.
  Accessor-looking calls through a stack temporary (`add r0, sp, #4; bl ...`) are small objects
  constructed on the stack (e.g. `NpcRef ref(id); ref.GetAffection()`).
* Literal pools come out in order of first use; a pool word mismatch usually means a different
  constant/symbol or a different order of use. Words that differ only in order usually mean wrong
  constants: compute which word each `ldr rX, [pc, #n]` loads (pc + 8 + n) before trying control-flow
  variants (0x020823F0).
* Scheduling is global: adding one temporary can fix differences hundreds of instructions later.
* Call arguments are evaluated **right to left**; a value the ROM computes earlier needs a local first
  (idioms/calls_args.md). **A register an argument seems not to set is a real parameter** (or a value
  reused from the previous call): check the callee's first instructions before fighting the allocator.
* A field read twice where mwcc CSEs it, or an index that gets the wrong register next to the GameData
  pointer: a `*(volatile T *)&x` read (idioms/regalloc.md, idioms/addressing.md).
* A global kept across calls / loads hoisted above stores: declare it `const`; when only some functions
  need that, or a copy from a global schedules wrongly (declared size), use a **namespace view**
  (idioms/globals_data.md).
* Stack slots: named locals first (highest address, source order), then temporaries, then inline locals by
  inline depth: a misplaced slot group means a wrong object kind or inline depth (idioms/stack_frames.md).
* A dead vptr store / stack object that must keep `this` in a register: a local struct with a
  user-declared empty destructor (idioms/cpp_classes.md).
* Big switches are generated in body-address order with switch_sim, not typed (idioms/switches.md).
* Callee-saved permutations: script all declaration orders and score them with variants.py.

## Housekeeping

* Keep experiments in `build/scratch/` (ignored by git). For parallel work use one git worktree per person
  (`tools/setup_worktree.py`) and bring branches back with `tools/integrate.py`.
* Git Bash rewrites command-line arguments that start with `//` (path conversion): pass such text via a
  file, not as an argument.
* Python helper scripts on Windows must write with `newline="\n"` (otherwise CRLF).
* fmatch marks functions that are still asm with `(asm)`; a function counts as done only when it
  matches without that tag.
* Comments: tools/srcmeta.py takes every `//` comment line that *starts* with an address or a
  `func_XXXXXXXX` name (`// 0x020D6BA0 ...`, `// func_020d6ba0 is ...`) as a function marker; start
  such notes with a word, or use `/* */` comments. Markers inside `#if 0` drafts are ignored.
* New idioms go into the matching topic file below (by problem, with the symptom, the source form and
  the example address), not into this file. Entries keep the batch tag of the round that found them
  (`[V]`, `[BB]`, `[W]` = Cleanup W ...): source comments that cite an old section ("Batch V idioms",
  "Cleanup W idioms", "C++ pitfalls" = cpp_classes.md, "State messages" = state_messages.md) are found
  by grepping `docs/idioms/` for the tag (batches.md lists the tags).

## The strongest techniques for near-misses

When a near-miss resists ordinary source variants, these solved whole families (details under the tag):

* **Code-free block boundary**: an inline helper with N dead `double` locals (4 pcodes each, `float` 2)
  moves mwcc's 100-pcode block split by 4N pcodes without emitting code (scheduling.md [GY]). Note the split block inherits the statement's loop weight (shops, unsolved.md).
* **Twice-assigned local**: `u32 t = (u32)x; ... t = (int)t;` survives constant propagation, gets its own
  register and dependence chain, and the copy is deleted by the allocator – changes pass-1 order and
  allocation without code (contest entry [FB]; Tint_Calc [KX]).
* **Aliasing**: the scheduler compares alias records only; an outgoing stack argument is ordered behind
  any load of a writable global – declare read-only globals `const` (scheduling.md [MX]); a byte stack
  parameter read as a word, or a global's declared size, changes pass-1 aliasing ([HX]).
* **Allocator nodes**: single-def locals loaded once get no node; uninitialised variables interfere only
  at defs; `%=` in place makes the parameter copy; a callee that reads a register takes a real parameter
  (regalloc.md [NX], calls_args.md [OX]).
* **Real C++**: constructors written as real constructors (members with user-declared destructors stop
  front-end CSE), `const T &` constructor parameters, shadow polymorphic members for vptr store order
  (regalloc.md [HX], scheduling.md [KX]).
* **Method**: read the compiler code that decides the effect (Ghidra export, tools/ra/ghidra/), prove it
  with a patched compiler copy or tools/ra/sim.py, then search for the source form – and stop when a
  proof shows no source form exists (unsolved.md "Final state").

## Index of the topic files (`docs/idioms/`)

| file | read it when | covers |
|---|---|---|
| `regalloc.md` | right instructions, wrong registers | how mwcc allocates (numbering, simplify/select, @ temps, ternaries; tools/ra), declaration order, callee-saved permutations, volatile reads, const views for CSE, locals with 2+ uses, constant reuse, CSE avoidance (two spellings, `(u32)` index), loop counters |
| `scheduling.md` | same instructions, other order | load/store order, chained `a = b = 0`, inline setters, `GD()` inline vs accessor, re-read after store, operand order and `ldmib` |
| `calls_args.md` | argument registers / order around calls | right-to-left evaluation, pass-through and reused arguments, callee's declared parameter/return type, `const T &` params, varargs, namespace prototype views |
| `control_flow.md` | branch layout, predication, BOOLs | if/else order, early returns vs nested ifs, materialised BOOL / `\|\|` chains, range tests `(u32)(x - lo) <= n`, bitmask tests, dead `cmp`, `goto ok` |
| `switches.md` | jump tables, compare trees, giant switches | generated switches in body order, switch_sim, case clusters, `case -1`, do-nothing cases, gen/cmp_native_switch and the _ZN2vt10FieldScene10CallNativeEi status |
| `stack_frames.md` | sp offsets differ, huge functions | slot groups, inline depth, temporaries vs named locals, mwcc stops inlining, address-taken params, macros vs inlines |
| `globals_data.md` | loads of globals/tables in the wrong place | `const` globals, declared size of a global (`2 * offset + 4`), namespace views, section-start addressing, split dsd symbols, string-literal paths, .bss arrays |
| `addressing.md` | offsets folded/unfolded, base/index registers | record addresses `(gd + base) + i * 8`, `id - K` unfolded, volatile id through an inline accessor, element pointers vs `arr[i]`, member pointers, `mla` forms |
| `cpp_classes.md` | vtables, ctors/dtors, statics, links | dead-strip and weak dedup, D0/D1/C/D2, empty-destructor stand-ins, dead objects (DeadClock), vptr stores by hand, inline virtual placement, thunks, `__register_global_object`, new/delete, tail padding, templates |
| `state_messages.md` | `dcd vtbl_StateMsg` + `bl StateMachine_Message` | StateMachine_Post / PostText, message 8/9/10 (PostMenu, PostMenu4), TalkArg / StateArg, zero-register copies, message slots |
| `items_structs.md` | halfword copies, by-value items, templates | Item copies (high halfword first, CopyItem), items passed by value, aggregate initializers from .rodata templates, copy-construction vs assignment, zeroing unions |
| `loops_arith.md` | loop shape, arithmetic idioms | strength reduction pragma, hoisting one level, IV order, zero loops, `smulbb`, `* -1`, `%`, `/ 2` vs `>> 1`, u16 shifts, palette blends, float `_ffix` |
| `libraries.md` | libs/ files | NitroSystem 1.2/sp3 (reverse order, defer_codegen), NitroSDK pragmas, MSL 2.0/base, runtime asm (asm2mnem), exceptions |
| `unsolved.md` | before starting on one of the four remaining functions | the hard cases: what was tried, what worked, what is left |
| `batches.md` | a `[tag]` or an old "Batch X idioms" reference | batch tag → files and headers of that round |
