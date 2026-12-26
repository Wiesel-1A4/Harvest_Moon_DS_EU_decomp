#include "game/StorageMenu.h"
#include "game/GameData.h"

/* Argument block {text, 0} of BottomWindow_ShowText (a StateMsgArg without flags). */
struct TextArg {
    u32 value;
    u32 flags;

    TextArg(u32 v) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        value = v;
    }
};

extern "C" void BottomWindow_ShowText(void *self, const TextArg &arg);

/*
 * Shows `text` in a message window. The text goes through a local with two uses (constructor and
 * explicit set): with a single use mwcc allocates the text register before the zero (r2/r3 swapped).
 */
static inline void ShowText(void *box, const char *text) {
    u32 v = (u32)text;
    TextArg arg(v);
    arg.value = v;
    BottomWindow_ShowText(box, arg);
}

extern "C" {

extern const U8Point s_StorageSlotPos[];
extern char s_StorageSlotPosY[];
extern GameData *g_GameData;
BOOL Item_IsNone(const Item *item);  /* empty slot */
int Item_GetKind(const Item *item);
BOOL Item_FitsFridge(const Item *item);
BOOL Item_FitsToolBox(const Item *item);
BOOL Item_FitsShelf(const Item *item);
BOOL Item_FitsBeautyBox(const Item *item);
void ItemIcon_SetOam(int id, u16 tile, u16 palette, UiPos *pos);
void ItemIcon_Load(int id, int variant, u16 tile, u16 palette, BOOL sub);
u16 StorageMenu_GetIconTile(int slot, BOOL first);
u16 StorageMenu_GetIconPalette(int slot, BOOL first);

/* Draws the item icon of a slot into its OBJ tile/palette bank. */
// 0x0201fa30
BOOL StorageMenu_LoadIcon(StorageMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot - ITEM_SLOT_FIRST];
    if (view->changed && !Item_IsNone(&view->item)) {
        u16 tile = StorageMenu_GetIconTile(slot, !view->shown);
        u16 palette = StorageMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_Load(view->item.id, view->item.variant, tile, palette, slot >= ITEM_SLOT_SECOND);
        return TRUE;
    }
    return FALSE;
}

/* Updates the icon sprite of a slot after StorageMenu_LoadIcon (hidden when the slot is empty). */
// 0x0201fad8
void StorageMenu_UpdateIcon(StorageMenu *self, int slot) {
    ItemSlotView *view = &self->slots[slot - ITEM_SLOT_FIRST];
    if (!view->changed) {
        return;
    }
    IconSpriteView *icon = &self->icons[slot - ITEM_SLOT_FIRST];
    if (Item_IsNone(&view->item)) {
        UiPos_SetVisible(&icon->pos, 0);
    } else {
        u16 tile = StorageMenu_GetIconTile(slot, !view->shown);
        u16 palette = StorageMenu_GetIconPalette(slot, !view->shown);
        ItemIcon_SetOam(view->item.id, tile, palette, &icon->pos);
        icon->SetPos(s_StorageSlotPos[slot].x << 8, s_StorageSlotPos[slot].y << 8);
        icon->pos.unkC = 1;
        UiPos_SetVisible(&icon->pos, 1);
        view->shown = !view->shown;
    }
    view->changed = 0;
}

/* Moves the icon sprite of a slot to the slot position. */
// 0x0201fbcc
void StorageMenu_SnapIcon(StorageMenu *self, int slot) {
    IconSpriteView *icon = &self->icons[slot - ITEM_SLOT_FIRST];
    icon->pos.unkC = 1;
    icon->SetPos(s_StorageSlotPos[slot].x << 8, s_StorageSlotPos[slot].y << 8);
}

/* Can `item` be put into this state's container (by state id)? */
// 0x0201fc18
BOOL StorageMenu_Accepts(StorageMenu *self, const Item *item) {
    switch (self->id) {
    case 0x61:
        return Item_FitsToolBox(item);
    case 0x62:
        return Item_FitsShelf(item);
    case 0x63:
        return Item_FitsFridge(item);
    case 0x64:
        return Item_FitsBeautyBox(item);
    }
    return FALSE;
}

