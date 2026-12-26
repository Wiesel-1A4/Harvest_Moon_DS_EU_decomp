# Scenes, the state machine, menus and UI

## Scenes (game/Scene.h, src/main.cpp, src/scene_manager_020013a0.cpp)

The top level is a **scene**: one object at a time, constructed with placement new into the
SceneManager's 0x3904-byte buffer (`SceneManager_CreateScene` 0x0200147C):

| id | scene | constructor |
|---|---|---|
| 1 | title screen (src/title_0212cb6c.cpp) | `TitleScene_Construct` 0x0212CB6C |
| 2 | the field: the game itself (src/field_scene_02117154.cpp, game/FieldScene.h) | `FieldScene_Construct` 0x02117184 |
| other | empty scene | `new EmptyScene` |

The main loop calls three virtual functions per frame: `SceneManager_Update` (slot 2, before
VBlank), `SceneManager_VBlank` (slot 3, after VBlank: OAM/BG uploads) and
`SceneManager_PostVBlank` (slot 4). `Scene_Change(id)` (0x02001508) destroys the current scene
(its `next` field is returned) and constructs the new one immediately. The SceneManager is a
singleton (`g_SceneManager`).

## The field scene

`FieldScene` (0x3904 bytes) owns the map, the player, NPC list, farm animals, Harvest Sprites,
other entities, the script runner (event scripts, see [scripts-events.md](scripts-events.md)) and
a **StateMachine** for everything that is not walking around (menus, shops, mini games...).
Per frame (FieldScene vfunc08, 0x02117A84): unless paused, if the state machine is busy
(`StateMachine_Update` returns nonzero) the world is frozen; otherwise the player, NPCs, animals,
sprites and other entities update, the clock ticks, then the script runner runs. Afterwards
everything animates and draws through the OAM builder `SpriteMgr` (`g_SpriteMgr`, see below):
main screen = the map, sub screen = the current state (`StateMachine_DrawSub`).
`FieldScene` vfunc0C uploads OAM and calls `StateMachine_VBlank`; vfunc10 calls
`StateMachine_PostVBlank`, which applies a pending state change.

## State machine (game/StateMachine.h, src/state_machine_02001fe4.cpp)

`StateMachine` (0x38 bytes, `StateMachine_Construct` 0x02001FE4) holds the current `State` in a
0xD544-byte buffer. A change of state is requested with message 0xC
(`StateMachine_Message` / `StateMachine_Post`, applied by `StateMachine_PostVBlank`) or done
directly with `StateMachine_ChangeState`; `StateMachine_CreateState` (0x02002400) is the big
switch from state id to constructor. State virtual slots (defaults `State_Default*`):

| slot | dispatcher | meaning |
|---|---|---|
| 2 (0x08) | `StateMachine_Update` | per frame; nonzero = state busy (world frozen) |
| 3 (0x0C) | `StateMachine_DrawSub` | queue sub-screen sprites |
| 4 (0x10) | `StateMachine_DrawMain` | queue main-screen sprites (only in some modes) |
| 5 (0x14) | `StateMachine_VBlank` | VRAM uploads (menus call it "Load") |
| 6 (0x18) | `StateMachine_PostVBlank` | after VBlank; menus apply `nextState` here |
| 7 (0x1C) | `StateMachine_OnNewDay` | called by `FieldScene_OnNewDay` on every day change (default `State_DefaultOnNewDay`) |
| 8, 9 | - | `State_DefaultVfunc20/24` (return 0; some states return their map) |
| 10 (0x28) | - | `OnMessage(StateMsg *)` |

`State_GetReturnState` (0x0201851C) maps a state id to the state that "back" returns to.

State ids (constructors from `StateMachine_CreateState`, as far as known):

