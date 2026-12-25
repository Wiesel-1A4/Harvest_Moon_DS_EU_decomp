/* List menu: Harvest Sprites (SpriteListMenu) - title. */

#include "game/ListMenu.h"
#include "game/GameData.h"

extern "C" {

extern GameData *g_GameData;

// 0x02034e2c
void SpriteListMenu_DrawTitle(SpriteListMenu *self) {
    u8 lang = g_GameData->language;
    if (lang == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Lutins de r\xc2" "colte");
    } else if (lang == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Erntewichtel");
    } else if (lang == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Folletti del raccolto");
    } else if (lang == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Duendes de Cosecha");
    } else if (lang == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Harvest Sprites");
    }
}

}  // extern "C"
