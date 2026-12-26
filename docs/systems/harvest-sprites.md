# Harvest Sprites (helper elves)

The sprites the player rescues and hires to work on the farm. They're not the same as the
*graphics* sprites (SpriteGfx.h, UiSprite.h, MapSprite), so the names use the prefixes
`HSprite_` (records, screens), `SpriteRef_` (record accessor) and `SpriteWork_` (the workers).
Function names are those of the source (config/eur/arm9/symbols.txt).

## Entities and records

* Worker sprites: entity ids 0x53..0xA6 (84 = 7 teams of 12; team t = ids 0x53 + 12t ..),
  records `SpriteRec` (0xC bytes) at GameData+0x5A54 (include/game/SpriteStatus.h).
* Ids 0xA7..0xAE: 8 more entities with 4-byte records `StatusRecB` at GameData+0x5E44, read by
  the same accessor. The sprite list (src/unk/unk_02034f48.cpp) counts 0x53..0xAE with the
  "rescued" slot set (92) plus event flags 0xAD..0xB5 (9) = 101 sprites.
* `SpriteRec` fields as far as proven:
  * `rescued` (bit 0) - `HSprite_IsRescued` (0x020A0520); set by `SpriteWork_WorkerRescue`.
  * `value2` - **friendship** 0..255 (`HSprite_GetFriendship` 0x020A0458): script opcodes
    0x87/0x88/0x89 use it where villagers use `NpcRef::Get/Add/SetFriendship`; drops by 1
    (10 % per day) after two days without `bit3`/`bit4` (`SpriteWork_WorkerNewDay`).
  * `value3` - **experience** 0..255 (`HSprite_GetExperience` 0x020A04BC): +1 by chance after
    work (`SpriteWork_WorkerGainExperience` 0x020DBA0C), gives the work level `SpriteWorker::level` 0..4
    (`SpriteWork_WorkerUpdateLevel`, steps of 50), and the team price grows with the team total.
  * `team` 0..6, `workState` (0, 5, 0xA..0x12; on map 0x2D the home spot), countdowns
    `unk4/unk6/unk8` from per-team/level tables (`s_SpriteWork_RestFrames`, `s_SpriteWork_WorkFrames`,
    `s_SpriteWork_OffscreenFrames`). `bit3` = talked to today (script command 0x8E `mark_talked`),
    `bit4` = given something today (0x95 `mark_given`, which sets both).

## Accessor (src/harvest_sprite_020a0344.cpp)

`SpriteRef_Init(&ref, id)` (0x020A0370) builds `{vptr vtbl_SpriteRef, {class vptr, id}}`;
`HSprite_IsWorkerId` (0x020A0344) picks the class: worker records (vtable vtbl_HSpriteStatusA) or
the 0xA7..0xAE records (vtbl_HSpriteStatusB, `HSprite_Extra*`). Slots: 2/3 friendship, 4/5
experience, 6/7 set rescued (+ bit3/bit4), 8 rescued, 9 bit3, 10 bit4.

The accessor's inner classes: `HSpriteStatus` (base, vtbl_HSpriteStatus, empty default setters
`HSpriteStatus_Default*`), `HSpriteStatusA` (workers 0x53..0xA6, vtbl_HSpriteStatusA) and `HSpriteStatusB`
(0xA7..0xAE, vtbl_HSpriteStatusB). Slot 7 is SetRescued (`HSprite_SetRescued` / `HSprite_ExtraSetRescued`);
script native 0xDF rescues 0xA7..0xAE through it.


## Hiring (GameData+0x5A34, `SpriteJob` in SpriteWork.h)

* `SpriteWork_HireTeam` (0x020D9128) pays `SpriteWork_GetTeamPrice` (0x020D9644) medals per
  day: price row by the team's total experience (`SpriteWork_SumTeamExperience`), discount
  30 % / 60 % by average friendship (`SpriteWork_AvgTeamFriendship`). A second hire is queued
  (`nextTeam`). `SpriteWork_CancelHire` refunds the remaining days.
