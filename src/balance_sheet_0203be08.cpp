#include "game/RecordPage.h"

extern "C" {

extern GameData *g_GameData;
void BalanceSheetMenu_BuildLines(TextListMenu *self);
void BalanceSheetMenu_AddBestDay(TextListMenu *self);
void BalanceSheetMenu_AddBestSeason(TextListMenu *self);

// 0x0203be08
int BalanceSheetMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0xe) {
        BalanceSheetMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203be2c
void BalanceSheetMenu_InitWindow(TextListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x16);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x0203be98
void BalanceSheetMenu_InitCommands(TextListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 7);
    ListMenuBase_AddCommand(self, 3, 5);
    ListMenuBase_AddCommand(self, 2, 8);
    ListMenuBase_AddCommand(self, 1, 7);
    ListMenuBase_AddCommand(self, 0, 6);
}

/* Title "%s Farm Balance Sheet" with the farm name. */
// 0x0203beec
void BalanceSheetMenu_DrawTitle(TextListMenu *self) {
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

// 0x0203c064
void BalanceSheetMenu_Refresh(TextListMenu *self) {
    TextListMenu_AttachIcons(self);
    BalanceSheetMenu_BuildLines(self);
}

// 0x0203c07c
void BalanceSheetMenu_BuildLines(TextListMenu *self) {
    self->lineCount = 0;
    BalanceSheetMenu_AddBestDay(self);
    BalanceSheetMenu_AddBestSeason(self);
    TextListMenu_DrawLines(self);
}

}  // extern "C"
