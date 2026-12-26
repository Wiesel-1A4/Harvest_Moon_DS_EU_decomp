# Library code in the HMDS ARM9 (NitroSDK / NitroSystem / MSL / runtime)

Harvest Moon DS (EUR, `ABCP`), NitroSDK 3.0 (`SDK_VERSION 0x03007532`). Everything below was derived from
`arm9.bin` + `config/eur/arm9/{symbols,relocs}.txt` and public reference sources (no ROM data from other
games). Tools: `tools/sdk_id/` (see *Reproduce*). The report shows the state of this analysis; the library functions
that were unnamed then have names now (`config/eur/arm9/symbols.txt`).

Deliverables:

| file | content |
|---|---|
| `docs/sdk_matches.tsv` | 755 rows: `address hmds_symbol name library confidence evidence` (753 functions + 2 rows documenting dsd split tails) |
| `docs/sdk_objects.tsv` | contiguous runs of functions per reference object = library translation units, in link order |
| `docs/sdk_ref_files.tsv` | per reference C file: functions present in HMDS / exact, HMDS range, differing functions |
| `docs/sdk_data_matches.tsv` | 70 library data symbols (`.rodata/.data/.bss/.dtcm`) named from literal pools of exactly matched functions |

## 1. Summary

| | exact | callgraph | likely | total |
|---|---:|---:|---:|---:|
| NitroSDK (OS, MI, GX, FX, SND, PXI, FS, CP, SPI, RTC, CARD, CTRDG, crt0, syscall) | 433 | 20 | 24 | 477 |
| NitroSystem (FND, SND) | 166 | 3 | 7 | 176 |
| MSL C | 52 | – | 1 | 53 |
| runtime (FP emulation, div, ll, semihosting, static init, C++) | 37 | – | 11 | 48 |
| game entry (`NitroMain`, called by crt0) | – | 1 | – | 1 |
| **total** | **688** | **24** | **43** | **755** |

* `exact`: normalized bytes identical (relocated words masked, branch targets checked through the call graph)
  and same size, against a compiled/assembled reference. `callgraph`: name of a callee / function pointer at the
  same offset in an exactly matched function. `likely`: high fuzzy similarity *and* consistent object order /
  call graph, or a hand-checked identification (`tools/sdk_id/manual.tsv`, evidence says `manual:`).
* Coverage of the library regions: ITCM 5/5, syscall stubs 18/18, crt0 8/8, tail of `.text`
  (0x021311E8–0x021478F4) 717/738 dsd functions accounted for (2 of them are tails of
  real functions), plus 6 functions that have no dsd symbol of their own
  (see §6). The 21 unnamed ones are all C++ exception-handling runtime (0x02145EEC–0x0214789C, §7).
* Library code was searched only inside those regions; no library function was found in game code
  (the only exact hits outside were ≤0x20-byte look-alikes such as `ldr r0,=x; ldr r0,[r0]; bx lr`).

## 2. Memory map

