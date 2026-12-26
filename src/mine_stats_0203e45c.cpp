#include "game/RecordPage.h"

extern "C" {

extern const RecordEntry s_MineStatsMenu_BuildLines_FR[];
extern const RecordEntry s_MineStatsMenu_BuildLines_DE[];
extern const RecordEntry s_MineStatsMenu_BuildLines_IT[];
extern const RecordEntry s_MineStatsMenu_BuildLines_ES[];
extern const RecordEntry s_MineStatsMenu_BuildLines_0[];
extern char s_Txt_MineStatsMenu_DrawTitle_FR[];
extern char s_Txt_MineStatsMenu_DrawTitle_DE[];
extern char s_Txt_MineStatsMenu_DrawTitle_IT[];
extern char s_Txt_MineStatsMenu_DrawTitle_ES[];
extern char s_Txt_MineStatsMenu_DrawTitle_EN[];
extern char s_Fmt_MineStatsMenu_BuildLines_EN[];
extern char s_Fmt_MineStatsMenu_BuildLines_ES[];
extern char s_Txt_MineStatsMenu_BuildLines_0[];
extern GameData *g_GameData;
void MineStatsMenu_BuildLines(TextListMenu *self);

// 0x0203e45c
int MineStatsMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0x16) {
        MineStatsMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203e480
void MineStatsMenu_InitWindow(TextListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x28);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x0203e4ec
void MineStatsMenu_InitCommands(TextListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 0x10);
    ListMenuBase_AddCommand(self, 3, 5);
    ListMenuBase_AddCommand(self, 2, 0x22);
    ListMenuBase_AddCommand(self, 1, 0x21);
    ListMenuBase_AddCommand(self, 0, 0x20);
}

/* Title "Mine List". */
// 0x0203e540
void MineStatsMenu_DrawTitle(TextListMenu *self) {
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineStatsMenu_DrawTitle_FR);
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineStatsMenu_DrawTitle_DE);
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineStatsMenu_DrawTitle_IT);
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineStatsMenu_DrawTitle_ES);
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->text, &self->screen, 5, 1, s_Txt_MineStatsMenu_DrawTitle_EN);
    }
}

// 0x0203e65c
void MineStatsMenu_Refresh(TextListMenu *self) {
    TextListMenu_AttachIcons(self);
    MineStatsMenu_BuildLines(self);
}

/* The ten mine statistics (GameData::stats.counters): icon, name and value, "???" while 0. */
// 0x0203e674
void MineStatsMenu_BuildLines(TextListMenu *self) {
    int y = 0;
    TextListMenu_ClearIcons(self);
    self->lineCount = 0;
    for (u32 i = 0; i < 10; i++) {
        int n = g_GameData->stats.counters[i];
        if (n > 0) {
            TextListMenu_AddListIcon(self, 0x30, y * 8 + 8, s_MineStatsMenu_BuildLines_0[i].icon, 1, 0, 0);
            if (g_GameData->language == 1) {
                TextListMenu_AddLine(self, 3, y, s_Fmt_MineStatsMenu_BuildLines_EN, s_MineStatsMenu_BuildLines_0[i].name);
            } else if (g_GameData->language == 2) {
                TextListMenu_AddLine(self, 3, y, s_Fmt_MineStatsMenu_BuildLines_EN, s_MineStatsMenu_BuildLines_FR[i].name);
            } else if (g_GameData->language == 3) {
                TextListMenu_AddLine(self, 3, y, s_Fmt_MineStatsMenu_BuildLines_EN, s_MineStatsMenu_BuildLines_DE[i].name);
            } else if (g_GameData->language == 4) {
                TextListMenu_AddLine(self, 3, y, s_Fmt_MineStatsMenu_BuildLines_EN, s_MineStatsMenu_BuildLines_IT[i].name);
            } else if (g_GameData->language == 5) {
                TextListMenu_AddLine(self, 3, y, s_Fmt_MineStatsMenu_BuildLines_EN, s_MineStatsMenu_BuildLines_ES[i].name);
            }
            TextListMenu_AddLine(self, 3, y + 2, s_Fmt_MineStatsMenu_BuildLines_ES, n);
            y += 4;
        } else {
            for (int j = 0; j < 2; j++) {
                TextListMenu_AddLine(self, 1, y, s_Txt_MineStatsMenu_BuildLines_0);
                y += 2;
            }
        }
    }
    TextListMenu_ShowListIcons(self);
    TextListMenu_DrawLines(self);
}

