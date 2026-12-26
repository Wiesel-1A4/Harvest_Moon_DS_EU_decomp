# Maps and entities

The field world: the `Map` object (one record of `/map/map.bin` drawn on three BG layers), its
per-tile attributes, patches, animations and doors, the warp and area tables, and the `Entity`
base classes of the map objects (player, human NPCs, pets, farm animals, Harvest Sprites, static
objects and mine creatures use them). Fishing and the "sconmap" picture strips are documented here too because they
live in the same address range, and the whole-map screen because it belongs to the subject.

Function names are those of the source (config/eur/arm9/symbols.txt).

## Entities (src/entity_020ea030.cpp, include/game/human_npc.h, FieldEntity.h)

`Entity` (0x40 bytes, vtable `data_0218b5b8`) has the id at 0x04 and a `MapSprite` at 0x10
(x/y in 24.8 at 0x10/0x14, height 0x18, OBJ priority 0x1C, sprite flags 0x1E with bit 0 =
visible, cell animation at 0x20, animation set at 0x3C). The animation index is
`set << 2 | direction`; exceptions: the player (id 0, per-set data from `CharaGfx_Get` (0x02127BDC)), and entity 0xAE,
for which `Entity_SetDir` uses the direction alone.
`onMainMap` / `onSubMap` (0x08 / 0x09) say that the entity is on the map shown on the main / sub screen
(`SpriteWork_WorkerReloadGfx` releases its graphics for those).

The real position lives in `GameData::entityPos[id]` (`EntityPos`, 8 bytes at GameData+0xFDC:
x, y in pixels, map, dir, flags). The position setters write both the record and the sprite (`pixel << 8`)
unless the entity is *detached* (`hasOwnPos`, 0x0A), in which case only the object holds x/y/map
(`ownMap`). `Entity_SetMap` has no sprite part, `Entity_SetFinePosMap` always writes `ownMap`, and the direction
is always written to the record. Directions are `Direction` of human_npc.h (0 up, 1 right, 2 down, 3 left).

