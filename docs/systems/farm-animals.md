# Farm animals

Cows, sheep, chickens and ducks the player owns: a saved record per animal, a per-kind accessor
class over the record, a map object per animal on the farm/in the buildings, and the barns and
coops that house them. Function names are those of the source (config/eur/arm9/symbols.txt).

## Kinds and entity ids

* Entity ids 0x37..0x52 (28 animals), record `GameData::animals[id - 0x37]` (`AnimalRec`, 0x18
  bytes at GameData+0x5EAC, include/game/GameData.h).
* `AnimalRec::kind`: 0 empty, 1 **Cow**, 2 **Sheep**, 3 **Chicken**, 4 **Duck** (English kind
  names: string table s_AnimalListKindNames_EN; animal list menu, src/unk/unk_02037620.cpp).
* Condition (`unk0_8`, 0..5): strings s_AnimalListHealthTexts_EN = 0 Healthy, 1 Unhappy, 2 Sick,
  3 Passed (Illness), 4 Passed (Old Age); 5 = gone (set by `Animal_LeaveMap`, skipped by the list).

## AnimalRec fields (as far as proven)

| field | meaning | evidence |
|---|---|---|
| `growthDays` (5 bits) | growth days, +1 per fed day (max 31) | `Animal_IncGrowthDays` only after `Animal_IsFed`; stage thresholds 7/14/21 |
| `unk0_8` | condition (above) | status strings |
| `unk0_11` (0..1000) | days lived | +1 per new day; old-age death chance > 600/660/720 days (cow) |
| `unk0_21` (0..1000) | affection | script opcode 0x8A; list menu bar /1000; egg size 400/800 |
| `unk0_31` | fed today | grazing (6000 ticks outside) / barn trough; list menu icon |
| `unk4_3` (0..6) | days unhappy | roll table s_Cow_FallsIllChance[days] for falling sick |
| `unk4_6` (0..4) | days sick | roll table s_Cow_DiesIllChance[days] for dying |
| `productVariant` | product variant | copied into the variant of milk/wool/egg items |
| `unk6_1` | petted today | +1 affection and heart icon; missing it costs 2 affection |
| `unkE` | outdoor time today | ticks on map 1 (farm); 4500 rain, 6000 grazing, 7500 sun |
| `birthDay` | day stamp year*120+season*30+day | `Animal_SetBirthday` |
| `a.flag1` (cow/sheep) | brushed today | can-brush checks, +1 affection |
| `a.flag2` (cow/sheep) | pregnant | contest text "A pregnant sheep cannot enter." |
| `a.value` (cow/sheep, 0..21) | pregnancy days | birth at 21 (`FarmAnimal_ListGiveBirth`) |
| `a.k1.flag2` (cow) | milked today | can-milk check |
| `a.k2.mask` (sheep) | shorn patches (6 bits) | each regrows after 8 days; 0 = unshorn ("A shorn sheep cannot enter.") |
| `b.flag0`, `b.values[3]` (birds) | egg laid, at map/x/y | `FarmAnimal_ListPickUpEgg` |

