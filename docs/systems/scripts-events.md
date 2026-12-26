# Scripts, natives and events

Event scripts drive cutscenes, conversations, festivals and most one-time story events. A script is
bytecode for a small stack VM. The field scene runs it and gives it access to the game through
"natives" (numbered calls). Talking to someone, reaching a counter milestone or the day rollover all
come down to `ScriptMgr_RunScript(&scene->runner, index, ...)`.

Function names are those of the source (config/eur/arm9/symbols.txt). Guesses are marked *guess*.

## Files and data on the ROM

* `script/Script{E,F,G,I,S,US}.bin`: one counted archive per language (`tbl_ScriptFileByLang`,
  indexed by `GameData.language - 1`). It is opened as a `ScriptArchive` (0x10 bytes,
  `ScriptArchive_Construct` 0x020C1204, `Read(index, size, buf)` in vtable slot 5).
* Each archive entry is one script, a RIFF file `RIFF <size> "SCR "` with three chunks. `CODE` holds
  the bytecode, `STR ` holds a count, an offset table and the string data, and `JUMP` holds the
  `switch` tables (`ScriptJumpTable`: count, default target, sorted `{value, target}` cases).
  `ScriptVM_Load` (0x0212BD68) parses it. It checks the RIFF/SCR tags and the chunk tags, then clears
  the 100 locals.
* Script buffer: `SCRIPT_BUFFER` = 0x06880000, VRAM bank E mapped to LCDC by
  **`ScriptRunner_Construct`**. `ScriptMgr_RunScript` DMA-clears `ScriptRunner_BufferSize` (0x5800)
  bytes there, reads entry `index` into it and loads it.

## The VM (include/game/ScriptVM.h, src/script_vm_0212bd20.cpp)

`ScriptVM` (0x354 bytes; vtable vtbl_ScriptVM = {D1, D0, Run, CallNative pure}):

| off | field | |
|---|---|---|
| 0x004 | state | 1 running, 0 stopped |
| 0x008 / 0x00C / 0x010 | code, pc, codeSize | CODE chunk |
| 0x014..0x01C | numStrings, strOffsets, strData | STR chunk |
| 0x020 / 0x024 | numJumpTables, jumpTables | JUMP chunk |
| 0x028 | ScriptStack stack | vtable vtbl_ScriptStack, `s32 data[100]`, `sp` at +0x194; a push onto a full stack is dropped |
| 0x1C0 | `s32 vars[100]` | locals |
| 0x350 | frameBase | added to operands whose opcode has bit 7 set |

* Opcodes (low 7 bits, enum in the .cpp). The ops are NOP, the ASSIGN family (=, +=, -=, *=, /=, %=
  on `vars[index]`), the arithmetic and logic ops, INC/DEC/NEG/LNOT, CMP (pushes s_CompareResults
  {gt, lt, eq}), PUSHVAR/POPVAR, DUP/DROP, PUSH32/16/8, JMP, conditional jumps on the popped top
  (<0, <=0, ==0, !=0, >=0, >0), JMP_POP, END, CALL (native id operand), and SWITCH (binary search,
  `ScriptVM_FindCase`).
* `ScriptVM_Step` (0x0212C0D4) runs one instruction. It returns 0 to continue, 1 on END, and
  -1/-2 on a bad opcode or a division by zero. For CALL it returns the native's result.
  `ScriptVM::Run` (0x0212BF4C) loops until a non-zero result and stops the VM on 2/-1/-2/-3.
* Helpers: `ScriptVM_GetOpcode`, `ScriptVM_IsFrameRelative`, `ScriptVM_ReadOperand32/16/8`,
  `ScriptVM_GetState`, `ScriptVM_Stop`. Lifetime: **`ScriptVM_Construct`** (0x0212BD24),
  **`ScriptVM_Dtor`** / **`ScriptVM_DeletingDtor`** / **`ScriptVM_BaseDtor`** (0x0212BD4C / 0x0212BD50 /
  0x0212BD64), and **`ScriptStack_Dtor`** / **`ScriptStack_DeletingDtor`** (0x0212BD20 / 0x0212CB58).

