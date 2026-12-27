# The player

The boy is field entity 0 (`class Player : MovingEntity`, 0x6C4 bytes), one instance at FieldScene+0x5C4. He walks,
runs and rides entity 0x34 (the rideable pet), uses the equipped tool, holds an item over his head or carries an
entity (pets 0x35/0x36, chickens and ducks of the farm animals 0x37..0x52), throws it, picks things up, carries a
30-item basket, reacts to low stamina / high fatigue, talks to entities and triggers event scripts.

Sources: `include/game/Player.h` (all types below), `include/game/human_npc.h` (the base class),
`src/player_020fe49c.cpp` (core: construction, update, animation, actions), `src/player_0210e904.cpp` (sub-objects,
accessory, arrival events), `src/player_0210e8b4.cpp`, `src/player_02113418.cpp`, `src/player_talk_02113214.cpp`,
`src/player_mine_02113dd0.cpp`, `src/player_events_02114130.cpp` (event checks, palettes, letters). Graphics:
`/chara/boy.bin` (`src/boy_02127784.cpp`). Function names are those of the source (config/eur/arm9/symbols.txt).

## Types (Player.h)

| type | size | notes |
| --- | --- | --- |
| `Player` | 0x6C4 | vtable `vtbl_Player` = {D1, D0, update, animate, draw, MovingEntity_ShowIcon (0x020EAB14), MovingEntity_HideIcon (0x020EAC20)} |
| `PlayerData` | 0x20 | GameData+0x0C (`Player::data`, +0x1DC): stamina 0x01 / maxStamina 0x02, fatigue 0x03 / maxFatigue 0x1D, money 0x04, `item18` 0x0C = equipped tool, `held` 0x10 = item in hand (-1 none), `accessory` 0x14, `unk18` 0x18 = carried entity id (-1 none), set-flags 0x1C |
| `PlayerItemIcon` | 0x28 | Player+0x70: icon of the equipped tool |
| `PlayerHeldItem` | 0x58 | Player+0x98: held item icon (`OamSprite`), bobbing (`CarryBob`), splash sprite at +0x28 |
| `PlayerCarry` | 0x18 | Player+0xF0: carried entity, bobbing, height speed +0x14 |
| `Player108` | 0xCC | Player+0x108: the basket (item 0x188): sprite, copy of `GameData::items0B3C` (30 items), `GameDataFBC` (count/map/mine floor/x/y) |
| `Player340` | 0x30 | Player+0x340: the ball (item 0x187), its place is stored in `GameData::unk8E40`; pet 0x35 runs after it when it is thrown nearby |
| `MapSprite[16]` | | Player+0x370: effect sprites (footprints in snow / on attribute-8 cells) |

Important fields: `action` 0x645 (current action), `unk646` next action (0x22 = none), `prevAction` previous action,
`loadedAnim` next boy.bin animation (0x4C = none), `animSet` (Entity) current animation, `unk654` anim flag,
`lastStamina` 0x644 / `lastFatigue` 0x640, `pending32B` / `pending32E..334` event checks, `litterPenaltyDue` litter
flag, `sm` 0x20C (field StateMachine; `StateMachine_Post(sm, 0xB)` = items changed; only the rucksack screen reacts to
it and redraws its slots).

Actions seen in the code (guesses where marked): 0 free, 1 holding an item, 4 waiting for the current animation to
end, then the queued action follows (reactions, equip change, eating, ...), 0xC picking up (anim 0x20), 0xD throwing
the held item, basket or entity, also into the shipping bin (anim 0x2B), 0xF shipping everything in the basket (anim
5), 0x12 riding (anims 0x12..0x14), 0x1D / 0x1E wait for a fade (0x1D, set by a map change from a script, then goes to
0 or 1), 0x1F knocked back / collapsed. Animations: 0 stand, 1 walk, 2 run, 0x22/0x24 carry run/walk, 0x23 carry
stand, 0x13 ride stand.

## Key functions

Lifetime and per-frame (`src/player_020fe49c.cpp`):
- `Player_Init` (0x020FE49C), `Player_Destroy` (0x020FE688), `Player_Delete` (0x020FE6C0).
- `Player_Reset` (0x020FE700): when the field scene is built and after loading a diary, not on a normal map
  change (that calls `Player_ApplyItemChanges`); re-inits the sub-objects except the tool icon, accessory, tool animations.
- `Player_Update` (0x020FEB68, vfunc08): input and actions. `Player_Animate` (0x020FE9D4, vfunc0C)
  calls `Player_UpdateAction` (0x02107408, the animation-driven action step: mount/dismount, lifts, throws,
  arrival events). `Player_Draw` (0x02108E30, vfunc10).
- `Player_OnNewDay` (0x02106C0C): called by FieldScene_OnNewDay (0x021185B4) (day rollover); with fatigue >= 50 the clock
  is moved to 8:00 and the extra hours restore stamina and lower fatigue.
