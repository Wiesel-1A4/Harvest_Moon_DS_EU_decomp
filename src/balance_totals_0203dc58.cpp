#include "game/RecordPage.h"

extern "C" {

extern GameData *g_GameData;

/* Title "%s Farm Balance Sheet" with the farm name. */
// 0x0203dc58
void BalanceTotalsMenu_DrawTitle(TextListMenu *self) {
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Bilan de la ferme %s", EntityName_Get(0));
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "%s Bauernhof-Bilanz", EntityName_Get(0));
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 4, 1, "Bilancio fattoria %s", EntityName_Get(0));
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 4, 1, "Balance de la granja %s", EntityName_Get(0));
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "%s Farm Balance Sheet", EntityName_Get(0));
    }
}

}  // extern "C"
