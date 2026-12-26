#include "game/RecordPage.h"
#include "game/GameClock.h"

extern "C" {

extern const u32 g_VramFreeOffset;  /* OBJ/BG VRAM offset of the free area (bytes) */
extern GameData *g_GameData;
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a);
void BalanceGraphMenu_BuildLines(BalanceGraphMenu *self);
void BalanceGraphMenu_AddSeasonTotal(BalanceGraphMenu *self, int x, int y);
void BalanceGraphMenu_AddDayRows(BalanceGraphMenu *self, int x, int y);
void BalanceGraphMenu_AddGraph(BalanceGraphMenu *self, int x, int y);

// 0x0203ccbc
int BalanceGraphMenu_OnMessage(BalanceGraphMenu *self, StateMsg *msg) {
    if (msg->type == 0xe) {
        BalanceGraphMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203cce0
void BalanceGraphMenu_InitWindow(BalanceGraphMenu *self) {
    int rows = GameClockObj()->GetDay() * 3 + 0x11;
    if (rows < 0x14) {
        rows = 0x14;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, rows);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x0203cda0
void BalanceGraphMenu_InitCommands(BalanceGraphMenu *self) {
    ListMenuBase_LoadCommandCells(self, 7);
    ListMenuBase_AddCommand(self, 3, 5);
    ListMenuBase_AddCommand(self, 2, 8);
    ListMenuBase_AddCommand(self, 1, 7);
    ListMenuBase_AddCommand(self, 0, 6);
}

/* Title "%s Farm Balance Sheet" with the farm name. */
// 0x0203cdf4
void BalanceGraphMenu_DrawTitle(BalanceGraphMenu *self) {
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

// 0x0203cf6c
void BalanceGraphMenu_Refresh(BalanceGraphMenu *self) {
    TextListMenu_AttachIcons(self);
    ConsBg_Load(0x19, (void *)((g_VramFreeOffset & ~0x1f) + 0x6218000), 0, 0, 0);
    ConsBg_Load(0x1a, 0, 0, 1, 0);
    /* reloaded after the calls: a non-const access */
    TextRenderer_SetGaugeTiles(&self->text, *(u32 *)&g_VramFreeOffset >> 5, 1);
    BalanceGraphMenu_BuildLines(self);
}

// 0x0203cfec
void BalanceGraphMenu_BuildLines(BalanceGraphMenu *self) {
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    BalanceGraphMenu_AddSeasonTotal(self, 2, 1);
    BalanceGraphMenu_AddDayRows(self, 0, 8);
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
    BalanceGraphMenu_AddGraph(self, 0, 8);
}

}  // extern "C"
