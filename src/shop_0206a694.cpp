/*
 * Shop helpers (include/game/Shop.h): goods availability (Shop_IsGoodsAvailable, Shop_IsSpecialGoodsAvailable), buy
 * limits (Shop_CalcBuyLimits), buying (Shop_Buy), effects of bought goods (Shop_ApplyPurchase), price
 * checks, and clearing the quantity selector (ListCursor_ClearQuantity).
 */

#include "game/GameData.h"
#include "game/Shop.h"
#include "game/inventory.h"
#include "game/GameClock.h"
#include "game/npc.h"


void Rucksack_SetLevel(int level);

/* Date range of a special shop goods (8 bytes, Shop_IsSpecialGoodsAvailable): available from
   MakeTime(start) on (compared with GameData::unk8E58) until ... (compared with GameData::time). */
struct DateRange {
    u8 y0;    /* 0x0: 1-based */
    u8 s0;    /* 0x1 */
    u16 d0;   /* 0x2: 1-based */
    u8 y1;    /* 0x4 */
    u8 s1;    /* 0x5 */
    u16 d1;   /* 0x6 */
};
/* The two single date ranges of goods 0x89 / 0x8A (static data of the original TU, addressed from the
   .rodata section start: ldr =s_ShopGoodsTable; ldrb [#0xdbc], ldrh from s_shop_0206a694_0 = section + 0xD00). */
struct SpecialRodata {
    u8 pad[0xdbc];
    DateRange r89;   /* 0xDBC */
    DateRange r8a;   /* 0xDC4 */
};
namespace sgv { extern "C" const SpecialRodata s_ShopGoodsTable; }
extern "C" {
void _Z8AddMoneyi(int amount);
void _Z9AddMedalsi(int amount);

extern const Item s_ShopGoodsTable[];  /* goods table (static in the original: addressed from the section start) */
extern const DateRange s_DvdSaleDates_02[];
extern const DateRange s_DvdSaleDates_03[];
extern const DateRange s_DvdSaleDates_04[];
extern const DateRange s_DvdSaleDates_05[];
extern const DateRange s_DvdSaleDates_06[];
extern const DateRange s_DvdSaleDates_07[];
extern const DateRange s_DvdSaleDates_08[];
extern const DateRange s_DvdSaleDates_09[];
extern const DateRange s_DvdSaleDates_10[];
extern const DateRange s_DvdSaleDates_11[];
extern const DateRange s_DvdSaleDates_12[];
extern const DateRange s_DvdSaleDates_13[];
extern const DateRange s_DvdSaleDates_14[];
extern char s_shop_0206a694_0[];
extern const DateRange s_DvdSaleDates_15[];
extern const char s_Txt_ListCursor_UpdateQuantity_0[];
extern char vtbl_ClockVar[];
extern GameData *g_GameData;
void _ZN18ScopedRucksackViewD1Ev(RucksackViewObj *self);
BOOL ItemView54_HasRoom(RucksackViewObj *view, const Item *item, int count);
int ItemView54_Add(RucksackViewObj *view, const Item *item, int amount);
u32 ItemView54_Find(RucksackViewObj *view, const Item *item, u32 start);
BOOL ItemView162_HasRoom(ItemViewObj *view, const Item *item, int count);
int ItemView162_Add(ItemViewObj *view, const Item *item, int amount);
u32 ItemView162_Find(ItemViewObj *view, const Item *item, u32 start);
void TextRenderer_PrintTiles(TextRenderer *renderer, TextWindow *window, int x, int y, const char *fmt, ...);
void _ZN17ScopedStorageViewD1Ev(void *self);
void Shop_CalcBuyLimits(ShopStock *self, s16 id, s8 variant, u32 price, bool medals);
int Shop_IsSpecialGoodsAvailable(ShopStock *self, int id);
BOOL Animal_Count(int a, int b);
BOOL _Z12GetEventFlagj(int flag);
int GameVar_Get(int id);
void House_SetFurniture(int id, int value);
BOOL House_HasFurniture(int id);
int Building_GetStock(int x);
void Building_AddStock(int x, s16 n);
int Building_Count(int x);
int Item_GetStorageKind(const Item *item);
int Child_GetAffection(void);
RucksackViewObj *RucksackView_Construct(RucksackViewObj *self);
u32 RucksackView_Size(RucksackViewObj *self);
ItemViewObj *FridgeView_Construct(ItemViewObj *self);
ItemViewObj *ToolBoxView_Construct(ItemViewObj *self);
ItemViewObj *ShelfView_Construct(ItemViewObj *self);
ItemViewObj *BeautyBoxView_Construct(ItemViewObj *self);
BOOL Inventory_CountItem(const Item *item);
void _Z8MakeTimeiiiii(void);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int id);
u8 GameCounter_Get(int id);
u32 SpriteWork_GetTeamMask(void *obj);

/* Stack views whose destructor calls the compiler adds at every return. */
struct RucksackView : RucksackViewObj {
    RucksackView() { RucksackView_Construct(this); }
    ~RucksackView() { _ZN18ScopedRucksackViewD1Ev(this); }
};
struct StorageView : ItemViewObj {
    ~StorageView() { _ZN17ScopedStorageViewD1Ev(this); }
};

