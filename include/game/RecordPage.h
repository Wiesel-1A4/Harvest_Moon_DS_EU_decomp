#ifndef GAME_RECORDPAGE_H
#define GAME_RECORDPAGE_H

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/TextPrinter.h"

/*
 * Record pages (0x0203BDD4..0x020432F8): text list menus (TextListMenu, ListMenu.h) that print
 * the farm records. Each page has a constructor (TextListMenu_Construct(self, owner, id, screen, flag)
 * and its vtable), OnMessage (refresh on a message), InitWindow (text window size),
 * InitCommands (command buttons), DrawTitle (title in the game language), Refresh and the
 * implicit D1/D0 (destructor body ListMenuBase_DtorBody).
 *  - "%s Farm Balance Sheet": best day / season (BalanceSheetMenu_Construct), the daily graph
 *    (BalanceGraphMenu_Construct, BalanceGraphMenu), season totals (BalanceTotalsMenu_Construct);
 *  - "Mine List": statistics (MineStatsMenu_Construct), found items (MineItemsMenu_Construct), broken stone /
 *    unearthed soil and achievement levels (MineLevelsMenu_Construct);
 *  - "Pet List" (PetListMenu_Construct); the player page (PlayerRecordMenu_Construct, PlayerRecordMenu in
 *    game/ListMenu.h, derived from ListMenuBase directly: tools and touch-screen scores);
 *  - "Shipment List" (ShipmentListMenu_Construct, ShipmentListMenu) and the item record opened from it
 *    (ItemRecordMenu_Construct, ItemRecordMenu); the spouse page (SpouseRecordMenu_Construct); "Dish List"
 *    (DishListMenu_Construct, derived from RecipeListMenu).
 */

/* Deprecated: use &self->text. */
inline TextRenderer *ListMenu_Text(ListMenuBase *self) {
    return &self->text;
}

/* The menu's 32 x 24 screen entries. */
inline u16 *ListMenu_Screen(ListMenuBase *self) {
    return &self->screen.arr.At(0);
}

/* Entry of the per-language list tables: icon and name. */
struct RecordEntry {
    int icon;          /* 0x0 */
    const char *name;  /* 0x4 */
};

/*
 * "Farm Balance Sheet" graph page (ctor BalanceGraphMenu_Construct, vtable s_BalanceGraphMenu_Construct_0): daily income and
 * expense bars of the season.
 */
struct BalanceGraphMenu : TextListMenu {
    int scale;  /* 0xBABC: money per graph step: 10000, or 100000 once a logged day reached 100000 */
};

#define SHIPMENT_ITEMS 0x112

/*
 * "Shipment List" page (ctor ShipmentListMenu_Construct, vtable vtbl_ShipmentListMenu): shipped count of each of the
 * 0x112 shippable items (Shipment_GetCount); touching a row toggles between count and name, the
 * list buttons open the item's record page (state 0x1D).
 */
struct ShipmentListMenu : TextListMenu {
    s8 showName[SHIPMENT_ITEMS];  /* 0xBABC: show the item name instead of the count */

    /* Item of list button i (iconIds, filled by TextListMenu_ShowListIcons). */
    s16 &ButtonItem(int i) { return iconIds[i]; }
};

/*
 * Item record page opened from the shipment list (ctor ItemRecordMenu_Construct, vtable vtbl_ItemRecordMenu):
 * the item's icon and 100 rows "Lv n" with four marks (Shipment_IsRecorded).
 */
struct ItemRecordMenu : TextListMenu {
    int item;                 /* 0xBABC: g_ItemRecordMenu_Construct_0 (set by the shipment list) */
    int itemIcon;             /* 0xBAC0: index of the item's icon in icons[] */
    ConsObj cells;        /* 0xBAC4: cons_obj entry 0x32 */
    ButtonSpriteView marks[4];     /* 0xBAD0: column header sprites (ctor UiButtonSprite_ConstructAt2) */
};
LM_ASSERT_OFFSET(ItemRecordMenu, marks, 0xBAD0);

/* Object of the first command (ListCmd::button), declared for the virtual call only. */
class RecordCmdButton {
public:
    virtual ~RecordCmdButton();
    virtual void vfunc08();
    virtual BOOL vfunc0C();  /* slot 3 */
};

extern "C" {
const char *EntityName_Get(int index);
}

#endif
