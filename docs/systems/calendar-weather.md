# Calendar, time and weather

The game clock is one `u32` in `GameData::time` (+0x0004). Weather for today and tomorrow is stored next
to it (+0x0008 / +0x000A). Festivals are a fixed table of days of the year. The field clock HUD draws the
date, the weather icon and the time.

Sources: `include/game/GameClock.h`, `include/game/ClockHud.h`, `include/game/CalendarState.h`,
`src/game_clock_020bb238.cpp`, `src/time_util_020badb8.cpp` (time arithmetic), `src/festival_02099070.cpp`
(festivals), `src/weather_020bc40c.cpp` (weather), `src/clock_hud_0212119c.cpp` (clock HUD),
`src/pedometer_020bb5cc.cpp`, `src/reading_list_020087ac.cpp` (calendar screen).

## Time value

`t` counts 25 per minute: minute = t/25 % 60, hour = t/1500 % 24, day = t/36000 % 30 (0-based day of the
season), season = t/1080000 % 4 (0 spring .. 3 winter), year = t/4320000 (0-based). A year has 120 days.
The weekday is `t/36000 % 7`, the number of days since the start of the game (clock HUD).

- `MakeTime(year, season, day, hour, minute)` (0x020BAFE4).
- `WrapTime` (0x020BB300): times from year 262 on are moved back by 7 years.
- `TimeBase` (GameClock.h) is the polymorphic interface {GetTime, SetTime} with the inline getters
  `GetDay/GetSeason/GetYear` and the out-of-line `AddMinutes/AddDays/AddYears` (0x020BB024..),
  comparisons (0x020BB0E0..), `Tick` (0x020BB270, +1 with wrap), `Set` (0x020BB2A4 / 0x020BB2CC),
  `GetFarmSeason` (0x020BB32C: before 6:00 on day 1 it is still the previous season).
- `Clock` (vtable `vtbl_ClockVar`): no state, reads and writes `GameData::time`
  (`_ZNK5Clock7GetTimeEv` 0x020BB238, `_ZN5Clock7SetTimeEj` 0x020BB24C). C code builds it on the stack
  as `GameClockObj`.
- `Date` (vtable `vtbl_Date`): {vptr, u32 time}, a stored time; "no date" is time 0xFFFFFFFF.
- Day stamp `DayStampObj` (vtable `vtbl_DayStamp`): u16 day count = year*120 + season*30 + day (used by
  the NPC and money records).

The new game starts at year 0, spring, day index 1 (shown as day 2), 6:00 (`GameData_InitNewGame`
0x020A30A0).

## Festivals

`tbl_Festivals` (`s_TimeBase_GetFestivalToday_0`, 14 `FestivalRec` {dayOfYear, isGathering, u16}).
`TimeBase::GetFestivalToday` (0x02099090) returns the festival index of the date or -1;
`IsGatheringFestival` (0x0209912C) tells whether villagers gather (1) or not (0: Thanksgiving and Pumpkin
day per the header comment; days of year 13, 89 and 103 in the table).

## Weather (src/weather_020bc40c.cpp)

Weather ids, from the per-season table `s_Weather_Draw_0` {fairChance, stormChance, fair, bad, storm}:
0 = fair; bad = 1 in spring/summer/autumn, 2 in winter; storm = 3, in winter 4. The usual reading is
1 rain, 2 snow, 3 typhoon, 4 blizzard (a guess from the table; only spring and autumn have no storm
chance, summer 13/255, winter 26/255).

| function | address | |
|---|---|---|
| `Weather_Draw(season, bonus)` | 0x020BC40C | r = Rand_UpTo(255): r < storm -> storm, r < fair + bonus -> fair, else bad |
| `Weather_GetFairBonus` | 0x020BC44C | (affection of entity 0x2D - affection of entity 0x33) / 1000 (Harvest Goddess vs. Witch Princess per the source comment) |
| `Weather_GetToday` / `Weather_SetToday` | 0x020BC488 / 0x020BC4B0 | `GameData::weatherToday` |
| `Weather_GetTomorrow` / `Weather_SetTomorrow` | 0x020BC49C / 0x020BC4C4 | `GameData::weatherTomorrow` |
| `Weather_InitNewGame` | 0x020BC4D8 | both days fair |
| `Weather_IsFairDay(date)` | 0x020BC560 | gathering festival, the day stored in the spouse's `NpcRec::date` (exact day count incl. year, so not a yearly anniversary), or any day up to a pending wedding date (`Marriage_GetWeddingDate`, game-data.md; test `wedding >= date`) of one of 9 characters |
| `Weather_AdvanceDay` | 0x020BC91C | tomorrow becomes today; new tomorrow = fair if `Weather_IsFairDay`, else `Weather_Draw` |

