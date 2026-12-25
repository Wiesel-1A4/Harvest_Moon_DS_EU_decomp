#ifndef GAME_ITEM_H
#define GAME_ITEM_H

#include "types.h"
#include "game/Containers.h"

/*
 * Item table entry (tbl_Items, s_ItemTable: 405 x 12 bytes, indexed by internal item id).
 * The table symbol starts at the sell price; the u32 at +8 holds the *next* item's buy price
 * (pre-decomp notes: the real record is probably {buy, sell, ...} based 4 bytes earlier).
 */
struct ItemData {
    u32 sellPrice;  /* 0x0 */
    s8 stamina;     /* 0x4 */
    s8 fatigue;     /* 0x5 */
    s8 flagA;       /* 0x6 */
    s8 flagB;       /* 0x7 */
    u32 unk8;       /* 0x8: buy price of item id+1 */
};

typedef char __check_ItemData_size[(sizeof(ItemData) == 12) ? 1 : -1];

/* Recipe table s_RecipeTable: recipe index <-> dish item id (140 entries). */
struct RecipeItem {
    int recipe;
    int item;
};

#define NUM_RECIPES 140
#define RECIPE_MAX_INGREDIENTS 8

int Recipe_GetDish(int recipe);                       /* 0x0209E39C */
int Dish_GetRecipe(int item);                         /* 0x0209E3D4 */
int Recipe_GetIngredients(Item *out, int recipe);     /* 0x0209E408: returns the count */

int Item_ToMsgIndex(int id, int variant);             /* 0x020A9470: itemmsg entry, -1 if none */
BOOL Item_GetName(const Item *item, char *buf);       /* 0x020AB0E0: at most 0x5C bytes */
BOOL Item_IsDish(const Item *item);                   /* 0x020A8E10 */
u32 Item_GetSellPrice(int item);
int Item_ToGiftRow(int item, int variant);
int Entity_ToGiftColumn(int entity);
int GetGiftReaction(int entity, int item, int variant);

#endif