| ids | state | constructor / file |
|---|---|---|
| 1 | diary (save / load) | `Diary_Construct` (src/diary_0201072c.cpp) |
| 2 | rucksack screen | RkMenu2::RkMenu2 (0x020272C4) (src/rucksack_02026db8.cpp) |
| 3 | whole map | `WholeMap_Construct` (src/wholemap_0202bb00.cpp) |
| 4 | map area view: the area touched on the whole map (`WholeMap_ChangeState`, arg = the area's map) on the sub screen with NPCs, pets, touch actions (pick up, fishing) | `MapAreaView_Construct` (src/map_area_view_02004070.cpp) |
| 5 | farm assets ("%s Farm Assets") | `FarmAssetsMenu_Construct` |
| 6..8 | farm balance sheet pages | `BalanceGraphMenu_` / `BalanceTotalsMenu_` / `BalanceSheetMenu_Construct` |
| 9..0xC | player, spouse, child records, pet list | `PlayerRecordMenu_`, `SpouseRecordMenu_`, `ChildRecordMenu_`, `PetListMenu_Construct` |
| 0xD..0x12 | farm animal lists (per kind) / one animal | `AnimalListMenu_Construct`, `AnimalRecordMenu_Construct` |
| 0x13 | Harvest Sprites list | `SpriteListMenu_Construct` |
| 0x14..0x19, 0x1A | recipe lists per category, recipe screen | `RecipeListMenu_ConstructAlt`, `RecipeScreen::RecipeScreen` |
| 0x1B..0x1D | buildings, shipment list, item record | `BuildingListMenu_`, `ShipmentListMenu_`, `ItemRecordMenu_Construct` |
| 0x1F..0x22 | fish list, mine lists | `FishListMenu_`, `MineItemsMenu_`, `MineStatsMenu_`, `MineLevelsMenu_Construct` |
| 0x23..0x27 | card lists | `CardListMenu_Construct` |
| 0x28 | collection flag list | `FlagListMenu_Construct` |
| 0x2B | talk (dialogue) window of the script native talk_open | `TalkState_Construct` (game/TalkState.h) |
| 0x2C, 0x2D | blank sub screen fading in from black (0x2C, `Fade_Start(1)`) / white (0x2D, `Fade_Start(2)`) | `BlankScreen_Construct` (src/blank_screen_02006f2c.cpp) |
| 0x2E..0x31 | console mini games (see minigames.md) | src/console_state_020832dc.cpp .. |
| 0x32 | Harvest Sprite Station (pause-menu tab 5): nine channel buttons, see below | `SpriteStation_Construct` (src/sprite_station_02053920.cpp) |
| 0x33 | station "no broadcast" (cons_bg 9, "Pi-----") | `StationOffAir_Construct` (same file) |
| 0x34 | weather forecast (`Weather_GetTomorrow`, cons_msg 3/0) | `WeatherChannel_Construct` (src/weather_channel_0204b2e0.cpp) |
| 0x35 | shopping channel "Harvest Shopping Network 2" (an unowned building / furniture -> GameCounter 0) | `ShoppingChannel_Construct` |
| 0x36 | "Harvest Sprite Information": a returned sprite / a hint for a missing one | `SpriteInfoChannel_Construct` |
| 0x37 | "The Farm King": 120 farming lessons (GameCounter 5) | `FarmKingChannel_Construct` |
| 0x38 | music channel (24 h) -> 0x3D | `MusicChannel_Construct` |
| 0x39 | "Valley News" (date events, festival winners) | `ValleyNews_Construct` |
| 0x3A | drama "Rookie Detective Kanako" (cons_msg group 8, one episode per week) | `DramaState::DramaState` |
| 0x3B | "Tutorial" channel (24 h) -> 0x3E farm lessons / 0x3F animal lessons | `TutorialChannel_Construct` |
| 0x3C | quiz show (35 questions, one per day, prize Relax Tea Leaves) | `QuizChannel_Construct` |
| 0x3D | song player (25 songs, GameFlag 0x2E + i) | `MusicPlayer_Construct` |
| 0x3E, 0x3F | tutorial lesson lists (farm / animals): a row runs its event script | `FarmTutorialMenu_` / `AnimalTutorialMenu_Construct` |
| 0x40 | scripted station program (script native 0x9E; self-playing ScreenGame via natives 0x122 / 0x123) | `ScriptedProgram_Construct` (src/scripted_program_02052ddc.cpp) |
| 0x41 | telephone ("Make a phone call?") | `PhoneMenu_Construct` |
| 0x42..0x4E | shops (see shops-money.md) | src/shop_*.cpp, medal shop 0x4C |
| 0x4F..0x52 | Harvest Sprite screens (team, map, days, rules) | src/sprite_team / wholemap_02065f40 / sprite_days / sprite_rules |
| 0x54..0x5A | Harvest Sprite team list (team id - 0x54: Animal 1, Lumber, Animal 2, Harvest, Fishing, Healing, Watering): give n of the held item to a rescued sprite (script 0x1FD(entity, n)); base id 0x53 | `HSprite_GiveScreenInit` (src/sprite_give_02020820.cpp) |
| 0x5B..0x5E | contest entry | src/contest_entry_0205bf9c.cpp |
| 0x5F | name entry (6 letters, Yes/No, `Entity_SetName`), opened by script native 0x9C | `NameEntry_Construct` (src/name_entry_020191c8.cpp) |
| 0x60..0x64 | storage menus (0x61 tool box, 0x62 shelf, 0x63 refrigerator, 0x64 beauty box) | `StoreMenu61::StoreMenu61` (game/StorageMenu.h) |
| 0x65 | sell menu | src/sell_menu_0206fc2c.cpp |
| 0x66 | credits | `CreditsState::CreditsState` |
| 0x67 | carpenter build placement: scrolls the farm map with the building to place (`ConsObj_LoadFarmBuilding`, cursor of src/unk/unk_020c243c.cpp) | `BuildPlacement_Construct` (src/build_placement_02009f88.cpp) |
| 0x68..0x6A | medal card table, dealer Hops / Tep / Jum (minigames.md) | `CardTable_Construct` (src/card_table_0205457c.cpp) |
| 0x6B | picture from /console/background.bin (index from the StateArg), shown for a time | `BackgroundState_Construct` (src/background_02005454.cpp) |
| 0x6C | calendar (festivals, birthdays, dates) | `CalendarState_Construct` (src/reading_list_020087ac.cpp; slots in src/calendar_020098b8.cpp) |
| 0x6D | birthday entry (new game) | `BirthdayState_Construct` |
| 0x6E..0x70, 0x72, 0x73 | books / letters / newspapers lists | `ReadingList_Construct` (`ReadingList_Collect*`) |
| 0x71 | DVD list (18 categories, entries unlocked by GameFlag 0x47 + n; texts cons_msg group 2) | `DvdList_Construct` (src/dvd_list_0200ed68.cpp) |
| 0x74..0x79 | dish lists | `DishListMenu_Construct` |
| 0x7A | cooking: recipe page (utensil, ingredients; Cook / pick / back) | `CookRecipe_Construct` (src/cook_recipe_020433e0.cpp) |
| 0x7B, 0x7C | cooking: pick up to 8 ingredients from rucksack + refrigerator (free / for a recipe) | `ItemPickScreen::ItemPickScreen`, `RecipeIngredientMenu_Construct` |
| 0x7D | cooking: choose the utensil (owned ones + no tool) | `UtensilMenu_Construct` |
| 0x7E | cooking: "Ready to start cooking?" | `CookConfirm_Construct` |
| 0x7F | cooking: result (match the recipe, dish, record / compare / overwrite the recipe) | `CookResult_Construct` (src/cook_result_020488f0.cpp) |

Ids without a case in `StateMachine_CreateState`: 0x1E, 0x29, 0x2A, 0x53. 0x60 has a case but no storage
of its own: the constructor's switches and `StorageMenu_Accepts` only know 0x61..0x64.

## Harvest Sprite Station (states 0x32..0x40)

Pause-menu tab 5 opens the selector 0x32 (title "Harvest Sprite Station", cons_obj 0x15). Button
i (0..8) is enabled by event flag 0xAD + i and opens channel 0x34 + i (`s_Txt_SpriteStation_Update_0`) with arg
screen = i + 1; before 6:00 buttons 0, 1 and 6 go to 0x33 ("no broadcast"), and in the EU ROM
buttons 2, 3, 5 and 8 (Sprite Info, Farm King, Valley News, Quiz) always go to 0x33 (no time check
at 0x020542F8). `State_GetReturnState` maps 0x33..0x40 back to 0x32.

Every program derives from `StationProgram` (0x1E38 bytes, src/station_program_02053218.cpp,
game/UiScreen.h): picture cons_bg screen - 1 (9 for 0x33), title cell cons_obj 0x16, presenter
`ConsObj_LoadSub(0x17, k)`, texts from cons_msg group 3 blocks 0..6; the close button returns to
0x32, the day change (slot 7, `StationProgram_OnNewDay`) closes the program, and before 6:00 the
base Update switches to 0x33 (except 0x33, 0x38 music and 0x3B tutorial).

Daily counters, from `GameFlags_OnNewDay`: `ShoppingChannel_DailyUpdate` (GameCounter 1/2),
`SpriteInfoChannel_DailyUpdate` (GameCounter 3/4 reset), `FarmKingChannel_DailyUpdate`
(GameCounter 5, when its button is enabled), `DramaChannel_DailyUpdate` (GameCounter 6..12, one per
weekday; groups 4..10 of cons_msg are untranslated Japanese dramas, the EU constructor only uses
group 8). The lesson lists 0x3E / 0x3F run event scripts, which show state 0x40 (screen 8) through
native 0x9E and may run a self-playing console game (`ScriptedProgram_StartGame`, natives 0x122 /
0x123). `TextSlot_SetDate` (0x0204F33C) formats "<season> <day>" per language for text slots.

## Menu building blocks

* `MenuState` (game/MenuState.h, `MenuState_Construct` 0x020185C0): a State with the
  bottom-screen window (`BottomWindow`, 0x1D98 bytes, `BottomWindow_Construct` 0x0202258C) and a
  32 x 24 BG0 screen. The window has modes (0 closed, 1 opening, 2 text message, 3/4 menus;
  game/BottomWindow.h, WindowModeMsg.h): `BottomWindow_ShowText` (0x0202266C),
  `BottomWindow_OpenMode3/4`, `BottomWindow_ChangeMode`, `BottomWindow_IsTextShowing`.
* Window modes (src/bottom_window_0202258c.cpp): 0 closed (`WindowMode0`), 1 opening and 5 closing
  (common base `WindowModeAnim`; mode 1 then `WindowMode1_SwitchToNext`, mode 5 `WindowMode5_Close` -> 0),
  2 text (`WindowMode2_*`; `WindowText_MeasureExpanded` / `WindowText_Expand` expand the 0xFF codes for
  names, text slots and variables), 3 and 4 menus (3 or 2 rows per column, `..._CloseWhenConfirmed`).
  `FieldStateBase_Update / _Draw / _Load / _OnMessage` forward to the window.

* `MenuTabState` (game/MenuTab.h, `MenuTabState_Construct` 0x02026824): pause-menu screens with
  the five tab buttons (switching to states 1 diary, 2 rucksack, 3 whole map, 5 farm assets and 0x32 Harvest Sprite Station).
* List menus (game/ListMenu.h, src/list_menu_02030aec.cpp ..): `ListMenuBase` (up to 7 command
  buttons that switch to other states: `ListMenuBase_AddCommand`; a scrolling `TextWindow`;
  icons `ListMenuBase_AddIcon`), `TextListMenu` (up to 0x260 printf lines:
  `TextListMenu_AddLine`, `TextListMenu_DrawLines`). The record pages of the pause menu
  (game/RecordPage.h) are TextListMenus: each has Construct, OnMessage, InitWindow, InitCommands,
  DrawTitle and Refresh.
* Text: `TextRenderer_Print` / `TextRenderer_PrintAt` draw printf-style text into a BG screen;
  `TextWindow_*` (game/TextPrinter.h): scrolling text window with up/down buttons and attached
  sprites (`TextWindow_AddItem`, `TextWindow_ScrollTo`, `TextWindow_Update`, `TextWindow_Draw`,
  `TextWindow_LoadVram`). See [system-library.md](system-library.md) for fonts and formatting.

## Sprites and touch UI (game/UiScreen.h, game/UiSprite.h, src/ui_sprite_02018c90.cpp, menu_state_0201839c.cpp)

* Class hierarchy (vtables emitted by the compiler from game/UiSprite.h): `UiSprite` ->
  `UiOamSprite` (`OamSprite_Construct`) -> `UiIconSprite` (`UiIconSprite_Construct`, own OAM
  attributes, `UiIconSprite_SetOam`); `UiCellSprite` (`CellSprite_Construct`, cell animation:
  `CellSprite_LoadCells` 0x02018E24 from a `ConsObj`, `CellSprite_SetAnimation`) ->
  `UiButtonSprite` (`UiButtonSprite_Construct*`); buttons = sprite + `UiTouchArea`
  (`IconButton`, `UiTouchButton`, `UiTouchButtonUp/Down` which move 3 pixels while pressed).
* Every drawable has a `UiPos` block at +4 (24.8 fixed-point x/y, flags); `UiPos_SetVisible`
  (0x02018FB8) / `UiPos_SetShown` (0x02004BC4, same operation) show or hide it.
* Touch: `TouchArea_UpdateAt` (state 2 just touched, 3 held, 1 released).

## OBJ graphics and OAM (game/SpriteGfx.h, src/effect_02124fdc.cpp)

* Sprite graphics cache (`g_SpriteGfxCache`, 80 reference-counted entries keyed by kind << 12 | id):
  `SpriteGfx_AcquireCharacter` (kind 1, `/chara/character.bin`; ids 1, 0xB, 0xC pick a variant), `SpriteGfx_AcquireAnimal` (2, `/chara/animal.bin`), `SpriteGfx_AcquireEnemy`
  (3), `SpriteGfx_AcquireItemBreak` (4, `/item/break.bin`), `SpriteGfx_AcquireExtraChar` (5),
  `SpriteGfx_Release`. Files are opened once by `SpriteGfx_OpenFiles` (0x02126B40).
* Sprite animation (`MapSpriteAnim`): `SpriteAnim_Init`, `SpriteAnim_Play(anim, index, frame)`
  (0x02126998), `SpriteAnim_TickOnce` / `SpriteAnim_TickLoop`, `SpriteAnim_Init<Kind>` helpers.
* OAM builder `SpriteMgr` (`g_SpriteMgr`): `SpriteMgr_Begin(oam, count, screen)`,
  `SpriteMgr_SetScroll`, `SpriteMgr_Add(list, prio, sprite, mode)` (0x02125760, queues a sprite in
  one of 4 priority-sorted lists; about 200 call sites), `SpriteMgr_Flush` (writes the OAM buffer).
* Item icons from `/item/item.bin`: `ItemIcon_Read`, `ItemIcon_Load`, `ItemIcon_SetOam`.