// 0x0206a694
void ListCursor_ClearQuantity(ListCursor *self, TextWindow *window, TextRenderer *renderer) {
    TextRenderer_PrintTiles(renderer, window, self->qtyX, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
    TextRenderer_PrintTiles(renderer, window, self->qtyX + 3, self->index * self->rowStep + self->qtyY, s_Txt_ListCursor_UpdateQuantity_0);
    TextRenderer_PrintTiles(renderer, window, self->qtyX + 3, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
    TextRenderer_PrintTiles(renderer, window, self->qtyX + 1, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
    TextRenderer_PrintTiles(renderer, window, self->qtyX + 2, self->index * self->rowStep + self->qtyY + 1, s_Txt_ListCursor_UpdateQuantity_0);
}

/* Copies a table Item high halfword first, as the ROM does. */
static inline void CopyItem(Item *dst, const Item *src) {
    ((u16 *)dst)[1] = ((const u16 *)src)[1];
    ((u16 *)dst)[0] = ((const u16 *)src)[0];
}

// 0x0206a798
BOOL Shop_IsGoodsAvailable(ShopStock *self, int id) {
    if (id == -1) {
        return TRUE;
    }
    switch (id) {
    case 0x00:
        if (Animal_Count(3, -1)) {
            return TRUE;
        }
        break;
    case 0x01:
        if (g_GameData->unk61EC[12].flag) {
            return TRUE;
        }
        break;
    case 0x02:
        if (Animal_Count(4, -1)) {
            return TRUE;
        }
        break;
    case 0x03: {
        Item item;
        item.id = 0x12e;
        item.variant = 0;
        item.unk3 = 1;
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x04:
        if (Animal_Count(1, -1)) {
            return TRUE;
        }
        break;
    case 0x05:
        if (Animal_Count(2, -1)) {
            return TRUE;
        }
        break;
    case 0x06: {
        Item item;
        item.id = 10;
        item.variant = 0;
        item.unk3 = 0;
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x07: {
        Item item;
        item.id = 12;
        item.variant = 0;
        item.unk3 = 0;
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x08: {
        Item item;
        item.id = 7;
        item.variant = 0;
        item.unk3 = 0;
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x09: {
        Item item;
        item.id = 6;
        item.variant = 0;
        item.unk3 = 0;
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x0a:
    case 0x0b:
    case 0x0c:
    case 0x0d:
        if (GameClockObj()->GetSeason() == 3) {
            if (GameClockObj()->GetDay() == 29) {
                return TRUE;
            }
        } else if (GameClockObj()->GetSeason() == 0) {
            if ((u32)GameClockObj()->GetDay() < 30) {
                return TRUE;
            }
        }
        break;
    case 0x0e:
    case 0x0f:
    case 0x10:
    case 0x11:
        if (GameClockObj()->GetSeason() == 0) {
            if (GameClockObj()->GetDay() == 29) {
                return TRUE;
            }
        } else if (GameClockObj()->GetSeason() == 1) {
            if ((u32)GameClockObj()->GetDay() < 30) {
                return TRUE;
            }
        }
        break;
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
        if (GameClockObj()->GetSeason() == 1) {
            if (GameClockObj()->GetDay() == 29) {
                return TRUE;
            }
        } else if (GameClockObj()->GetSeason() == 2) {
            if ((u32)GameClockObj()->GetDay() < 30) {
                return TRUE;
            }
        }
        break;
    case 0x16:
        if (g_GameData->unk61EC[4].flag) {
            return TRUE;
        }
        break;
    case 0x17:
        if (NpcRef(2).GetAffection() >= 50000 || NpcRef(3).GetAffection() >= 50000 ||
             NpcRef(4).GetAffection() >= 50000 || NpcRef(0xe).GetAffection() >= 50000 ||
             NpcRef(7).GetAffection() >= 50000 || NpcRef(0x27).GetAffection() >= 50000 ||
             NpcRef(0x25).GetAffection() >= 50000 || NpcRef(0x24).GetAffection() >= 50000 ||
             NpcRef(0x26).GetAffection() >= 50000 || NpcRef(0x23).GetAffection() >= 50000 ||
             NpcRef(0x32).GetAffection() >= 50000 || NpcRef(0x31).GetAffection() >= 50000 ||
            NpcRef(0x2d).GetAffection() >= 50000 || NpcRef(0x33).GetAffection() >= 50000) {
            if (!GameFlag_Test(0x6de)) {
                return TRUE;
            }
        }
        break;
    case 0x18:
        if (!GameFlag_Test(0x6df)) {
            return TRUE;
        }
        break;
    case 0x19:
        if (!GameFlag_Test(0x6e0)) {
            return TRUE;
        }
        break;
    case 0x1a:
        if (GameCounter_Get(0x23) >= 7 && !GameFlag_Test(0x6e1)) {
            return TRUE;
        }
        break;
    case 0x1b:
        if (g_GameData->unk61EC[5].flag && !House_HasFurniture(0x11)) {
            return TRUE;
        }
        break;
    case 0x1c:
        if (g_GameData->unk61EC[5].flag && !House_HasFurniture(0x12)) {
            return TRUE;
        }
        break;
    case 0x1d:
        if (g_GameData->unk61EC[5].flag && !House_HasFurniture(0x13)) {
            return TRUE;
        }
        break;
    case 0x1e:
        if (g_GameData->unk61EC[5].flag && !House_HasFurniture(0x14)) {
            return TRUE;
        }
        break;
    case 0x1f:
        if (g_GameData->unk61EC[5].flag && !House_HasFurniture(0x15)) {
            return TRUE;
        }
        break;
    case 0x20:
        if (g_GameData->unk61EC[5].flag && !House_HasFurniture(0x16)) {
            return TRUE;
        }
        break;
    case 0x21:
        if (g_GameData->sub7808.unk0 != 2 && House_HasFurniture(2)) {
            return TRUE;
        }
        break;
    case 0x22:
        if (g_GameData->sub7808.unk0 == 2 && !g_GameData->unk61EC[7].flag) {
            return TRUE;
        }
        break;
    case 0x23:
        if (g_GameData->sub7808.unk0 == 2 && !g_GameData->unk61EC[8].flag) {
            return TRUE;
        }
        break;
    case 0x24:
        if (g_GameData->sub7808.unk0 == 2 && !g_GameData->unk61EC[11].flag) {
            return TRUE;
        }
        break;
    case 0x25:
        return TRUE;
    case 0x26:
        return TRUE;
    case 0x27:
        if (!g_GameData->unk61EC[0].flag) {
            return TRUE;
        }
        break;
    case 0x28:
        if (!g_GameData->unk61EC[4].flag) {
            return TRUE;
        }
        break;
    case 0x29:
        if (Building_Count(1) > 0 && Building_Count(2) > 0 && !g_GameData->unk61EC[5].flag) {
            return TRUE;
        }
        break;
    case 0x2a:
        if (!g_GameData->unk61EC[1].flag) {
            return TRUE;
        }
        break;
    case 0x2b:
        if (!g_GameData->unk61EC[2].flag) {
            return TRUE;
        }
        break;
    case 0x2c:
        if (!g_GameData->unk61EC[3].flag) {
            return TRUE;
        }
        break;
    case 0x2d:
        if (GameVar_Get(0x62) && !g_GameData->unk61EC[6].flag) {
            return TRUE;
        }
        break;
    case 0x2e:
        if (!g_GameData->unk61EC[12].flag) {
            return TRUE;
        }
        break;
    case 0x2f:
        if (GameVar_Get(0x61)) {
            return TRUE;
        }
        break;
    case 0x30:
        if (GameVar_Get(0x90)) {
            return TRUE;
        }
        break;
    case 0x31:
        if (GameVar_Get(0x91) == 1) {
            return TRUE;
        }
        break;
    case 0x32:
        if (GameVar_Get(0x91) == 2) {
            return TRUE;
        }
        break;
    case 0x33:
        if (GameVar_Get(0x91) == 3) {
            return TRUE;
        }
        break;
    case 0x34: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[61]);
        if (GameFlag_Test(0x76c) && GameFlag_Test(0x772) && GameFlag_Test(0x778) && GameFlag_Test(0x77e) &&
            GameFlag_Test(0x784) && GameFlag_Test(0x78a) && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x35: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[62]);
        if (GameFlag_Test(0x76d) && GameFlag_Test(0x773) && GameFlag_Test(0x779) && GameFlag_Test(0x77f) &&
            GameFlag_Test(0x785) && GameFlag_Test(0x78b) && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x36: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[63]);
        if (GameFlag_Test(0x76e) && GameFlag_Test(0x774) && GameFlag_Test(0x77a) && GameFlag_Test(0x780) &&
            GameFlag_Test(0x786) && GameFlag_Test(0x78c) && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x37: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[64]);
        if (GameFlag_Test(0x76f) && GameFlag_Test(0x775) && GameFlag_Test(0x77b) && GameFlag_Test(0x781) &&
            GameFlag_Test(0x787) && GameFlag_Test(0x78d) && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x38: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[65]);
        if (GameFlag_Test(0x770) && GameFlag_Test(0x776) && GameFlag_Test(0x77c) && GameFlag_Test(0x782) &&
            GameFlag_Test(0x788) && GameFlag_Test(0x78e) && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x39: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[66]);
        if (GameFlag_Test(0x771) && GameFlag_Test(0x777) && GameFlag_Test(0x77d) && GameFlag_Test(0x783) &&
            GameFlag_Test(0x789) && GameFlag_Test(0x78f) && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x3a: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[67]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x3b: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[68]);
        if (GameCounter_Get(0x28) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x3c: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[69]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x3d: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[70]);
        if (GameCounter_Get(0x29) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x3e: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[71]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x3f: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[72]);
        if (GameCounter_Get(0x2a) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x60: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[73]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x61: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[74]);
        if (GameCounter_Get(0x24) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x62: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[75]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x63: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[76]);
        if (GameCounter_Get(0x25) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x64: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[77]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x65: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[78]);
        if (GameCounter_Get(0x26) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x66: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[79]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x67: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[80]);
        if (GameCounter_Get(0x27) >= 30 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x68: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[81]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x69: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[82]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x6a: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[83]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x6b: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[84]);
        if (!Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x6c: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[85]);
        if (GameFlag_Test(0x732) == 1 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x6d: {
        Item item;
        CopyItem(&item, &s_ShopGoodsTable[86]);
        if (GameFlag_Test(0x732) == 1 && !Inventory_CountItem(&item)) {
            return TRUE;
        }
        break;
    }
    case 0x6e:
        if (!GameFlag_Test(0x735)) {
            return TRUE;
        }
        break;
    case 0x6f:
        if (!GameFlag_Test(0x736)) {
            return TRUE;
        }
        break;
    case 0x70:
        if (!GameFlag_Test(0x737)) {
            return TRUE;
        }
        break;
    case 0x71:
        if (!GameFlag_Test(0x738)) {
            return TRUE;
        }
        break;
    case 0x72:
        if (!GameFlag_Test(0x739)) {
            return TRUE;
        }
        break;
    case 0x73:
        if (!GameFlag_Test(0x73a)) {
            return TRUE;
        }
        break;
    case 0x74:
        if (!GameFlag_Test(0x73b)) {
            return TRUE;
        }
        break;
    case 0x75:
        if (!GameFlag_Test(0x73c)) {
            return TRUE;
        }
        break;
    case 0x76:
        if (GameFlag_Test(0x73c) == 1 && !GameFlag_Test(0x73d)) {
            return TRUE;
        }
        break;
    case 0x77:
        return TRUE;
    case 0x78:
        return TRUE;
    case 0x79:
        if (_Z12GetEventFlagj(0x287)) {
            return TRUE;
        }
        break;
    case 0x40:
        if (!GameFlag_Test(0x2e)) {
            return TRUE;
        }
        break;
    case 0x41:
        if (!GameFlag_Test(0x2f)) {
            return TRUE;
        }
        break;
    case 0x42:
        if (!GameFlag_Test(0x30)) {
            return TRUE;
        }
        break;
    case 0x43:
        if (!GameFlag_Test(0x31)) {
            return TRUE;
        }
        break;
    case 0x44:
        if (!GameFlag_Test(0x32)) {
            return TRUE;
        }
        break;
    case 0x45:
        if (!GameFlag_Test(0x33)) {
            return TRUE;
        }
        break;
    case 0x46:
        if (!GameFlag_Test(0x34)) {
            return TRUE;
        }
        break;
    case 0x47:
        if (!GameFlag_Test(0x35)) {
            return TRUE;
        }
        break;
    case 0x48:
        if (!GameFlag_Test(0x36)) {
            return TRUE;
        }
        break;
    case 0x49:
        if (!GameFlag_Test(0x37)) {
            return TRUE;
        }
        break;
    case 0x4a:
        if ((_Z12GetEventFlagj(0x10a) || _Z12GetEventFlagj(0xcb) || _Z12GetEventFlagj(0xd1) || _Z12GetEventFlagj(0xd8) ||
             _Z12GetEventFlagj(0xdf) || _Z12GetEventFlagj(0x106) || _Z12GetEventFlagj(0x10d) || _Z12GetEventFlagj(0x118) ||
             _Z12GetEventFlagj(0x11e)) &&
            !GameFlag_Test(0x38)) {
            return TRUE;
        }
        break;
    case 0x4b:
        if ((_Z12GetEventFlagj(0x10a) || _Z12GetEventFlagj(0xcb) || _Z12GetEventFlagj(0xd1) || _Z12GetEventFlagj(0xd8) ||
             _Z12GetEventFlagj(0xdf) || _Z12GetEventFlagj(0x106) || _Z12GetEventFlagj(0x10d) || _Z12GetEventFlagj(0x118) ||
             _Z12GetEventFlagj(0x11e)) &&
            !GameFlag_Test(0x39)) {
            return TRUE;
        }
        break;
    case 0x4c:
        if ((_Z12GetEventFlagj(0x10a) || _Z12GetEventFlagj(0xcb) || _Z12GetEventFlagj(0xd1) || _Z12GetEventFlagj(0xd8) ||
             _Z12GetEventFlagj(0xdf) || _Z12GetEventFlagj(0x106) || _Z12GetEventFlagj(0x10d) || _Z12GetEventFlagj(0x118) ||
             _Z12GetEventFlagj(0x11e)) &&
            !GameFlag_Test(0x3a)) {
            return TRUE;
        }
        break;
    case 0x4d:
        if ((_Z12GetEventFlagj(0x10a) || _Z12GetEventFlagj(0xcb) || _Z12GetEventFlagj(0xd1) || _Z12GetEventFlagj(0xd8) ||
             _Z12GetEventFlagj(0xdf) || _Z12GetEventFlagj(0x106) || _Z12GetEventFlagj(0x10d) || _Z12GetEventFlagj(0x118) ||
             _Z12GetEventFlagj(0x11e)) &&
            !GameFlag_Test(0x3b)) {
            return TRUE;
        }
        break;
    case 0x4e:
        if ((_Z12GetEventFlagj(0x10a) || _Z12GetEventFlagj(0xcb) || _Z12GetEventFlagj(0xd1) || _Z12GetEventFlagj(0xd8) ||
             _Z12GetEventFlagj(0xdf) || _Z12GetEventFlagj(0x106) || _Z12GetEventFlagj(0x10d) || _Z12GetEventFlagj(0x118) ||
             _Z12GetEventFlagj(0x11e)) &&
            !GameFlag_Test(0x3c)) {
            return TRUE;
        }
        break;
    case 0x4f:
        if (Child_GetAffection() > 0xf0 && !GameFlag_Test(0x3d)) {
            return TRUE;
        }
        break;
    case 0x50:
        if (Child_GetAffection() > 0xf0 && !GameFlag_Test(0x3e)) {
            return TRUE;
        }
        break;
    case 0x51:
        if (Child_GetAffection() > 0xf0 && !GameFlag_Test(0x3f)) {
            return TRUE;
        }
        break;
    case 0x52:
        if (Child_GetAffection() > 0xf0 && !GameFlag_Test(0x40)) {
            return TRUE;
        }
        break;
    case 0x53:
        if (Child_GetAffection() > 0xf0 && !GameFlag_Test(0x41)) {
            return TRUE;
        }
        break;
    case 0x54:
        if (GameVar_Get(100) && !GameFlag_Test(0x42)) {
            return TRUE;
        }
        break;
    case 0x55:
        if (GameVar_Get(100) && !GameFlag_Test(0x43)) {
            return TRUE;
        }
        break;
    case 0x56:
        if (GameVar_Get(100) && !GameFlag_Test(0x44)) {
            return TRUE;
        }
        break;
    case 0x57:
        if (GameVar_Get(100) && !GameFlag_Test(0x45)) {
            return TRUE;
        }
        break;
    case 0x58:
        if (GameVar_Get(100) && !GameFlag_Test(0x46)) {
            return TRUE;
        }
        break;
    case 0x59:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x40)) {
            return TRUE;
        }
        break;
    case 0x5a:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x8)) {
            return TRUE;
        }
        break;
    case 0x5b:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x2)) {
            return TRUE;
        }
        break;
    case 0x5c:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x20)) {
            return TRUE;
        }
        break;
    case 0x5d:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x1)) {
            return TRUE;
        }
        break;
    case 0x5e:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x4)) {
            return TRUE;
        }
        break;
    case 0x5f:
        if (self->cursor.unkC != 0 && (SpriteWork_GetTeamMask((u8 *)self->cursor.unkC + 0x3314) & 0x10)) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x0206c6e8
