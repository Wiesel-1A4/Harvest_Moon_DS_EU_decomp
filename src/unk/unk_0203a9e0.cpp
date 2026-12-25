/* Farm assets page (FarmAssetsMenu): livestock section (animal counts and fodder stock). */

#include "game/ListMenu.h"

extern "C" {

int Animal_CollectKind(int kind, int *ids, int *count);
s16 Building_GetStock(int i);

// 0x0203a9e0
void FarmAssetsMenu_LayoutAnimals(FarmAssetsMenu *self, int x, int y, int msg) {
    int cows, sheep, chickens, ducks;
    if (msg == 0x17) {
        cows = Animal_CollectKind(3, 0, 0);
        self->ids[self->btnCount] = cows ? 0xd : 0;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0x23);
        sheep = Animal_CollectKind(4, 0, 0);
        self->ids[self->btnCount] = sheep ? 0xe : 0;
        FarmAssetsMenu_AddButton(self, (x + 2) * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0x14);
        FarmAssetsMenu_AddIcon(self, 0xa8, y * 8 + 8, &self->icons[self->iconCount++], 0x25);
        chickens = Animal_CollectKind(1, 0, 0);
        self->ids[self->btnCount] = chickens ? 0xf : 0;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, (y + 3) * 8 + 8, &self->buttons[self->btnCount++], 4);
        ducks = Animal_CollectKind(2, 0, 0);
        self->ids[self->btnCount] = ducks ? 0x10 : 0;
        FarmAssetsMenu_AddButton(self, (x + 2) * 8 + 0x28, (y + 3) * 8 + 8, &self->buttons[self->btnCount++], 0x2c);
        FarmAssetsMenu_AddIcon(self, 0xa8, (y + 3) * 8 + 8, &self->icons[self->iconCount++], 0x22);
    }
    if (msg == 0x17 || msg == 0x11) {
        u16 chr = self->baseChr + 0x134;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 8, y, "%4d", cows + sheep);
        chr = self->baseChr + 0x160;
        TextRenderer_PrintAt(&self->text, chr, &self->window, 0x16, y, "%6d", Building_GetStock(4));
        int y2 = y + 3;
        chr = self->baseChr + 0x18c;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 8, y2, "%4d", chickens + ducks);
        chr = self->baseChr + 0x1b8;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x16, y2, "%6d", Building_GetStock(3));
    }
}

}  // extern "C"
