#include "game/RecordPage.h"
#include "game/data_table.h"

bool Shipment_IsRecorded(int category, int item, int base);

extern "C" {

extern const int s_ItemRecordItems[];
extern TextStyle g_TextStyle;
extern const char *const s_ItemRecordMenu_DrawRows_0[];
extern char s_Txt_ItemRecordMenu_DrawTitle_FR[];
extern char s_Txt_ItemRecordMenu_DrawTitle_DE[];
extern char s_Txt_ItemRecordMenu_DrawTitle_IT[];
extern char s_Txt_ItemRecordMenu_DrawTitle_ES[];
extern char s_Txt_ItemRecordMenu_DrawRows_0[];
extern char s_Fmt_ItemRecordMenu_DrawRows_0[];
extern GameData *g_GameData;
void TextWindow_InitFrame(TextWindow *win, int a);
void ItemRecordMenu_DrawRows(ItemRecordMenu *self);
BOOL ItemRecordMenu_HasAltForm(ItemRecordMenu *self, int item);
int ItemRecordMenu_GetAltForm(ItemRecordMenu *self, int item);
BOOL ItemRecordMenu_IsListed(ItemRecordMenu *self, int item);
BOOL ItemRecordMenu_HasSizes(ItemRecordMenu *self, int item);
int sprintf(char *buf, const char *fmt, ...);

// 0x02041e4c
int ItemRecordMenu_OnMessage(ItemRecordMenu *self, StateMsg *msg) {
    if (msg->type == 0x14) {
        ItemRecordMenu_DrawRows(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x02041e70
void ItemRecordMenu_InitWindow(ItemRecordMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0xc8);
    TextWindow_InitFrame(&self->window, 0);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x02041eec
void ItemRecordMenu_InitCommands(ItemRecordMenu *self) {
    self->marks[0].pos.unkC = 1;
    self->marks[1].pos.unkC = 1;
    self->marks[2].pos.unkC = 1;
    self->marks[3].pos.unkC = 1;
    ListMenuBase_LoadCommandCells(self, 0xf);
    ListMenuBase_AddCommand(self, 1, 5);
    ListMenuBase_AddCommand(self, 0, 0x1c);
}

/* Header: column sprites, the item icon and "Lv". */
// 0x02041f38
void ItemRecordMenu_DrawTitle(ItemRecordMenu *self) {
    ConsObj_Load(&self->cells, 0x32, self->nextTile, 3, 0);
    self->nextTile = self->cells.NextTileSlot();
    CellSprite_LoadCells(&self->marks[0], &self->cells, 0);
    CellSprite_LoadCells(&self->marks[1], &self->cells, 1);
    CellSprite_LoadCells(&self->marks[2], &self->cells, 2);
    CellSprite_LoadCells(&self->marks[3], &self->cells, 3);
    self->itemIcon = self->iconCount;
    ListMenuBase_AddGraphicIcon(self, 0x38, 0x12, &self->icons[self->iconCount++], self->item, 0, 0);
    self->icons[self->itemIcon].pos.unkC = 1;
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 8, 1, s_Txt_ItemRecordMenu_DrawTitle_FR);
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 8, 1, s_Txt_ItemRecordMenu_DrawTitle_DE);
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 8, 1, s_Txt_ItemRecordMenu_DrawTitle_IT);
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 8, 1, s_Txt_ItemRecordMenu_DrawTitle_ES);
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 8, 1, s_Txt_ItemRecordMenu_DrawTitle_DE);
    }
    self->text.SetStyle(g_TextStyle);
}

// 0x02042198
void ItemRecordMenu_Refresh(ItemRecordMenu *self) {
    ItemRecordMenu_DrawRows(self);
}

/* The 100 rows "Lv  n" with the four marks (s_ItemRecordMenu_DrawRows_0[0..2]) of the item. */
// 0x020421a4
void ItemRecordMenu_DrawRows(ItemRecordMenu *self) {
    int y = 0;
    BOOL special = ItemRecordMenu_HasSizes(self, self->item);
    int listed = ItemRecordMenu_IsListed(self, self->item) == 0 ? 1 : 0;
    self->lineCount = 0;
    for (int lv = 0; lv < 100; lv++, y += 2) {
        char buf[0x20];
        int marks[4] = {0, 0, 0, 0};
        int total = 0;
        int done = 0;
        if (lv > 0 && special == 0) {
            marks[0] = 2;
        } else if (listed) {
            if (Shipment_IsRecorded(0, self->item, lv)) {
                marks[0] = 1;
                done++;
            }
            total++;
        } else {
            marks[0] = 2;
        }
        if (ItemRecordMenu_HasAltForm(self, self->item)) {
            if (Shipment_IsRecorded(0, ItemRecordMenu_GetAltForm(self, self->item), lv)) {
                marks[1] = 1;
                done++;
            }
            total++;
        } else {
            marks[1] = 2;
        }
        if (lv > 0 && special == 0) {
            marks[2] = 2;
        } else {
            if (Shipment_IsRecorded(1, self->item, lv)) {
                marks[2] = 1;
                done++;
            } else {
                marks[2] = 0;
            }
            total++;
        }
        if (total == 0) {
            marks[3] = 2;
        } else {
            marks[3] = total == done ? 1 : 0;
        }
        sprintf(buf, s_Txt_ItemRecordMenu_DrawRows_0, lv + 1, s_ItemRecordMenu_DrawRows_0[marks[0]], s_ItemRecordMenu_DrawRows_0[marks[1]],
                s_ItemRecordMenu_DrawRows_0[marks[2]], s_ItemRecordMenu_DrawRows_0[marks[3]]);
        TextListMenu_AddLine(self, 0, y, s_Fmt_ItemRecordMenu_DrawRows_0, buf);
    }
    TextListMenu_DrawLines(self);
}

