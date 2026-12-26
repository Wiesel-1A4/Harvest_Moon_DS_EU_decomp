# Game data and save layout

Everything that survives a save lives in one C++ object, `GameData` (0x8E64 bytes), reached through
the global pointer `g_GameData` (0x021C0E20). Nearly every game file reads it directly.
Save and load serialize this object field by field into one flash slot.

Sources: `include/game/GameData.h` (layout, offset checks), `include/game/Containers.h`,
`include/game/SaveStream.h`, `src/game_data_020a0f58.cpp`, `src/save_game_020b5ca8.cpp`,
`src/pedometer_020bb5cc.cpp` (GameData+0x7420 accessors), `src/tool_level_020bb490.cpp`,
`src/tool_level_020bb540.cpp`, `src/game_flags_020bbab8.cpp` (GameFlags_*, GameCounter_*).

## Object lifetime

| function | address | what it does |
|---|---|---|
| `GameDataBase_Init` | 0x020A5058 | singleton base: vtable `data_02189ff8`, sets `g_GameData = self` |
| `GameDataBase_Destroy` | 0x020A5044 | sets `g_GameData = 0` |
| `GameData_Init` | 0x020A257C | constructor (called from `main`): containers, then `GameData_InitNewGame` |
| `GameData_InitNewGame` | 0x020A30A0 | new-game defaults from `s_NewGameData` (money, start items, positions), clock = year 0, spring, day index 1 (shown as day 2), 6:00, `Weather_InitNewGame`; also called by the title scene |
| `GameData_Destroy` / `GameData_Delete` | 0x020A2F60 / 0x020A2FFC | complete / deleting destructor |
| `GameData::Serialize` | 0x020A4114 | save and load (the `SaveStream` decides the direction) |

GameData's vtable is `vtbl_GameData`. The containers inside it are small polymorphic templates
(Containers.h): `Array<T,N>` / `ItemArray<N>` (vptr + `T m[N]`), and `BitArray<N>` (vptr + words),
used through `BitRef` for single bits. Their destructors and accessors are the many 4- to 20-byte
functions at 0x020A2E5C..0x020A2F0C and 0x020A4BDC..0x020A50F0 (accessors are C++ template members,
e.g. `Array<Item,54>::At`, `BitArray<140>::Data`).

The D1 / D0 of the template instances are named `<Type><N>_Dtor` / `_DeletingDtor` (src/game_data_020a0f58.cpp):
BitArray 7, 23, 45, 80, 104, 140, 1296, 3040, 19782; ArrayS16x44, ArrayU32x4, ArrayU8x48; ItemArray 30, 54, 162,
256 (constructors `ArrayItemx54_Construct`, `BitArray45_Construct`); the base parts `IArrayS16_*`,
`IArrayItem_DtorBody`.

## Layout (main parts)

| offset | field | notes |
|---|---|---|
| 0x0004 | `time` | game clock, 25 per minute (see calendar-weather.md) |
| 0x0008 / 0x000A | `weatherToday` / `weatherTomorrow` | s16 weather ids |
| 0x000C | `playerBirthday` | day of year |
| 0x000D / 0x000E | stamina / maximum stamina | see field-crops.md (Stamina_*) |
| 0x000F | fatigue (maximum at +0x0029) | player.md; `Fatigue_AddByKind` 0x020E7DB0.. |
| 0x0010 / 0x0014 | `money` / `medals` | |
| 0x0018 / 0x001C / 0x0020 | equipped tool, item in the hands (id -1 = none), equipped accessory | `Item` = {s16 id, s8 variant, s8 unk3} |
| 0x002C | `rucksack` | `ItemArray<54>` (level 0..2 gives 18/36/54 usable slots, `Rucksack_GetLevel`) |
| 0x010C..0x0B3C | `storage0..3` | four `ItemArray<162>`: fridge, tool box, shelf, beauty box |
| 0x0FDC | `entityPos[195]` | `EntityPos` {x, y, map, dir, flags}, 0 = player (maps-entities.md) |
| 0x15F4 | `names` | 38 names of 16 chars + 4 texts (player, farm, child, animals ...) |
| 0x18E4 | `fieldTiles[0x3570]` | field tiles (field-crops.md) |
| 0x523C | `npc[51]` | `NpcRec` (0x28): friendship, affection, date, schedule |
| 0x5A54 | `spriteRecs[0x54]` | Harvest Sprite records (`SpriteRec`, harvest-sprites.md) |
| 0x5EAC | `animals[28]` | `AnimalRec` (0x18) for entities 0x37..0x52 (farm-animals.md) |
| 0x61EC | `unk61EC[13]` | farm building records (position, palette) |
| 0x6220 | `sub6220` | money log (30 days + best day/season + three seasons), shipped-item counters, collection bits |
| 0x72C0 | `vars` | script variables `GameVars` (see below) |
| 0x7420 | `sub7420` | rucksack level, tool levels and experience, pedometer steps |
| 0x7440 | `stats` | 80 flags, 12 statistics counters capped at 1e9, 4 maxima |
| 0x7488 | `records` | fish records (`GameRecords`, see below) |
| 0x75B0 | `sub75B0` | GameFlag_* bit set, GameCounter_* counters, GameFlagRec_* records |
| 0x7848 | `recipes` | known recipes (140 bits) and their ingredients |
| 0x8E60 | `language` | 1=E 2=F 3=G 4=I 5=S |

## Script variables (GameVars, +0x72C0)

A variable id is classified by `GameVar_GetType` (0 bit, 1 u8, 2 s16, 3 u32, -1 none) and mapped to
an array index by `GameVar_GetIndex`. Event flags (1296 bits) have their own accessors
`GetEventFlag` (0x020A0CEC) and `SetEventFlag` (0x020A0D30).