- `Player_SetAnim(dir, anim, flag)` (0x021072E4, 262 call sites), `Player_SetAction` (0x021090F0, returns
  the old one), `Player_SetNextAction` (0x02109100), `Player_SetPrevAction` (0x0210910C).
- Position: `Player_SetPixelPos` (0x02109118), `Player_SyncEntityPos` (0x0210C320), `Player_SyncEntityMap`
  (0x0210C340), `Player_CenterCamera` (0x021090D4), `Player_PosToCell` (0x02106BCC, x >> 11).
- Movement: `Player_UpdateWalk` (0x0210A4A4) and `Player_UpdateRun` (0x0210AC3C): d-pad turning, footstep
  SE 0xAA every 0x18 / 0x10 frames, footprints, `Player_CheckStepMilestone` (0x02113CD8, scripts
  0x314..0x319 at 10^4..10^9 steps).
- Riding: `Player_GetHorseSide` (0x02109EAC), `Player_MountHorse` (0x0210A004), `Player_DismountHorse`
  (0x0210A1D0). Entity 0x34 is the ridden pet (pet code: pet state 4 "while 0x34 is ridden"); "horse"
  is from the game, not from the code.

Stamina and fatigue:
- `Player_AddStaminaByKind` (0x02109138), `Player_CheckStaminaLevel` (0x02109188, queues anims
  0x3F..0x42), `Player_AddFatigueByKind` (0x02109278), `Player_CheckFatigueLevel` (0x02109294, collapse
  script 0x270 at the maximum, anims 0x44/0x45).
- `Player_OnToolUse` (0x021093AC): tool use counters, `Stamina_UseTool`, items 0xC7..0xE2
  used up (count `unk3`), extra fatigue in bad weather outside (`Weather_GetToday` (0x020BC488) >= 1),
  after 22:00 and before 6:00.
- `Player_Sleep` (0x0210EC14), `Player_CheckCreatureHit` (0x0210E904, creatures 0xB3..0xC2).
- `Player_ApplyAccessory` (0x0211033C): accessory 0x134 sets maxStamina, 0x135 maxFatigue (70..250 by
  variant), 0x130..0x132 / 0x136 other modifiers.

Holding, carrying and throwing:
- Held item: `Player_InitHeldItem` (0x0210EF40), `Player_HoldItem` (0x0210EFC4, 54 call sites),
  `Player_ShowHeldItemAt` (0x0210F084), `Player_BobHeldItem` (0x0210F144), `Player_MoveHeldTo`
  (0x0210D2CC), `Player_RefreshHeldAtPos` (0x0210C35C), `Player_GetHoldState` (0x0210D488: 1 entity,
  0 item, -1 nothing).
- Carried entity: `Player_InitCarry` (0x0210F234), `Player_StartCarry` (0x0210F260),
  `Player_PlaceCarriedAt` (0x0210F298), `Player_BobCarried` (0x0210F308), `Player_ReleaseCarriedPet`
  (0x02113418).
- Pick up: `Player_TryPickUp` (0x0210CAF8), `Player_PickUpFrontTileItem` (0x0210B61C), `Player_PickUpTileItem`
  (0x0210B7E8), then `Player_LiftHeldItem` (0x0210CF28) / `Player_LiftCarriedEntity` (0x0210D140) fly the object up to
  the head (SE 0xA5).
- Throw: `Player_CanThrowHeldItem` (0x0210B99C), `Player_ThrowHeldItem` (0x0210D4C0, SE 0xA7),
  `Player_ResolveThrowTarget` (0x0210C148), `Player_FinishThrow` (0x02115048), `Player_ThrowCarriedEntity`
  (0x0210E368). `Player_StartPutDown` (0x0210ED60) starts shipping the held item or the basket's contents, at the
  shipping bin (map area 0x1CF) or at the horse; it refuses items without a price.
- `Player_ApplyLitterPenalty` (0x02113590): `litterPenaltyDue` is cleared when a throw starts and set once the item
  has landed on the ground and blinked away; a valid target (basket, maker, accepting tile...) clears it again. If it
  is still set at `Player_FinishThrow`, the penalty depends on the map: outside (maps 0, 2..9) every villager loses
  friendship -1 and affection -200 (a few are skipped); inside a house its residents lose friendship -5 (some also
  affection -500); on maps 0x2D/0x2E the entities 0x53..0xAE lose 5 (accessory 0x133: +5 / -6 / -7 / -10 by variant).
  Game counter 0 counts up (scripts 0x344.. at 10, 100, ...). "Litter" is an interpretation of this code.

