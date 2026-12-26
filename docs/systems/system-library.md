# System library (files, heap, input, sound, palettes, fades, fonts, random)

The game's own thin layer over NitroSDK / NitroSystem: src/main.cpp (from 0x02000BB4) and src/sys/*.cpp
(0x020BDE2C..0x020C1570). The interface is C-linkage (`extern "C"`); objects with vtables are mostly written with
explicit vptr stores, and their vtables are data arrays defined in the sources.

## Boot and main loop (src/main.cpp)

`main` (0x02000BB4): OS/RTC init, `Mem_InitHeap`, `Input_InitTouch`, GX init (2D power on),
VBlank IRQ `Main_VBlankIntr` (0x020011E0, sets the IRQ check flag), `FileSys_Init`,
`SpriteGfx_OpenFiles`, `Fade_Init`, `Pal_Init`, sound (`Sound_Init`, `Sound_LoadArchive("sound/sound_data.sdat")`,
`Sound_InitHandles`, `Sound_SetMasterVolume(0x7F)`, streams), then constructs the GameData
singleton (`new GameData`, constructor 0x020A257C) and the SceneManager (`SceneManager_Construct`),
seeds the RNG with `hour * minute * second` of the RTC and picks the language (owner info, else
the save header, else English). `Scene_Change(1)` starts the title scene.

Per frame (until the card is pulled out): fold check -> sleep mode, `Input_Update`,
`SceneManager_Update` (scene slot 2), `Sound_Main`, `Fade_Update`, wait for VBlank,
`Pal_FlushBg/Obj/BgExt/ObjExt` (dirty palette copies to VRAM), `SceneManager_VBlank` (slot 3),
`SceneManager_PostVBlank` (slot 4), `Rand_Next32` (one extra draw per frame).
Scenes and states: see [scenes-ui.md](scenes-ui.md).

## Heap (src/main.cpp, src/sys/heap_020bf1f8.cpp)

A best-fit heap over the main arena (`Mem_GameHeap`): `Heap_Init` / `Heap_Alloc` / `Heap_Free`
(0x02000E94..) on a `Heap {size, used, free}` header; blocks are carved from the top
(`Heap_CarveTop` 0x02001034) or reused from the free list (`Heap_FindBestFit` 0x02000F6C);
`Heap_FreeBlock` (0x02001120) unlinks a block and merges it with the following free block
(`Heap_MergeWithNext`) or returns it to the top. `Mem_Alloc` / `Mem_Free` and the global
`operator new/delete` use the game heap.

## Files and archives

* `FileObj_*` (src/sys/file_020bde2c.cpp): wrapper of `FSFile` (open by path or `FSFileID`,
  read, seek, length). `FileSys_Init/Exit` (src/file_020bddd0.cpp): FS_Init plus the FAT/FNT
  table cache (`FileSys_TableCache`).
* Packed files (game/Archive.h, src/sys/archive_020c0d50.cpp): a u32 count, `count` u32 offsets,
  then the entries. Implementations of the `IArchive` interface (IsEmpty, Count, GetSize, Read,
  GetOffset, IsValid): `RomArchive` (reads from ROM each time), `ScriptArchive`
  (`ScriptArchive_Construct` 0x020C1204, used for the script files), `IndexedArchive`
  (`IndexedArchive_Construct` 0x020C10C8, offset table kept in memory), `MemArchive` (whole file
  in memory, `MemArchive_Load` 0x020C0D50, `MemArchive_GetData` 0x020C0F04).
* `/console/cons_obj*` and `cons_bg*` graphics (per language; src/cons_bg_020255cc.cpp,
  game/ConsObj.h): `ConsObj_Construct` / `ConsObj_Load` (0x02025D58: cells, palette, tiles into
  OBJ VRAM), `ConsObj_LoadSub`, `ConsObj_LoadFarmBuilding` (`/console/farm_build.bin`),
  `ConsBg_Load` (0x02025ACC: BG tiles, map and palette).
* Icons (`/console/icon.bin`, src/icon_020189c8.cpp): `Icon_Load`, `Icon_Load256`,
  `Icon_LoadGraphic`.

* Item texts: `ItemMsgArchive` (src/item_msg_archive_020ac9a0.cpp), a singleton at g_ItemMsgArchive over
  /message/itemmsg?.bin, created by the title scene once the language is known (`ItemMsgArchive_Construct`).
* u16 buffers (game/U16Buf.h): `ScreenBuf` (abstract vtable vtbl_LocalU16Buffer), copied with
  `ScreenBuf_Blit(dst, src, x, y)` (0x0200E698) through two `BufRect`s (`BufRect_Copy`, destination
  vtable vtbl_BufRectDst, source vtbl_BufRectSrc, `BufRect_Blit` 0x0200E940); `ScreenBuf_CopyFrom` /
  `ScreenBuf_CopyRectFrom` fill from a u16 array. `SubScreen_InitDisplay` (0x020255CC) /
  `MainScreen_InitDisplay` (0x02025750) set up an engine's BG layout, VRAM, palettes and BG3 characters;
  `BgChar_LoadSolid` (0x0202598C) loads single-colour characters.


## Input (src/sys/input_020bea98.cpp)