- `GameVar_Get` (0x020A0F58), `GameVar_Set` (0x020A11D8, clamps with `GameVar_Clamp` 0x020A10C4),
  `GameVar_Add` (0x020A1080, calls `GameVar_OnChanged` 0x020A104C, which only reacts to id 0xC0).
- `GameVars_OnNewDay` (0x020A1360): when married, var 0x89 +1 every day and var 0x88 +1 on the first
  day of the year. So 0x89 = days married and 0x88 = years married (guess from the code; the 3-year
  time skip `FieldScene_SkipThreeYears` (0x021186E8) adds 3 to 0x88).
- Other ids seen in code: 0x6C..0x79 day counters of the engagement per bachelorette (used by
  `Marriage_GetWeddingDate`), 0x80 / 0x9F tool at the blacksmith (flag / tool), 0xB5..0xBD play counts
  and high scores of the console mini games, 0xC0 a value whose 41 levels are given by `PlayerTitle_LevelOf`.

## Marriage helpers

- `Marriage_GetSpouse` (0x020A156C): entity id of the spouse, from the "married to X" event flags
  0x10A, 0xCB, 0xD1, 0xD8, 0xDF, 0x106, 0x10D, 0x118, 0x11E (entities 2, 3, 4, 7, 0xE, 0x2D, 0x33,
  0x32, 0x31); -1 when unmarried.
- `Marriage_GetWeddingDate` (0x020A170C): for one of those 9 characters, when the "engaged" flag is
  set but the "married" flag is not: today + 7 - var(0x6C + n), moved forward past festivals, day of
  year 0x72 and both birthdays; otherwise no date (time -1). `Weather_IsFairDay` forces fair weather on
  every day up to and including it. (The "engaged" meaning of the first flag is a guess.)
- `Child_Exists`: one of event flags 0x253..0x25B set (portraits use it for Kate and Hugh grown up).
  `EventFlag_Is26ESet` tests event flag 0x26E.

## Fish records (GameRecords, +0x7488)

Per fish id 0..0x39: best size, catch count, flags; per fishing area (0..2) one bit per fish kind.

- `FishRecord_Add` (0x020A21B0): (fish, size, area) from the fishing code.
- `FishRecord_GetBestSize` (0x020A23A4), `FishRecord_GetCount` (0x020A2428),
  `FishRecord_CountAreaKinds` (0x020A24A8), `FishRecord_GetTotalCaught` (0x020A2524, ids 0x2D..0x33
  left out), `FishRecord_GetName` (0x020A2518).
- Index mappers: `FishRecord_BestIndex` (0x020A1A6C), `FishRecord_CountIndex` (0x020A1C9C),
  `FishRecord_FlagIndex` (0x020A1F14), `FishRecord_AreaBitIndex` (0x020A1F80).

## GameData+0x7420 (Unk7420)

`Rucksack_GetLevel` / `Rucksack_SetLevel` (bits 0-1), `Tool7Level_*` (bits 2-8, 0x020BB490..),
`Tool6Level_*` (bits 9-15, 0x020BB540..), `ToolLevel_Get` / `ToolLevel_Set` (0x020BB7AC / 0x020BB87C,
six 3-bit levels of tools 0..5), `Pedometer_*` steps, `ToolExp_Get` / `ToolExp_Add` / `ToolExp_Set`
(0x020BB710 / 0x020BB72C / 0x020BB758, u16 experience per tool). Bytes +0x7422 / +0x7423 are the water
left in the watering can (+0x7422 for can levels 0..4, +0x7423 for higher ones; `WateringCan_Fill`,
`ToolAction_Water`). Their getters are still called `Pedometer_GetUnk2` / `Pedometer_GetUnk3`; they are
shown in the item texts of ids 4/0xA/0x10/0x16/0x1C and 0x28/0x2E.

## Save game (src/save_game_020b5ca8.cpp)

2-Mbit flash. Header (16 bytes) at 0: `used[2]`, `slotCrc[2]` (CRC16 of each slot), magic 0x424B
"KB", CRC16 of bytes 0..7, then one u16 per slot that is set when the slot is written. Slot 0 at 0x200,
slot 1 at 0x8E00, each 0x8C00 bytes. Backup access is
wrapped in a lock (CARD_LockBackup) and only done when the backup type is flash (2).

| function | address | |
|---|---|---|
| `Save_WriteSlot` | 0x020B5CE4 | serialize through the writer stream (vtable `vtbl_SaveWriter`), CRC16, write slot and header |
| `Save_LoadSlot` | 0x020B6380 | read slot, check CRC16, deserialize through the reader stream (`vtbl_SaveReader`) |
| `Save_ReadSlotInfos` | 0x020B67EC | copies the first 0x28 bytes of each valid slot (time, language, names) for the diary's file list |
| `Save_IsSlotEmpty` | 0x020B5CC0 | time 0 and both name strings empty |
| `Save_ReadHeader` | 0x020B6D54 | reads the flash header; returns the read result |
| `SaveWriter_Transfer` / `SaveReader_Transfer` | 0x020B72EC / 0x020B7330 | the stream's `Transfer` slot: copy into / out of the heap buffer at `pos` |
| `Save_ClearStaleSlotFlags` | 0x020B6EA8 | for a slot with `used` = 0 and CRC 0 whose word at +0xC/+0xE is still 1 (a write that did not finish), clears the word and returns 2; called by the title scene |

The stream objects are {vptr, pos, heap buffer}; the buffer is an `IArray<u8>` (vtable
`vtbl_HeapArrayU8`). The diary (`src/diary_0201072c.cpp`) is the save / load screen.