BOOL Shop_ApplyPurchase(ShopStock *self, int id) {
    if (id == -1) {
        return FALSE;
    }
    if ((u32)(id - 0x7a) <= 0x8b - 0x7a) {
        GameFlag_Set(Shop_IsSpecialGoodsAvailable(self, id) + 0x47);
        GameFlag_Set(id + 0x6c7);
        return TRUE;
    }
    GameFlag_Set(id + 0x6c7);
    switch (id) {
    case 3:
        return TRUE;
    case 6:
        return TRUE;
    case 7:
        return TRUE;
    case 8:
        return TRUE;
    case 9:
        return TRUE;
    case 23:
        return TRUE;
    case 24:
        return TRUE;
    case 25:
        Rucksack_SetLevel(1);
        return TRUE;
    case 26:
        Rucksack_SetLevel(2);
        return TRUE;
    case 27:
        House_SetFurniture(0x11, 1);
        return TRUE;
    case 28:
        House_SetFurniture(0x12, 1);
        return TRUE;
    case 29:
        House_SetFurniture(0x13, 1);
        return TRUE;
    case 30:
        House_SetFurniture(0x14, 1);
        return TRUE;
    case 31:
        House_SetFurniture(0x15, 1);
        return TRUE;
    case 32:
        House_SetFurniture(0x16, 1);
        return TRUE;
    case 33:
        return TRUE;
    case 34:
        return TRUE;
    case 35:
        return TRUE;
    case 36:
        return TRUE;
    case 37:
        return TRUE;
    case 38:
        return TRUE;
    case 39:
        return TRUE;
    case 40:
        return TRUE;
    case 41:
        return TRUE;
    case 42:
        return TRUE;
    case 43:
        return TRUE;
    case 44:
        return TRUE;
    case 45:
        return TRUE;
    case 46:
        return TRUE;
    case 52:
        return TRUE;
    case 53:
        return TRUE;
    case 54:
        return TRUE;
    case 55:
        return TRUE;
    case 56:
        return TRUE;
    case 57:
        return TRUE;
    case 58:
        return TRUE;
    case 59:
        return TRUE;
    case 60:
        return TRUE;
    case 61:
        return TRUE;
    case 62:
        return TRUE;
    case 63:
        return TRUE;
    case 96:
        return TRUE;
    case 97:
        return TRUE;
    case 98:
        return TRUE;
    case 99:
        return TRUE;
    case 100:
        return TRUE;
    case 101:
        return TRUE;
    case 102:
        return TRUE;
    case 103:
        return TRUE;
    case 104:
        return TRUE;
    case 105:
        return TRUE;
    case 106:
        return TRUE;
    case 107:
        return TRUE;
    case 108:
        return TRUE;
    case 109:
        return TRUE;
    case 110:
        GameFlag_Set(0x34f);
        return TRUE;
    case 111:
        GameFlag_Set(0x35e);
        return TRUE;
    case 112:
        GameFlag_Set(0x35f);
        return TRUE;
    case 113:
        GameFlag_Set(0x360);
        return TRUE;
    case 114:
        GameFlag_Set(0x361);
        return TRUE;
    case 115:
        GameFlag_Set(0x362);
        return TRUE;
    case 116:
        GameFlag_Set(0x363);
        return TRUE;
    case 117:
        House_SetFurniture(3, 1);
        return TRUE;
    case 118:
        House_SetFurniture(4, 1);
        return TRUE;
    case 64:
        GameFlag_Set(0x2e);
        return TRUE;
    case 65:
        GameFlag_Set(0x2f);
        return TRUE;
    case 66:
        GameFlag_Set(0x30);
        return TRUE;
    case 67:
        GameFlag_Set(0x31);
        return TRUE;
    case 68:
        GameFlag_Set(0x32);
        return TRUE;
    case 69:
        GameFlag_Set(0x33);
        return TRUE;
    case 70:
        GameFlag_Set(0x34);
        return TRUE;
    case 71:
        GameFlag_Set(0x35);
        return TRUE;
    case 72:
        GameFlag_Set(0x36);
        return TRUE;
    case 73:
        GameFlag_Set(0x37);
        return TRUE;
    case 74:
        GameFlag_Set(0x38);
        return TRUE;
    case 75:
        GameFlag_Set(0x39);
        return TRUE;
    case 76:
        GameFlag_Set(0x3a);
        return TRUE;
    case 77:
        GameFlag_Set(0x3b);
        return TRUE;
    case 78:
        GameFlag_Set(0x3c);
        return TRUE;
    case 79:
        GameFlag_Set(0x3d);
        return TRUE;
    case 80:
        GameFlag_Set(0x3e);
        return TRUE;
    case 81:
        GameFlag_Set(0x3f);
        return TRUE;
    case 82:
        GameFlag_Set(0x40);
        return TRUE;
    case 83:
        GameFlag_Set(0x41);
        return TRUE;
    case 84:
        GameFlag_Set(0x42);
        return TRUE;
    case 85:
        GameFlag_Set(0x43);
        return TRUE;
    case 86:
        GameFlag_Set(0x44);
        return TRUE;
    case 87:
        GameFlag_Set(0x45);
        return TRUE;
    case 88:
        GameFlag_Set(0x46);
        return TRUE;
    }
    return FALSE;
}