/* "It's not a tool box / shelf / refrigerator / beauty box item." for this state's container, by language. */
// 0x0201fc78
void StorageMenu_ShowRejectText(StorageMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        switch (self->id) {
        case 0x61:
            ShowText(self->msgWindow, "Ce n'est pas un objet\npour bo\xc6te \xbc outils.");
            break;
        case 0x62:
            ShowText(self->msgWindow, "Ce n'est pas un objet\npour commode.");
            break;
        case 0x63:
            ShowText(self->msgWindow, "Ce n'est pas un objet\npour r\xc2" "frig\xc2rateur.");
            break;
        case 0x64:
            ShowText(self->msgWindow, "Ce n'est pas un objet\npour bo\xc6te de beaut\xc2.");
            break;
        }
    } else if (lang == 3) {
        switch (self->id) {
        case 0x61:
            ShowText(self->msgWindow, "Dies ist kein \nWerkzeug-Objekt.");
            break;
        case 0x62:
            ShowText(self->msgWindow, "Dies ist kein \nSchrank-Objekt.");
            break;
        case 0x63:
            ShowText(self->msgWindow, "Dies ist kein \nK\xd0hlschrank-Objekt.");
            break;
        case 0x64:
            ShowText(self->msgWindow, "Dies ist kein \nKosmetik-Objekt.");
            break;
        }
    } else if (lang == 4) {
        switch (self->id) {
        case 0x61:
            ShowText(self->msgWindow, "Non puoi spostare\nquell'oggetto.");
            break;
        case 0x62:
            ShowText(self->msgWindow, "Non \xc1 un oggetto\ndell'armadietto.");
            break;
        case 0x63:
            ShowText(self->msgWindow, "Non \xc1 un oggetto del\nfrigorifero.");
            break;
        case 0x64:
            ShowText(self->msgWindow, "Non \xc1 un oggetto del\nbeauty case.");
            break;
        }
    } else if (lang == 5) {
        switch (self->id) {
        case 0x61:
            ShowText(self->msgWindow, "No es un art\xc5" "culo de la caja\nde herramientas.");
            break;
        case 0x62:
            ShowText(self->msgWindow, "No es un art\xc5" "culo de estante.");
            break;
        case 0x63:
            ShowText(self->msgWindow, "No es un art\xc5" "culo de\nfrigor\xc5" "fico.");
            break;
        case 0x64:
            ShowText(self->msgWindow, "No es un art\xc5" "culo del estuche\nde belleza.");
            break;
        }
    } else if (lang == 1) {
        switch (self->id) {
        case 0x61:
            ShowText(self->msgWindow, "It's not a tool box item.");
            break;
        case 0x62:
            ShowText(self->msgWindow, "It's not a shelf item.");
            break;
        case 0x63:
            ShowText(self->msgWindow, "It's not a refrigerator item.");
            break;
        case 0x64:
            ShowText(self->msgWindow, "It's not a beauty box item.");
            break;
        }
    }
}

// 0x02020134
BOOL Item_IsKindOrNone(const Item *item, int kind) {
    if (!Item_IsNone(item)) {
        switch (kind) {
        case 0:
            return Item_GetKind(item) == 0;
        case 1:
            return Item_GetKind(item) == 1;
        case 2:
            return Item_GetKind(item) == 2;
        }
    }
    return TRUE;
}

/* OBJ tile of the icon of a slot (two banks). */
// 0x020201b8
u16 StorageMenu_GetIconTile(int slot, BOOL first) {
    return (slot - ITEM_SLOT_FIRST) * 2 + 0x1B + (first ? 0 : 0x4E);
}

/* OBJ palette of the icon of a slot (two banks). */
// 0x020201e0
u16 StorageMenu_GetIconPalette(int slot, BOOL first) {
    return slot - ITEM_SLOT_FIRST + (first ? 0 : 0x27);
}

}  // extern "C"
