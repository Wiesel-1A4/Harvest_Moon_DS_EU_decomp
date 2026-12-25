#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include "game/ListCursor.h"

/*
 * Shops (src/shop_0206a694.cpp helpers, src/shop_menu_0206e630.cpp shop menu state 0x48):
 * the goods list cursor plus the purchase state (0x24 bytes, ShopMenu+0x2560).
 *  - Shop_IsGoodsAvailable(stock, goods) / Shop_IsSpecialGoodsAvailable(stock, goods): is the goods id available
 *    (Shop_IsSpecialGoodsAvailable for the special goods 0x7A..0x8B, which pick one of the item ids 0..0x2F3
 *    whose obtained-flag (0x47 + id) is clear);
 *  - Shop_CalcBuyLimits: room and money limits for one goods (fills the fields below);
 *  - Shop_Buy: buy (hands the items out, pays with money or medals);
 *  - Shop_ApplyPurchase: effects of a bought goods (flags, rucksack level, ...);
 *  - Shop_CanAfford / Shop_CanAffordMedals: price <= money / medals.
 */
struct ShopStock {
    ListCursor cursor;  /* 0x00: cursor.unkC = the scene (goods 0x59..0x5F test SpriteWork_GetTeamMask(scene + 0x3314)) */
    s16 specialCap;     /* 0x1C: room in a counter store (Building_GetStock/Building_AddStock type specialType) */
    s8 storageCap;      /* 0x1E: room in the storage of type storageType */
    s8 rucksackCap;     /* 0x1F: room in the rucksack */
    s8 maxCount;        /* 0x20: number that can be bought (room and money), 0 = none */
    s8 specialType;     /* 0x21 */
    s8 storageType;     /* 0x22 */
    u8 pad23;
};

typedef char __check_ShopStock_size[(sizeof(ShopStock) == 0x24) ? 1 : -1];

/* Icon of a shop goods: the Item it shows. */
struct ShopIcon {
    int id;        /* 0x0: icon = Item id of the goods, -1 = none */
    int variant;   /* 0x4: Item variant */
};

/*
 * Shop table entry (0x18 bytes): the goods tables are static data of each shop TU (at +0xF4 of
 * its .rodata), copied into a list of the entries shown (.bss).
 */
struct ShopEntry {
    s16 text;      /* 0x00: name: cons_msg block 0xB string text + base; -1 ends the table */
    ShopIcon icon; /* 0x04 */
    int unkC;      /* 0x0C: 0 = bought one at a time */
    u32 price;     /* 0x10 */
    int item;      /* 0x14: goods id (Shop_IsGoodsAvailable / Shop_ApplyPurchase; -1 = always available) */
};

typedef char __check_ShopEntry_size[(sizeof(ShopEntry) == 0x18) ? 1 : -1];

#endif
