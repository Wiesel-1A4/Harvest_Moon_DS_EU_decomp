# Libraries: NitroSystem, NitroSDK, MSL C, CodeWarrior runtime

> Written while the work was going on: "stays asm", "open", "unsolved" and draft percentages describe the state at
> that time. Today every function matches; the hardest ones are described in [unsolved.md](unsolved.md).

Library files override the compiler with a `// mwcc: <version> <flags>` line.

## NitroSystem (mwcc 1.2/sp3) files

* `libs/nitro_system/**` use `// mwcc: 1.2/sp3 -lang c99`; shared types are in `libs/include/nnsys/{fnd,snd}.h`.
  Rerun `python configure.py` after adding the directive (build.py does not).
* mwcc 1.2 at -O4 defers C functions to the end of the file and emits them in **reverse** order (one section
  per function), so a fully converted file lists its functions in reverse address order (statics need
  prototypes). `asm` functions are emitted immediately, i.e. before all C functions: a file that still has
  asm functions uses `#pragma defer_codegen off` and keeps everything in address order (see
  `NNS_SND_stream.c`); drop the pragma and reverse the order when the last asm function is gone.
* 1.2 inline asm does not know `nofralloc` (asm functions get no frame anyway): replace that line with a
  comment that still contains the word `nofralloc` (tools/progress.py uses it to count asm baselines),
  declare every called symbol, and give the asm definition the real prototype from the header.
* Register/temporary allocation tips seen in 1.2: a call result compared against a struct field often needs
  a temporary (`readSize = FS_ReadFile(...); if (readSize != size)`), declaration order of locals decides
  register order, and loads the original hoists before a call usually were separate local variables.
* More from `NNS_SND_sndarc_stream.c` (MakeWaveData, 0x88c bytes, matched): in an `inline` function the
  *declaration* order of its locals (not the order of assignment) decides which inlined copy gets which register
  (`int step; int sample; int index; int diff;` then assign); reusing one loop counter `i` for several loops
  changes the spill-slot order of the other temporaries; a re-load of a field right after testing it
  (`ldrgt r0,[..]` after `ldr/cmp` of the same field) means the field is `volatile`; `x = a; if (..) {..}`
  vs computing `x` after the `if` decides whether a loaded value is coalesced with a variable; mwcc 1.2 keeps
  loop-invariant constants (0, 1) in stack slots when registers run out - that comes out by itself.

## NitroSDK

* NitroSDK (2.0/base) `snd_command.c`: `SND_CommandInit`/`SND_FlushCommand` only match inside
  `#pragma optimization_level 2` (unrotated loop with entry jump, no strength reduction); the rest of the file is -O4.
* NitroSDK-style inlines in game code: `SetWnd0` (addressing.md), GXOamAttr-style unions (items_structs.md).

## MSL C and CodeWarrior runtime (`libs/msl`, `libs/runtime`)

* MSL C files use `// mwcc: 2.0/base`: printf's `longlong2str` only matches with 2.0/base, sp1 or sp1p2
  (sp1p5 and later allocate registers differently), every other MSL function with any 2.0, no 1.2 does.
  zeldaret/st `libs/c/src` (newer MSL) is a good starting point; older shapes (signed `char` copies,
  post-increment loops) where it differs. Runtime C/C++ files match with every 2.0 (game default).
* The runtime's FP emulation / division helpers (`_dadd`, `_fdiv`, `_ll_sdiv`, `_s32_div_f` ...) were
  hand-written asm: they are mwcc inline asm with real mnemonics, made from the baseline by
  `python tools/asm2mnem.py FILE [0xADDR ...]` (pre-UAL syntax `subnes`/`ldrlth`/`stmfd sp!`, labels,
  `ldr rX, =value` for tail literal pools, data tables as `dcd`). A branch into the *middle of another
  function* (`_dadd` -> `_dsub`+0x10, `_ll_mod` -> `_ll_sdiv`+0x10 ...) cannot be written with mwcc labels
  and stays a commented `dcd`. Inline asm without `nofralloc` gets no frame in 2.0, so leave it out:
  progress.py counts `nofralloc` blocks as baseline, and fmatch tags them `(asm)` (readable asm shows
  `[inline asm]`). `gap_XXXXXXXX` blocks keep their name (lcf_keep forces them by that pattern).
* Linker-script symbols of dsd's lcf (`ARM9_CTOR_START`, `__exception_table_start__/end__`) can be
  referenced from C (`extern StaticInitializer ARM9_CTOR_START[];`); fmatch matches them by name.