| range | content |
|---|---|
| 0x01FF8000–0x01FF82D4 (ITCM) | NitroSDK `.itcm`: `OS_IrqHandler`, `OS_IrqHandler_ThreadSwitch` (os_irqHandler), `MIi_DmaSetParams{,_wait,_wait_noInt}` (mi_dma) |
| 0x027E0000– (DTCM) | `OSi_IrqThreadQueue` 0x027E0000, `OS_IRQTable` 0x027E0008 (os_irqTable `.dtcm`); `SDK_AUTOLOAD_DTCM_START` = 0x027E0000 |
| 0x02000000–0x02000800 | secure area with the 18 libsyscall stubs (`SVC_*`, thumb, `svc #n; bx lr`), in scrambled order |
| 0x02000800–0x02000B78 | NitroSDK `crt0` (`_start` = dsd `Entry`, `INITi_CpuClear32`, `MIi_UncompressBackward`, `do_autoload`, `_start_AutoloadDoneCallback`, `init_cp15`, `NitroStartUp`, `OSi_ReferSymbol`) |
| 0x02000B78–0x02000BB4 | crt0 data (`BuildInfo`, autoload table) |
| **0x02000BB4–0x021311E8** | **game code** (first function `NitroMain` = dsd `main` 0x02000BB4; last game functions are the C++ this-adjust thunks 0x021311C8/0x021311D8) |
| 0x021311E8–0x02135C54 | NitroSystem: FND (list, heapcommon, frameheap) 0x021311E8–0x021317FC, SND 0x021317FC–0x02135C54 |
| 0x02135C54–0x021406E4 | NitroSDK: FX, GX, OS, MI, SND, PXI, FS, CP, SPI(TP/PM), RTC, CARD, CTRDG |
| 0x021406E4–0x02143FC0 | MSL C |
| 0x02143FC0–0x021478F4 | CodeWarrior runtime: FP emulation, integer/long-long division, `_fp_init`, semihosting console I/O 0x02143FC0–0x02145EEC; C++ runtime (exception handling, `__call_static_initializers`, `__destroy_global_chain`, `__cxa_vec_*`, `std::terminate`, `__register_global_object`, `__FindExceptionTable`, `_ExitProcess`) 0x02145EEC–0x021478F4 |
| 0x021478F4–0x02147C3C (`.init`) | `__sinit_*` (static initializers of the **game**) |

Library data (from `docs/sdk_data_matches.tsv`): `.rodata` e.g. `FX_AtanTable_` 0x02173954, `SNDi_DecibelTable`
0x02173B58, `fsi_default_command` 0x0217452C; `.data` `GXi_DmaId` 0x021BF4A4 …; `.bss` from 0x022BD710
(NitroSystem FND `sRootList…`) through 0x022C1C78 (MSL `__cs`), same object order as `.text`.

## 3. Link order (= translation units)

From `docs/sdk_objects.tsv` (object names normalised to lower-case SDK file names as in ntrtwl, e.g. `os_thread`;
pokediamond calls the same files `OS_thread.c`):

* **NitroSystem FND**: list, heapcommon, frameheap.
  **NitroSystem SND**: main, resource_mgr, player, stream, capture, sndarc, heap, sndarc_loader, sndarc_player,
  **sndarc_stream (one object 0x02134314–0x02135BA4, 36 functions)**, fader.
