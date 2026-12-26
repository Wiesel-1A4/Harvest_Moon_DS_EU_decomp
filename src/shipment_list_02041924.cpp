#include "game/RecordPage.h"

extern "C" {

extern GameData *g_GameData;

/* Title "Shipment List". */
// 0x02041924
void ShipmentListMenu_DrawTitle(ShipmentListMenu *self) {
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Liste d'exp\xc2" "dition");
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Versandliste");
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Elenco delle spedizioni");
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Lista de env\xc5os");
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Shipment List");
    }
}

}  // extern "C"