// 0x0206cd78
void Shop_CalcBuyLimits(ShopStock *self, s16 id, s8 variant, u32 price, bool medals) {
    int special = 5;
    int storage = 4;
    Item item;
    item.id = id;
    item.variant = variant;
    item.unk3 = 99;
    switch (item.id) {
    case 0x1c:
        special = 4;
        storage = 1;
        break;
    case 0xf:
        special = 3;
        storage = 1;
        break;
    case 0x18d:
        special = 0;
        storage = 1;
        break;
    case 0x18e:
        special = 1;
        storage = 1;
        break;
    case 0x18f:
        special = 2;
        storage = 1;
        break;
    default:
        switch (Item_GetStorageKind(&item)) {
        case 0:
            storage = 2;
            break;
        case 1:
            storage = 0;
            break;
        case 2:
            storage = 1;
            break;
        case 3:
            storage = 3;
            break;
        }
        break;
    }
    self->specialCap = 0;
    switch (special) {
    case 3:
        if (g_GameData->unk61EC[0].flag) {
            self->specialCap = 999 - Building_GetStock(3);
            if (self->specialCap > 99) {
                self->specialCap = 99;
            }
        } else {
            self->specialCap = 0;
        }
        break;
    case 4:
        if (Building_Count(2) > 0) {
            self->specialCap = 999 - Building_GetStock(4);
            if (self->specialCap > 99) {
                self->specialCap = 99;
            }
        } else {
            self->specialCap = 0;
        }
        break;
    case 0:
        if (g_GameData->unk61EC[1].flag) {
            self->specialCap = 999 - Building_GetStock(0);
            if (self->specialCap > 99) {
                self->specialCap = 99;
            }
        } else {
            self->specialCap = 0;
        }
        break;
    case 1:
        if (g_GameData->unk61EC[2].flag) {
            self->specialCap = 999 - Building_GetStock(1);
            if (self->specialCap > 99) {
                self->specialCap = 99;
            }
        } else {
            self->specialCap = 0;
        }
        break;
    case 2:
        if (g_GameData->unk61EC[3].flag) {
            self->specialCap = 999 - Building_GetStock(2);
            if (self->specialCap > 99) {
                self->specialCap = 99;
            }
        } else {
            self->specialCap = 0;
        }
        break;
    default:
        self->specialCap = 0;
        break;
    }
    RucksackView rucksack;
    StorageView storage1;
    StorageView storage2;
    StorageView storage0;
    StorageView storage3;
    ToolBoxView_Construct(&storage1);
    ShelfView_Construct(&storage2);
    FridgeView_Construct(&storage0);
    BeautyBoxView_Construct(&storage3);
    item.unk3 = 99;
    item.id = id;
    item.variant = variant;
    self->storageCap = 0;
    switch (storage) {
    case 0:
        if (!House_HasFurniture(0)) {
            self->storageCap = 0;
        } else if (ItemView162_Find(&storage1, &item, 0) != storage1.View162()->Size()) {
            item.unk3 = 99;
            for (u8 i = 0; i < 99; i++) {
                if (ItemView162_HasRoom(&storage1, &item, item.unk3)) {
                    self->storageCap = item.unk3;
                    break;
                }
                item.unk3--;
            }
        } else if (ItemView162_HasRoom(&storage1, &item, item.unk3)) {
            self->storageCap = 99;
        } else {
            self->storageCap = 0;
        }
        break;
    case 1:
        if (!House_HasFurniture(7)) {
            self->storageCap = 0;
        } else if (ItemView162_Find(&storage2, &item, 0) != storage2.View162()->Size()) {
            item.unk3 = 99;
            for (u8 i = 0; i < 99; i++) {
                if (ItemView162_HasRoom(&storage2, &item, item.unk3)) {
                    self->storageCap = item.unk3;
                    break;
                }
                item.unk3--;
            }
        } else if (ItemView162_HasRoom(&storage2, &item, item.unk3)) {
            self->storageCap = 99;
        } else {
            self->storageCap = 0;
        }
        break;
    case 2:
        if (!House_HasFurniture(8)) {
            self->storageCap = 0;
        } else if (ItemView162_Find(&storage0, &item, 0) != storage0.View162()->Size()) {
            item.unk3 = 99;
            for (u8 i = 0; i < 99; i++) {
                if (ItemView162_HasRoom(&storage0, &item, item.unk3)) {
                    self->storageCap = item.unk3;
                    break;
                }
                item.unk3--;
            }
        } else if (ItemView162_HasRoom(&storage0, &item, item.unk3)) {
            self->storageCap = 99;
        } else {
            self->storageCap = 0;
        }
        break;
    case 3:
        if (!House_HasFurniture(1)) {
            self->storageCap = 0;
        } else if (ItemView162_Find(&storage3, &item, 0) != storage3.View162()->Size()) {
            item.unk3 = 99;
            for (u8 i = 0; i < 99; i++) {
                if (ItemView162_HasRoom(&storage3, &item, item.unk3)) {
                    self->storageCap = item.unk3;
                    break;
                }
                item.unk3--;
            }
        } else if (ItemView162_HasRoom(&storage3, &item, item.unk3)) {
            self->storageCap = 99;
        } else {
            self->storageCap = 0;
        }
        break;
    default:
        self->storageCap = 0;
        break;
    }
    item.unk3 = 99;
    item.id = id;
    item.variant = variant;
    self->rucksackCap = 0;
    if (ItemView54_Find(&rucksack, &item, 0) != RucksackView_Size(&rucksack)) {
        item.unk3 = 99;
        for (u8 i = 0; i < 99; i++) {
            if (ItemView54_HasRoom(&rucksack, &item, item.unk3)) {
                self->rucksackCap = item.unk3;
                break;
            }
            item.unk3--;
        }
    } else if (ItemView54_HasRoom(&rucksack, &item, item.unk3)) {
        self->rucksackCap = 99;
    } else {
        self->rucksackCap = 0;
    }
    int total = self->specialCap + self->storageCap + self->rucksackCap;
    if (total >= 99) {
        self->maxCount = 99;
    } else {
        self->maxCount = total;
    }
    u32 n;
    if (!medals) {
        n = g_GameData->money / price;
    } else {
        n = g_GameData->medals / price;
    }
    if (n < self->maxCount) {
        if (self->specialCap != 0) {
            if (n > self->specialCap) {
                n -= self->specialCap;
            } else {
                self->specialCap = n;
            }
        }
        if (self->storageCap != 0) {
            if (n > self->storageCap) {
                n -= self->storageCap;
            } else {
                self->storageCap = n;
            }
        }
        if (self->rucksackCap != 0) {
            if (n > self->rucksackCap) {
                n -= self->rucksackCap;
            } else {
                self->rucksackCap = n;
            }
        }
        self->maxCount = n;
    }
    self->specialType = special;
    self->storageType = storage;
}

