# Items, inventory and storage

Function names are those of the source (config/eur/arm9/symbols.txt). Guesses are marked *guess*.

## Item

`Item` (4 bytes, Containers.h): `s16 id` (-1 = none), `s8 variant` (tool level, size, quality;
6 = cursed tool), `s8 unk3` = amount (stacks of at most 99). The empty item is s_EmptyItem.

Item table `s_ItemTable` (405 x 12 bytes, item.h `ItemData`): sell price, stamina,
fatigue, `flagA` = kind (0 tool box items, 1 goods, 2 beauty box items). Names: cons_msg group 0
block 9 (**`Item_GetNameStr`** 0x020A87A8), `Item_GetName` (0x020AB0E0), message arguments
**`Item_SetMsgArgs`** (0x020AAAD8).

Predicates and accessors (src/unk/unk_020a8398.cpp, item_class_020a8ce8.cpp, item_020a9470.cpp):

| function | addr | |
|---|---|---|
| **`Item_IsNone`** | 0x020A876C | id == -1 |
| **`Item_Equals`** | 0x020A8784 | same id and variant |
| **`Item_GetKind`** | 0x020A8820 | flagA, -1 for none |
| **`Item_IsCursed`** | 0x020A8848 | tools 0..5 with variant 6, accessories 0x130..0x138 with variant 0 |
| **`Item_FitsRucksack`** | 0x020A8924 | FALSE for 0x188 (Basket), 0x18C, 0x190..0x195 |
| **`Item_FitsToolBox`** / **`Item_FitsShelf`** / **`Item_FitsFridge`** / **`Item_FitsBeautyBox`** | 0x020A89D8 / 0x020A8A20 / 0x020A8980 / 0x020A8C98 | storage rules |
| **`Item_IsFood`** | 0x020A8CE8 | id ranges that go to the fridge |
| **`Item_GetStorageKind`** | 0x020A9350 | 0 fridge, 1 tool box, 2 shelf, 3 beauty box, 4..7 counter items, 8.. others |
| **`Item_GetStamina`** / **`Item_GetFatigue`** | 0x020A92F8 / 0x020A9324 | table values; by id with dish recipes: 0x020AB160 / 0x020AB19C |
| `Item_IsDish` | 0x020A8E10 | one of the 140 recipe dishes |
| `Item_ToGiftRow`, `Entity_ToGiftColumn`, `GetGiftReaction` | 0x020AB220, 0x020AC16C, 0x020AC8B0 | gift table (src/gift_020ab220.cpp) |

Cursed items cannot be unequipped (0x020B90B4), moved out of an equipment slot (rucksack screen
message **`RucksackMenu_ShowCursedMsg`** 0x0202924C) or sold (script 0x39E). Accessory 0x133 with
variant 0 negates friendship gains (NpcRef::AddFriendship).

## Where items are kept (GameData)

| field | offset | |
|---|---|---|
| item18 | 0x18 | equipped tool (**`Player_GetTool`** 0x020B0258, **`Player_SetTool`** 0x020B02A8; `Stamina_UseTool(item18.id)`) |
| item1C | 0x1C | item carried in the hands (**`Player_GetHeldItem`** 0x020B026C, set 0x020B02E4) |
| accessory | 0x20 | equipped accessory (**`Player_GetAccessory`** 0x020B0280, set 0x020B031C) |
| rucksack | 0x2C | ItemArray<54>; usable 18/36/54 by `Rucksack_GetLevel` |
| storage0..3 | 0x10C.. | ItemArray<162> each: fridge, tool box, shelf, beauty box |
| items0B3C | 0xB3C | ItemArray<30>: the basket (count/position at 0xFBC; **`Basket_CountItems`** 0x020B8C20) |
| stock | 0x18D4 | counters 0..999 for the bulk items 0x18D/0x18E/0x18F/0xF |

The field names `item18` / `item1C` are the tool and the carried item; storage0 is the fridge, storage1 the
tool box, storage2 the shelf and storage3 the beauty box.

## Container views (game/inventory.h, src/inventory_020b8c90.cpp, item_view_020ba278.cpp, unk/unk_02020200.cpp)