// 0x0203e874
TextListMenu *MineStatsMenu_Dtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x0203e888
TextListMenu *MineStatsMenu_DeletingDtor(TextListMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
extern char s_Txt_MineStatsMenu_DeletingDtor_0[];
extern char s_Txt_MineStatsMenu_DeletingDtor_1[];
extern char s_Txt_MineStatsMenu_DeletingDtor_2[];
extern char s_Txt_MineStatsMenu_DeletingDtor_3[];
extern char s_Txt_MineStatsMenu_DeletingDtor_4[];
extern char s_Txt_MineStatsMenu_DeletingDtor_5[];
extern char s_Txt_MineStatsMenu_DeletingDtor_6[];
extern char s_Txt_MineStatsMenu_DeletingDtor_7[];
extern char s_Txt_MineStatsMenu_DeletingDtor_8[];
extern char s_Txt_MineStatsMenu_DeletingDtor_9[];
extern char s_Txt_MineStatsMenu_DeletingDtor_10[];
extern char s_Txt_MineStatsMenu_DeletingDtor_11[];
extern char s_Txt_MineStatsMenu_DeletingDtor_12[];
extern char s_Txt_MineStatsMenu_DeletingDtor_13[];
extern char s_Txt_MineStatsMenu_DeletingDtor_14[];
extern char s_Txt_MineStatsMenu_DeletingDtor_15[];
extern char s_Txt_MineStatsMenu_DeletingDtor_16[];
extern char s_Txt_MineStatsMenu_DeletingDtor_17[];
extern char s_Txt_MineStatsMenu_DeletingDtor_18[];
extern char s_Txt_MineStatsMenu_DeletingDtor_19[];
extern char s_Txt_MineStatsMenu_DeletingDtor_20[];
extern char s_Txt_MineStatsMenu_DeletingDtor_21[];
extern char s_Txt_MineStatsMenu_DeletingDtor_22[];
extern char s_Txt_MineStatsMenu_DeletingDtor_23[];
extern char s_Txt_MineStatsMenu_DeletingDtor_24[];
extern char s_Txt_MineStatsMenu_DeletingDtor_25[];
extern char s_Txt_MineStatsMenu_DeletingDtor_26[];
extern char s_Txt_MineStatsMenu_DeletingDtor_27[];
extern char s_Txt_MineStatsMenu_DeletingDtor_28[];
extern char s_Txt_MineStatsMenu_DeletingDtor_29[];
extern char s_Txt_MineStatsMenu_DeletingDtor_30[];
extern char s_Txt_MineStatsMenu_DeletingDtor_31[];
extern char s_Txt_MineStatsMenu_DeletingDtor_32[];
extern char s_Txt_MineStatsMenu_DeletingDtor_33[];
extern char s_Txt_MineStatsMenu_DeletingDtor_34[];
extern char s_Txt_MineStatsMenu_DeletingDtor_35[];
extern char s_Txt_MineStatsMenu_DeletingDtor_36[];
extern char s_Txt_MineStatsMenu_DeletingDtor_37[];
extern char s_Txt_MineStatsMenu_DeletingDtor_38[];
extern char s_Txt_MineStatsMenu_DeletingDtor_39[];
extern char s_Txt_MineStatsMenu_DeletingDtor_40[];
extern char s_Txt_MineStatsMenu_DeletingDtor_41[];
extern char s_Txt_MineStatsMenu_DeletingDtor_42[];
extern char s_Txt_MineStatsMenu_DeletingDtor_43[];
extern char s_Txt_MineStatsMenu_DeletingDtor_44[];
extern char s_Txt_MineStatsMenu_DeletingDtor_45[];
extern char s_Txt_MineStatsMenu_DeletingDtor_46[];
extern char s_Txt_MineStatsMenu_DeletingDtor_47[];
extern char s_Txt_MineStatsMenu_DeletingDtor_48[];
extern char s_Txt_MineStatsMenu_DeletingDtor_49[];
#pragma explicit_zero_data on
extern void *const s_MineStatsMenu_BuildLines_FR[] = {
    (void *)0x17, (void *)s_Txt_MineStatsMenu_DeletingDtor_0, (void *)0x19,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_1, (void *)0x18, (void *)s_Txt_MineStatsMenu_DeletingDtor_2,
    (void *)0x1a, (void *)s_Txt_MineStatsMenu_DeletingDtor_3, (void *)0x1b,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_4, (void *)0x1c, (void *)s_Txt_MineStatsMenu_DeletingDtor_5,
    (void *)0x1d, (void *)s_Txt_MineStatsMenu_DeletingDtor_6, (void *)0x1e,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_7, (void *)0x1f, (void *)s_Txt_MineStatsMenu_DeletingDtor_8,
    (void *)0x20, (void *)s_Txt_MineStatsMenu_DeletingDtor_9,
};
extern void *const s_MineStatsMenu_BuildLines_DE[] = {
    (void *)0x17, (void *)s_Txt_MineStatsMenu_DeletingDtor_10, (void *)0x19,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_11, (void *)0x18, (void *)s_Txt_MineStatsMenu_DeletingDtor_12,
    (void *)0x1a, (void *)s_Txt_MineStatsMenu_DeletingDtor_13, (void *)0x1b,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_14, (void *)0x1c, (void *)s_Txt_MineStatsMenu_DeletingDtor_15,
    (void *)0x1d, (void *)s_Txt_MineStatsMenu_DeletingDtor_16, (void *)0x1e,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_17, (void *)0x1f, (void *)s_Txt_MineStatsMenu_DeletingDtor_18,
    (void *)0x20, (void *)s_Txt_MineStatsMenu_DeletingDtor_19,
};
extern void *const s_MineStatsMenu_BuildLines_IT[] = {
    (void *)0x17, (void *)s_Txt_MineStatsMenu_DeletingDtor_20, (void *)0x19,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_21, (void *)0x18, (void *)s_Txt_MineStatsMenu_DeletingDtor_22,
    (void *)0x1a, (void *)s_Txt_MineStatsMenu_DeletingDtor_23, (void *)0x1b,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_24, (void *)0x1c, (void *)s_Txt_MineStatsMenu_DeletingDtor_25,
    (void *)0x1d, (void *)s_Txt_MineStatsMenu_DeletingDtor_26, (void *)0x1e,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_27, (void *)0x1f, (void *)s_Txt_MineStatsMenu_DeletingDtor_28,
    (void *)0x20, (void *)s_Txt_MineStatsMenu_DeletingDtor_29,
};
extern void *const s_MineStatsMenu_BuildLines_ES[] = {
    (void *)0x17, (void *)s_Txt_MineStatsMenu_DeletingDtor_30, (void *)0x19,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_31, (void *)0x18, (void *)s_Txt_MineStatsMenu_DeletingDtor_32,
    (void *)0x1a, (void *)s_Txt_MineStatsMenu_DeletingDtor_33, (void *)0x1b,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_34, (void *)0x1c, (void *)s_Txt_MineStatsMenu_DeletingDtor_35,
    (void *)0x1d, (void *)s_Txt_MineStatsMenu_DeletingDtor_36, (void *)0x1e,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_37, (void *)0x1f, (void *)s_Txt_MineStatsMenu_DeletingDtor_38,
    (void *)0x20, (void *)s_Txt_MineStatsMenu_DeletingDtor_39,
};
extern void *const s_MineStatsMenu_BuildLines_0[] = {
    (void *)0x17, (void *)s_Txt_MineStatsMenu_DeletingDtor_40, (void *)0x19,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_41, (void *)0x18, (void *)s_Txt_MineStatsMenu_DeletingDtor_42,
    (void *)0x1a, (void *)s_Txt_MineStatsMenu_DeletingDtor_43, (void *)0x1b,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_44, (void *)0x1c, (void *)s_Txt_MineStatsMenu_DeletingDtor_45,
    (void *)0x1d, (void *)s_Txt_MineStatsMenu_DeletingDtor_46, (void *)0x1e,
    (void *)s_Txt_MineStatsMenu_DeletingDtor_47, (void *)0x1f, (void *)s_Txt_MineStatsMenu_DeletingDtor_48,
    (void *)0x20, (void *)s_Txt_MineStatsMenu_DeletingDtor_49, NULL,
    (void *)0x4, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x3, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x2,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x5,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x4, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    (void *)0x3, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, (void *)0x6,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)0x2, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
};
char s_Txt_MineStatsMenu_DrawTitle_FR[] = "Liste de la mine";
char s_Txt_MineStatsMenu_DrawTitle_DE[] = "Minenliste";
char s_Txt_MineStatsMenu_DrawTitle_IT[] = "Elenco miniera";
char s_Txt_MineStatsMenu_DrawTitle_ES[] = "Lista de la mina";
char s_Txt_MineStatsMenu_DrawTitle_EN[] = "Mine List";
char s_Txt_MineStatsMenu_DeletingDtor_0[] = "Papillon noir";
char s_Txt_MineStatsMenu_DeletingDtor_1[] = "Scarab\xc2" "e noir";
char s_Txt_MineStatsMenu_DeletingDtor_2[] = "Papillon noir 2";
char s_Txt_MineStatsMenu_DeletingDtor_3[] = "Scarab\xc2" "e noir 2";
char s_Txt_MineStatsMenu_DeletingDtor_4[] = "Poussin noir";
char s_Txt_MineStatsMenu_DeletingDtor_5[] = "Poule noire";
char s_Txt_MineStatsMenu_DeletingDtor_6[] = "Cane noire";
char s_Txt_MineStatsMenu_DeletingDtor_7[] = "Brebis noire";
char s_Txt_MineStatsMenu_DeletingDtor_8[] = "Vache noire";
char s_Txt_MineStatsMenu_DeletingDtor_9[] = "Perso. principal noir";
char s_Txt_MineStatsMenu_DeletingDtor_10[] = "Schwarzer Schmetterling";
char s_Txt_MineStatsMenu_DeletingDtor_11[] = "Schwarzer K\xbf" "fer";
char s_Txt_MineStatsMenu_DeletingDtor_12[] = "Schwarz. Schmetterling 2";
char s_Txt_MineStatsMenu_DeletingDtor_13[] = "Schwarzer K\xbf" "fer 2";
char s_Txt_MineStatsMenu_DeletingDtor_14[] = "Schwarzes K\xd0ken";
char s_Txt_MineStatsMenu_DeletingDtor_15[] = "Schwarzes Huhn";
char s_Txt_MineStatsMenu_DeletingDtor_16[] = "Schwarze Ente";
char s_Txt_MineStatsMenu_DeletingDtor_17[] = "Schwarzes Schaf";
char s_Txt_MineStatsMenu_DeletingDtor_18[] = "Schwarze Kuh";
char s_Txt_MineStatsMenu_DeletingDtor_19[] = "Schwarze Hauptfigur";
char s_Txt_MineStatsMenu_DeletingDtor_20[] = "Farfalla nera";
char s_Txt_MineStatsMenu_DeletingDtor_21[] = "Scarabeo nero";
char s_Txt_MineStatsMenu_DeletingDtor_22[] = "Farfalla nera 2";
char s_Txt_MineStatsMenu_DeletingDtor_23[] = "Scarabeo nero 2";
char s_Txt_MineStatsMenu_DeletingDtor_24[] = "Pulcino nero";
char s_Txt_MineStatsMenu_DeletingDtor_25[] = "Pollo nero";
char s_Txt_MineStatsMenu_DeletingDtor_26[] = "Anatra nera";
char s_Txt_MineStatsMenu_DeletingDtor_27[] = "Pecora nera";
char s_Txt_MineStatsMenu_DeletingDtor_28[] = "Mucca nera";
char s_Txt_MineStatsMenu_DeletingDtor_29[] = "Personag. princ. nero";
char s_Txt_MineStatsMenu_DeletingDtor_30[] = "Mariposa negra";
char s_Txt_MineStatsMenu_DeletingDtor_31[] = "Escarabajo negro";
char s_Txt_MineStatsMenu_DeletingDtor_32[] = "Mariposa negra 2";
char s_Txt_MineStatsMenu_DeletingDtor_33[] = "Escarabajo negro 2";
char s_Txt_MineStatsMenu_DeletingDtor_34[] = "Polluelo negro";
char s_Txt_MineStatsMenu_DeletingDtor_35[] = "Gallina negra";
char s_Txt_MineStatsMenu_DeletingDtor_36[] = "Pato negro";
char s_Txt_MineStatsMenu_DeletingDtor_37[] = "Oveja negra";
char s_Txt_MineStatsMenu_DeletingDtor_38[] = "Vaca negra";
char s_Txt_MineStatsMenu_DeletingDtor_39[] = "Protagonista negro";
char s_Txt_MineStatsMenu_DeletingDtor_40[] = "Black Butterfly";
char s_Txt_MineStatsMenu_DeletingDtor_41[] = "Black Beetle";
char s_Txt_MineStatsMenu_DeletingDtor_42[] = "Black Butterfly 2";
char s_Txt_MineStatsMenu_DeletingDtor_43[] = "Black Beetle 2";
char s_Txt_MineStatsMenu_DeletingDtor_44[] = "Black Chick";
char s_Txt_MineStatsMenu_DeletingDtor_45[] = "Black Chicken";
char s_Txt_MineStatsMenu_DeletingDtor_46[] = "Black Duck";
char s_Txt_MineStatsMenu_DeletingDtor_47[] = "Black Sheep";
char s_Txt_MineStatsMenu_DeletingDtor_48[] = "Black Cow";
char s_Txt_MineStatsMenu_DeletingDtor_49[] = "Black Main Character";
char s_Fmt_MineStatsMenu_BuildLines_EN[] = "%s";
char s_Fmt_MineStatsMenu_BuildLines_ES[] = "%10d";
char s_Txt_MineStatsMenu_BuildLines_0[] = "???";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
