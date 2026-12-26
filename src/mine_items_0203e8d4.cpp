#include "game/RecordPage.h"

extern "C" {

extern GameData *g_GameData;
bool Stats_GetFlag(int index);
int MineItemsMenu_GetEntrySprite(TextListMenu *self, int id, int *extra);
const char *MineItemsMenu_GetEntryName(TextListMenu *self, int id);
void MineItemsMenu_BuildLines(TextListMenu *self);

// 0x0203e8d4
int MineItemsMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0x16) {
        MineItemsMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203e8f8
void MineItemsMenu_InitWindow(TextListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x80);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x0203e964
void MineItemsMenu_InitCommands(TextListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 0x10);
    ListMenuBase_AddCommand(self, 3, 5);
    ListMenuBase_AddCommand(self, 2, 0x22);
    ListMenuBase_AddCommand(self, 1, 0x21);
    ListMenuBase_AddCommand(self, 0, 0x20);
}

/* Title "Mine List". */
// 0x0203e9b8
void MineItemsMenu_DrawTitle(TextListMenu *self) {
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, "Liste de la mine");
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, "Minenliste");
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, "Elenco miniera");
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, "Lista de la mina");
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, "Mine List");
    }
}

// 0x0203ead4
void MineItemsMenu_Refresh(TextListMenu *self) {
    TextListMenu_AttachIcons(self);
    MineItemsMenu_BuildLines(self);
}

/* Entries 2..0x41 (GameStats flags): icon and name, "???" while the flag is not set. */
// 0x0203eaec
void MineItemsMenu_BuildLines(TextListMenu *self) {
    int y = 0;
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    for (int id = 2; id <= 0x41; id++, y += 2) {
        if (Stats_GetFlag(id)) {
            int extra;
            TextListMenu_AddListIcon(self, 0x30, y * 8 + 8, MineItemsMenu_GetEntrySprite(self, id, &extra), 0, 0, extra);
            TextListMenu_AddLine(self, 3, y, "%s", MineItemsMenu_GetEntryName(self, id));
        } else {
            TextListMenu_AddLine(self, 1, y, "???");
        }
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

}  // extern "C"
