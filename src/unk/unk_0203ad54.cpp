/* Farm assets page (FarmAssetsMenu): Harvest Sprite section (sprites found, sprites of the current group
   that can help). */

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern GameData *g_GameData;
void HSprite_CollectExisting(int *ids, int *count, int *count2);
void HSprite_GetCurrentGroupRange(int *lo, int *hi);
int HSprite_GetGroupTextId(int id);

/* Number of ids in [lo, hi). */
static inline int CountInRange(const int *ids, int n, const int &lo, const int &hi) {
    int c = 0;
    for (int i = 0; i < n; i++) {
        if (lo <= ids[i] && ids[i] < hi) {
            c++;
        }
    }
    return c;
}

// 0x0203ad54
void FarmAssetsMenu_LayoutSprites(FarmAssetsMenu *self, int x, int y, int msg) {
    int ids[0x5C];
    int a, b;
    int lo, hi;
    int helpers;
    if (msg != 0x17) {
        return;
    }
    HSprite_CollectExisting(ids, &a, &b);
    int n = a + b;
    self->ids[self->btnCount] = n ? 0x13 : 0;
    FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0x16);
    TextRenderer_PrintAt(&self->text, self->baseChr + 0x1e4, &self->window, x + 4, y, "%5d", n);
    HSprite_GetCurrentGroupRange(&lo, &hi);
    helpers = CountInRange(ids, n, lo, hi);
    u16 chr = self->baseChr + 0x210;
    if (helpers != 0) {
        FarmAssetsMenu_AddIcon(self, (x + 0x14) * 8 + 0x28, y * 8 + 8, &self->icons[self->iconCount++],
                               HSprite_GetGroupTextId(lo));
        u8 lang = g_GameData->language;
        if (lang == 1) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Help      %4d", helpers);
        } else if (lang == 2) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "%4d       Aide", helpers);
        } else if (lang == 3) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Hilfe     %4d", helpers);
        } else if (lang == 4) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Aiuto     %4d", helpers);
        } else if (lang == 5) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Ayuda     %4d", helpers);
        }
    } else {
        u8 lang = g_GameData->language;
        if (lang == 1) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Help  N/A");
        } else if (lang == 2) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Aide S/O");
        } else if (lang == 3) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0xa, y, "Hilfe nicht verf\xd0gbar");
        } else if (lang == 4) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x10, y, "Aiuto: nessuno");
        } else if (lang == 5) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0xc, y, "Ayuda no disponible");
        }
    }
}

}  // extern "C"