`InputState` at `g_TouchFlags` 0x021C0E94 (0x54 bytes): `touch` flags (bit 3 touched this frame, bit 4 touching,
bit 5 released), `released/held/pressed/repeat` key masks (REG_KEYINPUT bits + X 0x400 / Y 0x800),
touch x/y. `Input_InitTouch` (TP calibration), `Input_StartTouchSampling`, `Input_Update`
(0x020BEB04, once per frame: keys, key repeat after 15 frames then every 6, touch sampling),
`Input_Clear` (0x020BED90; the field scene uses it to swallow input), `Input_TouchPadToKeys`
(touch zones act as d-pad keys).
UI touch areas: `TouchArea_UpdateAt` (0x0201839C, state 2 = just touched, 3 = held,
1 = released), `TouchArea_IsPressedRepeat`.

## Sound (src/sys/sound_020c0760.cpp)

Wrappers of NNS_Snd* over `SoundState` (`g_SoundState`) with a 960 KiB sound heap and 16 player
handles. `Sound_PlaySeq(seq, player)` (0x020C0870, about 250 call sites; player 0 = background music,
remembered as the current BGM), `Sound_StopSeq`, `Sound_StopAllSeqs`, `Sound_PlayStream` /
`Sound_StopStream` (streamed music, BGM id 0x21 = default stream), `Sound_GetBgm`,
`Sound_LoadWaveArc` / `Sound_LoadGroup` and the heap levels `Sound_SaveHeapState` /
`Sound_RestoreHeapState` / `Sound_LoadHeapState`, `Sound_SetTrackPitch` (used for the tired
player effect), `Sound_SetMasterVolume`.

## Palettes, tint and fades

* src/sys/palette_020bf2a0.cpp: for each of BG, OBJ, BG-ext and OBJ-ext palettes of both engines
  there is a *base* copy and a *display* copy (the one sent to VRAM). `Pal_LoadBg/Obj/BgExt`
  write both copies and mark them dirty, `Pal_Get*` / `Pal_Get*Base` return the copies,
  `Pal_Mark*Dirty`, `Pal_Flush*` (DMA during VBlank). OBJ palettes can be blended towards a
  colour (`Pal_SetObjBlend`, `Pal_BlendToColor`, `Pal_LoadObjBlended`).
* Time-of-day tint (`Tint_*`): blends the BG palettes between tint tables chosen by season and
  weather (`Tint_SelectTable` 0x020C012C) according to the clock; `Tint_SetFixed` forces a
  weather/hour (cut scenes).
* Screen fades (src/fade_020bc9d8.cpp): `Fade_Start(mode, speed, screen)` (0x020BCA4C; modes
  1/2 brightness fade in from black/white, 6/7 fade out, 3..5 palette fades to the base palette,
  8..10 fade to red/green/blue), `Fade_Update` (per frame), `Fade_IsActive(screen)` (polled by
  almost every state before acting), `Fade_StartReverse` (fade back in after mode 6/7).

## Fonts and text

* Fonts (src/sys/font_020bdfd4.cpp, game/Font.h): `FontManager` (singleton `g_FontManager`) with an
  8-pixel and a 16-pixel (Shift-JIS, two-byte) font per language, `CodeMap` from character code
  to glyph index; `Font_HasChar8/16`, `Font_DrawChar8/16` render 1bpp glyphs into 4bpp tiles.
* Text drawing (game/TextPrinter.h): `TextPrinter_Printf` (0x0202FAB8, printf-like: %c %s %d %x
  and fullwidth %C %S %D %X, `\n`), `TextPrinter_Format`, number formatting `Num_ToDec*`,
  `Num_ToHex*` (ASCII or fullwidth Shift-JIS digits). `TextRenderer` (glyph buffer DMA'd to BG
  character VRAM in two areas): `TextRenderer_Print` (0x0202D68C, about 400 call sites, one of the
  most called functions: prints at the next free character), `TextRenderer_PrintAt`, `TextRenderer_UseArea0/1`,
  `TextRenderer_PrintTiles` (fixed tile font for numbers), `TextRenderer_DrawGauge`.
  Scrolling text windows `TextWindow_*` (see scenes-ui.md).

## Random numbers (src/sys/random_020c066c.cpp)

LCG with seed `Rand_Seed`: `Rand_Next16`, `Rand_Next32`, `Rand_UpTo(n)`, `Rand_Range(min, max)`,
`Rand_Chance(percent)`. Seeded once at boot from the RTC; `Rand_Next32` is also called once per
frame by the main loop.

## Small utilities

* src/sys/util_020c0ab8.cpp: sign-magnitude fixed point (`FxSM_Make16/32`, `FxSM_ToInt`),
  `Fx_Distance`, `Mover_Step` (moves a point towards a target with a speed, TRUE when arrived),
  the VBlank DMA queue (`DmaQueue_Add`, up to 100 copies, `DmaQueue_Flush`).
* Containers (game/Containers.h, StateMachine.h): `Array<T, N>`, `HeapArray<T>`
  (`HeapArrayU8_*`, `HeapArrayU16_*` are the out-of-line instances), `InRange_Int/U16/U32`,
  `MinRef_Int`, `MaxRef_Int`.
