# Field tiles, crops and tools

The farm fields keep one 32-bit `MapTile` (include/game/map_tile.h) per plowable tile. The
player's tools (hoe, watering can, sickle, hammer, axe, seeds), the Harvest Sprites, farm animals
(grass), buildings, the day/season update and the new-game setup all read and change these
tiles. Every change is also sent to the two attached `Map`s as a map "patch" (`Map_DrawFieldTile` (0x020F0F4C)).

Function names are those of the source (config/eur/arm9/symbols.txt).

## Storage

- **Field maps**: `g_FieldMapIds` (0x0215437C) = map ids `{1, 2, 3, 6, 7, 9, 0x2F, 0x31,
  0x32, 0x33}` (farm, village, beach road, lake, mountain path, forest, `MAP_2F`, the three home
  basements; include/game/map_id.h). `Field_GetMapIndex` (0x020B5284) gives the index 0..9 (0xB = not a
  field map; `Field_IsFieldMap` 0x020B5CA8). Indexes 0..5 are outdoors: no hoeing, watering or sowing there
  in winter (`GameClock::GetFarmSeason() == 3`).
- **Rectangles**: each field map is a list of `MapRect {x0, y0, x1, y1, tiles}` (8 bytes);
  `g_FieldRectOffsets` (0x0219D5E8) holds 11 byte offsets (list of map i = `[i]..[i+1]`;
  inline helpers `Field_RectsBegin/End` in src/field_020b0514.cpp).
- **Tile memory**: `GameData::fieldTiles[0x3570]` (offset 0x18E4, in the save). `PlowArea_InitTiles`
  (0x020B0378) clears it at new game, points every MapRect's `tiles` into it (row-major), and sets
  the rectangles listed in `/map/plowarea_del.bin` (5-byte records `{map, x0, y0, x1, y1}`) to -1.
- **Access**: `Field_GetTile` (0x020B519C, 56 call sites) = `Field_FindRect` (0x020B5210) + index;
  NULL when outside every rect or the tile is -1. `Field_GetTileSafe` (0x020B51F8) also rejects
  index >= 10; `Field_ReadTile` (0x020B0570) returns a copy (raw -1 if none). `Field_GetOriginTile`
  (0x020B52B8) steps from a 2x2 object's corner tile to its top-left tile.
- **Attached maps**: `g_FieldMaps[2]` (0x021C0E2C), set by `Field_AttachMap` (0x020B0534) /
  `Field_DetachMap` (0x020B0550); `Field_InitScene` (0x020B0514) clears both. `Field_ApplyToMap`
  (0x020B3058) draws every tile into a Map when it loads (src/map_020ec63c.cpp).
- **Ripe grass per block**: `g_RipeGrassPerBlock[7][8]` counts ripe grass tiles of field 0 per 8x8 block
  (1-based); rebuilt by `Field_CountRipeGrass` (0x020B3D08).

## Tile format (`MapTile`)

Low byte: `type` (bits 0-2), flag3 = tilled, flag4 = watered, flag5 = ripe/harvestable,
flag6 = shaded (next to a grown tree: crops die, nothing grows), flag7 = seed quality already raised
(`Field_Sow`, `Field_TryRaiseTreeSeedQuality`; only clearing the tile resets it). Clearing keeps
`raw & 0x48` (tilled + shade) or `& 0x58`.

| type | meaning | upper bits |
|---|---|---|
| 0 | empty soil | - |
| 1 | crop / grass | `kind` 8-12 (item `0xE3 + kind`: 0 Turnip .. 0xE Bell Pepper, 0xF..0x13 flowers, 0x14 = grass/fodder), `unk13` 13-19 = quality (0..99), `stageDays` 20-22 = days left in the stage, `stage` 23-25 |
| 2 | 2x2 fruit tree | `unk8` 8-10 = kind (fruit item `0xF7 + kind`: Peach, Banana, Orange, Apple, Grape), `quality` 11-17 = quality, `unk18` 18-23 = days, `size` 24-26 = growth (0 seed .. 4 grown, 5/6 fruit), `corner` 27-28, `unk29` 29-31 = hits left for the axe |
| 3 | object (`g_DropDefs` kind) | `kind` 8-12, `corner` 13-14 (2x2 kinds 3/4/5), `hp` 15-17, bit 18 = hit during this swing |
| 4 | withered crop | upper halfword = map patch |
| 5 | big crop (2x2) | upper halfword = corner |

Note: `Field_GetOriginTile` tests `type == 3` twice; its third branch (upper-halfword corner, meant
for type 5?) is dead code in the ROM.

