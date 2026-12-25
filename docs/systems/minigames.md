# Mini games

Card games of the medal card screen, the four stylus ("touch animal") games, the animal contest
entry list, the Game Pak watcher and the cooking recipe matcher. Function names are those of the source (config/eur/arm9/symbols.txt).
Everything below comes from the code and headers; guesses are marked *(guess)*.

Batch tags of the matching work: P (card games, contest entry), S/BG/CD (console games),
T (cartridge), BE (contest Update draft). See docs/idioms/batches.md.

## Card games (medal card screen)

The card screen is `CardTable` (include/game/Screen54608.h, states 0x68..0x6A = dealer Hops / Tep / Jum
(`s_CardTable_Construct_0`), `CardTable_Construct` 0x02054608 in src/card_table_0205457c.cpp; slots `CardTable_Update`,
`_Draw`, `_DrawMain`, `_Load`, `_PostVBlank`; `CardTable_LoadPart` loads one card part). Matching game:
`CardMatch_NewGame`, `CardMatch_HitTest`, `CardMatch_TurnCard`, `CardMatch_CheckPair`,
`CardMatch_OpponentChoose` (the computer's turn after the player chose "Second"). No script was found
that opens 0x68..0x6A (native 0x9B takes the state id from the script stack). Cards are parts 0..51 of cons_obj entry 0x33 (13 per suit,
rank = card % 13, `CardRank`; rank 0 = ace counts highest), part 0x35 is the card back.
Win/lose shows cons_bg picture 0xF / 0x10 on the sub BG1 and plays SE 0xD8 / 0xD9.

| game | data | functions |
|---|---|---|
| Matching (concentration) | members of Screen54608: `cards[14]` (+0x33B2), `state[14]` (+0x33A4), `history[5]` (+0x33D8), `level` (+0x33D6), `showMarks` (+0x3398) | **CardMatch_DealCards** (0x02059890): 6 pairs of equal rank + 2 single cards of different ranks, 100 swaps (**CardMatch_SwapCards** 0x02059B64). **CardMatch_UpdateCard** (0x020594AC): per-slot flip / hide state machine; records the turned slot in `history[]` and lets the computer opponent forget entries with the per-level chance table `s_CardMatchMemoryChance` ([level][5] %). **CardMatch_UpdateMarks** (0x02059B78): marks the remembered slots |
| High-low ("Double Up") | `HighLowGame` (CardGame.h, 0x174 bytes, at Screen54608+0x2B78) | **HighLowGame_Construct** 0x0205A558 / **_Dtor** 0x0205A5F4, **_Start** 0x0205A678 (two random different cards), **_Update** 0x0205A844 (choice higher/lower/same, OK button), **_FlipDealerCard** 0x0205ACA4, **_FlipPlayerCard** 0x0205AD6C, **_CompareCards** 0x0205AE38. `outcome` 1 won, 2 lost, 3 won with "same" |
| Pick a higher card | `PickCardGame` (CardGame.h, 0x1B4 bytes, at +0x29C4) | **PickCardGame_Construct** 0x0205AF10 / **_Dtor** 0x0205AF8C, **_Start** 0x0205AFF0 (5 different cards, card[0] = dealer), **_Update** 0x0205B254 (cursor 0..3), **_FlipCard** 0x0205B948, **_CompareCards** 0x0205B860 (tie counts as a win) |

The screen's base state (layout `MenuState`, vtable `vtbl_CardScreenBase`, src/card_game_0205a558.cpp):
**CardScreenBase_Construct** 0x0205BA48, **_Dtor** 0x0205BBD8, **_DeletingDtor** 0x0205BC6C,
**_DtorBody** 0x0205BD08 (non-virtual copy used by the derived destructor) and the State slots
**_Update** 0x0205BD9C, **_DrawSub** 0x0205BDAC, **_DrawMain** 0x0205BDBC, **_VBlank** 0x0205BDD0,
**_PostVBlank** 0x0205BDFC (forwarders to the embedded `BottomWindow`). Sub BG1 picture helpers:
**CardScreen_ShowPicture** 0x0205BF20, **CardScreen_ClearPicture** 0x0205BF7C.
Source: src/card_game_020594ac.cpp, card_game_0205a558.cpp, card_game_0205be0c.cpp.

## Touch-animal ("console") games

Four stylus games played on the sub screen. All of them read their data from
`/console/touchanimal{,s,g,i}.bin` (path table `s_ConsoleGamePathByLang` / `s_TouchAnimalPathByLang`, index
`g_TextLanguage` / `g_FileLanguage` set from the language) and the frame from
`/console/background.bin`. The decomp calls them games A..D (include/game/ConsoleGame.h).

Common flow (all four): `Init(kind, arg)` -> 90-frame intro with a 3-2-1 countdown (`_Intro`) ->
play with the pen (touch position clamped to 8..0xF8 x 8..0xB8; `_PenAt(x, y)` for a tap,
`_PenLine` = Bresenham line of `_PenAt` points while dragging) -> time-out or quit (touch box
0xD8..0xF8 x 8..0x18 or a key; second request confirms) -> `_UpdateResult` (rewards, high score,
result screens, reward sprites) -> `done = 1`, the state fades out and leaves.
`kind` selects the picture/sound set (0..21; 0x11 = "special": the animal's own graphics are
loaded into BG1 and filtered by `Console_ApplyColourMask`), `arg` is the entity id of the
animal (0x34..0x36 the player's pets, >= 0x37 `GameData::animals[arg - 0x37]`, -1 none).

| game | state (ctor) | 5-slot class (ctor, vtable, size) | play counter / high score var | after-game scripts | reward |
|---|---|---|---|---|---|
| A | 0x2E (**ConsoleStateA_Construct** 0x020832DC) | `ConsoleGameA` (0x020856A8, vtbl_ConsoleGameA, 0x93D8) | 0xB7 / 0xBB | 0x74..0x77 at 50/100/300/500 plays | animal value +0..2 by score (s_ConsoleGameA_ScoreLimit3 thresholds); pet 0x34: Unk5E64Rec value |
| B | 0x30 (**ConsoleStateB_Construct** 0x02083C20) | `ConsoleGameB` (0x0208759C, vtbl_ConsoleGameB, 0xD528) | 0xB9 / 0xBD | 0x7B..0x7D at 100/300/700 | colours > 80 % cleared -> animal colour bits, item 0x2E/0x2F/0x30 by count with the animal's quality *(guess: wool)* |
| C | 0x2F (**ConsoleStateC_Construct** 0x0208453C) | `ConsoleGameC` (0x0208B114, vtbl_ConsoleGameC, 0x9514) | 0xB8 / 0xBC | 0x7E..0x80 at 100/300/700 | item 0x16F/0x170/0x171 with the animal's quality *(guess: milk)* |
| D | 0x31 (**ConsoleStateD_Construct** 0x02084DA4) | `ConsoleGameD` (0x0208CA8C, vtbl_ConsoleGameD, 0x719C) | 0xB5 / 0xBA | 0x70..0x73 at 50/100/300/500 | rank 1..3 (s_ConsoleRankLimits) added to the animal/pet value |

Gameplay as far as the code shows:
- **A**: each pen point near an existing sprite advances its state (0/2/4/6), otherwise a new
  sprite is placed (up to 127, `count1A08`); `ConsoleGameA_UpdateSprites` (0x020873DC) ages
  them back and sums the score (10/20/30/150 per sprite state). A bonus target at a random
  position from `s_ConsoleGameA_StartPositions` starts a 180-frame bonus when hit.
- **B**: the pen erases the BG1 picture; `ConsoleGameB_CountColours` (0x02089800)
  counts the pixels of up to 6 colours (animal colour bits,
  `animalValue`) and `ConsoleGameB_UpdateProgress` (0x0208ACF0) the colours above 80 %.
- **C**: pen points on set pixels of the BG character buffer count as hits; every 100 hits give
  500 points, level = score / 500 (max 31) (`ConsoleGameC_UpdateScore` 0x0208C8AC). 600-frame timer.
- **D**: pen hits are the score (`penCount`), life icons 0..6 (`ConsoleGameD_UpdateLifeIcons`
  0x0208EEBC), three ranks per kind (`s_ConsoleRankLimits`), rank animation
  `ConsoleGameD_UpdateRankAnim` 0x0208EB48. 600-frame timer.

Functions per game X in A..D (5-slot class, src/console_game_02085714.cpp; vtable order
{D1, D0, Init, Update, Draw}):
`ConsoleGameX_Construct / _Dtor / _DeletingDtor / _Init / _Update / _Draw / _Intro /
_UpdateResult / _PenAt / _PenLine`:

| | Construct | Dtor | DeletingDtor | Init | Update | Draw | Intro | UpdateResult | PenAt | PenLine |
|---|---|---|---|---|---|---|---|---|---|---|
| A | 0x020856A8 | 0x02085714 | 0x02085770 | 0x020857D4 | 0x02085A68 | 0x020860B8 | 0x020862D8 | 0x020864AC | 0x02086E2C | 0x020872CC |
| B | 0x0208759C | 0x020875FC | 0x02087678 | 0x020876FC | 0x02087B10 | 0x020882C8 | 0x02088340 | 0x020885DC | 0x02089148 | 0x020896F0 |
| C | 0x0208B114 | 0x0208B19C | 0x0208B1F8 | 0x0208B25C | 0x0208B678 | 0x0208BB28 | 0x0208BB7C | 0x0208BE44 | 0x0208C6D8 | 0x0208C79C |
| D | 0x0208CA8C | 0x0208CB18 | 0x0208CB94 | 0x0208CC18 | 0x0208CFC8 | 0x0208D728 | 0x0208D77C | 0x0208DA1C | 0x0208E5B8 | 0x0208EA38 |

`Draw` uploads the BG screens (B: also the BG1 characters) to VRAM; it runs from the state's
VBlank slot.
States (src/console_state_020832dc.cpp): game object at +0xC, then 4 argument words (`next`
state for `State_GetReturnState` (0x0201851C), `kind`, file index, animal id). Slots: Update (returns 1),
DrawSub (game Update unless fading), VBlank (game Draw), PostVBlank (when `done`: the scripts
above, change to the next state, restore the field BGM):

| state | Dtor | DeletingDtor | Update | DrawSub | VBlank | PostVBlank |
|---|---|---|---|---|---|---|
| A 0x2E | 0x020839C8 | 0x020839E8 | 0x02085688 | 0x02083A10 | 0x02083A44 | 0x02083A58 |
| B 0x30 | 0x02084278 | 0x02084298 | 0x02085690 | 0x020842C0 | 0x020842F4 | 0x02084308 |
| C 0x2F | 0x02084B94 | 0x02084BB4 | 0x02085698 | 0x02084BDC | 0x02084C10 | 0x02084C24 |
| D 0x31 | 0x02085430 | 0x02085450 | 0x020856A0 | 0x02085478 | 0x020854AC | 0x020854C0 |

### ScreenGame versions (screen 0x40)

src/console_screen_game_0208f15c.cpp holds a second copy of each game as a 7-slot `ScreenGame`
(include/game/ConsoleScreenGame.h): {D1, D0, Start, Update (returns `done`), Draw, VBlank
(OAM + screens to VRAM), IsBusy (advances `exitStep`, FALSE at 7)}. These play themselves: the
pen moves automatically through waypoint tables (`s_ConsoleScreenGameA_Waypoints`, `..808`, `..814`, `..828`) with
**Console_GetDirection** (0x0208F15C) and **Console_MoveByDirection** (0x0208F240), driven by the
screen's exitStep sequence. They are the demonstrations of the station tutorial lessons: state 0x40
(`ScriptedProgram`, src/scripted_program_02052ddc.cpp) creates one in `ScriptedProgram_StartGame` on message
0xD {0, kind} (kind 0 A, 1 C, 2 B, 3 D), sent by script native 0x122 (scripts 0x9F: kind 0, 0xA2: kind
2) and stopped by native 0x123.

| | Construct | Dtor | DeletingDtor | Start | Update | Draw | VBlank | IsBusy | Intro | PenAt | PenLine |
|---|---|---|---|---|---|---|---|---|---|---|---|
| A (kind 0) | 0x0208F410 | 0x0208F47C | 0x0208F4D8 | 0x0208F53C | 0x0208FCA4 | 0x0208FCB0 | 0x020903C4 | 0x0209053C | 0x020905EC | 0x020907F0 | 0x02090C90 |
| B (kind 2) | 0x02090F60 | 0x02090FD8 | 0x02091054 | 0x020910D8 | 0x02091974 | 0x02091980 | 0x020920D0 | 0x02092188 | 0x02092238 | 0x02092510 | 0x02092A48 |
| C (kind 1) | 0x0209446C | 0x020944F4 | 0x02094550 | 0x020945B4 | 0x02094F3C | 0x02094F48 | 0x020953B8 | 0x0209544C | 0x020954D4 | 0x02095800 | 0x020958C4 |
| D (kind 3) | 0x02095BAC | 0x02095C38 | 0x02095CB4 | 0x02095D38 | 0x02096644 | 0x02096650 | 0x02097184 | 0x02097218 | 0x020972C8 | 0x02097598 | 0x02097648 |

Extra copies: **ConsoleScreenGameA_UpdateSprites** 0x02090DA0, **ConsoleScreenGameB_CountColours**
0x02092B58, **ConsoleScreenGameB_UpdateProgress** 0x02094048, **ConsoleScreenGameC_UpdateScore**
0x020959D4, **ConsoleScreenGameD_UpdateLifeIcons** 0x02097758.

### Shared helpers and effects

- BG text on 32-wide screen buffers: **Console_PutTiles** (0x02097CDC, w x h tile block),
  **Console_DrawFrame** (0x02097BDC, frame tiles 0x14C..0x154), **Console_PrintDigits**
  (0x02097AEC, printf into 2-tile-high digits), **Console_FillBgScreen** (0x020979E4, linear map
  into a main/sub BG), **Console_FillScreenBuf** (0x02097AC4, same into a buffer).
- **Console_PlayKindJingle** (0x02097D60, SE 0xAC..0xB9 by kind), **Console_ApplyColourMask**
  (0x02097E58, mask at file offset 0x40000), **Console_MergeBg1Chars** (0x020982E8).
- `ConsoleSprites` (0x1AD8 bytes, ConsoleGame.h): reward sprites by rank, 8/4/4/0 entries of
  `s_ConsoleResultSprites`: **ConsoleSprites_Construct** 0x02098318, **_Dtor** 0x020983D8, **_Start**
  0x020983DC, **_Update** 0x0209849C.
- `TouchFx02098588` (TouchAnimalFx.h; ConsoleGame.h calls the same object `ConsoleSprites`): 18
  sprites at `s_TouchFx_SpritesReset_0` shown one by one, started only after a new high score:
  **TouchFx_SpritesInit** 0x02098588, dtor 0x02098648, **TouchFx_SpritesReset** 0x0209864C (src/touch_fx_0209864c.cpp),
  **TouchFx_SpritesUpdate** 0x020986F8.
- Falling particles `TouchFx0209881c` (game B, +0xD4BC): **TouchFx_ParticlesInit** 0x0209881C,
  `TouchFx_ParticlesDestroy` / `_Clear` / `_Update` / `_Spawn` (0x020988D4 .. 0x02098A00).
- Rising sprites `TouchFx02098bcc` (game D, +0x7100): **TouchFx_RisingInit** 0x02098BCC,
  `TouchFx_RisingDestroy` / `_Clear` / `_Update` / `_Spawn` (0x02098C84 .. 0x02098DD4).

Tables: `s_ConsolePicturePos` (BG2 tile base per kind), `s_ConsoleGameA_ScoreLimit3` (score thresholds per kind,
4 s16), `s_ConsoleRankLimits` (game D rank limits), `s_ConsoleKindCharSpans` / `s_ConsoleKindStartCharSpans` /
`s_ConsoleKindPaletteSpans` / `s_ConsoleStateA_Construct_0` (file offset/size pairs per kind or language),
`s_ConsoleGameA_StartPositions` (bonus target positions), `s_ConsoleGameD_Targets` (game D per-kind data).
Input globals used directly: `g_TouchFlags` (touch flags), `g_KeysPressed` (pressed keys),
`g_TouchX` / `g_TouchY` (touch x / y).

## Contest entry / animal list screen

`ContestEntryState` (include/game/ContestEntry.h, over TalkScreenState, states 0x5B..0x5E =
0x5A + kind 1..4), lists the player's animals of one kind in a talk window and asks to enter
one; when opened from the shop states 0x42/0x43 it shows the money and waits for a price script.
Vtable `vtbl_ContestEntry`: **ContestEntry_Construct** 0x0205BF9C (called from
`StateMachine_CreateState`), **_Dtor** 0x0205C410, **_DeletingDtor** 0x0205C534,
**_Update** 0x0205C660 (16 KB, asm; draft + generator under batch BE), base Draw 0x0201834C,
**_DrawMain** 0x02060760, **_VBlank** 0x020607A8, **_PostVBlank** 0x020607C4 (returns to
`prevState`). List: **ContestEntry_BuildList** 0x02060ABC, **ContestEntry_SetRowIcons**
0x02060844 (Icon_Load256 + TextWindow_AddItem per icon column).
**StateMsg_InitText** 0x020606F4: the out-of-line constructor of a type-8 text `StateMsg`
(170 calls from this Update and src/script_native_game.cpp).
Note: ContestEntry.h calls `prevState` 0x42/0x43 "the contest events", but ShopState.h /
src/shop_0207eaf0.cpp / shop_02081ce8.cpp identify 0x42 and 0x43 as the Poultry Farm and Yodel
Ranch shop states (reached from the telephone menu).
Source: src/contest_entry_0205bf9c.cpp, contest_entry_0205c660.cpp, contest_entry_02060844.cpp.

## Game Pak watcher

`CartWatch` (include/game/CartWatch.h, 8 bytes, at FieldScene+0x36B8) keeps a polymorphic
4-byte state that is replaced in place: wait for a cartridge (`CTRDG_IsExisting`) -> inserted
(sets game variable 100 to 0) -> wait for removal (`CTRDG_IsPulledOut`) -> wait again.
`CartWatch_Init` 0x02098E90, `CartWatch_Update` 0x02098F14 (named), **CartWatch_Dtor**
0x02098EB0, **_DeletingDtor** 0x02098EDC, **CartWatch_SetWaitInsert** 0x02098F30,
**_SetInserted** 0x02098F5C, **_SetWaitRemove** 0x02098F88; state updates
**CartWaitInsert_Update** 0x02098FB4, **CartInserted_Update** 0x02098FD4,
**CartWaitRemove_Update** 0x02098FF4 and their D1/D0 (0x02099058/0x02099044,
0x02099040/0x0209902C, 0x02099028/0x02099014, base 0x02098F10/0x0209905C).
Source: src/cartridge_020986f8.cpp (which also holds the touch-animal effects 0x020986F8..0x02098DD4).

## Cooking (not a mini game)

src/fryingpan_0204abdc.cpp matches the ingredients put into a utensil against that utensil's
recipe file (`s_RecipeFiles`: path + record count, records `CookRecipe` 0x2D4 bytes) and returns
the dish plus its stamina/fatigue values; no match gives the utensil's failed dish
(`s_FailedDishes`). Caller: the cooking result state 0x7F (`CookResult_Draw`, src/cook_result_020488f0.cpp;
the `Cooking` object is the `CookResultState` itself); the values are stamina / fatigue.
**Cooking_MatchRecipe** 0x0204ABDC, **Cooking_TakeRequired** 0x0204AE28 (all required items),
**Cooking_TakeAnyOf** 0x0204AF98 (one of a group), **Cooking_OnlyExtrasLeft** 0x0204B0B8,
**Cooking_AddExtraValues** 0x0204B158 (asm, float maths).

The cooking screens are states 0x74..0x7F. Shared session block `CookSession` at g_CookSession (mode
(1 = free cooking), recipe +8, utensil +0xC (0 frying pan, 1 pot, 2 oven, 3 mixer, 4 steamer, 5 none),
up to 8 items +0x10; `Cooking_SetIngredientList` / `Cooking_GetIngredientList`). Recipe path: dish list
0x74 + utensil -> recipe page 0x7A (`CookRecipe_*`) -> Cook, or pick ingredients 0x7C
(`RecipeIngredientMenu_*`) -> utensil 0x7D (`UtensilMenu_*`, owned utensils by `House_HasFurniture`) ->
confirm 0x7E (`CookConfirm_*`) -> result 0x7F. Free path: pick 0x7B (`IngredientMenu_*`, rucksack and
refrigerator, only items of kind 1) -> 0x7D -> 0x7E -> 0x7F. 0x7F removes the ingredients
(`Cooking_RemoveIngredients`), matches the recipe, adds the dish (`Cooking_AddDish`). Failed dishes are the
recipes 0x17 / 0x41 / 0x54 / 0x68 / 0x77 / 0x8B (the last one of each utensil). A new recipe is recorded
(`Recipe_Learn` + the stamina / fatigue values); for a known one the new values are compared with the
recorded ones (`CookResult_GetCompareTexts`, "SR" / "FR") and the player may overwrite them. Ends in
state 1. Nothing in the code posts 0x74 or 0x7B (presumably scripts through native 0x9B; unproven).

Recipe book (src/recipe_book_0209df78.cpp, GameData::recipes): `Recipe_ResetAll`, `Recipe_Learn`,
`Recipe_GetDish` / `Dish_GetRecipe`, `Recipe_GetIngredients`, `Recipe_GetCategoryStart`,
`Recipe_IsCategoryKnown` and the C++-linkage `Recipe_IsKnown`, `Recipe_GetUtensil` (recipe -> utensil),
`Recipe_CountForUtensil`, `Recipe_SetDishValues` / `Recipe_GetDishValues`, `Dish_GetRecordedStamina` /
`Dish_GetRecordedFatigue` (the stamina / fatigue recorded with the recipe, initialised by `Recipe_ResetAll`).

## OBJ graphics holder (ConsObj.h)

`ConsObj` (0xC bytes): cell data + OBJ VRAM tile range of one cons_obj / face / farm
building graphic, used by every card and UI sprite above. `ConsObj_Construct` 0x02025D1C,
`ConsObj_Free` 0x02025D3C, `ConsObj_Load` 0x02025D58, `ConsObj_LoadFarmBuilding` 0x02025F44,
`ConsObj_LoadSub` 0x020261A4, `ConsObj_LoadPartCells` 0x02026380 (already named),
**ConsObj_LoadFace** 0x020264F8 (src/cons_bg_020255cc.cpp, src/face_020264f8.cpp).
Full-screen pictures come from cons_bg via `ConsBg_Load` 0x02025ACC.