// 0x0206d520
void *BeautyBoxView_Dtor(void *self) {
    _ZN17ScopedStorageViewD1Ev(self);
    return self;
}

// 0x0206d534
void *ShelfView_Dtor(void *self) {
    _ZN17ScopedStorageViewD1Ev(self);
    return self;
}

// 0x0206d548
void *ToolBoxView_Dtor(void *self) {
    _ZN17ScopedStorageViewD1Ev(self);
    return self;
}

// 0x0206d55c
int Shop_Buy(ShopStock *self, Item item, u32 price, bool medals) {
    s8 count = item.unk3;
    u32 rest = count;
    s8 variant = item.variant;
    RucksackView rucksack;
    Item add;
    StorageView toolbox;
    StorageView shelf;
    StorageView fridge;
    StorageView beauty;
    ToolBoxView_Construct(&toolbox);
    ShelfView_Construct(&shelf);
    FridgeView_Construct(&fridge);
    BeautyBoxView_Construct(&beauty);
    add.id = item.id;
    add.variant = variant;
    add.unk3 = count;
    BOOL bought = FALSE;
    int result = 9;
    if (self->specialCap != 0) {
        if ((u32)count > self->specialCap) {
            switch (self->specialType) {
            case 0:
                Building_AddStock(0, self->specialCap);
                result = 0;
                break;
            case 1:
                Building_AddStock(1, self->specialCap);
                result = 0;
                break;
            case 2:
                Building_AddStock(2, self->specialCap);
                result = 0;
                break;
            case 3:
                Building_AddStock(3, self->specialCap);
                result = 1;
                break;
            case 4:
                Building_AddStock(4, self->specialCap);
                result = 2;
                break;
            }
            rest -= self->specialCap;
        } else {
            switch (self->specialType) {
            case 0:
                Building_AddStock(0, (u32)count);
                result = 0;
                break;
            case 1:
                Building_AddStock(1, (u32)count);
                result = 0;
                break;
            case 2:
                Building_AddStock(2, (u32)count);
                result = 0;
                break;
            case 3:
                Building_AddStock(3, (u32)count);
                result = 1;
                break;
            case 4:
                Building_AddStock(4, (u32)count);
                result = 2;
                break;
            }
            rest = 0;
        }
        bought = TRUE;
    }
    add.id = item.id;
    add.variant = variant;
    if (self->storageCap != 0 && rest != 0) {
        if (rest > self->storageCap) {
            add.unk3 = self->storageCap;
            rest -= self->storageCap;
        } else {
            add.unk3 = rest;
            rest = 0;
        }
        switch (self->storageType) {
        case 0:
            ItemView162_Add(&toolbox, &add, add.unk3);
            result = 3;
            break;
        case 1:
            ItemView162_Add(&shelf, &add, add.unk3);
            result = 4;
            break;
        case 2:
            ItemView162_Add(&fridge, &add, add.unk3);
            result = 5;
            break;
        case 3:
            ItemView162_Add(&beauty, &add, add.unk3);
            result = 6;
            break;
        }
        bought = TRUE;
    }
    add.id = item.id;
    add.variant = variant;
    if (self->rucksackCap != 0 && rest != 0) {
        add.unk3 = rest;
        ItemView54_Add(&rucksack, &add, add.unk3);
        if (bought) {
            result = 7;
        } else {
            result = 8;
        }
    }
    if (result == 9) {
        return result;
    }
    if (!medals) {
        _Z8AddMoneyi(-(price * count));
    } else {
        _Z9AddMedalsi(-(price * count));
    }
    Shop_CalcBuyLimits(self, item.id, variant, price, medals);
    return result;
}

// 0x0206d894
BOOL Shop_CanAfford(void *self, u32 price) {
    return price <= g_GameData->money;
}

// 0x0206d8b4
BOOL Shop_CanAffordMedals(void *self, u32 price) {
    return price <= g_GameData->medals;
}

inline GameData *GD() { return g_GameData; }
inline u32 Now() { return g_GameData->time; }

#define RANGE_LOOP(first, last, table)                                                          \
    for (id = first, i = 0; id < last; id++, i++) {                                            \
        if (!GameFlag_Test(id + 0x47) &&                                                       \
            (u32)GD()->unk8E58 >= MakeTime(table[i].y0 - 1, table[i].s0, table[i].d0 - 1, 0, 0) && \
            Now() >= MakeTime(table[i].y1 - 1, table[i].s1, table[i].d1 - 1, 0, 0)) {        \
            return id;                                                                         \
        }                                                                                      \
    }