**Object kinds** (`g_DropDefs` = `g_DropDefs` (0x02154260), 27 x 8 bytes: `u16 patch`, `s16 item`,
`u8 seasonMask` (bit n = survives season n), `hardness`, `hp`, `tileFlags`: bit 0 sickle/pick up,
bit 1 hammer, bit 2 axe).
0 Weed (0x189), 1 Stone (0x18B), 2 Branch (0x18A), 3 stump (2x2), 4 rock (2x2), 5 boulder (2x2),
6..0x16 forageables (flowers, coloured grasses, mushrooms, Bamboo Shoot, Wild Grape), 0x17 debris
(no item), 0x18 Lumber, 0x19 Material Stone, 0x1A Gold Lumber.

**Crop records** `CropDef` (12 bytes, `s_CropTypes`, kind 0x14 is the last row): `u16 patch`,
`stageDays[5]` = days per stage (0xFF = ripe stage), `last` = stage to regrow to after harvest (0xFF =
removed), byte 8-9 = withered patch, byte 0xA = season (4 = any). Trees: `BigObjDef` (10 bytes,
`s_FruitTreeTypes`). `Crop_AdjustStageDays` (0x020B5C10, src/crop_020b5c10.cpp) changes a stage's
day count by +-1 according to the field map's soil kind (`s_SoilOfFieldMap`; `s_SoilDays_Crops`,
`s_SoilDays_Trees`).

## Tools (player, src/unk/unk_020e50b4.cpp, tool_action_020e7388.cpp)

Tool ids (`Player_GetTool()->id`, GameData item18; `ToolUse_Start`): 0 axe, 2 hammer, 3 hoe,
4 sickle, 5 watering can (filled at water tiles, src/player_020fe49c.cpp `case 5`).

- `Field_UseHoe` (0x020B05A0): tills type 0 (watered at once when `weatherToday != 0`); removes
  sown seeds, young grass and unsprouted trees.
- `Field_Water` (0x020B0E9C): tilled and dry -> watered; counter `counters16[3]` +1. Player watering
  (arg 0) also sets game flag 0x76B and checks the three "water spots" (`Field_RollWaterSpots`
  0x020B4E38 at new game, `Field_CheckWaterSpot` 0x020B4F58; counters 0x14..0x1C).
- `Field_Sow` (0x020B0924): seed item 0xC7..0xDF, 3x3 for crop seeds. Crop: tilled empty tile ->
  type 1, kind `s_SeedKinds[item - 0xC7]` (kind 0x13 becomes 0x12 with 222/256 chance),
  quality = seed variant. Tree seeds 0xDB..0xDF need four tilled empty tiles (2x2 type 2). Sowing
  the same seed again on an unsprouted seed may raise its quality (50 %, once per day).
- `Field_UseSickle` (0x020B14E8): cuts crops, weeds/forageables, withered crops; ripe grass ->
  `Field_CutGrass` (0x020B1D14), result 3 = one fodder for the caller. Returns the effect kind
  (0x19 = nothing).
- `Field_UseHammer` (0x020B1670): untills soil; breaks hammer objects when `power - hardness`
  uses up `hp`. Returns material stones (stone 1, rock 2, boulder 3).
- `Field_UseAxe` (0x020B190C): trees (`power - 7` against `unk29`; 2/3/6 lumber by size, then
  `Field_FellTree` 0x020B3594 turns them into branches or a stump) and axe objects (branch,
  stump = 6 lumber). The hit bit 18 stops a charged swing from hitting one object twice;
  `Field_ClearHitFlags` (0x020B1BC4) resets it.
- `Field_PickUp` (0x020B100C): ripe crop / fruit / object item into the hand (src/player_020fe49c.cpp).
  `Field_PutDownItem` (0x020B1320): Stone, Branch, Lumber, Material Stone, Gold Lumber put back
  as objects.
- `Field_SpawnEffect` (0x020B1C74): tool effect sprite through `g_MapIcons`.
- Stamina (src/stamina_02122568.cpp, stamina_021226c8.cpp): `GameData::stamina`, max `maxStamina`.
  `Stamina_UseTool` (0x021226C8) takes `s_Stamina_UseTool_0[tool * 7 + level][variant]`; some tools only
  cost stamina when flag 0x76B (set by the field tools when they changed something) is set.
  `Stamina_AccessoryDelta` changes losses when accessory 0x137 is worn.

Field actions of the tools (src/tool_action_020e7388.cpp): `ToolAction_Water` (Field_Water over a w x h
area by tool level; the water left is GameData+0x7422 for can variants <= 4, +0x7423 for >= 5;
`WateringCan_Fill` / `WateringCan_ClampWater` from the capacity table s_WateringCanSize), `ToolAction_HoeTile`
(mine cell item or tilling), `ToolAction_HammerTile` (rocks, buried mine items), `ToolAction_AxeTile` (lumber,
max 99, or the stock once building record 1 exists). Mine digs count in GameStats counters 10 / 11
(`Stats_IncBuriedItemsDug`, `Stats_IncMineCellItems`).

## Day and season