| Function | Address | Notes |
|---|---|---|
| `Entity_Init` / `Entity_Dtor` / `Entity_Delete` / `Entity_DtorBase` | 0x020EA030 / 0x020EA074 / 0x020EA078 / 0x020EA08C | `DtorBase` is the empty base destructor body every derived dtor calls |
| `Entity_GetPosConst`, `Entity_GetPos` | 0x020EA090, 0x020EA0B0 | identical `&entityPos[id]`; the first is used by the inline read-only getters (`GetTileX/GetTileY/GetMap`) – 560 / 277 call sites |
| `Entity_Detach`, `Entity_Attach` | 0x020EA0D0, 0x020EA0DC | |
| `Entity_SetTileX/Y`, `Entity_SetFineX/Y`, `Entity_SetMap` | 0x020EA10C .. 0x020EA1D4 | `Tile` in these names means whole pixels, `Fine` = 24.8; the 8x8 map tile is pixel >> 3 (fine >> 11) |
| `Entity_SetTilePos[Map]`, `Entity_SetFinePos[Map]` | 0x020EA1F8, 0x020EA24C, 0x020EA2B0, 0x020EA2EC | |
| `Entity_LoadCharGfx[Id]`, `Entity_LoadAnimalGfx`, `Entity_LoadEnemyGfx`, `Entity_LoadExtraCharGfx` | 0x020EA334, 0x020EA374, 0x020EA3B0, 0x020EA3EC, 0x020EA428 | graphics from the sprite cache sets character / animal / enemy / extraChar (src/effect_02124fdc.cpp) |
| `Entity_SetDir`, `Entity_SetAnimSet`, `Entity_SetAnimSetDir`, `Entity_SetAnimKeepFrame` | 0x020EA464, 0x020EA514, 0x020EA5A0, 0x020EA638 | |
| `Entity_SetObjPriority`, `Entity_Set/ClearPosFlags`, `Entity_Set/ClearSpriteFlags`, `Entity_SetHeight` | 0x020EA694 .. 0x020EA6FC | |
| `Entity_AnimateSprite`, `Entity_DrawSprite` | 0x020EA704, 0x020EA744 | operate on a bare `MapSprite` |
| `Entity_Animate` | 0x020EA77C | the player's moving sets call `Pedometer_AddSteps` at each loop: 1 step for sets 1, 0x14, 0x24, 2 steps for 2, 0x12, 0x17, 0x21, 0x22, 3 steps for 0x11 (so riding and carrying count too) |
| `Entity_Draw`, `Entity_FindMap`, `Entity_MatchMap` | 0x020EA914, 0x020EA980, 0x020EAA10 | `Entity_Draw` draws when the entity is on the given map, and always when it is detached; the other two return the shown map (`FieldScene_GetMap (0x02118BDC)(scene, 0/1)`) the entity is on |
| `MovingEntity_Init/Dtor/Delete` | 0x020EAA60, 0x020EACAC, 0x020EAC90 | vtable `data_0218b594` |
| `MovingEntity_ShowIcon/HideIcon/UpdateIcon/DrawIcon` | 0x020EAB14, 0x020EAC20, 0x020EAC30, 0x020EAAA8 | icon sprite at +0x40 above the entity for `unk6C` frames; icons (animations of `s_HeadSignCells[0]`, graphics in `effect.bin`, ext. palette 7): 0 burst, 1 heart, 2 !, 3 ?, 4 drop, 5 music note, 6 ..., 7 pale face, 8 Zzz (no script uses it), 9 GOOD / 10 BAD (by language: 12..21 = GOOD/BAD, BON/MAUVAIS, GUT/SCHLECHT, BENE/MALE, BIEN/MAL; 9/10 themselves are Japanese leftovers), 11 scribble; script native 0x2A `show_sign(actor, icon, frames)`: scripts nearly always use 60 frames, some -1 (stays until it is hidden); `Entity_HideIcon` 0x020E00E8 is the empty base slot |

Entity id ranges (from the code): 0 player, 0x01..0x33 human NPCs, 0x34..0x36 pets, 0x37..0x52 farm
animals, 0x53..0xA6 Harvest Sprites (`SpriteWorker`), 0xA7..0xAE eight static objects on maps
0x2D/0x2E, 0xAF the Prowler (src/unk/unk_0211f640.cpp), 0xB0..0xB2 wild animals (src/unk/unk_0212286c.cpp),
0xB3..0xC2 mine creatures.

* **Static objects** 0xA7..0xAE (`Entity0218b310`, src/static_entity_020e00e8.cpp): built once as
  function-local statics by `StaticEntityList_Init` (0x020E0120), fixed positions in
  `StaticEntity_Init` (0x020E05D0) / `StaticEntity_ResetPos` (0x020E07A0); shown only while
  `StatusRecB::flag0` (GameData+0x5E44) is set; 0xAD is never shown. 0xAE rests at direction 3; script 495 (a map area
  in front of it) turns it, and `StaticEntity_Update` (0x020E0BB0) then steps it 0, 1, 2, 3 back to rest, after a
  random time or, from 0 and 2, at the end of the animation. The others play a random animation set after a random
  time.
* **Mine creatures** 0xB3..0xC2 (`Entity0218b3bc`, src/unk/unk_020e0d74.cpp): 16 objects in one
  heap block (`MineCreatureList_Init` 0x020E0D74), state records at GameData+0x61A8.
  `MineCreatureList_Spawn` (0x020E104C) fills a floor from `s_MineCreatureList_Spawn_0` by mine type
  (`Mine_GetId` (0x020F7534)) and floor (`Mine_GetFloor` (0x020F754C)); `MineCreature_Update` (0x020E2664): types 0..3 patrol
  back and forth (0/2 horizontally, 1/3 vertically), types 4..9 walk towards the player (`Map_ChooseStepDir`);
  state 1 = knocked back, 2 = pause after touching the player, 3 = blinks away; `MineCreatureList_ToolHit` (0x020E2260)
  forwards tool hits (vfunc24).

