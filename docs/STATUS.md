# Status

**The decompilation is complete.** The ROM rebuilds byte-identical (`python tools/build.py` ends with
`OK (c7613da8…)`).

* 5055 / 5059 functions (99.92 %) and 99.55 % of the code bytes are done. `python tools/progress.py` prints these
  numbers. They count library routines that are written as readable assembly as source.
* C/C++ alone: 4980 / 5059 functions (98.4 %) and 98.7 % of the code bytes.
* The other 75 done functions (0.8 % of the code bytes) are low-level routines in `libs/nitro/` and `libs/runtime/`:
  start-up code, cache and memory routines, floating-point and integer arithmetic. They are inline assembly with real
  instruction names. A few unnamed library fragments are assembly as well.
* NitroSystem and MSL are C. In the game's own code (`src/`) only three functions are assembly.
* Every function has a name. Some names are cautious guesses from what the code does.
* The ARM7 program is not decompiled; the build takes it from your ROM.

## The four open functions

They are raw assembly words. Each has a C draft in `#if 0` beside it. The analysis is in [idioms/unsolved.md](idioms/unsolved.md).

| function | best C | blocker |
|---|---|---|
| Shop49_Construct 0x02081078 (src/shop_02081078.cpp) | 99.7 % | weight of the loop-test block: the counter's spill cost is ≥ 56, the ROM's register order needs ≤ 44 |
| Shop4E_Construct 0x020801E4 (src/shop_020801e4.cpp) | 99.7 % | same code as Shop49_Construct |
| CardListMenu_Update 0x020330D4 (src/unk/unk_020330d4.cpp) | 98.6 % | a zero visible to the post-RA value-range analysis, against the spill-slot numbering |
| UnwindStack 0x02146514 (libs/runtime/RUNTIME_CPLUS_ExceptionHandler.cpp) | 94.6 % | address-mode propagation and a pass-1 scheduling rule |

## Moving code and data

All code and data are linked from relocatable objects, so the layout can change:

* In a test build with 0x40 bytes of code inserted near the start, `tools/shift_check.py` found 20,286
  pointers moved correctly and no real pointer left behind. That ROM boots and runs in melonDS.
* The heap and TCM arena starts are computed from the section ends in the linker script
  (tools/lcf_keep.py), and crt0 clears `.bss` up to the linker's `ARM9_BSS_END`.
* 242 data words that only look like pointers (NPC route steps and a few value tables) were marked as
  relocations by dsd and would have moved too. `tools/false_relocs.py` removed them; they are listed in
  `config/eur/arm9/relocs_removed.txt`. False pointers into `.rodata`/`.data` in other tables have not
  been searched for.
* Fixed by design: the section bases (ARM9 0x02000000, ITCM 0x01FF8000, DTCM 0x027E0000), the secure area
  and crt0 at the start of ARM9, and hardware registers.

## Open work

* **Names**: about 7,800 `data_XXXXXXXX` symbols and several hundred `unkXX` fields have no meaning yet.
* **Data passes**: 214 of the 443 files own their data in C, about 19 % of the `.data` and `.rodata` bytes. The rest is
  still linked from the extracted binary. Cases that need manual work:
  * ranges that look wrong (an object straddles into another file's range): player_0210e8b4,
    unk_020ab1f0, unk_020432f8;
  * unk_0212119c (its data is used by script_native_game.cpp); sys/input_020bea98 (about 40 files
    reference symbols inside its struct); unk_020013a0 (code references `_ZTV5Scene` implicitly);
    npc_020af8fc, game_clock_020bb238, map_020ec5b4 and main (temporaries, or a vtable repeated in
    several files);
  * about 30 files with mixed strings, pointer tables and vtables that the generators in
    `tools/datapass/` refuse;
  * the files that still contain assembly.
* **Duplicate types**: `include/game/AnimalRef.h` against the copy in src/animal_0209e580.cpp;
  TextWindowTouch / TextWindowButton against UiTouchArea / UiButtonY (TextPrinter.h); `ButtonSpriteRaw`
  in TalkState.h.
* The function at 0x020A0B54 matches only with three optimizer pragmas; a plain source form probably
  exists.
