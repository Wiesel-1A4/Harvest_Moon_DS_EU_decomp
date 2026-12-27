# Villagers, relationships, marriage, children and pets

Function names are those of the source (config/eur/arm9/symbols.txt). Guesses are marked *guess*.

## Entity ids

Every character is an entity id (npc.h): 0 player, 1 the child, 0x02..0x33 villagers, 0x34..0x36
the player's pets, 0x37..0x52 farm animals, higher ids Harvest Sprites and other map objects.
`Entity_ToGiftColumn` (0x020AC16C, src/gift_020ab220.cpp) lists the villager ids with their
names (2 Celia, 3 Muffy, 4 Nami, 7 Lumina, 0xE Flora, 0x23..0x27 Popuri/Ann/Karen/Elli/Mary,
0x2D Harvest Goddess, 0x31 Leia, 0x32 Keira, 0x33 Witch Princess, ...). Names: `Entity_GetName`
(0x020BA7C8), birthdays `Entity_GetBirthday` (0x0209DDE8).

## Relationship record (GameData.h)

`NpcRec` (0x28 bytes) at `GameData::npc[id - 1]` (GameData+0x523C), ids 1..0x33:

| off | field | |
|---|---|---|
| 0x00 | friendship | 0..255 |
| 0x01 | flag0..2, counter:5 | flag0 talked to today, flag1 given something today, flag2 met; counter = days without a talk or gift |
| 0x02 | dailyFlag:1, value2:6, childVariant:3 | dailyFlag cleared each day by **`Npc_ClearAllDailyFlags`** (0x020AFC7C) |
| 0x04 | affection | love points 0..65535, only for the 14 marriage candidates (`IsBachelorette` 0x020AFA38) |
| 0x06 | date | day stamp year*120+season*30+day (**`Npc_SetDate`** 0x020AFD1C) |
| 0x08..0x27 | NpcSchedule | schedule state of the map object (human_npc.h) |

Access goes through `NpcRef` (npc.h, C++ methods in src/npc_020acaec.cpp / npc_020af8fc.cpp):
`GetFriendship`, `AddFriendship` (accessory 0x133 scales or, with variant 0 (cursed), negates the
gain), `GetAffection`/`AddAffection` (clamp limits `s_SetFriendshipMax` .. `s_AddAffectionMin`), flags.

Hearts in the talk window (`TalkState_UpdateHearts` 0x0200E358) are shown for
**`Npc_ShowsAffectionHearts`** (0x020AFF24): 0x2D/0x31..0x33 always, 2/3/4/7/0xE unless event flags
0x389/0x38E/0x37A/0x37F/0x384 are set (the candidate has married the rival; the same flags select the
`SCHED_*_WITH_*` schedules).

## Marriage and child (src/unk/unk_020afba4.cpp)

* Spouse: **`Marriage_GetSpouse`** (0x020A156C, game-data file): first set marriage event flag
  0x10A/0xCB/0xD1/0xD8/0xDF/0x106/0x10D/0x118/0x11E gives 2/3/4/7/0xE/0x2D/0x33/0x32/0x31, -1 if
  unmarried. **`Spouse_GetDate`** (0x020AFD60) = the spouse record's date.