## Map (src/map_020ec63c.cpp, map_020ec5b4.cpp, include/game/map.h)

`Map` is embedded in the field scene; `FieldScene_GetMap (0x02118BDC)(scene, 1)` returns the current
one, `(scene, 0)` the other screen's. Key fields: `id` 0x04 (-1 = none), scroll 0x08/0x0C (24.8),
`width/height` 0x14 (8x8 tiles), `cells` 0xD4 (3 layers of BG entries), `attr` 0xD8 (one byte per
tile), `anim` 0xDC, `patches` 0xE0, scroll bounds 0xF0..0xFC, `anims` 0x104, weather 0x118,
`screen[3][0x320]` 0x3F0 (visible rows), `palettes[4]` 0x16B0 (time of day).

Attribute byte: bits 0-1 block movement (pets and Harvest Sprites test `& 3`; farm animals and mine creatures also
bit 3: `& 0xB`, `& 0xA` in some checks), the high
nibble is a class (0x60..0x90 = fishing water kinds, 0x3x special: `Map_GetAttrNoBlock3x` ignores
bit 0), `MapMarker_Init` sets bit 0 under the marker.

| Function | Address | Notes |
|---|---|---|
| `Map_Load` | 0x020EC988 | season from the clock; before 6:00 on the first day of a season the previous season |
| `Map_LoadSeason` | 0x020ECAA0 | `/map/map.bin` (s_Path_Map_LoadSeason_0) via `Map_GetFileIndex` 0x020ED45C (winter +0x4F for maps below 10, house level, home basements, barn/coop) |
| `Map_LoadGfx`, `Map_LoadGround`, `Map_CopyPalette` | 0x020ECE10, 0x020ED06C, 0x020ED3F0 | `/map/mapextra.bin`, `/map/ground.bin` (s_SeasonGroundGfx per season) |
| `Map_SetupObjects`, `Map_Reload` | 0x020ED640, 0x020ED518 | per-map animations, fixtures, doors, farm buildings |
| `Map_Unload`, `Map_ReleaseObjects` | 0x020EC63C, 0x020EC670 | `Map::~Map` calls `Map_Unload` |
| `Map_Update`, `Map_UploadBg`, `Map_DrawObjects` | 0x020EC6A4, 0x020EC840, 0x020F14DC | per frame / V-Blank / OAM |
| `Map_SetScrollBounds`, `Map_ResetScrollBounds`, `Map_CenterOn`, `Map_IsOnScreen` | 0x020EE44C, 0x020EE488, 0x020EE4B0, 0x020EE4FC | |
| `Map_GetAttr`, `Map_GetAttrNoBlock3x`, `Map_SetAttrRect` | 0x020EE53C, 0x020EE564, 0x020EE5A0 | `Map_GetAttr` has 287 call sites |
| `Map_GetPatch`, `Map_CopyPatch`, `Map_ClearCells`, `Map_PutPatch`, `Map_ErasePatch`, `Map_GetCell` | 0x020EE650 .. 0x020EE770, 0x020F151C | patch id = layer << 12 \| set << 8 \| index |
| `Map_DrawFarmBuilding`, `Map_PlaceFixture`, `Map_ApplyPatchSet` | 0x020EE7C0, 0x020EF368, 0x020EFB34 | hard-coded patch/attribute edits |
| `Map_SetDoor` | 0x020F0B74 | door table `s_DoorPatches` (`DoorRec`), SE 0xC1 open / 0xC2 close |
| `Map_PlaceObstacle`, `Map_RemoveObstacle` | 0x020F0D4C, 0x020F0DD4 | `s_MapObstacles`, flag `GameFlag_Test` (0x020BBEE4) |
| `Map_DrawFieldTile[Rect]` | 0x020F0F4C, 0x020F1424 | one 16x16 field tile, called by the farm field code (`Field_*`) and the mine floors (`Mine_*`); the `Rect` form is called only by `Map_SetupObjects` |
| `Map_ReadAt`, `Map_ReadLZ[Flush]`, `Map_SeekRecord` | 0x020F15C4, 0x020F1548, 0x020F15A0, 0x020F15F0 | file helpers (offset table of u32 at index * 4) also used by sconmap |
| `MapAnim_Add/Append/Update/Clear`, `MapAnim_AddTile/Patch/Pal`, `MapAnim_StepTile/Patch/Pal` | 0x020EBEC0 .. 0x020EC430 | src/map_anim_020ebe58.cpp; scripts of u16 (frame, duration), 0xF1 end, 0xF2 loop, 0xF3 sound (ignored by palette animations) |
| `MapShake_Update` | 0x020F1624 | vertical shake into `Map::shakeY` |
| `MapWeather_Init/Update/Draw`, `Map_StartWeather` | 0x020F16EC, 0x020F1868, 0x020F1ABC, 0x020F14A0 | falling particles on outdoor maps |
| `MapTv_*` | 0x020F1B20 .. 0x020F1CD0 | `MapObj1C` = the television sprite from `/console/television.bin` |
| `MapMarker_Init/Draw/Hide` | 0x020F1D04, 0x020F1E0C, 0x020F1E48 | marker on maps 1/2/3/6/7/9 |
| `MapExtra_Init/Draw/Load` | 0x020F1EA4, 0x020F1F58, 0x020F1F94 | `MapObj68` sprites: kinds 1..3 from `/map/mapextra.bin`, kinds 4 and 5 from `s_HeadSignCells[5]` / `[6]` (`effect.bin`) (release: MapObj68_Free) |

