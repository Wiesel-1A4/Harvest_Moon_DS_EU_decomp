/* Farm assets page (FarmAssetsMenu): money section. */

#include "game/ListMenu.h"

extern "C" {


}  // extern "C"

u32 GetMoney();

extern "C" {

// 0x0203a38c
void FarmAssetsMenu_LayoutMoney(FarmAssetsMenu *self, int x, int y, int msg) {
    if (msg == 0x17) {
        self->ids[self->btnCount] = 6;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0x29);
    }
    if (msg == 0x17 || msg == 0xe) {
        u16 chr = self->baseChr;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 6, y, "%20dG", GetMoney());
    }
}

}  // extern "C"