## ScriptRunner (src/script_runner_*.cpp)

`ScriptRunner : ScriptVM` (0x384 bytes; vtable vtbl_ScriptRunner = {D1, D0, Run, CallNative, OnLoad,
OnUpdate}) adds `waitCount` 0x354, `waitFrames` 0x358 (-1 = no wait), `language` 0x35C, `context`
0x360, `archive` 0x364 and `args[7]` 0x368.

* `ScriptMgr_RunScript` (0x02127E84; self, index, a0..a6) stores the 7 arguments. It reopens the
  archive when the language has changed (same code as `ScriptRunner_OpenArchive` 0x02127DC0), reads
  script `index` and calls `SetEventFlag(index, true)` (so an event flag N means "script N has
  run"). It then calls the virtual `OnLoad` and `ScriptVM_Load`. A newly started script replaces the
  running one.
* `ScriptRunner_Update` (0x02127FF0) runs once per frame. It calls `OnUpdate`, counts down a native
  wait (`waitFrames`), and otherwise calls `Run` and returns TRUE while the script is running.
* **`ScriptRunner_IsRunning`** (0x02128058, 44 calls) returns state == 1. **`ScriptRunner_Stop`**
  (0x02128070). Lifetime: **`ScriptRunner_Construct`** 0x02127D7C, **`_Dtor`** 0x02127E40,
  **`_DeletingDtor`** 0x02127E54, **`_BaseDtor`** 0x02127E70.
* Natives pop their arguments with `ScriptVM_PopInt` / `ScriptVM_PopString` (last pushed comes
  first; a bad string index gives "Error") and push results with `ScriptVM_Push`. Return values: 0
  means continue in the same frame, 1 means yield until the next frame. Unknown ids return 0.

### Event flags and game variables

* Event flags: `GetEventFlag` / `SetEventFlag` (C++, 0x020A0CEC / 0x020A0D30) work on the bit array
  `GameData.vars.flags`, indexed by script number. Natives 0x5B/0x5C read and write them.
* Game variables: **`GameVar_Get`** 0x020A0F58, **`GameVar_Set`** 0x020A11D8 and **`GameVar_Add`**
  0x020A1080 (src/game_data_020a0f58.cpp). Variables are typed by class: bit, u8, s16 or u32 inside
  `GameData.vars`. Natives 0xAC get, 0xAD set, 0xAE add.
* `GameFlag_*` (0x020BBEE4..) and `GameCounter*` are a separate flag/counter store. The event
  triggers below test both.

## Natives

### Common natives: `ScriptRunner::CallNative` (0x02128100, src/scriptvm_021280a0.cpp)

| id | behaviour |
|---|---|
| 2 | wait(frames) |
| 3..0xA | goto_script(index, up to 7 args) through `ScriptMgr_RunScript` |
| 0xB | event check: 1 if `context` is the code of that event, 2 if its flag is set |
| 0xC / 0xD / 0xE | get_ctx, set_ctx, get_arg(i) |
| 0x10 / 0x11 / 0x12 | random, random range, opposite direction ((d + 2) & 3) |
| 0x3B..0x3D | text slots: **`TextSlot_Set`**(slot, string or formatted number) |
| 0x54..0x57 | BGM play/stop (the stop returns the old BGM), SE play/stop (`Sound_*`) |
| 0x59 / 0x5A | `Fade_Start`, `Fade_IsActive` |
| 0x5B / 0x5C | event flag get/set |
| 0x5D / 0x5E | weather values (Weather_GetToday (0x020BC488) / Weather_GetTomorrow (0x020BC49C)) |
| 0x5F..0x66 | clock: year, season, day, hour, minute, weekday; set date/time; set time (next day if already past) |
| 0x44 | talk-window background for a map |
| 0x7C..0x85 | 0x7C riding the horse; item tests, gift reaction, find/add/remove in rucksack and storages (src/script_items_0212b488.cpp) |
| 0x86..0x8D | birthday, friendship get/add/set, affection, talk counter |
| 0x90..0x99 | spouse and child values, wedding date, wedding day and anniversary tests, talked / given / met flags of the villagers |
| 0xA0 / 0xA3 | money, medals |
| 0xA6 | **`Letter_CountNew`** / **`Newspaper_CountNew`** |
| 0xAA / 0xAB | collection flag test / set |
| 0xAC..0xAE | game variables |
| 0xCB, 0xCC, 0x12A, 0x132 | 0xCB/0xCC any GameFlag in a range, 0x12A text slot from cons_msg block 0xA, 0x132 building test |

`context` (ScriptRunner+0x360) is nonzero while an event is in progress. While it is set the field
clock stops, the counter-event triggers do nothing, and `Player_GetTalkScript` uses its
"during event" table.

### Field-scene natives: `vt::FieldScene::CallNative` (0x021192D0, src/script_native_game.cpp)

This is one switch of about 25 KB. Ids it does not handle go to `ScriptRunner::CallNative`. `self` is the
scene, the VM sits at +8 and the state machine at +0x3680. All commands are listed by number in
[script-commands.md](script-commands.md). The main groups:

* Entity control (most cases) uses **`FieldScene_GetEntity`** (0x02118E2C) and then the entity
  helpers (position, direction, animation, show/hide).
* Text and menus are sent as state-machine messages. 0x2D..0x30 build a type-8 message with
  **`StateMsg_InitText`** (0x020606F4) (show text at 4 speeds: normal, slow, fast, at once), sent with
  `StateMachine_Message` and freed with **`StateMsg_Dtor`** (0x020063C8). 0x31..0x34 are choice
  menus with 2..5 rows (templates s_MenuTemplate2..5). 0x35 uses **`StateMsg_InitWindowMode3`**
  (0x0211F590, type 9). 0x36..0x38 are mode-4 menus (**`StateMsg_InitWindowMode4`** 0x0211F4F4,
  type 10). 0x39 posts message 2 and pushes the result: the row chosen in the last menu
  (`BottomWindow::unk4`, -1 before a choice). 0x3A posts an empty text with **`Script_PostText`**
  (0x0211F480), which clears the window.
* Talk window: 0x3E is talk_open. It pops 7 values and does
  `StateMachine_ChangeState(sm, 0x2B, arg)`. Messages 0x3F..0x43 then send types 4, 3, 5, 6 and 7 to
  the talk state (see below).
* Scripted camera and moves (scene+0x36C0, `FsMoveList`): 0x50 is **`FsMoveList_ScrollMap`**
  (0x02120D98). 0x51 pushes 1 while that scroll is still running (the negation of
  **`FsMoveList_IsMapIdle`**). Entity moves use
  **`FsMoveList_MoveEntityX/Y`**. The scene's `OnLoad` (0x02119134) clears the list with
  **`FsMoveList_Reset`** whenever a script is loaded, and `OnUpdate` (0x02119120) steps it
  (**`FsMoveList_Update`**).
* Scene sprites (scene+0x3804, 10 `OamSprite`s): **`FieldScene_ShowSprite`** 0x021191BC,
  **`FieldScene_HideSprite`** 0x02119254, **`FieldScene_HideAllSprites`** 0x02119194,
  **`FieldScene_DrawSprites`** 0x02119274.
* Day control: 0x67 is **`FieldScene_OnNewDay`** (0x021185B4: money log, weather, all entity lists,
  GameFlags, the daily letter check). 0x68 is **`FieldScene_SkipThreeYears`** (0x021186E8,
  a time skip for the scripts: the child's birth date is set to
  today, then `AddYears(3)`).
* State changes for shops, menus and mini games: native 0x9C opens the name entry (state 0x5F,
  `NameEntry_Construct`) for an entity, 0x9E the scripted station program (0x40), 0x9B posts message
  0xC with a state id from the script; 0x122 / 0x123 start / stop the self-playing console game of
  state 0x40.

Completion checks used by `Letter_CheckDaily`: `Shipment_IsItemComplete` / `_AreItemsComplete` /
`_IsEveryItemRecorded` / `_IsEverythingRecorded`, `Building_AreAllBuilt`, `Building_AreAllInState`,
`HSprite_IsTeamExperienceMax`. Marriage helpers: `Marriage_GetCandidateIndex` (14 candidates -> 0..13),
`Marriage_FindBestCandidate` (highest friendship).


## The field scene as script host (src/field_scene_02117154.cpp, game/FieldScene.h)

`FieldScene` (0x3904 bytes) is `Scene` + `ScriptRunner runner` at +8 (the event manager). The
construction code is `FieldScene_Construct` 0x02117184. When flag 0xF65 is set it starts script
0x367; otherwise it enters state 1.

Each frame, `vt::FieldScene::vfunc08` (0x02117A84) does the following:

* If no state is busy and **`ScriptRunner_IsRunning`** is FALSE, it updates the player and all
  entities and ticks the clock (only while `runner.context == 0`). At 6:00 (or when
  `script446Running` is set) it starts script 0x446.
* It calls `ScriptRunner_Update` once per frame. When a full-screen state is active (`sm.unk28`), it
  calls it only while that state is not busy.
* Entities are animated and drawn after that (**`FieldScene_DrawEntities`** 0x02118440).

Other scene functions: **`FieldScene_GetMap`** / **`GetMapConst`** (0x02118BDC / 0x02118C14),
**`FieldScene_GetPlayer`** 0x02118C54, **`FieldScene_GetNpcs`** 0x02118C4C,
**`FieldScene_GetBgm`** 0x02118C60 (field music by state/weather/hour/season),
**`FieldScene_RestoreDisplay`** 0x021187D4 (after a full-screen state),
**`FieldScene_Reload`** 0x02118910 (rebuilds the field from GameData, stops the script and clears
`context`; called by the diary/save state), and **`FieldScene_IsWorkerId`** 0x02117154 (ids
0x53..0xA6).

## How events start

* Talking: the player code (`Player_Update` 0x020FEB68) finds the entity in front of the player
  (`Player_FindTalkTarget`) and calls
  **`Player_GetTalkScript`** (0x02113214, src/player_talk_02113214.cpp). This picks the script from
  s_TalkScripts (entities < 0x53), s_SpriteTalkScripts (0x53..) or s_TalkScriptsDuringEvent (during an event), with
  overrides for entities 1/11/12 once flags 0x253..0x25B are set and none for the spouse 0x31. The
  player code then calls `ScriptMgr_RunScript(&scene->runner, script, 0, ...)`.
* Player triggers (src/player_events_02114130.cpp): **`PlayerEvent_CheckPending`** (0x02114B1C)
  handles the player's `pending32E..334` bytes. It posts the matching state messages and then runs
  checks such as **`PlayerEvent_CheckCounterEvents`** (0x02114130, `GameCounter` thresholds, with
  kind = `data->item18.id`). These start one-time scripts (skipped if `GetEventFlag(script)`) and
  do nothing while `context != 0`.
* Fixed times: script 0x446 at 6:00 and script 0x367 on field entry with flag 0xF65.
* Script 0x365 runs after an item was put down or thrown where the player code set `script365Due`
  (on map 9; game variable 0x8C gets the reaction of entity 0x2D to the item), for example when
  `Player_FinishThrow` (0x02115048) ends a throw.
* Day rollover: **`Letter_CheckDaily`** (0x02115174) tests the condition of every letter 0..0x176
  that is neither new nor received. It delivers the letter with **`Letter_Deliver`** (0x02117020,
  GameFlag 0x364 + id = new). The letter list state (src/reading_list_020087ac.cpp, states 0x6F/0x72)
  turns new letters into received ones with **`Letter_Receive`** (0x02117058, GameFlag 0x4DB + id;
  letters 0x6D..0x75 also set a game variable).

## The talk window (state 0x2B; game/TalkState.h, src/background_0200c190.cpp)

`TalkState` (0x1F00 bytes) is a field state with left and right speakers:

| off | field |
|---|---|
| 0x1DA4 / 0x1DA8 | portraitL/R |
| 0x1DAC / 0x1DB0 | nameL/R |
| 0x1DB4 / 0x1DB8 | exprL/R |
| 0x1DC0 / 0x1DC1 | activeL/R |
| 0x1DC4 | buttons[6] |
| 0x1EE4 / 0x1EF0 | faceL/R |
| 0x1EFC | mainScreen |

* Construction: **`TalkState_Construct`** (0x0200C1A0) is called by the state factory for id 0x2B.
  **`TalkState_ConstructBase`** (0x0200C94C) is the copy that `TalkScreenState` (shop windows with
  their own BG0 screen, ctors TalkScreenSub_Construct / TalkScreenMain_Construct, game/TalkScreenState.h) calls.
  Destruction: **`TalkState_Dtor`** / **`DeletingDtor`** / **`BaseDtor`** (0x0200D0B8 / 0x0200D168 /
  0x0200D220).
* **`TalkState_OnMessage`** (0x0200D460) handles these messages:
  * 3: **`TalkState_SetBackground`** 0x0200D5BC (via **`TalkWindow_LoadBackground`** 0x0200E544)
  * 4: **`TalkState_SetNames`** 0x0200D73C
  * 5: active sides
  * 6: expressions
  * 7: portraits, through **`TalkState_SetPortraits`** 0x0200E1C0 (faces from
    **`Talk_GetFaceIndex`** 0x0200DBB8)

  After a name or face change it refreshes the heart icons (**`TalkState_UpdateHearts`**
  0x0200E358). Every other message goes to the field-state base (FieldStateBase_OnMessage). The text itself
  arrives as message 8 (`StateMsg_InitText`) and is handled by the base window object at +0xC.
* **`TalkState_Draw`** 0x0200D318 draws the name plates and the face buttons each frame.
* Talk arguments: `TalkArg` / `TalkArgSub` (0x14 / 0x10 bytes, game/TalkArg.h).

## Text slots

`GameData.names` + 0x260 holds 32-byte text slots (**`TextSlot_Get`** 0x020BA4EC). Scripts fill them
with **`TextSlot_Set`** 0x020BA568 (**`TextSlot_Clear`** + **`TextSlot_Write`**) for names and
numbers that appear in messages. The window text printer (`WindowText_Expand`) replaces the codes
0xFF 0x20..0x23 with text slots 0..3. The player-given name
slots next to them (`Entity_GetNameSlot`) are part of the NPC/name code.

## Important globals

| symbol | meaning |
|---|---|
| g_GameData (0x021C0E20) | `GameData *`: vars.flags (event flags), vars (game variables), language |
| tbl_ScriptFileByLang (0x0218CA40) | script archive path per language |
| vtbl_ScriptRunner / vtbl_ScriptVM / vtbl_ScriptStack | ScriptRunner / ScriptVM / ScriptStack vtables |
| s_CompareResults | CMP results {gt, lt, eq} |
| vtbl_StateMsg | StateMsg vtable {StateMsg_Dtor, StateMsg_DeletingDtor} |
| vtbl_TalkState | TalkState vtable |
| s_TalkScriptsDuringEvent / s_TalkScripts / s_SpriteTalkScripts | talk script tables (Player_GetTalkScript) |
| g_FsHooks | FsHooks (unk0 pedometer block; hook4/8/C = **`FieldScene_NopHook`** by default) |

## Source files

* include/game/ScriptVM.h, TalkState.h, TalkArg.h, TalkScreenState.h, FieldScene.h
* src/script_vm_0212bd20.cpp (VM), src/script_runner_02127d7c.cpp, script_runner_02127e84.cpp
  (runner)
* src/scriptvm_021280a0.cpp (common natives), src/script_items_0212b488.cpp (item helpers of the
  natives)
* src/script_native_game.cpp (field natives; first generated by tools/gen_native_switch.py from
  tools/native_switch/, which are out of date now)
* src/field_scene_02117154.cpp, field_scene_sprites_02119194.cpp, move_list_02120d74.cpp (move list)
* src/player_events_02114130.cpp, player_talk_02113214.cpp
* src/background_0200c190.cpp (TalkState), state_msg_0211f4f4.cpp, state_msg_0211f590.cpp (menu
  messages)
