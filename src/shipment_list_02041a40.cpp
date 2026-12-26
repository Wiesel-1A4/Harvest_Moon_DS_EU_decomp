#include "game/RecordPage.h"

u32 Shipment_GetCount(int i);

extern "C" {

extern GameData *g_GameData;
void ShipmentListMenu_ClearShowName(ShipmentListMenu *self);
void ShipmentListMenu_DrawRows(ShipmentListMenu *self);
int Shipment_GetItemId(int i);
const char *Item_GetNameStr(const Item *item);

// 0x02041a40
void ShipmentListMenu_Refresh(ShipmentListMenu *self) {
    TextListMenu_AttachIcons(self);
    ShipmentListMenu_ClearShowName(self);
    ShipmentListMenu_DrawRows(self);
}

// 0x02041a60
void ShipmentListMenu_ClearShowName(ShipmentListMenu *self) {
    for (int i = 0; i < SHIPMENT_ITEMS; i++) {
        self->showName[i] = 0;
    }
}

/* One row per shippable item: icon and shipped count (or name), "???" if never shipped. */
// 0x02041a8c
void ShipmentListMenu_DrawRows(ShipmentListMenu *self) {
    int y = 0;
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    for (int i = 0; i < SHIPMENT_ITEMS; i++, y += 2) {
        u32 count = Shipment_GetCount(i);
        if (count != 0) {
            TextListMenu_AddListIcon(self, 0x30, y * 8 + 8, Shipment_GetItemId(i), 0, 1, 0);
            if (self->showName[i] == 0) {
                if (g_GameData->language == 2) {
                    TextListMenu_AddLine(self, 3, y, "%10d pi\xc1" "ce(s)", count);
                } else if (g_GameData->language == 3) {
                    TextListMenu_AddLine(self, 3, y, "%10d mal", count);
                } else if (g_GameData->language == 4) {
                    TextListMenu_AddLine(self, 3, y, "%10d unit\xbc", count);
                } else if (g_GameData->language == 5) {
                    TextListMenu_AddLine(self, 3, y, "%10d unid.", count);
                } else if (g_GameData->language == 1) {
                    TextListMenu_AddLine(self, 3, y, "%10d Piece(s)", count);
                }
            } else {
                Item item;
                item.id = Shipment_GetItemId(i);
                TextListMenu_AddLine(self, 3, y, "%s", Item_GetNameStr(&item));
            }
        } else {
            TextListMenu_AddLine(self, 1, y, "???");
        }
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

}  // extern "C"