Small objects wrapping one ItemArray, built on the stack: **`RucksackView_Construct`** 0x020B8C90
(47 calls; size **`RucksackView_Size`** 0x020B8CD0), **`FridgeView_Construct`** 0x020B8D38
(storage0), **`ToolBoxView_Construct`** 0x020B8D68 (storage1; new game puts the starting tools
here), **`ShelfView_Construct`** 0x020B8D98 (storage2), **`BeautyBoxView_Construct`** 0x020B8DCC
(storage3). The mapping follows the furniture flags (`House_HasFurniture` (0x020A5FC0): 8 fridge, 0 tool box, 7 shelf,
1 beauty box; GameData::sub7808.bits) and the Item_Fits* checks in **`Inventory_AddCounterItem`**.
Operations: **`ItemView54_HasRoom`** / **`_Add`** / **`_Find`** (0x020202D8 / 0x02020374 /
0x02020460) and the same for 162 slots (0x02020504 / 0x020205A0 / 0x0202068C); C++ methods
`ItemView<N>::RemoveItems` / `HasItems`.

Inventory API:

* **`Inventory_AddItem`** (0x020B9BC8): add (amount > 0) or remove: the equipment slot of the
  item's kind (0x020B9EE8 / 0x020BA018 / 0x020BA148), the rucksack (**`Rucksack_AddItems`**
  0x020B976C), then the storage of **`Item_GetStorageKind`** (**`Fridge_AddItems`** 0x020B9A68,
  **`ToolBox_AddItems`** 0x020B9AC0, **`Shelf_AddItems`** 0x020B9B18, **`BeautyBox_AddItems`**
  0x020B9B70) or a bulk counter (**`CounterItem_Add`** 0x020B9690, only when its building exists).
  Returns the amount that did not fit.
* **`Inventory_CountItem`** (0x020B92C4, 40 calls): equipment + rucksack + 4 storages +
  counters.
* **`Inventory_SwapEquipSlot`** (0x020B90B4), per-container helpers for scripts
  (src/script_items_0212b488.cpp): `*_RemoveAll`, `*_FindItem`, `*_ClearSlot` for Rucksack,
  Fridge, ToolBox, Shelf, BeautyBox.

## Screens

* Rucksack screen, state 2 (src/rucksack_02026db8.cpp, a MenuTabState): 21 slots (0..2 the
  equipment, 3..20 one page of 18); **`RkMenu2::RkMenu2`** 0x020272C4, **`RucksackMenu_Update`**
  0x0202818C, **`RucksackMenu_MoveItem`** 0x02027AD8, **`RucksackMenu_SwapItems`** 0x02027DF4,
  slot helpers 0x02029B4C..0x02029F60.
* Storage screen, states 0x61 tool box / 0x62 shelf / 0x63 fridge / 0x64 beauty box
  (game/StorageMenu.h, src/storage_menu_0201c050.cpp, storage_menu_*.cpp): **`StoreMenu61::StoreMenu61`**
  0x0201AFEC, **`StorageMenu_Accepts`** 0x0201FC18, **`StorageMenu_ShowRejectText`** 0x0201FC78
  ("It's not a ... item." per language), page/slot drawing 0x0201E014 / 0x0201E0C4 / 0x0201F550.
* Sell screen, state 0x65: see shops-money.md.

## Shipping / income

GameData::shipment: `pendingIncome` is money still to be paid, `incomeMultiplier` a multiplier;
**`Money_PayPendingIncome`** (0x020B8BD0) pays `pendingIncome * incomeMultiplier` (max 1e9; no
multiplication when it is 0) with `AddMoney` and clears both. It is called by the player code (e.g. on
fainting, `Player_CheckFatigueLevel` 0x02109294) and by the villager code of entity 0x2E (Thomas).
Script native 0x7A (`ship`) is the shipping bin: it calls `Shipment_ShipItemScript(&shipment, ...)`, which
records the item (`Shipment_Record`) and, for type 0, adds `number * sell price * (variant + 1)^2` to
`pendingIncome` (`* (variant + 1)` only for items 0x166..0x178 and 0x2B..0x30).
