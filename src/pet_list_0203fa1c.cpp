#include "game/RecordPage.h"

extern "C" {

extern GameData *g_GameData;

/* One pet: icon, name (EntityName_Get(name)) and its value of GameData::sub5E64 (0..1000). */
// 0x0203fa1c
void PetListMenu_AddPet(TextListMenu *self, int x, int y, void *sprite, int icon, int name, int entity) {
    TextListMenu_AddListIcon(self, x * 8 + 0x28, y * 8 + 8, icon, 1, 0, 0);
    TextListMenu_AddLine(self, x + 3, y, "%s", EntityName_Get(name));
    ListMenuBase_DrawBar(self, x + 6, y + 2, g_GameData->sub5E64.recs[entity - 0x34].unk6, 1000);
}

// 0x0203fac4
TextListMenu *PetListMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203fad8
TextListMenu *PetListMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"