## Warps and areas

* `MapWarp` (12 bytes, table `s_MapWarps` with u16 offsets per map in src/data/map_warps.cpp; functions in
  src/map_warp_020eacfc.cpp):
  `Warp_Find` (0x020EAD74, warp under a position), `Warp_Get` (0x020EAE30),
  `Warp_GetArrivalPos` (0x020EACFC), `Warp_Copy` (0x020EAE74), `Warp_MoveTo` (0x020EAEE8),
  `Warp_Link` (0x020EAF2C), `Warp_LinkCopied` (0x020EB0E0), and the farm-building door setup
  `Warp_PlaceFarmBuildingDoor` (0x020EAFC8, maps 0x41..0x47 from `FarmBuildingRec`) /
  `Warp_PlaceFarmDoor` (0x020EB078). The table is modified at run time.
* `MapArea` (12 bytes, per-map tables `s_MapAreas_DarylsCellar..`, src/map_area_020eb1c4.cpp):
  `MapArea_GetId` (0x020EB1C4), `MapArea_FindIndex` (0x020EB8BC), `MapArea_FindIndex35`
  (0x020EBB3C), the farm-table movers `MapArea_MoveBuildingAreaA/B` (0x020EBBC8 / 0x020EBC90),
  `MapArea_SetBarnSign` (0x020EBD60), `MapArea_SetCoopSign` (0x020EBD90) and `MapArea_GetIdMap67` (0x020EBDC0,
  src/map_area_020ebdc0.cpp).
  Note: in `MapArea_FindIndex` the farm-building case tests `type == 1` twice, so the
  coop table `s_MapAreas_CoopInside` is unreachable there (`MapArea_GetId` tests 1 and 2) –
  an original bug.

## Entity names (src/entity_name_020ba4b8.cpp)

