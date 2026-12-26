# How the game works: system documentation

Short, code-based descriptions of the game's systems, with the key types, functions (by name and
address) and source files. Guesses are marked as guesses. Function names follow
`Subsystem_Verb[Object]` (C linkage) or the mangled name of a real C++ method; every rename is in
config/eur/renames.txt.

## Start here

1. [system-library.md](system-library.md): boot, main loop, heap, files and archives, input,
   sound, palettes / tint / fades, fonts and text, random numbers.
2. [scenes-ui.md](scenes-ui.md): scenes (title, field), the field scene's frame, the state
   machine and the list of state ids, menus, sprites, touch UI, OAM.
3. [game-data.md](game-data.md): the `GameData` singleton (`g_GameData`, 0x8E64 bytes) that holds
   the whole save state, script variables and game flags, save / load.

## World

* [calendar-weather.md](calendar-weather.md): clock, days and seasons, weather draw, clock HUD.
* [maps-entities.md](maps-entities.md): maps, map areas and warps, entities and their positions,
  the whole map, fishing, mine creatures.
* [field-crops.md](field-crops.md): field tiles, crops, tool use on the field, dropped items.
* [player.md](player.md): the player entity, actions and animations, carrying / throwing,
  stamina and fatigue.

## Farm and people

* [farm-animals.md](farm-animals.md): animal records and accessors, animals on the map, barns,
  farm buildings, touch effects.
* [harvest-sprites.md](harvest-sprites.md): the Harvest Sprites, their jobs and screens.
* [npcs.md](npcs.md): villagers, schedules, friendship, marriage, children, pets, the mine.
* [items-inventory.md](items-inventory.md): item ids and classes, rucksack, storages (fridge,
  tool box, shelf, beauty box), basket, shipping.
* [shops-money.md](shops-money.md): the shop states, prices, money log, medals.

## Logic and games

* [scripts-events.md](scripts-events.md): the script VM, natives, the field scene as script host,
  events, letters.
* [script-commands.md](script-commands.md): the 315 script commands by number (284 of them named, with parameters).
* [minigames.md](minigames.md): touch-animal ("console") games, card games, contests, the GBA
  cartridge watch, cooking.

## Names that mislead

* src/npc_020acaec.cpp holds the game statistics (`Stats_*`) as well as the `NpcRef` accessors.
* The `GameData` field names `item18` / `item1C` are the tool and the held item.

## Oddities of the original

These look like mistakes in the source, but the ROM does it this way:

* `MapArea_FindIndex` (0x020EB8BC) tests a farm building for type 1 (barn) twice, so a chicken coop never finds
  its table.
* `Fishing_SetBiteTimer` (0x020E8564) sets no waiting time from 9:00 to 17:00; the numbers for it are in the tables
  but are never read.
* `CounterItem_GetBuilding` (0x020B9634) gives building 2 for bird feed, and `CounterItem_Add` then reads building record
  2 - 3 = -1, a byte in front of the table.
* `WorkOrder_PlaceCarpenter` (0x020C1F4C): order 6 (second basement room) falls through into order 7 and so needs the
  third room to be under construction as well.

