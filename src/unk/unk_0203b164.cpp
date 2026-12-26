extern "C" {

void CardList_CountCollected(int category, int *count, int *total);
void _Z17Shipment_GetCounti(void);
void _Z14Recipe_IsKnownj(void);
int FishRecord_GetCount(int id);
bool Stats_GetFlag(int index);
void _fdiv(void);
void _ffix(void);
void _fflt(void);
void _fmul(void);

}  // extern "C"

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/map.h"
#include "game/data_table.h"

bool Recipe_IsKnown(u32 recipe);
u32 Shipment_GetCount(int i);

extern "C" {

extern const int s_FarmAssetsRecipeButtonIds[];           /* button state per recipe category */
extern const char *s_FarmAssetsMenu_LayoutRecipes_DE[5];  /* recipe count formats per language - 1 */
extern const char *s_FarmAssetsMenu_LayoutRecipes_1_DE[5];  /* the same for German */
extern GameData *g_GameData;
int Sprite_GetEndTile(void *self);
void TextWindow_AddItem(TextWindow *win, void *obj);
void TextWindow_AddTouchItem(TextWindow *win, void *obj);
void FarmAssetsMenu_AddItemIcon(FarmAssetsMenu *self, int x, int y, IconSpriteView *icon, int index, int format);
s16 Building_GetStock(int i);
BOOL Recipe_IsCategoryKnown(int category);
void TextRenderer_PrintTiles(TextRenderer *layer, TextWindow *win, int x, int y, const char *fmt, ...);

// 0x0203b164
void FarmAssetsMenu_LayoutRecipes(FarmAssetsMenu *self, int x, int y, int msg) {
    if (msg != 0x17) {
        return;
    }
    int n = 0;
    int i;
    for (i = 0; i < 0x8c; i++) {
        if (Recipe_IsKnown(i)) {
            n++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (Recipe_IsCategoryKnown(i)) {
            break;
        }
    }
    self->ids[self->btnCount] = n ? s_FarmAssetsRecipeButtonIds[i] : 0;
    FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0x2b);
    u16 chr = self->baseChr + 0x23c;
    int lang = g_GameData->language;
    if (lang == 3) {
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 6, y, s_FarmAssetsMenu_LayoutRecipes_1_DE[lang - 1], n);
    } else {
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 6, y, s_FarmAssetsMenu_LayoutRecipes_DE[lang - 1], n);
    }
}


// 0x0203b2d4
/* Farm assets menu, count lines: the volatile language read keeps lang created after chr (ROM chr r4 / lang r5; regalloc.md [RA]). */
void FarmAssetsMenu_LayoutStock(FarmAssetsMenu *self, int x, int y, int msg) {
    if (msg == 0x17) {
        FarmAssetsMenu_AddItemIcon(self, (x - 3) * 8 + 0x28, y * 8 + 8, &self->icons[self->iconCount++], 0x18d, 0);
        FarmAssetsMenu_AddItemIcon(self, (x - 3) * 8 + 0x28, (y + 3) * 8 + 8, &self->icons[self->iconCount++], 0x18e, 0);
        FarmAssetsMenu_AddItemIcon(self, (x - 3) * 8 + 0x28, (y + 6) * 8 + 8, &self->icons[self->iconCount++], 0x18f, 0);
    }
    if (msg != 0x17 && msg != 0x12) {
        return;
    }
    {
        u16 chr = self->baseChr + 0x268;
        int lang = g_GameData->language;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 3, y, s_FarmAssetsMenu_LayoutRecipes_1_DE[lang - 1], Building_GetStock(0));
    }
    {
        u16 chr = self->baseChr + 0x294;
        int lang = *(volatile u8 *)&g_GameData->language;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 3, y + 3, s_FarmAssetsMenu_LayoutRecipes_1_DE[lang - 1], Building_GetStock(1));
    }
    {
        u16 chr = self->baseChr + 0x2c0;
        int lang = g_GameData->language;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 3, y + 6, s_FarmAssetsMenu_LayoutRecipes_1_DE[lang - 1], Building_GetStock(2));
    }
}


// 0x0203b520
void FarmAssetsMenu_LayoutBuildings(FarmAssetsMenu *self, int x, int y, int msg) {
    if (msg != 0x17) {
        return;
    }
    int n = g_GameData->sub7808.unk0;
    int i;
    int j;
    for (i = 0x41; i < 0x48; i++) {
        FarmBuildingRec *b = (FarmBuildingRec *)g_GameData->farmBuildings;
        b += i - 0x41;
        if (b->type != 0xff) {
            n++;
        }
    }
    for (j = 3; j < 0x10; j++) {
        Unk61ECRec *p = g_GameData->unk61EC;
        p += j - 3;
        Unk61ECRec r = *p;
        if (r.flag) {
            n++;
        }
    }
    self->ids[self->btnCount] = n ? 0x1b : 0;
    FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 1);
    TextRenderer_PrintAt(&self->text, self->baseChr + 0x2ec, &self->window, x + 6, y,
                  s_FarmAssetsMenu_LayoutRecipes_DE[g_GameData->language - 1], n);
}

