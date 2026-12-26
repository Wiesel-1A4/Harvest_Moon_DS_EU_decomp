#include "game/HSpriteGive.h"
#include "game/npc.h"

extern "C" {

extern const char s_Fmt_HSprite_GiveScreenBuildList_0[];
extern const char s_Txt_HSprite_GiveScreenBuildList_0[];
extern GameData *g_GameData;

int Sprite_GetEndTile(IconSpriteView *self);

void HSprite_GiveScreenAddRowIcon(HSpriteGiveScreen *self, int id, int n, u16 y);
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintTiles(TextRenderer *renderer, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_DrawGauge(TextRenderer *self, void *screen, u32 x, u32 y, int cells, u32 value, int palette);
void TextWindow_SetRows(TextWindow *self, int rows);
void TextWindow_AddItem(TextWindow *self, void *item);
void ListCursor_Init(Cursor02020820 *self, void *sprite, int x, int y, s8 count);


// 0x020220c0
void HSprite_GiveScreenAddRowIcon(HSpriteGiveScreen *self, int id, int n, u16 y) {
    int iconMatch;
    int iconOther;
    int match;
    Icon_Load256(&self->icons2[n], 0x50, self->iconTile, self->iconPalette, 1);
    switch (self->type) {
    case 0x54:
        match = 0x53;
        iconMatch = 0x49;
        iconOther = 0x50;
        break;
    case 0x55:
        match = 0x5f;
        iconMatch = 0x4a;
        iconOther = 0x51;
        break;
    case 0x56:
        match = 0x6b;
        iconMatch = 0x4b;
        iconOther = 0x52;
        break;
    case 0x57:
        match = 0x77;
        iconMatch = 0x4c;
        iconOther = 0x53;
        break;
    case 0x58:
        match = 0x83;
        iconMatch = 0x4d;
        iconOther = 0x54;
        break;
    case 0x59:
        match = 0x8f;
        iconMatch = 0x4e;
        iconOther = 0x55;
        break;
    case 0x5a:
        match = 0x9b;
        iconMatch = 0x4f;
        iconOther = 0x56;
        break;
    }
    if (id == match) {
        Icon_Load256(&self->icons2[n], iconMatch, self->iconTile, self->iconPalette, 1);
        self->iconPalette++;
    } else {
        Icon_Load256(&self->icons2[n], iconOther, self->iconTile, self->iconPalette, 1);
    }
    self->icons2[n].pos.x = 0x9000;
    self->icons2[n].pos.y = (y + 1) << 11;
    self->icons2[n].pos.unkC = 3;
    TextWindow_AddItem(&self->window, &self->icons2[n]);
    self->iconTile = Sprite_GetEndTile(&self->icons2[n]);
}


/* The switch sets a separate `start` copied into the loop counter: with `id` assigned in every case the
   loop's id became a split-lifetime temp coloured first (r4); `start` coalesces into the named id (r8)
   ([KX] regalloc.md). `(u32)(id - 0x53)` keeps the per-iteration record addressing (addressing.md). */
// 0x02022244
void HSprite_GiveScreenBuildList(HSpriteGiveScreen *self) {
    GameData *gd;
    int end;
    s16 start;
    u8 n;
    s16 id;
    s16 y;
    switch (self->type) {
    case 0x54:
        self->gaugePalette = 2;
        start = 0x53;
        end = 0x5f;
        break;
    case 0x55:
        self->gaugePalette = 4;
        start = 0x5f;
        end = 0x6b;
        break;
    case 0x56:
        self->gaugePalette = 0;
        start = 0x6b;
        end = 0x77;
        break;
    case 0x57:
        self->gaugePalette = 5;
        start = 0x77;
        end = 0x83;
        break;
    case 0x58:
        self->gaugePalette = 6;
        start = 0x83;
        end = 0x8f;
        break;
    case 0x59:
        self->gaugePalette = 3;
        start = 0x8f;
        end = 0x9b;
        break;
    case 0x5a:
        self->gaugePalette = 1;
        start = 0x9b;
        end = 0xa7;
        break;
    }
    n = 0;
    y = 0;
    gd = g_GameData;
    for (id = start; id < end; id++) {
        if (g_GameData->spriteRecs[(u32)(id - 0x53)].rescued) {
            HSprite_GiveScreenAddRowIcon(self, id, n, y);
            TextRenderer_Print(&self->renderer, &self->window, 0x13, y, s_Fmt_HSprite_GiveScreenBuildList_0, Entity_GetName(id));
            TextRenderer_PrintTiles(&self->renderer, &self->window, 0x11, y + 2, s_Txt_HSprite_GiveScreenBuildList_0,
                                    g_GameData->spriteRecs[(u32)(id - 0x53)].value2 * 10 / 255);
            TextRenderer_DrawGauge(&self->renderer, &self->window, 0x10, y + 3, 10,
                                   g_GameData->spriteRecs[(u32)(id - 0x53)].value3 * 80 / 255, self->gaugePalette);
            Icon_LoadGraphic(&self->icons[n], gd->item1C.id, 0, 0xa0, 0x19, 1);
            self->icons[n].pos.x = 0x5800;
            self->icons[n].pos.y = ((n << 5) + 0x10) << 8;
            self->icons[n].pos.unkC = 1;
            self->icons[n].SetVisible(0);
            TextWindow_AddItem(&self->window, &self->icons[n]);
            self->scripts[n] = id;
            y += 4;
            n++;
        }
    }
    ListCursor_Init(&self->cursor, &self->button2954, 10, 6, n);
    self->cursor.unkC[4] = 4;
    TextWindow_SetRows(&self->window, n * 4);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char s_Fmt_HSprite_GiveScreenBuildList_0[] = "%s";
char s_Txt_HSprite_GiveScreenBuildList_0[] = "&10H";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