`Weather_AdvanceDay` runs in the field scene's day-start routine `FieldScene_OnNewDay` (0x021185B4), together with
`GameVars_OnNewDay` (0x020A1360), `GameFlags_OnNewDay` (0x020BBB44), `Tint_InitMain`, the NPC / sprite /
animal day updates and `ClockHud_Refresh`.

`Map_IsIndoors` (0x020BB31C, map id >= 10) is used by weather-dependent code (snow under the player, pets
and animals outside, colon blink of the HUD clock).

## Clock HUD (ClockHud.h, src/clock_hud_0212119c.cpp)

State `g_ClockHud` (`ClockHud`, 0xC bytes: mode, prevMode, flags, slide, window). BG tiles at
0x0600356A (date row) and 0x060035AA (time row).

- `ClockHud_Update` (0x0212119C): per frame; window slide (flag 8, 8 steps) and BG3 slide (flag 2,
  10 steps), the mode handlers `ClockHud_DrawSteps` (0x021219C4) / `ClockHud_DrawStamina` (0x02121B78) / `ClockHud_UpdateFriendPanel` (in
  src/clock_hud_02121874.cpp), then `ClockHud_DrawTime`.
- `ClockHud_ApplyScroll` (0x0212130C): writes the BG3 offset (`s_ClockHudSlideOffsets`) and the window 0
  rectangle (`s_ClockHudWindowHeights`).
- `ClockHud_Refresh` (0x021213B8) -> `ClockHud_DrawDate` (0x021213C4): season, day, weekday, weather
  icon (`Weather_GetToday` * 4 + base tile), then `ClockHud_DrawTime` (0x021215B4): AM/PM, hour, the
  colon (blinks every other minute outdoors) and the tens of minutes (the clock shows 10-minute steps).

Part 2 (src/clock_hud_02121874.cpp, despite the file name): the info panel under the clock.
`ClockHud_Init` (0x021223C4) loads the per-language /sconmap file (`s_HudScreenPaths`: palette, BG3 tiles);
`ClockHud_Show` / `ClockHud_Hide` (0x02122390 / 0x02122368) slide the HUD in and out; `ClockHud_ShowPanel`
(0x021221D0) and `ClockHud_SetMode` (0x02122288) pick the panel: mode 0 pedometer steps
(`ClockHud_SetupStepsPanel` / `ClockHud_DrawSteps`, 0x02121874 / 0x021219C4), mode 1 stamina and fatigue
numbers (`ClockHud_SetupStaminaPanel` / `ClockHud_DrawStamina`, 0x021219E4 / 0x02121B78), mode 2 friendship
of the talked-to character (`ClockHud_SetupFriendPanel` 0x02121BE4, `ClockHud_UpdateFriendPanel`). Helpers:
`ClockHud_DrawNumber` (0x02121FE0), `ClockHud_DrawFrame` (0x021220E4), `ClockHud_ClearPanel` (0x0212215C).

## Calendar screen

State 0x6C (`CalendarState`, CalendarState.h; constructor `CalendarState_Construct` in src/reading_list_020087ac.cpp):
7-column grid of day cells, festival marks from `s_FestivalDays` (14 {season, day}) and two extra marks
(birthday / date event). The same file also holds the book, letter and newspaper lists. This UI belongs to
the scenes/UI documentation.

Calendar helpers: `CalendarState_GetDayMark` (festival 0..13, extra marks 14 / 15), `CalendarState_PlaceOnDay`,
`CalendarState_ShowDayText`; `Marriage_FindPendingWedding` gives the pending wedding date shown.

## Related per-day counters

`GameData+0x7420` holds tool experience and levels (`ToolExp_*`, `ToolLevel_*`, `Tool6Level_*`,
`Tool7Level_*`, see game-data.md) and the pedometer: `Pedometer_AddSteps` (0x020BB614) counts only while
the Pedometer (item 0x126) is in the rucksack or equipped; `Pedometer_GetSteps` / `Pedometer_SetSteps`
(0x020BB5FC / 0x020BB6A8, max 1e9).