* C++ runtime functions that were compiled with exceptions on (frame pointer + `str sp, [fp, #0x14]`,
  landing-pad fragments like `bl _ZSt9terminatev; add r0, fp, #0; bl ...`) stay asm: with
  `-Cpp_exceptions on` their code matches exactly (`__cxa_vec_ctor`/`__cxa_vec_cleanup` with try/catch;
  dsd split the catch blocks off as separate functions), but every function of the object then gets a
  12-byte `.exceptix` entry in the linker's `EXCEPTION` block, which is empty in the original
  (`__exception_table_start__ == __exception_table_end__`), so the layout shifts.
* Varargs: `include/stdarg.h` (MSL style `va_start`, calls_args.md). operator new/delete: cpp_classes.md.
* **NitroSDK `optimization_level 2` + `opt_propagation off`** [EX] (CTRDGi_InitModuleInfo 0x021404AC, helper
  EXA): loops entered with a jump to the test (as SND_CommandInit) and a constant pointer kept in a
  register instead of folded into `add #0x2700000; strb [.., #0xc32]`: the function between `#pragma push`
  / `#pragma optimization_level 2` / `#pragma opt_propagation off` / `#pragma pop`. Base: ntrtwl's
  ctrdg_proc.c adapted to the older SDK (no CTRDG_IsExisting block, `if (!(reg_OS_PAUSE & 1))`,
  MI_Get/SetMainMemoryPriority written out on reg_MI_EXMEMCNT bit 15). Its "initialized" flag is a
  function-local static (a register load moves above its store only for a non-aliasing static).
* NitroSDK .bss layout of ctrdg_init.c [EX]: `CTRDGPulledOutCallback data_022c1a40 = NULL;` before the first
  function (without `= NULL` the global is emitted last and gets its own pool word), the two functions'
  `static BOOL isInitialized;` at +4/+8, `static CTRDGHeader data_022c1a60 __attribute__((aligned(32)));`
  between the two functions at +0x20.
* **C++ runtime compiled with exceptions: solved** [EX] (__cxa_vec_ctor 0x02147414, __cxa_vec_cleanup
  0x021474C4, the partial-array destructor __cxa_vec_ctor_cleanup): the ROM has no data or relocation referring to
  the catch fragments, i.e. the original link dropped the exception tables. The functions are C++ inside
  `#pragma exceptions on` / `#pragma exceptions reset`; the catch fragments dsd split off
  (0x02147400, 0x0214750C) were folded into their owners (tools/fold_tail.py), and tools/lcf_keep.py
  removes `.exceptix` from dsd's KEEP_SECTION and the `EXCEPTION` line from the lcf, so mwld drops the
  index (`__exception_table_start__ == __exception_table_end__` as in the original). Sources:
  `try { for (; count != 0; count--) { ctor(ptr); ptr += size; } } catch (...) { __cxa_vec_ctor_cleanup(array,
  ptr, size, dtor); throw; }` and `try { ... } catch (...) { std::terminate(); }`. The bullet above
  ("stay asm") is obsolete.
* **`#pragma exception_terminate` / `#pragma exception_arm` end the pass-1 block after a call** [FX]
  (HandleUnexpected 0x02146F9C MATCH, helper FXC): with `#pragma exceptions on` ... `#pragma exceptions
  reset` around the function, `#pragma exception_terminate` / `UnwindStack(context, info, unexp_id);` /
  `#pragma exception_arm` (the form of CodeWarrior's own ExceptionHandler.cp) gives the ROM's block boundary
  right after the call (tscan matched only at T=2..7), no code. With exceptions off the pragmas do nothing.
  UnwindStack 0x02146514: the same pragmas at the top/end of its body fix every `cmp flag, #0` placement
  (30 lines left at that time, solved in regalloc.md [FM]: action pointer r0 / switch index r1 vs ROM r2 / r0 - the per-case
  `and rX, r7, #0x20` flag temps are selected before `add r0, p, #1`; `sim.py --cut` of those 11 edges = ROM).
  An if/else adding the offset in each arm (`if (reg) ptr = regs[x] + off; else ptr = mem + off;`) is the
  ROM's case 9.
* **The runtime TU's compiler cannot be pinned down** [PX]: RUNTIME_CPLUS_ExceptionHandler.cpp's 13 matched
  functions match with every 2.0 (base ... sp2p4) and with no 1.2 / DSi compiler, and every 2.0 gives the same
  UnwindStack, so a per-file `// mwcc:` version does not help it; no flag or pragma does either
  (unsolved.md [PX]). DSi compilers (tools/mwccarm/dsi/*) run under fmatch (`--cc dsi/1.2`) but push no r3 pad
  register / use other frame sizes: nothing in this ROM was built with them.