// 0x0206d8d4
int Shop_IsSpecialGoodsAvailable(ShopStock *self, int item) {
    int id;
    int i;
    int last;
    if (item == 0x8b) {
        last = g_GameData->language != 0 ? 0x27d : 0x2f4;
        for (id = 0x27c; id < last; id++) {
            if (!GameFlag_Test(id + 0x47)) {
                return id;
            }
        }
        return -1;
    }
    if (g_GameData->unk8E58 == -1) {
        return -1;
    }
    switch (item) {
    case 0x7a:
        last = g_GameData->language != 0 ? 1 : 0x22;
        for (id = 0, i = 0; id < last; id++, i++) {
            if (!GameFlag_Test(id + 0x47)) {
                return id;
            }
        }
        break;
    case 0x7b:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x22, 0x32, s_DvdSaleDates_02)
        }
        break;
    case 0x7c:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x32, 0x3e, s_DvdSaleDates_03)
        }
        break;
    case 0x7d:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x3e, 0x65, s_DvdSaleDates_04)
        }
        break;
    case 0x7e:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x65, 0x7e, s_DvdSaleDates_05)
        }
        break;
    case 0x7f:
        last = g_GameData->language != 0 ? 0x7f : 0xad;
        RANGE_LOOP(0x7e, last, s_DvdSaleDates_06)
        break;
    case 0x80:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0xad, 0xb7, s_DvdSaleDates_07)
        }
        break;
    case 0x81:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0xb7, 0xc4, s_DvdSaleDates_08)
        }
        break;
    case 0x82:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0xc4, 0xe9, s_DvdSaleDates_09)
        }
        break;
    case 0x83:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0xe9, 0x10e, s_DvdSaleDates_10)
        }
        break;
    case 0x84:
        last = g_GameData->language != 0 ? 0x10f : 0x136;
        RANGE_LOOP(0x10e, last, s_DvdSaleDates_11)
        break;
    case 0x85:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x136, 0x142, s_DvdSaleDates_12)
        }
        break;
    case 0x86:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x142, 0x156, s_DvdSaleDates_13)
        }
        break;
    case 0x87:
        if (g_GameData->language == 0) {
            RANGE_LOOP(0x156, 0x17b, s_DvdSaleDates_14)
        }
        break;
    case 0x88:
        last = g_GameData->language != 0 ? 0x17c : 0x18c;
        RANGE_LOOP(0x17b, last, s_DvdSaleDates_15)
        break;
    case 0x89:
        if (g_GameData->language == 0) {
            for (id = 0x18c; id < 0x204; id++) {
                if (!GameFlag_Test(id + 0x47) &&
                    (u32)GD()->unk8E58 >= MakeTime(sgv::s_ShopGoodsTable.r89.y0 - 1, sgv::s_ShopGoodsTable.r89.s0, sgv::s_ShopGoodsTable.r89.d0 - 1, 0, 0) &&
                    Now() >= MakeTime(sgv::s_ShopGoodsTable.r89.y1 - 1, sgv::s_ShopGoodsTable.r89.s1, sgv::s_ShopGoodsTable.r89.d1 - 1, 0, 0)) {
                    return id;
                }
            }
        }
        break;
    case 0x8a:
        if (g_GameData->language == 0) {
            for (id = 0x204; id < 0x27c; id++) {
                if (!GameFlag_Test(id + 0x47) &&
                    (u32)GD()->unk8E58 >= MakeTime(sgv::s_ShopGoodsTable.r8a.y0 - 1, sgv::s_ShopGoodsTable.r8a.s0, sgv::s_ShopGoodsTable.r8a.d0 - 1, 0, 0) &&
                    Now() >= MakeTime(sgv::s_ShopGoodsTable.r8a.y1 - 1, sgv::s_ShopGoodsTable.r8a.s1, sgv::s_ShopGoodsTable.r8a.d1 - 1, 0, 0)) {
                    return id;
                }
            }
        }
        break;
    }
    return -1;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* Rows 0..60 (244 bytes) are no items but the menu templates of the shop screens. From row 61 on:
   the items Shop_IsGoodsAvailable looks for in the inventory (rows 64..86 in s_ShopGoodsTableTail). */
extern const Item s_ShopGoodsTable[] = {
    { 0x000, 0, 0 },
    { 0x004, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x003, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x002, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x004, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x003, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x002, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x006, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x005, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x000, 0, 0 },
    { 0x12F, 1, 0 },
    { 0x12F, 2, 0 },
    { 0x12F, 3, 0 },
};
extern const Item s_ShopGoodsTableTail[] = {
    { 0x12F, 4, 0 },
    { 0x12F, 5, 0 },
    { 0x12F, 7, 0 },
    { 0x130, 1, 0 },
    { 0x130, 2, 0 },
    { 0x131, 1, 0 },
    { 0x131, 2, 0 },
    { 0x133, 1, 0 },
    { 0x133, 2, 0 },
    { 0x134, 1, 0 },
    { 0x134, 2, 0 },
    { 0x135, 1, 0 },
    { 0x135, 2, 0 },
    { 0x137, 1, 0 },
    { 0x137, 2, 0 },
    { 0x138, 1, 0 },
    { 0x138, 2, 0 },
    { 0x125, 0, 0 },
    { 0x12A, 0, 0 },
    { 0x12B, 0, 0 },
    { 0x128, 0, 0 },
    { 0x12C, 0, 0 },
    { 0x12D, 0, 0 },
};
/* DVDs sold by the shops (Shop_IsSpecialGoodsAvailable; same numbering as s_DvdCategoryRanges, owned flag
   0x47 + number): one row per DVD from the category's first number on: two dates
   {year (1-based), season, day (1-based)} that both have to be reached. The function does not read the
   first group's dates (ids 0..0x21). */
