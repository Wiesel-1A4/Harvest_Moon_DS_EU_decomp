# Shops, money and medals

Function names are those of the source (config/eur/arm9/symbols.txt). Guesses are marked *guess*.

## Money and medals (src/unk/unk_020afba4.cpp, entity_0209917c.cpp, GameData.h)

`GameData::money` (+0x10) and `GameData::medals` (+0x14), both capped at `MONEY_MAX` (1e9):
`GetMoney` 0x020B00C4, `AddMoney` 0x020B00EC (logs the amount as income or expense of today, clamps
at 0; reaching the cap sets flag 0x792), `SetMoney` 0x020B01DC, `GetMedals` / `AddMedals` /
`SetMedals` 0x020B00D8 / 0x020B01AC / 0x020B0218 (C++ linkage, mangled names).

Money log (`Unk6220`, GameData+0x6220): `moneyLog[36]` of {income, expense}: [0..29] the days of
the current season, [30] best day, [31] best season, [32..34] totals of the last three seasons,
with the dates of the records at +0x6220..0x6226 (`MoneyLog_GetBestDay/SeasonIncome/ExpenseDate`;
`MoneyLog_HasEntryOver100000` picks the graph scale). Shipped counts per shippable item:
`Shipment_GetCount` / `_AddCount` / `_SetCount` (capped at 1e9), `Shipment_GetCounterIndex` (item -> counter). `MoneyLog_AddIncome` / `MoneyLog_AddExpense`
(0x020992E0 / 0x02099318), `MoneyLog_GetIncome` / `GetExpense` (day or `MONEY_LOG_TOTAL`),
`MoneyLog_GetSeasonTotal` (0x020991D0), **`MoneyLog_SetDay`** (0x02099354: sets a day and updates
the best-day / best-season records).

Pending income GameData::shipment: see items-inventory.md (**`Money_PayPendingIncome`** 0x020B8BD0).

## Shop screens (game/Shop.h, game/ShopState.h)

Each shop is a state of the field scene's state machine: a talk window with its own screen
(`TalkScreenState`, ctor TalkScreenMain_Construct) showing the shopkeeper, the money ("%10dG") and a scrolling
price list (`TextWindow` + `ListCursor`). The goods table of each shop is static data of its TU
(`s_Goods_*`, entries `ShopEntry`, 0x18 bytes: text, icon {item id, variant}, `unkC` (quantity selector),
price, goods id). Entries are shown when **`Shop_IsGoodsAvailable`** (0x0206A798) holds for their goods id.
Leaving runs a script and changes to the state passed to the constructor. States 0x42..0x46 are
also reached from the telephone menu.

| state | file | shop | constructor |
|---|---|---|---|
| 0x42 | src/shop_0207eaf0.cpp | Poultry Farm | **`ShopState42::ShopState42`** 0x0207EAF0 |
| 0x43 | src/shop_02081ce8.cpp | Yodel Ranch | **`ShopState43::ShopState43`** 0x02081CE8 |
| 0x44 | src/shop_02077b48.cpp | Supermarket | **`ShopState44::ShopState44`** 0x02077B48 |
| 0x45 | src/shop_02073e80.cpp | Saibara | **`ShopState45::ShopState45`** 0x02073E80 |
| 0x46 | src/shop_02075478.cpp | Gotz | **`ShopState46::ShopState46`** 0x02075478 |
| 0x47 | src/shop_02076b70.cpp | Vesta's farm (`s_Goods_VestaFarm`) | **`ShopState47::ShopState47`** 0x02076B70 |
| 0x48 | src/shop_menu_0206e630.cpp | Van's shop, the `ShopMenu` class (`s_Goods_Van`) | **`ShopState48::ShopState48`** 0x0206E630 |
| 0x49 | src/shop_02081078.cpp | Thomas: meals (`s_Goods_Thomas`) | **`ShopState49::ShopState49`** 0x02081078 |
| 0x4A | src/shop_02079a80.cpp | Jet, entity 0xAC (`s_Goods_Jet`) | **`ShopState4A::ShopState4A`** 0x02079A80 |
| 0x4B | src/shop_0207c708.cpp | Roller, entity 0xA8: goods for medals (recipe books; `s_Goods_Roller`) | **`ShopState4B::ShopState4B`** 0x0207C708 |
| 0x4C | src/medal_shop_0207b178.cpp | medal exchange | **`MedalShop_Construct`** 0x0207B178 |
| 0x4D | src/shop_02072dc8.cpp | Blue Bar (`s_Goods_BlueBar`): meals; buying may raise NPC 3's (Muffy) affection | **`Shop4D_Construct`** 0x02072DC8 |
| 0x4E | src/shop_020801e4.cpp | beach cafe (`s_Goods_BeachCafe`): meals (spaghetti 0xB3) | **`ShopState4E::ShopState4E`** 0x020801E4 |
| 0x65 | src/sell_menu_0206fc2c.cpp | selling from the rucksack | **`SellMenu60::SellMenu60`** 0x0206FC2C |

