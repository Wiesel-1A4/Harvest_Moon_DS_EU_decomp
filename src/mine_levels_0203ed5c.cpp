#include "game/RecordPage.h"

extern "C" {

extern char vtbl_MineLevelsMenu[];
extern char s_Txt_MineLevelsMenu_DrawTitle_FR[];
extern char s_Txt_MineLevelsMenu_DrawTitle_DE[];
extern char s_Txt_MineLevelsMenu_DrawTitle_IT[];
extern char s_Txt_MineLevelsMenu_DrawTitle_ES[];
extern char s_Txt_MineLevelsMenu_DrawTitle_EN[];
extern char s_Txt_MineLevelsMenu_BuildLines_EN[];
extern char s_Txt_MineLevelsMenu_BuildLines_FR[];
extern char s_Txt_MineLevelsMenu_BuildLines_DE[];
extern char s_Txt_MineLevelsMenu_BuildLines_IT[];
extern char s_Txt_MineLevelsMenu_BuildLines_ES[];
extern char s_Txt_MineLevelsMenu_BuildLines_1_EN[];
extern char s_Txt_MineLevelsMenu_BuildLines_1_FR[];
extern char s_Txt_MineLevelsMenu_BuildLines_1_DE[];
extern char s_Txt_MineLevelsMenu_BuildLines_1_IT[];
extern char s_Txt_MineLevelsMenu_BuildLines_1_ES[];
extern char s_Txt_MineLevelsMenu_BuildLines_2_EN[];
extern char s_Txt_MineLevelsMenu_BuildLines_2_FR[];
extern char s_Txt_MineLevelsMenu_BuildLines_2_DE[];
extern char s_Txt_MineLevelsMenu_BuildLines_2_IT[];
extern char s_Txt_MineLevelsMenu_BuildLines_2_ES[];
extern char s_Fmt_MineLevelsMenu_BuildLines_DE[];
extern GameData *g_GameData;
void MineLevelsMenu_BuildLines(TextListMenu *self);
void MineLevelsMenu_AddAchievement(TextListMenu *self, int x, int y, int i);

// 0x0203ed5c
TextListMenu *MineItemsMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203ed70
TextListMenu *MineItemsMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x0203ed8c
TextListMenu *MineLevelsMenu_Construct(TextListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, FALSE);
    self->vtable = vtbl_MineLevelsMenu;
    return self;
}

// 0x0203edc0
int MineLevelsMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0x16) {
        MineLevelsMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203ede4
void MineLevelsMenu_InitWindow(TextListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x1a);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x0203ee50
void MineLevelsMenu_InitCommands(TextListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 0x10);
    ListMenuBase_AddCommand(self, 3, 5);
    ListMenuBase_AddCommand(self, 2, 0x22);
    ListMenuBase_AddCommand(self, 1, 0x21);
    ListMenuBase_AddCommand(self, 0, 0x20);
}

/* Title "Mine List". */
// 0x0203eea4
void MineLevelsMenu_DrawTitle(TextListMenu *self) {
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineLevelsMenu_DrawTitle_FR);
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineLevelsMenu_DrawTitle_DE);
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineLevelsMenu_DrawTitle_IT);
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineLevelsMenu_DrawTitle_ES);
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineLevelsMenu_DrawTitle_EN);
    }
}

// 0x0203efc0
void MineLevelsMenu_Refresh(TextListMenu *self) {
    TextListMenu_AttachIcons(self);
    MineLevelsMenu_BuildLines(self);
}