extern const DateRange s_DvdSaleDates_01[] = {
    { 1, 1, 6, 1, 0, 3 },
    { 1, 1, 6, 1, 0, 3 },
    { 1, 1, 6, 1, 0, 3 },
    { 1, 1, 6, 1, 0, 3 },
    { 1, 2, 4, 1, 1, 3 },
    { 1, 2, 4, 1, 1, 3 },
    { 1, 2, 4, 1, 1, 3 },
    { 1, 2, 4, 1, 1, 3 },
    { 1, 3, 9, 1, 2, 3 },
    { 1, 3, 9, 1, 2, 3 },
    { 1, 3, 9, 1, 2, 3 },
    { 1, 3, 9, 1, 2, 3 },
    { 2, 0, 7, 1, 3, 3 },
    { 2, 0, 7, 1, 3, 3 },
    { 2, 0, 7, 1, 3, 3 },
    { 2, 0, 7, 1, 3, 3 },
    { 2, 1, 5, 2, 0, 3 },
    { 2, 1, 5, 2, 0, 3 },
    { 2, 1, 5, 2, 0, 3 },
    { 2, 1, 5, 2, 0, 3 },
    { 2, 2, 3, 2, 1, 3 },
    { 2, 2, 3, 2, 1, 3 },
    { 2, 2, 3, 2, 1, 3 },
    { 2, 2, 3, 2, 1, 3 },
    { 2, 3, 8, 2, 1, 3 },
    { 2, 3, 8, 2, 2, 3 },
    { 2, 3, 8, 2, 2, 3 },
    { 2, 3, 8, 2, 2, 3 },
    { 3, 0, 6, 2, 2, 3 },
    { 3, 0, 6, 2, 3, 3 },
    { 3, 0, 6, 2, 3, 3 },
    { 3, 0, 6, 2, 3, 3 },
    { 3, 1, 4, 3, 0, 3 },
    { 3, 1, 4, 3, 0, 3 },
};
extern const DateRange s_DvdSaleDates_02[] = {
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
    { 3, 0, 6, 6, 0, 3 },
};
extern const DateRange s_DvdSaleDates_03[] = {
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
    { 3, 1, 6, 5, 0, 8 },
};
extern const DateRange s_DvdSaleDates_04[] = {
    { 1, 1,  9, 1, 0, 8 },
    { 1, 1,  9, 1, 0, 8 },
    { 1, 1,  9, 1, 0, 8 },
    { 1, 1,  9, 1, 0, 8 },
    { 1, 2,  7, 1, 1, 8 },
    { 1, 2,  7, 1, 1, 8 },
    { 1, 2,  7, 1, 1, 8 },
    { 1, 2,  7, 1, 1, 8 },
    { 1, 3,  5, 1, 2, 8 },
    { 1, 3,  5, 1, 2, 8 },
    { 1, 3, 19, 1, 2, 8 },
    { 1, 3, 19, 1, 2, 8 },
    { 2, 0, 10, 1, 3, 8 },
    { 2, 0, 17, 1, 3, 8 },
    { 2, 0, 17, 1, 3, 8 },
    { 2, 0, 17, 1, 3, 8 },
    { 2, 0, 17, 2, 0, 8 },
    { 2, 1,  8, 2, 0, 8 },
    { 2, 1,  8, 2, 0, 8 },
    { 2, 1,  8, 2, 0, 8 },
    { 2, 1,  8, 2, 1, 8 },
    { 2, 2, 13, 2, 1, 8 },
    { 2, 2, 13, 2, 1, 8 },
    { 2, 2, 13, 2, 1, 8 },
    { 2, 2, 13, 2, 2, 8 },
    { 2, 3,  4, 2, 2, 8 },
    { 2, 3,  4, 2, 2, 8 },
    { 3, 0,  9, 2, 2, 8 },
    { 3, 0,  9, 2, 3, 8 },
    { 3, 0,  9, 2, 3, 8 },
    { 3, 0,  9, 2, 3, 8 },
    { 3, 1,  7, 2, 3, 8 },
    { 3, 1,  7, 3, 0, 8 },
    { 3, 1,  7, 3, 0, 8 },
    { 3, 2, 19, 3, 0, 8 },
    { 3, 2, 19, 3, 0, 8 },
    { 3, 2, 19, 3, 1, 8 },
    { 3, 2, 19, 3, 1, 8 },
    { 3, 2, 19, 3, 1, 8 },
};
extern const DateRange s_DvdSaleDates_05[] = {
    { 1, 1, 10, 1, 0, 13 },
    { 1, 1, 10, 1, 0, 13 },
    { 1, 1, 10, 1, 0, 13 },
    { 1, 1, 10, 1, 0, 13 },
    { 1, 2,  8, 1, 1, 13 },
    { 1, 2,  8, 1, 1, 13 },
    { 1, 2,  8, 1, 1, 13 },
    { 1, 2,  8, 1, 1, 13 },
    { 1, 3,  6, 1, 2, 13 },
    { 1, 3,  6, 1, 2, 13 },
    { 1, 3,  6, 1, 2, 13 },
    { 1, 3,  6, 1, 2, 13 },
    { 2, 0, 11, 1, 3, 13 },
    { 2, 0, 11, 1, 3, 13 },
    { 2, 0, 11, 1, 3, 13 },
    { 2, 0, 11, 1, 3, 13 },
    { 2, 1, 11, 2, 0, 13 },
    { 2, 1,  2, 2, 0, 13 },
    { 2, 1,  2, 2, 0, 13 },
    { 2, 1,  2, 2, 0, 13 },
    { 2, 1,  2, 2, 1, 13 },
    { 2, 2,  7, 2, 1, 13 },
    { 2, 2,  7, 2, 1, 13 },
    { 2, 2,  7, 2, 2, 13 },
    { 2, 2,  7, 2, 2, 13 },
};
extern const DateRange s_DvdSaleDates_06[] = {
    { 1, 1, 11, 1, 0, 18 },
    { 1, 1, 11, 1, 0, 18 },
    { 1, 1, 11, 1, 0, 18 },
    { 1, 1, 11, 1, 0, 18 },
    { 1, 2,  9, 1, 1, 18 },
    { 1, 2,  9, 1, 1, 18 },
    { 1, 2,  9, 1, 1, 18 },
    { 1, 2,  9, 1, 1, 18 },
    { 1, 3,  7, 1, 2, 18 },
    { 1, 3,  7, 1, 2, 18 },
    { 1, 3,  7, 1, 2, 18 },
    { 1, 3,  7, 1, 2, 18 },
    { 2, 0, 12, 1, 3, 18 },
    { 2, 0, 12, 1, 3, 18 },
    { 2, 0, 12, 1, 3, 18 },
    { 2, 0, 12, 1, 3, 18 },
    { 2, 1, 10, 2, 0, 18 },
    { 2, 1, 10, 2, 0, 18 },
    { 2, 1, 10, 2, 0, 18 },
    { 2, 1, 10, 2, 0, 18 },
    { 2, 2,  8, 2, 1, 18 },
    { 2, 2,  8, 2, 1, 18 },
    { 2, 2,  8, 2, 1, 18 },
    { 2, 2,  8, 2, 1, 18 },
    { 2, 3, 13, 2, 2, 18 },
    { 2, 3, 13, 2, 2, 18 },
    { 2, 3, 13, 2, 2, 18 },
    { 2, 3, 13, 2, 2, 18 },
    { 3, 0, 11, 2, 3, 18 },
    { 3, 0, 11, 2, 3, 18 },
    { 3, 0, 11, 2, 3, 18 },
    { 3, 0, 11, 2, 3, 18 },
    { 3, 1,  9, 3, 0, 18 },
    { 3, 1,  9, 3, 0, 18 },
    { 3, 1,  9, 3, 0, 18 },
    { 3, 1,  9, 3, 0, 18 },
    { 3, 2,  7, 3, 1, 18 },
    { 3, 2,  7, 3, 1, 18 },
    { 3, 2,  7, 3, 1, 18 },
    { 3, 2,  7, 3, 1, 18 },
    { 3, 3, 12, 3, 2, 18 },
    { 3, 3, 12, 3, 2, 18 },
    { 3, 3, 12, 3, 2, 18 },
    { 3, 3, 12, 3, 2, 18 },
    { 4, 0, 10, 3, 3, 18 },
    { 4, 0, 10, 3, 3, 18 },
    { 4, 0, 10, 3, 3, 18 },
};
extern const DateRange s_DvdSaleDates_07[] = {
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
    { 2, 3, 14, 8, 3, 14 },
};
extern const DateRange s_DvdSaleDates_08[] = {
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
    { 14, 1, 6, 7, 0, 8 },
};
extern const DateRange s_DvdSaleDates_09[] = {
    { 11, 0, 6, 1, 0, 23 },
    { 11, 0, 6, 1, 0, 23 },
    { 11, 0, 6, 1, 1, 23 },
    { 11, 0, 6, 1, 1, 23 },
    { 11, 1, 4, 1, 2, 23 },
    { 11, 1, 4, 1, 2, 23 },
    { 11, 1, 4, 1, 3, 23 },
    { 11, 1, 4, 1, 3, 23 },
    { 11, 2, 9, 2, 0, 23 },
    { 11, 2, 9, 2, 0, 23 },
    { 11, 2, 9, 2, 1, 23 },
    { 11, 2, 9, 2, 1, 23 },
    { 11, 3, 7, 2, 2, 23 },
    { 11, 3, 7, 2, 2, 23 },
    { 11, 3, 7, 2, 3, 23 },
    { 11, 3, 7, 2, 3, 23 },
    { 12, 0, 5, 3, 0, 23 },
    { 12, 0, 5, 3, 0, 23 },
    { 12, 0, 5, 3, 1, 23 },
    { 12, 0, 5, 3, 1, 23 },
    { 12, 1, 3, 3, 2, 23 },
    { 12, 1, 3, 3, 2, 23 },
    { 12, 1, 3, 3, 3, 23 },
    { 12, 1, 3, 3, 3, 23 },
    { 12, 2, 1, 4, 0, 23 },
    { 12, 2, 1, 4, 0, 23 },
    { 12, 2, 1, 4, 1, 23 },
    { 12, 2, 1, 4, 1, 23 },
    { 12, 3, 6, 4, 2, 23 },
    { 12, 3, 6, 4, 2, 23 },
    { 12, 3, 6, 4, 3, 23 },
    { 12, 3, 6, 4, 3, 23 },
    { 13, 0, 3, 5, 0, 23 },
    { 13, 0, 3, 5, 0, 23 },
    { 13, 0, 3, 5, 1, 23 },
    { 13, 0, 3, 5, 1, 23 },
    { 13, 0, 3, 5, 1, 23 },
};
extern const DateRange s_DvdSaleDates_10[] = {
    { 11, 0,  7, 1, 0, 23 },
    { 11, 0,  7, 1, 0, 23 },
    { 11, 0,  7, 1, 1, 23 },
    { 11, 0,  7, 1, 1, 23 },
    { 11, 1,  5, 1, 2, 23 },
    { 11, 1,  5, 1, 2, 23 },
    { 11, 1,  5, 1, 3, 23 },
    { 11, 1,  5, 1, 3, 23 },
    { 11, 2, 10, 2, 0, 23 },
    { 11, 2, 10, 2, 0, 23 },
    { 11, 2, 10, 2, 1, 23 },
    { 11, 2, 10, 2, 1, 23 },
    { 11, 3,  8, 2, 2, 23 },
    { 11, 3,  8, 2, 2, 23 },
    { 11, 3,  8, 2, 3, 23 },
    { 11, 3,  8, 2, 3, 23 },
    { 12, 0,  6, 3, 0, 23 },
    { 12, 0,  6, 3, 0, 23 },
    { 12, 0,  6, 3, 1, 23 },
    { 12, 0,  6, 3, 1, 23 },
    { 12, 1,  4, 3, 2, 23 },
    { 12, 1,  4, 3, 2, 23 },
    { 12, 1,  4, 3, 3, 23 },
    { 12, 1,  4, 3, 3, 23 },
    { 12, 2,  2, 4, 0, 23 },
    { 12, 2,  2, 4, 0, 23 },
    { 12, 2,  2, 4, 1, 23 },
    { 12, 2,  2, 4, 1, 23 },
    { 12, 3,  7, 4, 2, 23 },
    { 12, 3,  7, 4, 2, 23 },
    { 12, 3,  7, 4, 3, 23 },
    { 12, 3,  7, 4, 3, 23 },
    { 13, 0,  4, 5, 0, 23 },
    { 13, 0,  4, 5, 0, 23 },
    { 13, 0,  4, 5, 1, 23 },
    { 13, 0,  4, 5, 1, 23 },
    { 13, 0,  4, 5, 1, 23 },
};
extern const DateRange s_DvdSaleDates_11[] = {
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
    { 16, 3, 4, 11, 0, 1 },
};
extern const DateRange s_DvdSaleDates_12[] = {
    { 11, 1, 7, 1, 0, 28 },
    { 11, 1, 7, 1, 0, 28 },
    { 11, 1, 7, 1, 0, 28 },
    { 11, 1, 7, 1, 0, 28 },
    { 11, 2, 5, 1, 1, 28 },
    { 11, 2, 5, 1, 1, 28 },
    { 11, 2, 5, 1, 1, 28 },
    { 11, 2, 5, 1, 1, 28 },
    { 11, 3, 3, 1, 2, 28 },
    { 11, 3, 3, 1, 2, 28 },
    { 11, 3, 3, 1, 2, 28 },
    { 11, 3, 3, 1, 2, 28 },
};
extern const DateRange s_DvdSaleDates_13[] = {
    { 12, 0, 9, 5, 0, 18 },
    { 12, 0, 9, 5, 0, 18 },
    { 12, 0, 9, 5, 0, 18 },
    { 12, 0, 9, 5, 0, 18 },
    { 12, 1, 7, 5, 1, 18 },
    { 12, 1, 7, 5, 1, 18 },
    { 12, 1, 7, 5, 1, 18 },
    { 12, 1, 7, 5, 1, 18 },
    { 12, 2, 5, 5, 2, 18 },
    { 12, 2, 5, 5, 2, 18 },
    { 12, 2, 5, 5, 2, 18 },
    { 12, 2, 5, 5, 2, 18 },
    { 12, 3, 3, 5, 3, 18 },
    { 12, 3, 3, 5, 3, 18 },
    { 12, 3, 3, 5, 3, 18 },
    { 12, 3, 3, 5, 3, 18 },
    { 13, 0, 1, 6, 0, 18 },
    { 13, 0, 1, 6, 0, 18 },
    { 13, 0, 1, 6, 0, 18 },
    { 13, 0, 1, 6, 0, 18 },
};
/* DateRange rows like above (s_shop_0206a694_0 is a cut through the same table). */
extern const u32 s_DvdSaleDates_14[] = {
    0x00090101, 0x00120106, 0x00090101, 0x00120106, 0x00090101, 0x00120106, 0x00090101, 0x00120106,
    0x00090101, 0x00120206, 0x00090101, 0x00120206, 0x00090101, 0x00120206, 0x00090101, 0x00120206,
    0x00090101, 0x00120306, 0x00090101, 0x00120306, 0x00090101, 0x00120306, 0x00090101, 0x00120306,
    0x00090101, 0x00120007, 0x00090101, 0x00120007, 0x00090101, 0x00120007, 0x00090101, 0x00120007,
    0x00090101, 0x00120107, 0x00090101, 0x00120107, 0x00090101, 0x00120107, 0x00090101, 0x00120107,
    0x00090101, 0x00120207, 0x00090101, 0x00120207, 0x00090101, 0x00120207, 0x00090101, 0x00120207,
    0x00090101, 0x00120307, 0x00090101, 0x00120307, 0x00090101, 0x00120307, 0x00090101, 0x00120307,
    0x00090101, 0x00120008, 0x00090101, 0x00120008, 0x00090101,
};
extern const u32 s_shop_0206a694_0[] = {
    0x00120008, 0x00090101, 0x00120008, 0x00090101, 0x00120108, 0x00090101, 0x00120108, 0x00090101,
    0x00120108, 0x00090101, 0x00120108, 0x00090101, 0x00120108,
};
/* The last two rows are the single date ranges of goods 0x89 and 0x8A (SpecialRodata). */
extern const DateRange s_DvdSaleDates_15[] = {
    {  1, 1,  9,  6, 0, 23 },
    {  1, 1,  9,  6, 0, 23 },
    {  1, 1,  9,  6, 0, 23 },
    {  1, 1,  9,  6, 0, 23 },
    {  1, 1,  9,  6, 1, 23 },
    {  1, 1,  9,  6, 1, 23 },
    {  1, 1,  9,  6, 1, 23 },
    {  1, 1,  9,  6, 1, 23 },
    {  1, 1,  9,  6, 2, 23 },
    {  1, 1,  9,  6, 2, 23 },
    {  1, 1,  9,  6, 2, 23 },
    {  1, 1,  9,  6, 2, 23 },
    {  1, 1,  9,  6, 3, 23 },
    {  1, 1,  9,  6, 3, 23 },
    {  1, 1,  9,  6, 3, 23 },
    {  1, 1,  9,  6, 3, 23 },
    {  1, 1,  9,  6, 3, 23 },
    { 20, 3, 30, 15, 3, 30 },
    {  2, 0,  1, 19, 0,  1 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