// 0x0203b678
void FarmAssetsMenu_LayoutShipments(FarmAssetsMenu *self, int x, int y, int msg) {
    int n = 0;
    int i;
    for (i = 0; i < 0x112; i++) {
        if (Shipment_GetCount(i)) {
            n++;
        }
    }
    if (msg == 0x17) {
        self->unk2FAC = self->btnCount;
        self->btnCount++;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->unk2FAC], 0x30);
    }
    if (msg != 0x17 && msg != 0x14) {
        return;
    }
    if (self->unk2FB8 == n) {
        return;
    }
    self->unk2FB8 = n;
    self->ids[self->unk2FAC] = n ? 0x1c : 0;
    TextRenderer_PrintAt(&self->text, self->baseChr + 0x318, &self->window, x + 6, y,
                  s_FarmAssetsMenu_LayoutRecipes_DE[g_GameData->language - 1], n);
}

// 0x0203b7bc
void FarmAssetsMenu_LayoutFish(FarmAssetsMenu *self, int x, int y, int msg) {
    int n = 0;
    int i;
    for (i = 0; i < 0x3a; i++) {
        if (FishRecord_GetCount(i) > 0) {
            n++;
        }
    }
    if (msg == 0x17) {
        self->unk2FB0 = self->btnCount;
        self->btnCount++;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->unk2FB0], 0x21);
    }
    if (msg != 0x17 && msg != 0x15) {
        return;
    }
    if (self->unk2FBC == n) {
        return;
    }
    self->unk2FBC = n;
    self->ids[self->unk2FB0] = n ? 0x1f : 0;
    TextRenderer_PrintAt(&self->text, self->baseChr + 0x344, &self->window, x + 6, y,
                  s_FarmAssetsMenu_LayoutRecipes_DE[g_GameData->language - 1], n);
}

// 0x0203b8f8
void FarmAssetsMenu_LayoutGroupTotal(FarmAssetsMenu *self, int x, int y, int msg) {
    if (msg != 0x17) {
        return;
    }
    int total = 0;
    int i;
    for (i = 0; i < 5; i++) {
        int n;
        CardList_CountCollected(i, &n, 0);
        total += n;
    }
    self->ids[self->btnCount] = total ? 0x23 : 0;
    FarmAssetsMenu_AddButton(self, (x - 3) * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 2);
    TextRenderer_PrintAt(&self->text, self->baseChr + 0x370, &self->window, x + 3, y,
                  s_FarmAssetsMenu_LayoutRecipes_1_DE[g_GameData->language - 1], total);
}

// 0x0203ba0c
void FarmAssetsMenu_LayoutStatFlags(FarmAssetsMenu *self, int x, int y, int msg) {
    int n = 0;
    int i;
    for (i = 2; i <= 0x41; i++) {
        if (Stats_GetFlag(i)) {
            n++;
        }
    }
    if (msg == 0x17) {
        self->unk2FB4 = self->btnCount;
        self->btnCount++;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->unk2FB4], 0x2a);
    }
    if ((u32)(msg - 0x16) > 1) {
        return;
    }
    if (self->unk2FC0 == n) {
        return;
    }
    self->unk2FC0 = n;
    if (Stats_GetFlag(0x4c) || Stats_GetFlag(0x4d) || Stats_GetFlag(0x4e) || Stats_GetFlag(0x4f)) {
        self->ids[self->unk2FB4] = 0x20;
    } else {
        self->ids[self->unk2FB4] = 0;
    }
    TextRenderer_PrintAt(&self->text, self->baseChr + 0x39c, &self->window, x + 6, y,
                  s_FarmAssetsMenu_LayoutRecipes_DE[g_GameData->language - 1], n);
}

// 0x0203bb98
void FarmAssetsMenu_AddButton(FarmAssetsMenu *self, int x, int y, IconButton *button, int index) {
    Icon_Load256(button, index, self->nextTile, self->nextPalette, 0);
    button->pos.x =x << 8;
    button->pos.y =y << 8;
    button->pos.unkC =3;
    button->touch.x =-8;
    button->touch.y =-8;
    button->touch.w =0x10;
    button->touch.h =0x10;
    TextWindow_AddTouchItem(&self->window, button);
    self->nextTile = Sprite_GetEndTile(button);
    self->nextPalette++;
}

// 0x0203bc2c
void FarmAssetsMenu_AddIcon(FarmAssetsMenu *self, int x, int y, IconSpriteView *icon, int index) {
    Icon_Load256(icon, index, self->nextTile, self->nextPalette, 0);
    icon->pos.x =x << 8;
    icon->pos.y =y << 8;
    icon->pos.unkC =3;
    TextWindow_AddItem(&self->window, icon);
    self->nextTile = Sprite_GetEndTile(icon);
    self->nextPalette++;
}

// 0x0203bca8
void FarmAssetsMenu_AddItemIcon(FarmAssetsMenu *self, int x, int y, IconSpriteView *icon, int index, int format) {
    Icon_LoadGraphic(icon, index, format, self->nextTile, self->nextPalette, 0);
    icon->pos.x =x << 8;
    icon->pos.y =y << 8;
    icon->pos.unkC =3;
    TextWindow_AddItem(&self->window, icon);
    self->nextTile = Sprite_GetEndTile(icon);
    self->nextPalette++;
}

// 0x0203bd34
/* Bar of 'H' characters, value / max of 10. */
void FarmAssetsMenu_DrawBar(FarmAssetsMenu *self, int x, int y, int value, int max) {
    char buf[12];
    int n = 10.0f * ((f32)value / (f32)max);
    int i;
    for (i = 0; i < n; i++) {
        buf[i] = 'H';
    }
    buf[i] = 0;
    TextRenderer_PrintTiles(&self->text, &self->window, x, y, buf);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const int s_FarmAssetsRecipeButtonIds[] = {
    20, 21, 22, 23, 24, 25,
};
extern const MenuTemplates s_MenuTemplates_0214b510 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