/* "Broken Stone" and "Unearthed Soil" counts (stats.counters[10] / [11]) and four achievement levels. */
// 0x0203efd8
void MineLevelsMenu_BuildLines(TextListMenu *self) {
    int y = 0;
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    GameStats *stats = &g_GameData->stats;
    int stone = stats->counters[10];
    int soil = stats->counters[11];
    ListMenuBase_AddGraphicIcon(self, 0x30, 8, &self->icons[self->iconCount++], 0x18c, 0, 1);
    TextListMenu_AddListIcon(self, 0x30, 8, 0x18c, 0, 0, 0);
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 3, y, s_Txt_MineLevelsMenu_BuildLines_EN);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 3, y, s_Txt_MineLevelsMenu_BuildLines_FR);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 3, y, s_Txt_MineLevelsMenu_BuildLines_DE);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 3, y, s_Txt_MineLevelsMenu_BuildLines_IT);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 3, y, s_Txt_MineLevelsMenu_BuildLines_ES);
    }
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 3, 2, s_Txt_MineLevelsMenu_BuildLines_1_EN, stone);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 3, 2, s_Txt_MineLevelsMenu_BuildLines_1_FR, stone);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 3, 2, s_Txt_MineLevelsMenu_BuildLines_1_DE, stone);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 3, 2, s_Txt_MineLevelsMenu_BuildLines_1_IT, stone);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 3, 2, s_Txt_MineLevelsMenu_BuildLines_1_ES, stone);
    }
    TextListMenu_AddListIcon(self, 0x30, 0x30, 0x2a, 1, 0, 0);
    if (g_GameData->language == 1) {
        TextListMenu_AddLine(self, 3, 5, s_Txt_MineLevelsMenu_BuildLines_2_EN);
    } else if (g_GameData->language == 2) {
        TextListMenu_AddLine(self, 3, 5, s_Txt_MineLevelsMenu_BuildLines_2_FR);
    } else if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 3, 5, s_Txt_MineLevelsMenu_BuildLines_2_DE);
    } else if (g_GameData->language == 4) {
        TextListMenu_AddLine(self, 3, 5, s_Txt_MineLevelsMenu_BuildLines_2_IT);
    } else if (g_GameData->language == 5) {
        TextListMenu_AddLine(self, 3, 5, s_Txt_MineLevelsMenu_BuildLines_2_ES);
    }
    if (g_GameData->language == 3) {
        TextListMenu_AddLine(self, 3, 7, s_Txt_MineLevelsMenu_BuildLines_1_DE, soil);
    } else {
        TextListMenu_AddLine(self, 3, 7, s_Fmt_MineLevelsMenu_BuildLines_DE, soil);
    }
    y += 10;
    for (int i = 0; i < 4; i++, y += 4) {
        MineLevelsMenu_AddAchievement(self, 1, y, i);
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void MineLevelsMenu_Dtor(void);
void MineLevelsMenu_DeletingDtor(void);
void TextListMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MineLevelsMenu_OnMessage(void);
void MineLevelsMenu_InitWindow(void);
void MineLevelsMenu_InitCommands(void);
void MineLevelsMenu_DrawTitle(void);
void MineLevelsMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
extern char s_MineLevelsMenu_BuildLines_0[];
extern char s_MineLevelsMenu_BuildLines_1[];
extern char s_MineLevelsMenu_BuildLines_2[];
extern char s_MineLevelsMenu_BuildLines_3[];
extern char s_Txt_MineLevelsMenu_BuildLines_0[];
extern char s_Txt_MineLevelsMenu_BuildLines_1[];
extern char s_Txt_MineLevelsMenu_BuildLines_2[];
extern char s_Txt_MineLevelsMenu_BuildLines_3[];
extern char s_Txt_MineLevelsMenu_BuildLines_4[];
extern char s_Txt_MineLevelsMenu_BuildLines_5[];
extern char s_Txt_MineLevelsMenu_BuildLines_6[];
extern char s_Txt_MineLevelsMenu_BuildLines_7[];
extern char s_Txt_MineLevelsMenu_BuildLines_8[];
extern char s_Txt_MineLevelsMenu_BuildLines_9[];
extern char s_Txt_MineLevelsMenu_BuildLines_10[];
extern char s_Txt_MineLevelsMenu_BuildLines_11[];
extern char s_Txt_MineLevelsMenu_BuildLines_12[];
extern char s_Txt_MineLevelsMenu_BuildLines_13[];
extern char s_Txt_MineLevelsMenu_BuildLines_14[];
extern char s_Txt_MineLevelsMenu_BuildLines_15[];
#pragma explicit_zero_data on
void *data_0217e204[] = {
    (void *)0xffff0000, (void *)0x2, NULL,
    (void *)0x4, (void *)s_MineLevelsMenu_BuildLines_0, (void *)s_MineLevelsMenu_BuildLines_1,
    (void *)s_MineLevelsMenu_BuildLines_2, (void *)s_MineLevelsMenu_BuildLines_3,
};
void *s_MineLevelsMenu_AddAchievement_DE[] = {
    (void *)s_Txt_MineLevelsMenu_BuildLines_0, (void *)s_Txt_MineLevelsMenu_BuildLines_1, (void *)s_Txt_MineLevelsMenu_BuildLines_2,
    (void *)s_Txt_MineLevelsMenu_BuildLines_3,
};
void *s_MineLevelsMenu_AddAchievement_IT[] = {
    (void *)s_Txt_MineLevelsMenu_BuildLines_4, (void *)s_Txt_MineLevelsMenu_BuildLines_5, (void *)s_Txt_MineLevelsMenu_BuildLines_6,
    (void *)s_Txt_MineLevelsMenu_BuildLines_7,
};
void *s_MineLevelsMenu_AddAchievement_ES[] = {
    (void *)s_Txt_MineLevelsMenu_BuildLines_8, (void *)s_Txt_MineLevelsMenu_BuildLines_9, (void *)s_Txt_MineLevelsMenu_BuildLines_10,
    (void *)s_Txt_MineLevelsMenu_BuildLines_11,
};
void *s_MineLevelsMenu_AddAchievement_EN[] = {
    (void *)s_Txt_MineLevelsMenu_BuildLines_12, (void *)s_Txt_MineLevelsMenu_BuildLines_13, (void *)s_Txt_MineLevelsMenu_BuildLines_14,
    (void *)s_Txt_MineLevelsMenu_BuildLines_15, NULL, NULL,
};
void *vtbl_MineLevelsMenu[] = {
    (void *)MineLevelsMenu_Dtor, (void *)MineLevelsMenu_DeletingDtor, (void *)TextListMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MineLevelsMenu_OnMessage, (void *)MineLevelsMenu_InitWindow,
    (void *)MineLevelsMenu_InitCommands, (void *)MineLevelsMenu_DrawTitle, (void *)MineLevelsMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
char s_Txt_MineLevelsMenu_DrawTitle_FR[] = "Liste de la mine";
char s_Txt_MineLevelsMenu_DrawTitle_DE[] = "Minenliste";
char s_Txt_MineLevelsMenu_DrawTitle_IT[] = "Elenco miniera";
char s_Txt_MineLevelsMenu_DrawTitle_ES[] = "Lista de la mina";
char s_Txt_MineLevelsMenu_DrawTitle_EN[] = "Mine List";
char s_Txt_MineLevelsMenu_BuildLines_EN[] = "Broken Stone";
char s_Txt_MineLevelsMenu_BuildLines_FR[] = "Pierre bris\xc2" "e";
char s_Txt_MineLevelsMenu_BuildLines_DE[] = "Geborstener Stein";
char s_Txt_MineLevelsMenu_BuildLines_IT[] = "Pietra rotta";
char s_Txt_MineLevelsMenu_BuildLines_ES[] = "Piedra partida";
char s_Txt_MineLevelsMenu_BuildLines_1_EN[] = "%10d Piece(s)";
char s_Txt_MineLevelsMenu_BuildLines_1_FR[] = "%10d pi\xc1" "ce(s)";
char s_Txt_MineLevelsMenu_BuildLines_1_DE[] = "%10d mal";
char s_Txt_MineLevelsMenu_BuildLines_1_IT[] = "%10d unit\xbc";
char s_Txt_MineLevelsMenu_BuildLines_1_ES[] = "%10d unid.";
char s_Txt_MineLevelsMenu_BuildLines_2_EN[] = "Unearthed Soil";
char s_Txt_MineLevelsMenu_BuildLines_2_FR[] = "Terre d'excavation ";
char s_Txt_MineLevelsMenu_BuildLines_2_DE[] = "Aushub";
char s_Txt_MineLevelsMenu_BuildLines_2_IT[] = "Zolle smosse:";
char s_Txt_MineLevelsMenu_BuildLines_2_ES[] = "Tierra excavada";
char s_Fmt_MineLevelsMenu_BuildLines_DE[] = "%10d";
char s_MineLevelsMenu_BuildLines_0[] = "D\xc2" "but";
char s_MineLevelsMenu_BuildLines_1[] = "Moyen";
char s_MineLevelsMenu_BuildLines_2[] = "Elev\xc2";
char s_MineLevelsMenu_BuildLines_3[] = "Maximum";
char s_Txt_MineLevelsMenu_BuildLines_0[] = "Anfang";
char s_Txt_MineLevelsMenu_BuildLines_1[] = "Mitte";
char s_Txt_MineLevelsMenu_BuildLines_2[] = "Hoch";
char s_Txt_MineLevelsMenu_BuildLines_3[] = "H\xcc" "chstwert";
char s_Txt_MineLevelsMenu_BuildLines_4[] = "Inizio";
char s_Txt_MineLevelsMenu_BuildLines_5[] = "Centro";
char s_Txt_MineLevelsMenu_BuildLines_6[] = "Alto";
char s_Txt_MineLevelsMenu_BuildLines_7[] = "Altissimo";
char s_Txt_MineLevelsMenu_BuildLines_8[] = "principiante";
char s_Txt_MineLevelsMenu_BuildLines_9[] = "medio";
char s_Txt_MineLevelsMenu_BuildLines_10[] = "avanzado";
char s_Txt_MineLevelsMenu_BuildLines_11[] = "experto";
char s_Txt_MineLevelsMenu_BuildLines_12[] = "Beginning";
char s_Txt_MineLevelsMenu_BuildLines_13[] = "Middle";
char s_Txt_MineLevelsMenu_BuildLines_14[] = "High";
char s_Txt_MineLevelsMenu_BuildLines_15[] = "Highest";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