* **NitroSDK**: fx_mtx22, fx_cp, fx_atan · gx, gxstate, gx_vramcnt, gx_bgcnt, gx_g2, gx_load2d ·
  os_irqHandler(.text part: `OS_WaitIrq`), os_irqTable, os_interrupt, os_spinLock, os_thread, os_context,
  os_emulator, os_message, os_mutex, os_cache, os_init, os_arena, os_tcm, os_protectionUnit,
  os_protectionRegion, os_exception, os_timer, os_tick, os_valarm, os_system, os_reset, os_ownerInfo,
  os_vramExclusive, os_terminate_proc · mi_wram, mi_dma, mi_memory, mi_swap, mi_uncompress, mi_dma_card,
  mi_init · snd_interface, snd_main, snd_command, snd_alarm, snd_work, snd_util, snd_bank · pxi_init, pxi_fifo ·
  fs_command, fs_command_default, fs_archive, fs_file, fs_rom · cp_context · tp, pm · rtc external, internal,
  convert · card_common, card_spi, card_backup, card_rom, card_request, card_pullOut · ctrdg(_common), ctrdg_proc.
  (Same order as Pokémon Diamond's `arm9.lsf`, minus the unused objects.)
* **MSL C** (archive order): abort_exit, ansi_files, arith, buffer_io, file_io, mbstring, mem, mem_funcs, printf,
  signal, string, s_copysign, s_fabs, s_frexp, s_ldexp, fp_ansi, math.
* **runtime**: d_add, d_dtoull, d_mul, d_sub, f_add, f_cmp, f_div, f_ftoi, f_ftou, f_itof, f_mul, f_sub, ll_div,
  s32_div_f, u32_div_f, ieee_status (`_fp_init`), ARM_semihosted_console_io, C++ EH (ExceptionHandler),
  CPLUS_StaticInitializers, NMWException/vec (`__cxa_vec_ctor/cleanup`, `dthandler`, `duhandler`,
  `std::terminate`), global_destructor_chain (`__register_global_object`), exception-table code
  (`__FindExceptionTable` …), NITRO_eabi_init (`_ExitProcess`).

Boundary corrections relative to `docs/tu_split_delinks.txt` (which was made from an earlier state of the TSV):
`sndarc_stream` is a single object 0x02134314–0x02135BA4 (the 12 boundaries 0x021350C4…0x021358AC are inside it);
`fs_file` ends / `fs_rom` starts at **0x0213D0C4** (`FSi_OnRomReadDone` is the first, static, function of
fs_rom.c), `cp_context` is its own object **0x0213D31C–0x0213D3BC**, `card_spi` = 0x0213F184–0x0213F340 and
`card_backup` starts at **0x0213F340**; `ctrdg_proc` 0x02140428–0x021406E4 has **no** boundary at 0x02140660
(ctrdg_proc.c = `CTRDG_Init`, `CTRDGi_InitModuleInfo`, `CTRDGi_CallbackForInitModuleInfo`,
`CTRDGi_PulledOutCallback`, …, `CTRDG_TerminateForPulledOut`).

## 4. Compilers and flags

| library | compiler | flags | evidence |
|---|---|---|---|
| **NitroSDK 3.0** (all modules) | **mwccarm 2.0/base** | `-O4,p -proc arm946e -enum int -fp soft -lang c99 -inline on,noauto -interworking -gccext,on` (no `-ipa file`) | identified HMDS functions reproduced by pokediamond C (SDK 3.2): 2.0/base **356/397** exact, 2.0/sp1, sp1p5, sp2 337, 1.2/sp3 = sp4 146, 1.2/sp2p3 105; by ntrtwl C (SDK 4.2): 2.0/base **398/459**, 2.0/sp1 377, 1.2/sp3 158. **Only 2.0/base** reproduces the functions with inline `asm` / labels (`MI_Cpu*`, `MIi_Cpu*`, `DC_*`/`IC_*`, `INITi_CpuClear32`, `MIi_UncompressBackward`, `do_autoload`, `OS_IrqHandler`, `OS_SpinWait`, `RtcWaitBusy`, `TP_GetCalibratedPoint`): 2.0/base emits an explicit `b` to a label that directly follows (e.g. `DC_FlushRange`: `bic r0,r0,#0x1f; b L; L: mcr …`), later versions do not. For plain C functions all 2.0 versions (base…sp2p4) are identical. With 2.0/base, `-O4,s` → 261/397, `-ipa file` → 325/396. Functions keep **source order** (2.0 behaviour). Confirmed with `tools/fmatch.py --versions` on annotated copies: MI_memory.c 8/8 and OS_cache.c 6/6 only with 2.0/base; GX_bgcnt.c 16/16, FS_file.c 12/12, CARD_common.c 12/12, OS_thread.c 18/24 with every 2.0 version. |
| **NitroSystem** (FND, SND) | **mwccarm 1.2/sp3** (1.2/sp4 identical) | `-O4,p -proc arm946e -enum int -lang c99 -inline on,noauto -interworking` (`-char signed` or not: no difference seen) | ntrtwl NitroSystem 071126 C: 1.2/sp3 = 1.2/sp4 130/155 exact, 1.2/sp2p3 45, every 2.0 version 63; pokediamond NNS FND C: 1.2/sp3 12/14 vs 2.0 7/14. `-O4,s` 91/155; 1.2 does not support `-ipa file`. fmatch: sndarc_loader.c 21/21 and heap.c 10/10 only with 1.2/sp3/sp4. Functions in **reverse source order** (1.2 behaviour, e.g. FND list: `NNS_FndGetPrevListObject` first, `NNS_FndInitList` last). |
| **MSL C** | prebuilt CodeWarrior library, **byte-identical to Pokémon Diamond's MSL** (52/53 functions exact against pokediamond `asm/MSL_*.s`) | – | the C parts that can be compiled (zeldaret/st `libs/c/src` arith.c, mem_funcs.c, part of string.c / math_api.c) match with every mwcc 2.0 version (2.0/base…sp2p4 6/9 exact, DSi 1.2p1 4/9, 1.2 does not compile them) → built with a CW-for-NITRO 2.0 compiler; exact SP not determinable. Keep as asm (pokediamond has it). |
| **runtime** | hand-written asm from CodeWarrior's runtime library, byte-identical to pokediamond `asm/RUNTIME_*.s` | – | 37 exact. C++ runtime parts have no byte reference (§7). |
| game | (for comparison) 2.0/sp1p5 per `configure.py` | | NitroSDK was **not** built with the game's compiler but with 2.0/base. |

Caveat: 1.2/base and 1.2/sp2 were not tested. 1.2/sp2p3, sp3 and sp4 all lose clearly against 2.0/base
for the SDK, and win clearly for NitroSystem, so the conclusions should hold.

## 5. Reference C files that compile to exact matches

Full table: `docs/sdk_ref_files.tsv` (152 files with functions present in HMDS, 101 of them reproduce *every*
present function; with `-dead` stripping in the link the whole reference file can be used as the TU). Paths
are relative to `external/refs/`. Compiler as in §4 and the flags of `tools/sdk_id/build_refs.py`.

Completely matching (best reference first; `pd` = `pokediamond/arm9/lib`, `ntr` = `ntrtwl-NitroSDK/libraries`,
`nns` = `ntrtwl-NitroSystem/libraries`):

| HMDS range | reference file | exact |
|---|---|---|
| 0x01FF81C0 (+0x02139A24–0x02139E54) | ntr `mi/src/mi_dma.c` (also pd `MI_dma.c`) | 12/12 |
| 0x021311E8–0x021313F0 | pd `libnns/src/NNS_FND_list.c` (also nns `fnd/src/list.c`) | 8/8 |
| 0x021313F0–0x02131524 | pd `libnns/src/NNS_FND_heapcommon.c` | 4/4 |
| 0x021317FC–0x0213191C | nns `snd/src/main.c` | 5/5 |
| 0x0213191C–0x02131A40 | nns `snd/src/resource_mgr.c` | 6/6 |
| 0x021322C8–0x021328E8 | nns `snd/src/stream.c` | 13/13 |
| 0x021328E8–0x02132B6C | nns `snd/src/capture.c` | 5/5 |
| 0x0213326C–0x02133614 | nns `snd/src/heap.c` | 10/10 |
| 0x02133614–0x0213412C | nns `snd/src/sndarc_loader.c` | 20/20 |
| 0x0213412C–0x02134314 | nns `snd/src/sndarc_player.c` | 3/3 |
| 0x02135BA4–0x02135C54 | nns `snd/src/fader.c` | 5/5 |
| 0x02135C54–0x02135C78 | ntr `fx/src/fx_mtx22.c` | 2/2 |
| 0x02135C78–0x02135D48 | pd `NitroSDK/src/FX_cp.c` (also ntr) | 5/5 |
| 0x02135D48–0x02135EF0 | pd `FX_atan.c` | 1/1 |
| 0x021361C8–0x021370B0 | pd `GX_state.c`, `GX_vramcnt.c`, `GX_bgcnt.c`, `GX_g2.c` (also ntr) | 1/1, 15/15, 16/16, 4/4 |
| 0x02137B8C–0x021382CC | pd `OS_irqTable.c`, `OS_interrupt.c`, `OS_spinLock.c` | 10/10, 10/10, 18/18 |
| 0x02138D88–0x02139130 | pd `OS_message.c`, `OS_mutex.c`, `OS_cache.c`, `OS_init.c` | 1, 7, 6, 1 |
| 0x02139130–0x021394C0 | pd `OS_arena.c`, `OS_tcm.c`, `OS_protectionUnit.c`, `OS_protectionRegion.c` | 8, 1, 2, 2 |
| 0x021396BC–0x02139820 | pd `OS_timer.c`, `OS_tick.c`, `OS_valarm.c` | 1, 2, 1 |
| 0x02139820–0x021398C4 | ntr `os/src/os_system.c` (pd differs in `OS_SpinWait`) | 8/8 |
| 0x021398C4–0x02139A24 | pd `OS_reset.c`, `OS_ownerInfo.c`, `OS_vramExclusive.c`, `OS_terminate_proc.c`, `MI_wram.c` | all |
| 0x02139E54–0x0213A1D4 | pd `MI_memory.c`, `MI_swap.c`, `MI_uncompress.c` (`MI_UncompressLZ8` only) | 8, 1, 1 |
| 0x0213A2B8–0x0213A344 | pd `MI_dma_card.c`, `MI_init.c` | 1, 1 |
| 0x0213A344–0x0213A75C | ntr `snd/src/snd_interface.c` (23/23), pd `SND_main.c` | |
| 0x0213AEAC–0x0213B4A4 | pd `SND_alarm.c`, `SND_work.c`, `SND_util.c`; ntr `snd_bank.c` (8/8) | |
| 0x0213B4A4–0x0213B9B8 | pd `PXI_init.c`, `PXI_fifo.c`, `FS_command.c` | |
| 0x0213C318–0x0213D0C4 | ntr `fs/src/fs_archive.c` 15/15, `fs_file.c` 13/13 (pd `FS_file.c` 12/12) | |
| 0x0213E630–0x0213EE3C | ntr `rtc/src/external.c` 7/7; pd `RTC_internal.c`, `RTC_convert.c` | |
| 0x0213EE3C–0x0213F184 | pd `CARD_common.c` | 12/12 |
| 0x0213FDC0–0x0213FFA0 | pd `CARD_request.c` | 3/3 |
| 0x02140110–0x02140428 | pd `CTRDG_common.c` (also ntr `ctrdg.c`) | 10/10 |
| 0x021408E4–0x021408FC, 0x02140C2C | `st/libs/c/src/arith.c` (abs, labs), `mem_funcs.c` (`__fill_mem`) | 2/2, 1/1 |

Partially matching (SDK 3.0 differs from 3.2/4.2 in these functions; mostly static-data offsets or small code
changes): os_irqHandler (`OS_IrqHandler_ThreadSwitch` 96%: instruction order), crt0 (`_start`), gx (`GX_DispOn/Off`,
`GX_SetGraphicsMode`), gx_load2d (6 ExtPltt functions), os_thread (`OS_RescheduleThread`), os_context
(`OS_InitContext`), os_emulator (`OS_GetConsoleType`), os_exception, snd_command (`SND_FlushCommand`),
fs_command_default (4), fs_rom (`FSi_OnRomReadDone`), cp_context (both), tp (3), pm (6), card_spi, card_backup,
card_rom (2), card_pullOut (2), ctrdg_proc (3), NitroSystem player (5 small accessors), sndarc (2),
sndarc_stream (13), MSL string (`strlen`, `strncpy` vs st's newer MSL).

## 6. dsd function boundaries that do not match the real functions

Byte-verified against pokediamond's runtime/MSL asm (`tools/sdk_id/embedded.py`); listed in the TSV with
`(inside …)`, `(no dsd symbol)` or `(tail of …)` in `hmds_symbol`/`name`:

| dsd | real |
|---|---|
| `func_02143580` size 0x4c + `func_021435CC` size 4 | `__dorounddecup` 0x02143580 size **0x50** |
| `func_02144A94` size 0x21c + `func_02144CB0` size 8 | `_fadd` 0x02144A94 size **0x224** |
| gap 0x021446C8 (0x18) | `_drsb` (unreferenced, d_sub.o) |
| gap 0x02144F00 (0xc) | `_frdiv` (unreferenced, f_div.o) |
| gap 0x021455A8 (0xc) | `_frsb` (unreferenced, f_sub.o) |
| `func_0214582C` size 0x1c0 | `_ll_mod` 0x0214582C (0x10) + `_ll_sdiv` 0x0214583C (0x1b0) |
| `func_021459EC` size 0x48 | `_ll_udiv` 0x021459EC (0xc) + `_ull_mod` 0x021459F8 (0x3c) |
| `func_02145C40` size 0x1e4 | `_u32_div_f` 0x02145C40 (0x8) + `_u32_div_not_0_f` 0x02145C48 (0x1dc) |

## 7. Not identified

21 functions 0x02145EEC–0x0214789C: CodeWarrior C++ exception-handling runtime (unwinder, catch matching,
`__throw`/`__end_catch`-like code; it calls `__FindExceptionTable` and `std::terminate`). No byte reference
exists in the public repos (pokediamond is C-only; zeldaret/ph and st name only a few of these in their
`symbols.txt`). Ten of the surrounding functions were named as `likely` from semantics and identical
size/position in zeldaret/st: `BinarySearch`, `CurrentAction`, `HandleUnexpected`, `SetupCatchInfo`,
`__cxa_vec_ctor`, `__cxa_vec_cleanup`, `dthandler`, `duhandler`, `std::terminate` (`_ZSt9terminatev`),
`__register_global_object`.

## 8. Notes for splitting / decompiling

* Treat 0x021311E8–0x021478F4, crt0 and the TCM parts as library TUs, one per object in §3 /
  `docs/sdk_objects.tsv`. Objects with `.itcm` parts: os_irqHandler (`.itcm` + `OS_WaitIrq` in `.text`),
  mi_dma (`.itcm` `MIi_DmaSetParams*` + `.text`); os_irqTable has `.dtcm`.
* NitroSDK TUs need **2.0/base** (`-O4,p`, no `-ipa`; functions in source order), NitroSystem TUs **1.2/sp3**
  (reverse function order). Note: `docs/tu_split.md` says "NitroSDK/NitroSystem objects show reverse function
  order" — that only holds for NitroSystem; the NitroSDK objects are in source order (2.0 behaviour);
  a per-file compiler override (`srcmeta`) is required since the game uses 2.0/sp1p5. MSL and runtime can stay
  asm (pokediamond's `asm/MSL_*.s`, `asm/RUNTIME_*.s` are byte-identical for every present function).
* SDK 3.0 sources are not public; pokediamond (SDK 3.2) is usually closest, ntrtwl (SDK 4.2) covers files
  pokediamond only has as asm (tp.c, pm.c, rtc external.c, fx_mtx22.c, ctrdg_proc.c). Static-data offsets
  differ in a few GX/OS functions (`GX_DispOff` stores to `[r1,#4]` instead of `[r1]`, scheduler fields at
  `+4` instead of `+0xc`, …) — reorder/resize the statics when decompiling.
* Static function names are not unique across objects (`BeginSleep`, `EndSleep`, `ShutdownPlayer`,
  `ForceStopStrm`, `FreeChannel`, `AlarmCallback`, `StrmCallback`, `DisposeCallback`, …); the TSV evidence
  says `static in <object>` — give them file-local symbols (or prefixes) when integrating.
* `NitroMain` (dsd `main`, 0x02000BB4) is the first game TU; crt0 ends at 0x02000B78 (+ BuildInfo data).
* dsd boundary fixes of §6 should go into `symbols.txt` (and the split points of ll_div / u32_div_f / f_add /
  fp_ansi objects follow from them).

## 9. Reproduce

Reference repos (shallow clones, not in git) in `external/refs/`: `pokediamond`
(pret), `ntrtwl-NitroSDK`, `ntrtwl-NitroSystem` (ntrtwl), `st` (zeldaret, sparse: config/libs/tools); `ph`
(zeldaret) was only used for names. Build outputs go to `build/sdk_id/` (gitignored).

```
python tools/sdk_id/build_refs.py pd_asm pd_msl pd_nns ntr_nns            # default compilers (asm / 2.0sp1 / 1.2sp3)
python tools/sdk_id/build_refs.py pd_sdk ntr_sdk --cc 2.0/base --tag 20base   # -> pd_sdk.20base, ntr_sdk.20base
python tools/sdk_id/build_refs.py st_msl --cc 2.0/sp1 --tag 20sp1             # -> st_msl.20sp1   (= DEFAULT_SETS of match.py)
# other compilers for scoring: --cc 2.0/sp1 --tag 20sp1, --cc 1.2/sp3 --tag 12sp3, --extra=-O4,s --tag 20base_O4s, ...
python tools/sdk_id/match.py                                        # -> docs/sdk_matches.tsv, sdk_objects.tsv, sdk_data_matches.tsv
python tools/sdk_id/file_report.py                                  # -> docs/sdk_ref_files.tsv
python tools/sdk_id/compiler_id.py pd_sdk.20base pd_sdk.20sp1 pd_sdk.12sp3 --lib NitroSDK -v   # compiler scoring
python tools/sdk_id/verify_fmatch.py pd lib/NitroSDK/src/MI_memory.c --versions                # fmatch cross-check
```

Helpers: `diff.py` (side-by-side reference vs HMDS), `bestmatch.py` (fuzzy candidates for a range),
`embedded.py` (reference functions at non-dsd addresses), `xref.py` (call graph with names), `show.py`
(dsd disassembly), `manual.tsv` (hand-checked additions, merged by `match.py`), `stubinc/` (minimal libc
headers for the ntrtwl sources).

Decompilation status (batch L4): all MSL C files are C (`// mwcc: 2.0/base`; printf.c `longlong2str` needs 2.0/base..sp1p2, every other
2.0 version matches, every 1.2 fails). The runtime TUs now follow the real objects (`RUNTIME_d_sub.c` =
`_drsb`+`_dsub`, `RUNTIME_f_add.c`, `RUNTIME_f_div.c` = `_frdiv`+`_fdiv`, `RUNTIME_f_sub.c` = `_frsb`+`_fsub`,
`RUNTIME_ll_div.c` = `_ll_mod`…`_ull_mod`, `RUNTIME_u32_div_f.c`, `RUNTIME_ARM_semihosted_console_io.c` ends at
0x02145EEC, `RUNTIME_CPLUS_ExceptionHandler.cpp` = 0x02145EEC–0x02147348); the hand-written asm is readable
inline asm (see MATCHING.md), `func_02144e98` is `_feq` (returns 1 and sets Z when equal; pokediamond's
`_feq` label is the inverse). C++ EH runtime: everything except `UnwindStack` (0x8a8, + its dsd-split
8-byte tail 0x02146DBC) and `HandleUnexpected` (one swapped instruction pair) is C++; names found from the
calls mwcc emits: `__end__catch` 0x02147320, `__rethrow` 0x0214789C (hand-written asm, like the register
restore 0x0214786C), `__throw_catch_compare` 0x02147570. `__cxa_vec_ctor`/`__cxa_vec_cleanup` and the
array-destructor helper 0x021473B8 match as C++ only with `-Cpp_exceptions on` (see MATCHING.md) and stay asm.

Note (integration): `_drsb` 0x021446c8, `_frdiv` 0x02144f00 and `_frsb` 0x021455a8 are not given function
symbols because dsd rejects functions that start with `eor`; the asm baseline keeps them as gap blocks.