Every shop TU has the same vtable layout, named `ShopNN_Dtor`, `_DeletingDtor`, `_Update`,
`_Draw`, `_LoadVram` (vfunc14), `_Leave` (vfunc18) and `_Buy` (the purchase helper); state 0x48 names
them `ShopMenu_*`. The talk lines are scripts (state 0x42: greeting 0x3BE, leave 0x3B4, no money 0x3B5,
no room 0x3B6).

Shared helpers (src/shop_0206a694.cpp, `ShopStock` = ListCursor + limits, 0x24 bytes):

* **`Shop_CalcBuyLimits`** 0x0206CD78: room in the counter store / storage / rucksack and the
  number affordable (money or medals) -> `ShopStock::maxCount`.
* **`Shop_Buy`** 0x0206D55C: builds the rucksack and storage views, hands the items out and pays
  (`AddMoney(-price)` or `AddMedals`); the result selects the script.
* **`Shop_ApplyPurchase`** 0x0206C6E8: effects of goods ids (flags, rucksack level, animals,
  furniture ...); TRUE = rebuild the list.
* **`Shop_CanAfford`** / **`Shop_CanAffordMedals`** 0x0206D894 / 0x0206D8B4,
  **`Shop_IsSpecialGoodsAvailable`** 0x0206D8D4 (goods 0x7A..0x8B: a DVD not yet owned from a range of
  numbers, with sale dates).
* Availability examples from **`Shop_IsGoodsAvailable`**: animal goods need an animal of that kind
  (`Animal_Count`), seeds are sold from the last day of the previous season, goods 0x17 (the Blue
  Feather, item 0x0B) when one candidate's affection is >= 50000 (and GameFlag 0x6DE is clear),
  furniture goods when not yet owned (`House_HasFurniture` (0x020A5FC0)).

`ListCursor` (0x1C bytes, game/ListCursor.h, a plain struct): set up by **`ListCursor_Init`** 0x02069B88, driven by **`ListCursor_Update`** 0x02069C18 (returns
the index, -1 cancel, -2 chosen) and drawn by **`ListCursor_DrawSprite`** 0x02069FC4; quantity
selector **`ListCursor_UpdateQuantity`** 0x0206A03C, **`ListCursor_ShowQuantity`** 0x0206A4E8,
**`ListCursor_DrawQuantity`** 0x0206A5E8, **`ListCursor_ClearQuantity`** 0x0206A694. Also used
by non-shop list menus.

## Selling (state 0x65)

The sell screen reuses the rucksack grid (21 slots) over a talk window. Three modes: a quantity
dialog (**`SellMenu_OpenQuantityDialog`** 0x02072A00, script 0x3A0), one item
(**`SellMenu_SellOne`** 0x02072AF4, script 0x39C), the whole stack (**`SellMenu_SellStack`**
0x02072BD8, script 0x39D); cursed items give script 0x39E. The script does the sale; the item is
removed by **`SellMenu_Update`** (0x02070B4C) once the money changed (`moneyBefore`). The offered
value is a random 1.1..1.65 times a price: the item's sell price times (variant + 1) squared, times
(variant + 1) for items 0x166..0x178, a table of their own for the accessories 0x129 and 0x12F..0x138,
and fixed 10000 / 1000000 for the items 0x1F / 0x20.

## Medals

Medals are won at the card table (states 0x68..0x6A, see minigames.md), can be bought in state 0x4C for
10 G each (**`MedalShop_Update`** 0x0207B9B0 uses both AddMoney and AddMedals) and are spent in state
0x4B (`AddMedals(-price)`).
