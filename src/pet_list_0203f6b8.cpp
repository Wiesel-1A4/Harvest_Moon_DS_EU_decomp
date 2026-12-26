#include "game/RecordPage.h"

extern "C" {

extern const u32 g_VramFreeOffset;  /* OBJ/BG VRAM offset of the free area (bytes) */
extern GameData *g_GameData;
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a);
void TextRenderer_DrawGauge(TextRenderer *text, TextWindow *win, int x, int y, int w, u32 a, u32 b);
void PetListMenu_BuildLines(TextListMenu *self);
void PetListMenu_AddPet(TextListMenu *self, int x, int y, void *sprite, int icon, int name, int entity);
BOOL EventFlag_Is26ESet(void);

// 0x0203f6b8
int PetListMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0x10) {
        PetListMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203f6dc
void PetListMenu_DrawTitle(TextListMenu *self) {
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 4, 1, "Liste d'animaux domestiques");
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Haustierliste");
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Elenco animali domestici");
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Lista de mascotas");
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 6, 1, "Pet List");
    }
}

// 0x0203f7f8
void PetListMenu_Refresh(TextListMenu *self) {
    TextListMenu_AttachIcons(self);
    ConsBg_Load(0x19, (void *)((g_VramFreeOffset & ~0x1f) + 0x6218000), 0, 0, 0);
    ConsBg_Load(0x20, 0, 0, 1, 0);
    /* reloaded after the calls: a non-const access */
    TextRenderer_SetGaugeTiles(&self->text, *(u32 *)&g_VramFreeOffset >> 5, 1);
    PetListMenu_BuildLines(self);
}

// 0x0203f878
void PetListMenu_BuildLines(TextListMenu *self) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    PetListMenu_AddPet(self, 2, 2, &self->icons[self->iconCount++], 0x13, 5, 0x35);
    float bar = (float)(g_GameData->sub5E64.recs[1].unk17 % 255) / 255.0f * 80.0f;
    TextRenderer_DrawGauge(&self->text, &self->window, 7, 5, 10, (u32)bar, 0);
    PetListMenu_AddPet(self, 2, 8, &self->icons[self->iconCount++], 3, 6, 0x36);
    if (EventFlag_Is26ESet()) {
        PetListMenu_AddPet(self, 2, 0xe, &self->icons[self->iconCount++], 0x26, 4, 0x34);
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

}  // extern "C"