`GameData::names` (0x15F4): `names[38][16]` player-given names (slot from `Entity_GetNameSlot`),
`texts[4][32]` text variables, filled by script commands (0x3B..0x3D, 0xF1, 0x113..0x115, 0x12A; script-commands.md)
and by several screens (calendar, diary, shops, TV programs). `EntityName_Get/Slot/Set/
Clear/Copy` (0x020BA4B8 .. 0x020BA54C), the text slots `TextSlot_Lookup` (0x020BA4E0), `TextSlot_Get` (0x020BA4EC),
`TextSlot_Set` (0x020BA568), `TextSlot_Clear` (0x020BA588), `TextSlot_Write` (0x020BA5A4), `TextSlot_Reset`
(0x020BA5C0), `EntityName_GetItemName` (0x020BA87C),
`EntityName_GetFishName` (0x020BA8A0, cons_msg 0/11 strings 0xEC + fish).

## Fishing (src/fishing_*.cpp, include/game/Fishing.h)

`Fishing` (0x90) holds a `FishingLine` (bobber + splash sprites). Flow: `Fishing_Init` (0x020E7F0C)
→ `Fishing_Cast` (0x020E7F44, `FishingLine_Cast` 0x020E96B0) → `Fishing_UpdateCast`
(0x020E7FA4, `FishingLine_Fly` 0x020E97B0) → `Fishing_DetectArea` (0x020E8348, area column from
the map id and the attribute class under the line) → `Fishing_CheckBite` (0x020E829C) →
`Fishing_Resolve` (0x020E8080: `Fishing_RollResult` 0x020E8700, `Fishing_PickFish` 0x020E9264,
`Fishing_PickJunk`, `Fishing_PickSeasonal`, `Fishing_RollSize`). `FishSpot_*` (0x020E98E0 ..
0x020E9E94) is a second, timer-driven variant (callers SpriteWork_WorkerJobFish, SpriteWork_WorkerOffscreenFish,
SpriteWork_WorkerInstantFish: the Harvest Sprite fishing jobs).

## Screens

* Whole map, state 3 (`WholeMapState`, src/wholemap_0202bb00.cpp): `WholeMap_Construct`
  (0x0202BB00), `WholeMap_Update` (0x0202C194: touching an area with accessory 0x125 warps via
  `ScriptMgr_RunScript(0x442)`), `WholeMap_PlaceMarker` (0x0202D0C8), `WholeMap_Draw` (0x0202D250).
* Harvest Sprite map choice (`SpriteMapScreen`, src/wholemap_02065f40.cpp / 02066924.cpp):
  `SpriteMapScreen_Init` (0x02065F40), `SpriteMapScreen_Update` (0x02066924),
  `SpriteMapScreen_CountMarks` (0x02069258).
* Sconmap picture strips (`SconMap`, `g_SconMap`, src/sconmap_020e40c4.cpp): `SconMap_Init`
  (0x020E4598), `SconMap_Update` (0x020E40C4), `SconMap_VCountIrq` (0x020E43E4),
  `SconMap_LoadStrip` (0x020E4B10), `SconMap_WipeIn/WipeOut/Grow/Shrink/Slide`,
  `SconMap_IsBusy` (0x020E4904), `SconMap_Shutdown` (0x020E4A34), `SconMap_GetPictureId`
  (0x020E4E8C).

## Files that belong elsewhere

* src/clock_hud_02121874.cpp is the field **clock HUD** (`ClockHud`, g_ClockHud), not sconmap; see
  calendar-weather.md (`ClockHud_*`).
* src/fishing_020e7db0.cpp begins with the four `Fatigue_*` functions (GameData+0x0F, maximum +0x29),
  (0x020E7DB0 .. 0x020E7E88), which mirror `Stamina_*` (src/stamina_02122568.cpp); see player.md.
* src/tool_action_020e7388.cpp and unk_020e50b4.cpp are tool actions on tiles (`ToolUseState`),
  src/sprite_jobs_020ddeb8.cpp holds Harvest Sprite (`SpriteWorker`) jobs; src/entity_0209917c.cpp is
  mostly the money log, the shipment records (`Shipment_*`) and collection flags (`Collection_*`), plus two entity helpers
  (`Entity_ToCharIndex`, `Entity_GetBirthday`).
