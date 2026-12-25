/* Farm assets page (FarmAssetsMenu): family section (spouse, child) and pets section. */

#include "game/ListMenu.h"
#include "game/GameData.h"
#include "game/npc.h"

extern "C" {

extern GameData *g_GameData;
/* Button state per marriage candidate (Marriage_GetCandidateIndex). */
extern const int s_FarmAssetsMenu_LayoutFamily_0[9] = {0x38, 0x36, 0x37, 0x35, 0x31, 0x32, 0x34, 0x33, 0x39};
const char *EntityName_Get(int index);
int Child_GetStageTextId(void);
int Marriage_GetCandidateIndex(int id);
int Marriage_GetSpouse(void);
BOOL EventFlag_Is26ESet(void);
BOOL Child_Exists(void);
/* Bar of `value` out of `max` at tile (x, y). */
void FarmAssetsMenu_DrawBar(FarmAssetsMenu *self, int x, int y, int value, int max);

// 0x0203a450
BOOL FarmAssetsMenu_LayoutFamily(FarmAssetsMenu *self, int x, int y, int msg) {
    BOOL married = Marriage_GetSpouse() != -1;
    BOOL child = Child_Exists();
    if (msg == 0x17) {
        self->ids[self->btnCount] = 9;
        int row = y;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0);
        u16 chr = self->baseChr + 0x2c;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, row, "%s", EntityName_Get(1));
        if (married) {
            self->ids[self->btnCount] = 10;
            row = y + 3;
            FarmAssetsMenu_AddButton(self, x * 8 + 0x28, row * 8 + 8, &self->buttons[self->btnCount++],
                                     s_FarmAssetsMenu_LayoutFamily_0[Marriage_GetCandidateIndex(Marriage_GetSpouse())]);
            chr = self->baseChr + 0x58;
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, row, "%s", Entity_GetName(Marriage_GetSpouse()));
        }
        if (child) {
            self->ids[self->btnCount] = 11;
            FarmAssetsMenu_AddButton(self, (x + 0xe) * 8 + 0x28, row * 8 + 8, &self->buttons[self->btnCount++],
                                     Child_GetStageTextId());
            chr = self->baseChr + 0x84;
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x15, row, "%s", EntityName_Get(3));
        }
    }
    if (msg == 0x17 || msg == 0xf) {
        if (married) {
            y += 3;
            FarmAssetsMenu_DrawBar(self, x + 4, y + 2, NpcRef(Marriage_GetSpouse()).GetAffection(), 0xffff);
        }
        if (child) {
            FarmAssetsMenu_DrawBar(self, x + 0x14, y + 2, NpcRef(1).GetAffection(), 0xffff);
        }
    }
    return married || child;
}

// 0x0203a738
BOOL FarmAssetsMenu_LayoutPets(FarmAssetsMenu *self, int x, int y, int msg) {
    BOOL cat = EventFlag_Is26ESet();
    if (msg == 0x17) {
        self->ids[self->btnCount] = 12;
        FarmAssetsMenu_AddButton(self, x * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 0x13);
        self->ids[self->btnCount] = 12;
        FarmAssetsMenu_AddButton(self, (x + 0xe) * 8 + 0x28, y * 8 + 8, &self->buttons[self->btnCount++], 3);
        if (cat) {
            self->ids[self->btnCount] = 12;
            FarmAssetsMenu_AddButton(self, x * 8 + 0x28, (y + 4) * 8 + 8, &self->buttons[self->btnCount++], 0x26);
        }
    }
    if (msg == 0x17 || msg == 0x10) {
        u16 chr = self->baseChr + 0xb0;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, "%s", EntityName_Get(5));
        FarmAssetsMenu_DrawBar(self, x + 6, y + 2, g_GameData->sub5E64.recs[1].unk6, 1000);
        chr = self->baseChr + 0xdc;
        TextRenderer_PrintAt(&self->text, chr, &self->window, x + 0x15, y, "%s", EntityName_Get(6));
        FarmAssetsMenu_DrawBar(self, x + 0x14, y + 2, g_GameData->sub5E64.recs[2].unk6, 1000);
        if (cat) {
            chr = self->baseChr + 0x108;
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y + 4, "%s", EntityName_Get(4));
            FarmAssetsMenu_DrawBar(self, x + 6, y + 6, g_GameData->sub5E64.recs[0].unk6, 1000);
        }
    }
    return cat;
}

}  // extern "C"