* The child uses record `npc[0]` (entity 1): **`Child_SetBirthDate`** / **`Child_GetBirthDate`**
  (0x020AFD9C / 0x020AFDD0), **`Child_SetVariant`** (0x020AFDE8: childVariant picked from the spouse,
  random 0..4 otherwise) / **`Child_GetVariant`** (0x020AFED4, selects graphics and texts),
  **`Child_GetAffection`** (0x020AFD04, npc[0].affection) and **`Child_GetStage`** (0x020AFEF4:
  0 below 240, 1 below 480, else 2). The stage selects the child's gift-table column and the child
  schedule table (`HumanNpc_RefreshScheduleTable` 0x020F3520). `FieldScene_SkipThreeYears` (0x021186E8,
  script command 0x68 `skip_three_years`) sets the birth date to today, the variant from the spouse and
  adds three years (the story's time skip).
* Event flags 0x253..0x25B (`Child_Exists`): when any is set the child, Kate (0xB), Hugh (0xC),
  Barney (0x21) and Mimi (0x22) get other schedules and Kate/Hugh other gift columns: the child has
  been born (*guess*: one flag per spouse). Galen (0x14) and Nina (0x15) get the
  `SCHED_CHILD_BORN` routes on the same flags.

## Human NPCs on the map (human_npc.h, src/human_npc_020f2954.cpp, human_npc_mine_020f3778.cpp)

`HumanNpc` (0x88 bytes) derives from `MovingEntity` (0x70) / `Entity` (0x40); one static object
per id in g_HumanNpcs[0x34], built by **`HumanNpcList_Init`** (0x020F2954) with
**`HumanNpc_Construct`** (0x020F36FC; vtable vtbl_HumanNpc, D1/D0 **`HumanNpc_Dtor`** 0x020F3748 /
**`HumanNpc_DeletingDtor`** 0x020F375C). Fields: `state` 0x70 (1 normal, 6 hidden, 7 halted), Entity
`onMainMap` / `onSubMap` 0x8 / 0x9, `scene` 0x80 the field scene, `schedule` 0x84 = &NpcRec+8.

`HumanNpcList` (FieldScene::npcs, scene+0x3240) loops over ids 1..0x33:

| list function | per NPC | when |
|---|---|---|
| **`HumanNpcList_DailyUpdate`** 0x020F3170 | **`HumanNpc_DailyUpdate`** 0x020F37EC (friendship changes, events) | new day (0x021185B4) |
| **`HumanNpcList_SelectSchedules`** 0x020F319C | **`HumanNpc_SelectSchedule`** 0x020F3E60 | field init, new day |
| **`HumanNpcList_CheckOnMap`** 0x020F31C8 | **`HumanNpc_CheckOnMap`** 0x020F49F0 | map changes, scripts |
| **`HumanNpcList_Update`** 0x020F3244 | **`HumanNpc_Update`** 0x020F4BAC (unk38FA steps per frame) | every frame |
| **`HumanNpcList_Animate`** / **`_Draw`** 0x020F32CC / 0x020F3308 | vfunc0C / vfunc10 | every frame |
| **`HumanNpcList_SetState`** 0x020F33D8, **`HumanNpcList_HideAll`** 0x020F3460, **`HumanNpcList_Reset`** 0x020F3470 | **`HumanNpc_SetState`** 0x020F6110 | scripts |

Schedules: `s_NpcSchedules[id]` = `ScheduleVariant` table (12 bytes: route, day, weather, special,
flag); **`HumanNpc_Setup`** (0x020F3778) installs it, **`HumanNpc_RefreshScheduleTable`**
(0x020F3520) swaps in the alternative tables. The tables are in src/npc_schedule/, one file per
villager; types and condition names in include/game/human_npc.h, map names in include/game/map_id.h.
Written in the natural order (steps, list and route of each routine, then the table) mwcc sorts them
into exactly the order of the ROM, so the original had one file per villager in this order too. A
route is `RouteEntry[]` {hour, minute, map, moves}; **`HumanNpc_IsNextStopDue`** (0x020F66F0) compares the clock with the next stop.
Movement stops for the player (**`HumanNpc_IsBlockedByPlayer`** 0x020F61C0) and other NPCs
(**`HumanNpc_IsBlockedByNpc`** 0x020F63CC); **`HumanNpc_Halt`** (0x020F6198) is used by the player
code when talking (through `HumanNpcList_HaltNpc`).

## Pets 0x34..0x36 (src/pet_020f7e20.cpp)

`Pets` (0x238 bytes, FieldScene::ent34) holds the three pet entities (classes
Horse / Pet35 / Pet36 in human_npc.h; 0x34 follows the riding animations,
*guess* the horse; 0x35/0x36 can be carried). Records `GameData::sub5E64.recs[id - 0x34]` (0x18
bytes): `unk6` love 0..1000 (shown in the pet list), `unkC` state (0 idle, 1 touched, 2 walking
to the player, 3, 4 ridden). Functions: **`Pets_Construct`** 0x020F8004, **`Pets_Dtor`** 0x020F80D8,
**`Pets_Animate`** / **`Pets_Draw`** 0x020F8100 / 0x020F8144, **`Pets_CheckOnMap`** 0x020F8188,
**`Pets_DailyUpdate`** 0x020F81C0, **`Pets_FindNear`** 0x020F8328 (pet within 4 pixels; its
follow timer is then set from the love value by `Pets_SendSelectedTo` 0x020F84D4).

## Statistics and collection flags (src/npc_020acaec.cpp)

`GameStats` (GameData+0x7440): **`Stats_GetFlag`** 0x020ACAEC, **`Stats_SetItemFlag`** 0x020ACEA4
(flags 2..0x41 per item id, set for items found in the mine), flags 0x42..0x4B for mine entity
kinds 0..9 seen (`RecordFlag_SetCreatureSeen` 0x020AF134), counters **`Stats_IncCounter`** /
**`Stats_GetCounter`** 0x020AF678 / 0x020AF718, deepest mine floor per mine **`Stats_RecordMineFloor`** 0x020AF734.
src/player_events_02114130.cpp checks whether all 0x50 flags are set (an event condition).

## Mine floors (src/human_npc_mine_020f3778.cpp, second half)

Maps 0x39..0x40. `GameData::sub5234`: unk1 = mine 0..3 (**`Mine_GetId`** / **`Mine_SetId`**
0x020F7534 / 0x020F7564), unk2 = floor (**`Mine_GetFloor`** / **`Mine_SetFloor`** 0x020F754C /
0x020F757C); floor 0xFF, multiples of 10/50 are special, mine 3 goes up to 0xFFFF. The floor grid
is GameData::mineCells (one byte per tile; high nibble: a rock, 0 none, 1 empty, n + 2 with item n of the
mine's rock list; low nibble: what is buried in the ground; see `MineFloorDef` in human_npc.h), size per
map s_GridSizeByMap, state g_MineGrid. **`Mine_GenerateFloor`** 0x020F72EC, **`Mine_GetCell`**
0x020F6C6C, **`Mine_TakeCellItem`** 0x020F6CC4 / **`Mine_DigBuriedItem`** 0x020F7030 (called by
the tool code `ToolAction_HoeTile` / `ToolAction_HammerTile`; the found item goes into the hands),
**`Mine_ClearCell`** 0x020F7268, **`Mine_DrawCells`** 0x020F6ADC, **`Mine_Reset`** 0x020F673C (new game).

## Maker shed (game/maker.h, src/maker_020f2080.cpp)

The six mushroom logs of the mushroom house (map 0x35, `MAP_MUSHROOM_HOUSE`; `s_MushroomTypes`,
`s_MushroomWoodPos`; `MakerRec` u32 bitfields at GameData+0x4E54): **`Maker_Place`** 0x020F2168,
**`Maker_PutItems`** 0x020F21F8 (input item 0xE0+type), **`Maker_DailyUpdate`** 0x020F26B4 (stage
timers; ready from stage 3), **`Maker_TakeProduct`** 0x020F2414, **`Maker_Remove`** 0x020F2590,
**`Maker_DrawAll`** 0x020F27A4, getters **`Maker_Get`** / **`Maker_GetWithPos`** 0x020F28F8 /
0x020F2914.

## Player character graphics (game/CharaGfx.h, src/boy_*.cpp)

Not NPC code but in these files: the /chara/boy.bin sub-file cache g_CharaGfx:
**`CharaGfx_Init`** 0x021276FC, **`CharaGfx_Get`** 0x02127BDC (used by every entity animation),
**`CharaGfx_Stream`** / **`CharaGfx_StreamStep`** 0x021278D8 / 0x02127A30 (0x800 bytes per call).

## Important globals

g_GameData (0x021C0E20) GameData*, s_NpcSchedules schedule tables, g_HumanNpcs the HumanNpc objects,
g_MineGrid mine grid state, s_MineGridTables mine cell tables, s_MineFloorDefs mine floor tables (`MineFloorDef`).