`Field_DailyUpdate` (0x020B2144; called by the field scene's day start `FieldScene_OnNewDay` (0x021185B4)):
on day 1 of a season `Field_SeasonChange` (0x020B2BA8); scatters new objects
(`Drop_ScatterObjects`, row `s_FieldNewLitterPerDay[season]`, +1 or +2 by the weather); then per tile
(not in winter): crops of another season or shaded die, watered crops (grass: every day) count
`stageDays` down and advance a stage
(day count from `CropDef.vals` via `Crop_AdjustStageDays`), reaching the 0xFF stage sets flag5;
trees grow when `Field_TreeHasRoom` (0x020B3978) and shade their ring (`Field_ShadeAround`
0x020B3740, `Field_MarkShaded` 0x020B37D8; undone by `Field_UnshadeAround` 0x020B3800 /
`Field_TryUnshade` 0x020B38BC). Ripe 2x2 squares of equal crop and quality can become one big
crop (`Field_TrySpawnBigCrop` 0x020B2974: four type-5 tiles + a GameFlagRec record with item
`0x111 + kind`, a 64x64 sprite item; `Field_RemoveBigCrop` 0x020B2AF0 after it is taken). Every
tile's watered flag is reset at the same time: set again on the outdoor maps if the day's
`weatherToday != 0`, cleared otherwise and on the indoor maps. Last, `Field_CountRipeGrass`.

The home basements (field indexes 7..9) take their season from the season stone placed there
(`Basement_GetSeasonStone`, item - 0x182); without one nothing grows.

`Field_SeasonChange(season)`: winter removes crops, untills outdoor soil, cuts grass back, sets
trees above size 3 to 3 and removes objects without the winter bit; other seasons turn last
season's crops into withered tiles (type 4), drop fruit (size 5/6 -> 3) and remove objects whose
season bit is clear; expired big crops are removed.

`Field_ResetGrownOnPlayerMap` (0x020B4FD4, script native 0x103): on the player's map, grown
crops are removed, grass cut back, trees above size 3 set to 3 (event use not identified).

## Other users

- Harvest Sprites (src/sprite_jobs_020ddeb8.cpp, src/sprite_work_020d7904.cpp; script natives
  0xD5..0xDA): `Field_FindDryCrop`/`AnyDryCrop`/`CountCrops`/`WaterCrop`/`WaterNear`,
  `Field_FindDebris`/`AnyDebris`/`CountDebris`/`ClearDebris`/`ClearDebrisNear` (only for the
  storage buildings `unk61EC[1]` lumber / `[2]` stone that exist), `Field_FindHarvestable`/
  `AnyHarvestable`/`CountHarvestable`/`HarvestTile`/`HarvestNear` (0x020B4054..0x020B4D68).
- Farm animals: `Field_GrazeGrass` (0x020B3BBC) eats a ripe grass tile near the animal
  (`Field_FindRipeGrassInBlock` 0x020B3B14, `Field_IsRipeGrass` 0x020B3AB8).
- Buildings (src/farm_building_020a5184.cpp, barn_020a61a4.cpp): `Field_ClearArea` (0x020B3DF0)
  on placement, `Field_RestoreArea` (0x020B3F14) on removal (it passes rect-relative x/y to
  `Field_TryUnshade`, which looks like an original bug), `Field_CheckBuildArea` (0x020B3FB8),
  `Field_FillAreaWithObjects` (0x020B2010) for rubble, `Field_ResetMapTiles` (0x020B1F80).
- New game: `PlowArea_InitTiles` -> `Field_SetupNewGame` (0x020B2F4C: dropdata row 0 and a grown
  tree at (0x17, 0x11) of field 0).

## Dropdata (src/dropdata_020b53ac.cpp)

`Drop_ScatterObjects` (0x020B5940) reads row `n` (0x34 bytes) of `/map/dropdata.bin` per outdoor
area: 26 `{min, max}` counts for `s_ScatterKinds`: 2x2 kinds 3/4/5 (`Drop_ScatterLarge` 0x020B541C),
1x1 kinds 6..0x16, 2, 1, 0 (`Drop_ScatterSmall` 0x020B53AC), then a number of tiles to untill
(`Drop_UntillRandom` 0x020B5738), and as chances out of 256 lumber decay 0x18 -> 0x17 (`Drop_DecayLumber`
0x020B5790) and felling trees (`Drop_FellTrees` 0x020B5818). `Field_ClearObject` (0x020B55E4) clears a tile or a
whole 2x2 object. `Crop_GetGrassPatch` (0x020B5B24) picks a grass patch from its neighbours.

## Source files

src/field_020b0514.cpp, src/plowarea_del_020b0378.cpp, src/dropdata_020b53ac.cpp,
src/crop_020b5c10.cpp, src/stamina_02122568.cpp, src/stamina_021226c8.cpp,
include/game/map_tile.h, include/game/GameData.h.