// 0x020423ac
BOOL ItemRecordMenu_HasAltForm(ItemRecordMenu *self, int item) {
    item += 0x2e;
    if (item >= 0x111 && item < 0x125) {
        return TRUE;
    }
    return FALSE;
}

// 0x020423d8
int ItemRecordMenu_GetAltForm(ItemRecordMenu *self, int item) {
    if (!ItemRecordMenu_HasAltForm(self, item)) {
        return item;
    }
    int other = item + 0x2e;
    if (other >= 0x111 && other < 0x125) {
        return other;
    }
    return item;
}

// 0x02042418
BOOL ItemRecordMenu_IsListed(ItemRecordMenu *self, int item) {
    for (u32 i = 0; i < 0x83; i++) {
        if (item == s_ItemRecordItems[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

// 0x02042448
BOOL ItemRecordMenu_HasSizes(ItemRecordMenu *self, int item) {
    if ((item >= 0xe3 && item <= 0xf6) || (item >= 0xf7 && item <= 0x104) || (item >= 0x166 && item <= 0x174) ||
        (item >= 0x176 && item <= 0x178) || (item >= 0x2b && item <= 0x30)) {
        return TRUE;
    }
    return FALSE;
}

// 0x020424b8
ItemRecordMenu *ItemRecordMenu_Dtor(ItemRecordMenu *self) {
    self->cells.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells);
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x020424ec
ItemRecordMenu *ItemRecordMenu_DeletingDtor(ItemRecordMenu *self) {
    self->cells.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->cells);
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* Item ids listed by the item record menu (131). */
extern const int s_ItemRecordItems[] = {
    161, 172, 175, 114, 174, 115, 125, 155, 178, 176, 177, 112,  94,  96, 116, 156,
    145, 146, 142, 103, 187, 151, 188, 329, 330, 352, 127, 192, 129, 153, 105, 147,
    356, 354, 355, 357, 124, 138, 139, 140, 143, 141, 128, 137, 150, 131, 130, 126,
    171, 164, 165, 168, 162, 163, 167, 166, 170, 169, 189, 190, 191, 331, 113, 182,
    184, 106,  95,  98,  93, 180, 148, 149, 117, 107, 109, 108, 100, 102, 101,  99,
    340, 342, 346, 347, 348, 349, 341, 334, 335, 343, 344, 338, 339, 383, 378, 154,
    110, 111,  83,  86,  82,  89,  81,  90,  84,  88,  85,  87, 120, 121, 185, 186,
    193, 157, 158, 134, 132, 133, 160,  97, 159, 144, 135, 119, 270, 152, 328, 123,
    104,  91, 122,
};
extern const MenuTemplates s_MenuTemplates_0214c91c = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 3 }, { 2 }, { 6 }, { 5 }, { 4 } } };
char s_Txt_ItemRecordMenu_DrawTitle_FR[] = "N.";
char s_Txt_ItemRecordMenu_DrawTitle_DE[] = "Lv ";
char s_Txt_ItemRecordMenu_DrawTitle_IT[] = "Liv ";
char s_Txt_ItemRecordMenu_DrawTitle_ES[] = "Nv ";
CharTable<4> s_Txt_ItemRecordMenu_Draw_0 = { "\x81@\0" };
U8Table<4> s_Txt_ItemRecordMenu_Draw_1 = { {
    -127, -101,    0,    0,
} };
CharTable<4> s_Txt_ItemRecordMenu_Draw_2 = { "\x81~\0" };
CharTable<28> s_Txt_ItemRecordMenu_DrawRows_0 = { "Lv  %3d#\x81@ %s\x81@%s\x81@%s\x81@%s\0\0" };
char s_Fmt_ItemRecordMenu_DrawRows_0[] = "%s";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