* `SpriteWork_NewDay` (0x020D7944): days--, refund when no sprite of the team worked (`bit2`),
  the queued hire starts, every worker gets `SpriteWork_WorkerNewDay`, and the job is active
  unless the weather is 3/4 or there is a festival.
* Team jobs (from the callees; `SpriteWork_WorkerWork` dispatches by team): 0 animal products +
  troughs (`SpriteWork_WorkerJobProducts`), 1 debris (`JobDebris`), 2 animal care (`JobAnimalCare`),
  3 crop harvest (`JobHarvest`), 4 fishing (`JobFish`), 5 stays home and restores the player's
  stamina (and lowers fatigue) by a percentage of the team experience (`SpriteWork_RestoreStamina`
  0x020D89BC, script command 0xDD `restore_sprites`), 6 watering (`JobWater`). Teams 0 / 2 switch to
  harvest / watering in phase 1 (`SpriteWork_WorkerSetPhase`). Each job also has an `Offscreen*` variant (worker not on a shown
  map) and an `Instant*` variant (`SpriteWork_DoWorkHours`: hours of work done at once on a new day
  or by script). Products go through `Shipment_ShipItem` (0x020B7370).
* Animal care by sprites goes through the farm-animal list: `FarmAnimal_ListFindNeedingCare`,
  `FarmAnimal_ListGiveCare`, `FarmAnimal_ListFindHarvest`, `FarmAnimal_ListHarvest`
  (docs/systems/farm-animals.md); barns are entered with `Barn_GetInsidePos` / `Barn_GetDoorPos`.

## Workers on the map (src/sprite_work_020d7904.cpp, sprite_work_020d6bd8.cpp)

* `SpriteWorkMgr` (scene + 0x3314): `SpriteWork_Init` (0x020D6BD8) builds 84 static
  `SpriteWorker` objects with `SpriteWork_WorkerInit` (0x020D9804, 84 call sites; the file comment
  plans the mangled names `_ZN12SpriteWorkerC1Ei` / `D1Ev` / `D0Ev` for 0x020D9804/9824/9838).
* Frame hooks: `SpriteWork_Update` (0x020D8744), `SpriteWork_Animate`, `SpriteWork_Draw`,
  `SpriteWork_Pause` / `SpriteWork_Resume`.
* Placement: `SpriteWork_WorkerStartJob`, `SpriteWork_WorkerJoinJob`, `SpriteWork_WorkerMoveToMap`,
  `SpriteWork_JobNextMap` (next picked map), `SpriteWork_WorkerGoHome` /
  `SpriteWork_SendIdleHome` (home spots on map 0x2D).
* Rescue: `SpriteWork_RescueSprite` (0x020D9044) -> `SpriteWork_WorkerRescue`;
  `SpriteWork_CountRescued`.

## Screens (game/SpriteHelpers.h)

`HSprite_TeamScreen*` (teams, `HSprite_TeamScreenInit` 0x02060F7C), `HSprite_RulesScreen*` ("Helpers'
Rules", `HSprite_RulesScreenInit` 0x02062D94), `HSprite_DaysScreen*` (hire for 1/3/7 days,
`HSprite_DaysScreenInit` 0x02063D58; `SpriteWork_ClearPickedMaps` 0x02065ED4). The map-picking screen is
`SpriteMapScreen_Init` (0x02065F40, src/wholemap_02065f40.cpp; maps-entities.md).
`HSprite_GiveScreen*` (states 0x54..0x5A, one per team, `HSprite_GiveScreenInit` 0x02020820,
src/sprite_give_02020820.cpp):
the rescued members of the team with friendship / experience gauges; gives n of the held item
(GameData::item1C) to the chosen sprite through script 0x1FD(entity, n). The Harvest Sprite Station
(TV, states 0x32..0x40) is described in scenes-ui.md.

Team, rules and map screens share the talk-screen bases (slot 4 DrawMain, 5 Load, 6 PostVBlank);
`SpriteMapScreen_PostCountText` puts the crop / harvestable / debris count into text slot 0.


## Globals

* g_SpriteWork_WorkerJobWater_0: work-slot/target index shared by the workers (reset by `SpriteWork_Reset`).
* data_0218b28c: SpriteWorker vtable.