Basket (Player108, item 0x188; "basket" = 30-item container that is carried and put down, game term):
`Player_InitBasket` (0x0210F3F8), `Player_IsBasketInReach` (0x0210F530), `Player_PickUpBasket`
(0x0210F6AC), `Player_PutBasketAt` (0x0210F6E4), `Player_IsBasketInFront` (0x0210F774),
`Player_BasketAddItem` (0x0210F888), `Player_BasketHasRoom` (0x0210F91C), `Player_StartBasketBounce`
(0x0210F93C), `Player_UpdateBasket` (0x0210F984), `Player_EmptyBasket` (0x0210FCA4).
The functions of the ball (`unk8E40`) are `Player340_InitSprite` (0x0210FCF0), `Player340_PutDown`
(0x0210FD6C), `Player340_Draw` (0x0210FF8C) and `Player340_IsInReach` (0x02110074).

Graphics:
- `Player_LoadAnimPalette` (0x02114EF4), `Player_LoadItemPalette` (0x02114F30, OBJ palette slot 5),
  `Player_LoadItemGfx` (0x02114F80, tiles 0x107), `Player_LoadHeldItemGfxSub` (0x02114FF0),
  `Player_LoadToolPalette` (0x0210B37C), `Player_LoadAnimItemPalette` (0x0210B3A0),
  `Player_LoadToolAnims` (0x021106D4, boy.bin animation slots of the equipped tool),
  `Player_ShowToolIcon` (0x0210EED4).
- Effects: `Player_InitEffects` (0x021101B0), `Player_SpawnEffect` (0x0211021C), `Player_UpdateEffects`
  (0x0211029C), `Player_DrawEffects` (0x021102E4).

Interaction and events:
- `Player_IsFacingEntity` (0x02109A5C), `Player_FindTalkTarget` (0x02109BC4) ->
  `Player_GetTalkScript` (0x02113214), `Player_IsEntityNearTile` (0x02109E10),
  `Player_IsFacingMapMarker` (0x0210B890).
- `Player_RunScript` (0x021131DC), `Player_RunArrivalEvent` (0x02110888: script per map left and destination; going
  from map 7 to 0x39 and from 14 to 0xF is counted once a day, and at 30, 60, 90, 120 and 150 visits entity 0xE / 7
  gains 2500 affection), `Mine_RunFloorEvent` (0x02113DD0: mine floor scripts 0x328..).
- `PlayerEvent_CheckPending` (0x02114B1C) dispatches the `pending32B` / `pending32E..334` flags to
  `PlayerEvent_CheckCounterEvents` (0x02114130), `PlayerEvent_CheckToolLevelEvents`
  (0x02114738), `PlayerEvent_CheckFishingEvents` (0x02114980), `PlayerEvent_CheckAllWonderfuls`
  (0x02114A70, items 0x22..0x2A) and `PlayerEvent_CheckCounter10` (0x021148DC).
- Letters (`Letter_CheckDaily` 0x02115174, `Letter_Deliver` 0x02117020, `Letter_Receive` 0x02117058, `Letter_CountNew`
  0x021170A8, `Newspaper_CountNew` 0x02117100): flag 0x364+id = new letter, 0x4DB+id = read, 0x654+n = new newspaper;
  the two `CountNew` functions return 0 unless the language is 0 (Japanese). `PlayerEvent_InitLetters` (0x0211512C,
  from `GameFlags_Init`). Some of the letter conditions are helpers at 0x02116B3C..0x02116FB8:
  `Letter_AreNineFlagsClear`, `Shipment_*`, `Building_AreAllBuilt` / `Building_AreAllInState`,
  `PlayerEvent_HasBarnAndCoop` (0x02116F5C) and `HSprite_IsTeamExperienceMax`.

Fatigue mirrors stamina on GameData::unkF (maximum unk29): `Fatigue_AddByKind`, `Fatigue_AddFood`
(Item_GetFatigueById), `Fatigue_Add`, `Fatigue_AccessoryDelta` (accessory 0x138). Player title: game variable 0xC0
holds title points; `PlayerTitle_LevelOf` gives a level 0..40, `PlayerTitle_GetLevel` the current one, which selects
cons_msg 0/0xB + 0x196 (levels 0..19 are only numbers there, the words "Learner Lv" and "Apprentice Lv" are in the
code; 20 "Soldier" .. 39 "Deity", 40 "Supreme Deity"), formatted by `PlayerTitle_Format` / `PlayerTitle_FormatLines`
(player record page).

## Globals

- `g_GameData` (0x021C0E20) (GameData): `PlayerData` at +0x0C, basket items `items0B3C`, `unkFBC`, `unk8E40`.
- `g_Player_Reset_0` (0x64 bytes, `PlayerBss`): the file's .bss = the functions' local
  statics (counters, lift/flight start and target positions), each offset used by one function;
  Update/Mount/Dismount/UpdateWalk/UpdateRun/LiftHeldItem/LiftCarriedEntity/ThrowHeldItem/ThrowCarriedEntity
  define theirs as `static` (docs/idioms/globals_data.md [PD]).
- `g_KeysHeld` / `g_KeysPressed`: pad held / pressed bits used by the walk/run handlers.
- `vtbl_Player`: Player vtable. `g_SpriteMgr`: OAM manager used for drawing.