Still unknown: `unk4_0` (behaviour mode, 2 = follows a call, 4 after `MakePregnant`), `unk6_0`
(a third daily care flag, "care 1" of the sprites), `unk6_2`, `listStats[4]` (numbers shown with icons
in the list menu), `unkB_0`, `unkB_1` (animal not on the farm: skipped by the daily update and
the drawing; brought back by `Animal_LeaveMap`), `a.flag0` (once-a-day bonus when a cow comes to
the player's call), `a.k1.unk0` (2 bits set when a cow is bought/born).

## Growth stage (vfunc0C)

`Animal_CowGetStage` (0x0209E904): growth >= 21 adult (0, or 3 when pregnant), >= 14 young (1),
else 2. `Animal_SheepGetStage` (0x0209E968): >= 14 adult/pregnant, else 2.
`Animal_BirdGetStage` (0x0209E9C4): >= 7 adult, else 2 (chick). Birds lay from 10 growth days
(`Animal_BirdCanLay`, 0x0209F28C).

## Accessor classes (src/animal_0209e580.cpp, include/game/AnimalRef.h)

`AnimalRef_Init(&obj, id)` (0x0209E764) builds `{vptr vtbl_AnimalRef, {class vptr, id}}` on the
stack; the inner vtable depends on the kind (cow vtbl_AnimalCow, sheep vtbl_AnimalSheep, chicken
vtbl_AnimalChicken, duck vtbl_AnimalDuck, empty vtbl_AnimalNone). Slots (offsets as in AnimalRef.h):

* 0x0C stage, 0x10/0x70 condition, 0x14/0x18 pregnant, 0x1C/0x20 birthday, 0x24/0x28 affection,
  0x44/0x74 fed, 0x54 product item, 0x58/0x6C product variant, 0x80/0x84 outdoor time,
  0x88/0x8C petted, 0x90/0x94 milked (cow), 0xA0/0xA4 brushed, 0xA8/0xAC days lived,
  0xB0 growth day, 0xB4/0xB8 unhappy days, 0xBC/0xC0 sick days, 0xC4/0xC8 pregnancy days,
  0xD4 wool regrowth (sheep), 0x34/0x38 sheep unshorn / fully shorn, 0x3C/0x68 egg laid,
  0x5C/0x60/0x64/0xEC egg position, 0xE8 can lay, 0xF8 leave a map.
* Products (slot 0x54): `Animal_CowGetMilk` (Milk S/M/L 0x16F..0x171), `Animal_SheepGetWool`
  (Wool S/M/L 0x2E..0x30), `Animal_ChickenGetEgg` (0x172..0x174) and `Animal_DuckGetEgg`
  (0x176..0x178) by affection >= 400 / 800. Item names from the comments of `Item_ToGiftRow`.
* `Animal_Count` / `Animal_FindNext` (existing names) filter by kind, stage and condition.

Class tree of the accessors (one 0x10C-byte vtable each, ROM data): `AnimalData` (abstract,
vtbl_AnimalData) -> `AnimalNone` (kind 0, vtbl_AnimalNone: getters return -1 / 0, setters are empty,
`AnimalNone_IsEmpty` = 1) and `AnimalCommon` (vtable 0x0218971C: the record accessors and the default
stubs `AnimalCommon_*` for features a kind lacks) -> `AnimalLivestock` (vtable 0x02189608) -> `AnimalCow`
(vtbl_AnimalCow) / `AnimalSheep` (vtbl_AnimalSheep); `AnimalCommon` -> `AnimalPoultry` (vtable 0x021892CC) ->
`AnimalChicken` (vtbl_AnimalChicken) / `AnimalDuck` (vtbl_AnimalDuck). Slot 2 (0x08) is IsEmpty
(`Animal_IsEmpty` returns 0 for the four real kinds). Some return-0 stubs were emitted in other TUs
(`AnimalCommon_SheepIsUnshorn` in contest_entry_0205c660.cpp, `AnimalCommon_IsPregnant` /
`_SheepIsFullyShorn` in console_state_020832dc.cpp, `AnimalNone_SetAffection` in console_game_02085714.cpp).

## Animals on the map (src/unk/unk_020c32bc.cpp, FarmAnimal*.h)

* `FarmAnimalList` (scene + 0x35C8): 28 objects of 0xCC bytes; `FarmAnimal_ListInit`
  (0x020C704C), `FarmAnimal_ListGet` (0x020C9C28, 35 call sites) / `FarmAnimal_ListAt` (0x020C9C18),
  `FarmAnimal_ListConstruct` (0x020C9A9C) builds the per-kind class: `FarmAnimal_CowInit`
  0x020C9E34, `FarmAnimal_SheepInit` 0x020CD610, `FarmAnimal_ChickenInit` 0x020D11A8,
  `FarmAnimal_DuckInit` 0x020D3948.
* Broadcasts: `FarmAnimal_ListUpdate` / `ListAnimate` / `ListDraw` (Entity slots 0x08/0x0C/0x10),
  `FarmAnimal_ListNewDay` (0x020C720C, slot 0x24: e.g. `FarmAnimal_CowNewDay` 0x020CB25C,
  `FarmAnimal_ChickenNewDay` 0x020D1F68), `FarmAnimal_ListSkipNight` (slot 0x34).
* Player actions (player_020fe49c.cpp): `ListFindFacing` (0x020C7330) and per action a
  `ListCanXFacing` / `ListCanXAt` check plus the action: milk (slots 0x3C/0x54), shear (0x40/0x90),
  brush (0x44/0x5C), pet (0x28), eggs (`ListFindEggFacing`, `ListPickUpEgg`).
* Script natives (script_native_game.cpp): add (`ListAddBorn` 0x020C9574), remove
  (`ListRemove` 0x020C9928), births (`ListHasBirthDue`, `ListGiveBirth`), cure, pregnancy.
  Shops: `ListFindBarnPlace` / `ListFindCoopPlace` (4 animals per building) and `ListBuy`
  (0x020C9750).
* Harvest Sprite care and harvesting: `FarmAnimal_GetCareNeeded`, `ListFindNeedingCare`,
  `ListGiveCare`, `GetHarvestMap`, `ListFindHarvest`, `ListHarvest` (search over maps 1,
  0x41..0x47, 0x37).
* Direction helpers `Map_ChooseStepDir` / `Map_ChooseStepDirOtherAxis` / `Map_ChooseStepDirNoBlock3x`
  (0x020C32BC / 0x020C473C / 0x020C5BC4, also used by pets, mine creatures and entity 0xAF: step
  direction 0-3 towards a target around blocked tiles); `MapSprite_GetBaseY` (0x020CB018).
* Virtual slots (per class `FarmAnimal_Base*` = empty base, `FarmAnimal_Cow*`,
  `_Sheep*`, `_Chicken*`, `_Duck*`, list broadcast `FarmAnimal_List*`): 08 Update, 0C Animate,
  10 Draw, 1C ResetRecord, 20 LoadGfx, 24 NewDay, 28 Pet, 2C Drop (birds: put down by the player,
  `Player_GetCarriedEntity` = GameData+0x24), 30 ReturnToFarm (birds, on a new day), 34 SkipNight,
  38 HoldStill (tool 9 used on it), 3C/40/44 CanMilk/CanShear/CanBrush, 48 CanPickUp, 4C
  MakePregnant, 50 Cure, 54 Milk, 58 Nop58 (empty in every class), 5C Brush, 60 SetCare1
  (AnimalRec::unk6_0, from ConsoleGameD), 64 Bump (player walks into a cow/sheep), 68/6C HearBell /
  HearBellAt (tool 10, plain or at a touched tile), 70 HitByTool, 74 Attacked (by entity 0xAF `Prowler_*`, src/unk/unk_0211f640.cpp: appears at 20:00, chases healthy animals on the farm, can be driven off with tools or by pet 0x35; it
  also upsets animals left out: `FarmAnimal_ListUpsetOnFarm`), 78 SendTo / 7C Select (bottom-screen
  touch: `FarmAnimal_ListSelectAt`, `ListSendSelected`), 80 SetGrowth, 84/88 Get/SetFlag82 (unknown
  per-object flag, list unkC = any set), 8C SetPlayerRiding, 90 ShearPatch, 94 Harvest (sprites).

## Barns and coops (src/barn_020a61a4.cpp, `FarmBuildingRec` in map.h)

Records GameData+0x6170 for the maps 0x41..0x47: type 1 barn (6x6), 2 coop (5x6), 0xFF none.
Barn: `animal` = the animal assigned to it (`Barn_AssignAnimal`; a pregnant animal moves there,
released at birth). Coop: an incubating egg (`Barn_StartIncubation`, `days` 0..3, 3 = hatch,
`Barn_GetHatchKind`). Five (barn) / four (coop) trough slots in byte 0 bits 1..5
(`Barn_GetTroughSlotAt`, `Barn_FillTrough` uses stock 3 fodder / 4 chicken feed).
`Barn_DailyUpdate` (0x020A66B0) feeds one animal per filled trough, advances incubation and
rolls storm damage.

## Farm buildings and stock (src/farm_building_020a5184.cpp)

* Buildings 3..15, `GameData::unk61EC[id - 3]` (flag = built, `unk0_4` = under construction):
  `Building_Place`, `Building_Finish`, `Building_Destroy`, `Building_ClearSite`,
  `Building_FindAt`, `Building_DailyDamage`, `Building_RestoreMapLinks`.
* House: `Building_GetHouseLevel` (0x020A6044, GameData+0x7808, picks map 0x4A..0x4C for 0x30),
  furniture and machines `House_HasFurniture` (0x020A5FC0, 69 call sites) / `House_SetFurniture`: 0 tool box, 1 beauty
  box, 2 coffee table, 3 television, 4 DVD player, 5 clock, 6 socks, 7 shelves, 8 refrigerator, 9 kitchen, 10 pot,
  11 mixer, 12 frying pan, 13 steamer, 14 oven, 15 big bed, 17 mayonnaise, 18 cheese, 19 yogurt, 20 yarn, 21 seed,
  22 canned food maker. Sources: the shop goods and the TV shopping texts; 6 is only used by the scripts, its name is
  a guess.
* Basement: `Basement_CountRooms` (buildings 12..14), `Basement_GetSeasonStone` (0x020A60F0: item 0x182 + season
  that lies in the room, -1 none; without one it is always winter there, `Field_*` in src/field_020b0514.cpp).
* Stock counters `GameData::stock[0..7]` (0..999): 0 lumber, 1 stone, 2 golden lumber, 3 fodder, 4 bird feed,
  5..7 large, middle, small fish; `Building_ToStockKind` (0x020A6264) gives the kind a building keeps:
  `Building_GetStock` (0x020A6188), `Building_SetStock`, `Building_AddStock` (0x020A61A4),
  `Building_SubStock`.

## Touch effects (src/touch_fx_0209864c.cpp, cartridge_020986f8.cpp)

Sprite effects of the console-game screens (`TouchAnimalFx.h`): `TouchFx_SpritesInit/Reset/Update`,
`TouchFx_Particles*`, `TouchFx_Rising*`. Not farm-animal logic.

## Notes

* `AnimalData::vfunc54` (product item): cows use the argument (>= 4000/7000/12000) and sheep the argument
  (>= 1/3/5); chickens and ducks ignore it and go by affection (`unk0_21`).
