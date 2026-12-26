#include "game/RecordPage.h"

BOOL GetEventFlag(u32 id);
u32 GetMedals();

/*
 * The player's birthday (day of the year), returned by value by Player_GetBirthday. The user-declared
 * constructor makes it a non-POD class, returned through a hidden pointer (a 1-byte POD would come
 * back in r0).
 */
struct Birthday {
    u8 day;
    Birthday() {}
    u32 Season() const { return (u32)day / 30; }
    u32 DayOfSeason() const { return (u32)day % 30; }
};
extern "C" Birthday Player_GetBirthday(void);  /* GameData::playerBirthday */

extern "C" {

extern const u32 g_VramFreeOffset;  /* OBJ/BG VRAM offset of the free area (bytes) */
extern char s_Fmt_PlayerRecordMenu_DrawTitle_0[];
extern char s_Txt_PlayerRecordMenu_BuildLines_0[];
extern char s_Txt_PlayerRecordMenu_BuildLines_DE[];
extern char s_Txt_PlayerRecordMenu_BuildLines_IT[];
extern char s_Txt_PlayerRecordMenu_BuildLines_ES[];
extern char s_Txt_PlayerRecordMenu_BuildLines_EN[];
extern char s_Txt_PlayerRecordMenu_BuildLines_FR[];
extern char s_Txt_PlayerRecordMenu_BuildLines_1_DE[];
extern char s_Txt_PlayerRecordMenu_BuildLines_2_DE[];
extern char s_Txt_PlayerRecordMenu_BuildLines_1_IT[];
extern char s_Txt_PlayerRecordMenu_BuildLines_2_IT[];
extern char s_Txt_PlayerRecordMenu_BuildLines_1_ES[];
extern char s_Txt_PlayerRecordMenu_BuildLines_2_ES[];
extern char s_Txt_PlayerRecordMenu_BuildLines_1_EN[];
extern char s_Txt_PlayerRecordMenu_BuildLines_1_FR[];
extern char s_Txt_PlayerRecordMenu_BuildLines_1[];
extern char s_Txt_PlayerRecordMenu_BuildLines_2[];
extern char s_Txt_PlayerRecordMenu_BuildLines_3[];
extern char s_Txt_PlayerRecordMenu_BuildLines_4[];
extern char s_Txt_PlayerRecordMenu_BuildLines_5[];
extern char s_Txt_PlayerRecordMenu_BuildLines_3_DE[];
extern char s_Txt_PlayerRecordMenu_BuildLines_6[];
extern char s_Txt_PlayerRecordMenu_BuildLines_7[];
extern char s_Txt_PlayerRecordMenu_BuildLines_8[];
extern char s_Txt_PlayerRecordMenu_BuildLines_9[];
extern char s_Txt_PlayerRecordMenu_BuildLines_10[];
extern char s_Txt_PlayerRecordMenu_BuildLines_3_IT[];
extern char s_Txt_PlayerRecordMenu_BuildLines_11[];
extern char s_Txt_PlayerRecordMenu_BuildLines_12[];
extern char s_Txt_PlayerRecordMenu_BuildLines_13[];
extern char s_Txt_PlayerRecordMenu_BuildLines_14[];
extern char s_Txt_PlayerRecordMenu_BuildLines_15[];
extern char s_Txt_PlayerRecordMenu_BuildLines_3_ES[];
extern char s_Txt_PlayerRecordMenu_BuildLines_16[];
extern char s_Txt_PlayerRecordMenu_BuildLines_17[];
extern char s_Txt_PlayerRecordMenu_BuildLines_18[];
extern char s_Txt_PlayerRecordMenu_BuildLines_19[];
extern char s_Txt_PlayerRecordMenu_BuildLines_20[];
extern char s_Txt_PlayerRecordMenu_BuildLines_2_EN[];
extern char s_Txt_PlayerRecordMenu_BuildLines_21[];
extern char s_Txt_PlayerRecordMenu_BuildLines_22[];
extern char s_Txt_PlayerRecordMenu_BuildLines_23[];
extern char s_Txt_PlayerRecordMenu_BuildLines_24[];
extern char s_Txt_PlayerRecordMenu_BuildLines_25[];
extern char s_Fmt_PlayerRecordMenu_BuildLines_0[];
extern GameData *g_GameData;
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void ListMenuBase_AddIcon(ListMenuBase *self, int x, int y, IconSpriteView *sprite, int index);
void PlayerRecordMenu_DrawToolLevel(PlayerRecordMenu *self, int x, int y, int tool, u16 row);
void PlayerRecordMenu_DrawToolExpBar(PlayerRecordMenu *self, int x, int y, int tool);
int GameVar_Get(int id);
void PlayerRecordMenu_BuildLines(PlayerRecordMenu *self, int type);
BOOL Inventory_HasItemAnyVariant(u16 item);
void PlayerTitle_FormatLines(char *name, char *farm);
int ToolLevel_Get(int tool);
void _Z9GetMedalsv(void);

// 0x0203fc58
void PlayerRecordMenu_DrawTitle(PlayerRecordMenu *self) {
    TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Fmt_PlayerRecordMenu_DrawTitle_0, EntityName_Get(1));
}

// 0x0203fca0
void PlayerRecordMenu_Refresh(PlayerRecordMenu *self) {
    ConsBg_Load(0x19, (void *)((g_VramFreeOffset & ~0x1f) + 0x6218000), 0, 0, 0);
    /* reloaded after the call: a non-const access */
    ConsBg_Load(0x1e, (void *)(((*(u32 *)&g_VramFreeOffset >> 5) + 10) * 32 + 0x6218000), 0, 1, 0);
    self->eventFlag287 = GetEventFlag(0x287);
    self->hasItem7 = Inventory_HasItemAnyVariant(7);
    self->hasItem6 = Inventory_HasItemAnyVariant(6);
    PlayerRecordMenu_BuildLines(self, 0x17);
}

/*
 * Player record page: names, birthday, tool icons and the touch-screen game records in the game
 * language, then the tool levels and medals. The declaration order `int row; u16 chr; u16 c2; u16
 * c0;` was found with tools/variants.py [BG]; the birthday is a non-POD class returned by value
 * (hidden pointer), one call per use: idioms/stack_frames.md "class returned by value" [CD].
 */
// 0x0203fd50
void PlayerRecordMenu_BuildLines(PlayerRecordMenu *self, int type) {
    int row; u16 chr; u16 c2; u16 c0;
    if (type == 0x17) {
        char name[0x14];
        char farm[0x14];
        row = 1;
        PlayerTitle_FormatLines(name, farm);
        c0 = self->firstChr;
        chr = c0 + 0x34;
        c2 = c0 + 0x68;
        if (g_GameData->language == 2) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, 5, s_Fmt_PlayerRecordMenu_DrawTitle_0, name);
            TextRenderer_PrintAt(&self->text, c2, &self->window, 4, 3, s_Fmt_PlayerRecordMenu_DrawTitle_0, farm);
            TextRenderer_PrintAt(&self->text, c0, &self->window, 4, row, s_Txt_PlayerRecordMenu_BuildLines_0);
        } else if (g_GameData->language == 3) {
            TextRenderer_PrintAt(&self->text, c0, &self->window, 4, row, s_Txt_PlayerRecordMenu_BuildLines_DE);
            TextRenderer_PrintAt(&self->text, chr, &self->window, 5, 3, s_Fmt_PlayerRecordMenu_DrawTitle_0, name);
            TextRenderer_PrintAt(&self->text, c2, &self->window, 5, 5, s_Fmt_PlayerRecordMenu_DrawTitle_0, farm);
        } else if (g_GameData->language == 4) {
            TextRenderer_PrintAt(&self->text, c0, &self->window, 4, row, s_Txt_PlayerRecordMenu_BuildLines_IT);
            TextRenderer_PrintAt(&self->text, chr, &self->window, 5, 3, s_Fmt_PlayerRecordMenu_DrawTitle_0, name);
            TextRenderer_PrintAt(&self->text, c2, &self->window, 5, 5, s_Fmt_PlayerRecordMenu_DrawTitle_0, farm);
        } else if (g_GameData->language == 5) {
            TextRenderer_PrintAt(&self->text, c0, &self->window, 4, row, s_Txt_PlayerRecordMenu_BuildLines_ES);
            TextRenderer_PrintAt(&self->text, chr, &self->window, 5, 3, s_Fmt_PlayerRecordMenu_DrawTitle_0, name);
            TextRenderer_PrintAt(&self->text, c2, &self->window, 5, 5, s_Fmt_PlayerRecordMenu_DrawTitle_0, farm);
        } else if (g_GameData->language == 1) {
            TextRenderer_PrintAt(&self->text, c0, &self->window, 4, row, s_Txt_PlayerRecordMenu_BuildLines_EN);
            TextRenderer_PrintAt(&self->text, chr, &self->window, 5, 3, s_Fmt_PlayerRecordMenu_DrawTitle_0, name);
            TextRenderer_PrintAt(&self->text, c2, &self->window, 5, 5, s_Fmt_PlayerRecordMenu_DrawTitle_0, farm);
        }
        chr = self->firstChr + 0x9c;
        if (g_GameData->language == 2) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, 8, s_Txt_PlayerRecordMenu_BuildLines_FR, ListMenuBase_GetSeasonName(self, Player_GetBirthday().Season()), Player_GetBirthday().DayOfSeason() + 1);
        } else if (g_GameData->language == 3) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, 8, Player_GetBirthday().DayOfSeason() + 1 >= 10 ? s_Txt_PlayerRecordMenu_BuildLines_1_DE : s_Txt_PlayerRecordMenu_BuildLines_2_DE, Player_GetBirthday().DayOfSeason() + 1, ListMenuBase_GetSeasonName(self, Player_GetBirthday().Season()));
        } else if (g_GameData->language == 4) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, 8, Player_GetBirthday().DayOfSeason() + 1 >= 10 ? s_Txt_PlayerRecordMenu_BuildLines_1_IT : s_Txt_PlayerRecordMenu_BuildLines_2_IT, Player_GetBirthday().DayOfSeason() + 1, ListMenuBase_GetSeasonName(self, Player_GetBirthday().Season()));
        } else if (g_GameData->language == 5) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, 8, Player_GetBirthday().DayOfSeason() + 1 >= 10 ? s_Txt_PlayerRecordMenu_BuildLines_1_ES : s_Txt_PlayerRecordMenu_BuildLines_2_ES, Player_GetBirthday().DayOfSeason() + 1, ListMenuBase_GetSeasonName(self, Player_GetBirthday().Season()));
        } else if (g_GameData->language == 1) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, 8, s_Txt_PlayerRecordMenu_BuildLines_1_EN, ListMenuBase_GetSeasonName(self, Player_GetBirthday().Season()), Player_GetBirthday().DayOfSeason() + 1);
        }
        ListMenuBase_AddGraphicIcon(self, 0x28, 0x60, &self->icons[self->iconCount++], 3, ToolLevel_Get(3), 1);
        ListMenuBase_AddGraphicIcon(self, 0x90, 0x60, &self->icons[self->iconCount++], 4, ToolLevel_Get(4), 1);
        ListMenuBase_AddGraphicIcon(self, 0x28, 0x70, &self->icons[self->iconCount++], 0, ToolLevel_Get(0), 1);
        ListMenuBase_AddGraphicIcon(self, 0x90, 0x70, &self->icons[self->iconCount++], 2, ToolLevel_Get(2), 1);
        row += 0xe;
        ListMenuBase_AddGraphicIcon(self, 0x28, row * 8 + 8, &self->icons[self->iconCount++], 5, ToolLevel_Get(5), 1);
        if (self->eventFlag287) {
            ListMenuBase_AddGraphicIcon(self, 0x90, row * 8 + 8, &self->icons[self->iconCount++], 1, ToolLevel_Get(1), 1);
        }
        if (self->hasItem7 || self->hasItem6) {
            row += 3;
        }
        if (self->hasItem7) {
            ListMenuBase_AddGraphicIcon(self, 0x28, row * 8 + 8, &self->icons[self->iconCount++], 7, 0, 1);
        }
        if (self->hasItem6) {
            ListMenuBase_AddGraphicIcon(self, 0x90, row * 8 + 8, &self->icons[self->iconCount++], 6, 0, 1);
        }
        ListMenuBase_AddIcon(self, 0x28, (row + 4) * 8 + 8, &self->icons[self->iconCount++], 0x28);
        if (g_GameData->language == 2) {
            chr = self->firstChr + 0x104;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x7, s_Txt_PlayerRecordMenu_BuildLines_1_FR);
            chr = self->firstChr + 0x138;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x9, s_Txt_PlayerRecordMenu_BuildLines_1);
            chr = self->firstChr + 0x16c;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xb, s_Txt_PlayerRecordMenu_BuildLines_2, GameVar_Get(0xba));
            chr = self->firstChr + 0x1a0;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xd, s_Txt_PlayerRecordMenu_BuildLines_3, GameVar_Get(0xbc));
            chr = self->firstChr + 0x1d4;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xf, s_Txt_PlayerRecordMenu_BuildLines_4, GameVar_Get(0xbd));
            chr = self->firstChr + 0x208;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x11, s_Txt_PlayerRecordMenu_BuildLines_5, GameVar_Get(0xbb));
        } else if (g_GameData->language == 3) {
            chr = self->firstChr + 0x104;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x7, s_Txt_PlayerRecordMenu_BuildLines_3_DE);
            chr = self->firstChr + 0x138;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x9, s_Txt_PlayerRecordMenu_BuildLines_6);
            chr = self->firstChr + 0x16c;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xb, s_Txt_PlayerRecordMenu_BuildLines_7, GameVar_Get(0xba));
            chr = self->firstChr + 0x1a0;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xd, s_Txt_PlayerRecordMenu_BuildLines_8, GameVar_Get(0xbc));
            chr = self->firstChr + 0x1d4;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xf, s_Txt_PlayerRecordMenu_BuildLines_9, GameVar_Get(0xbd));
            chr = self->firstChr + 0x208;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x11, s_Txt_PlayerRecordMenu_BuildLines_10, GameVar_Get(0xbb));
        } else if (g_GameData->language == 4) {
            chr = self->firstChr + 0x104;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x7, s_Txt_PlayerRecordMenu_BuildLines_3_IT);
            chr = self->firstChr + 0x138;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x9, s_Txt_PlayerRecordMenu_BuildLines_11);
            chr = self->firstChr + 0x16c;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xb, s_Txt_PlayerRecordMenu_BuildLines_12, GameVar_Get(0xba));
            chr = self->firstChr + 0x1a0;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xd, s_Txt_PlayerRecordMenu_BuildLines_13, GameVar_Get(0xbc));
            chr = self->firstChr + 0x1d4;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xf, s_Txt_PlayerRecordMenu_BuildLines_14, GameVar_Get(0xbd));
            chr = self->firstChr + 0x208;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x11, s_Txt_PlayerRecordMenu_BuildLines_15, GameVar_Get(0xbb));
        } else if (g_GameData->language == 5) {
            chr = self->firstChr + 0x104;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x7, s_Txt_PlayerRecordMenu_BuildLines_3_ES);
            chr = self->firstChr + 0x138;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x9, s_Txt_PlayerRecordMenu_BuildLines_16);
            chr = self->firstChr + 0x16c;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xb, s_Txt_PlayerRecordMenu_BuildLines_17, GameVar_Get(0xba));
            chr = self->firstChr + 0x1a0;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xd, s_Txt_PlayerRecordMenu_BuildLines_18, GameVar_Get(0xbc));
            chr = self->firstChr + 0x1d4;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xf, s_Txt_PlayerRecordMenu_BuildLines_19, GameVar_Get(0xbd));
            chr = self->firstChr + 0x208;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x11, s_Txt_PlayerRecordMenu_BuildLines_20, GameVar_Get(0xbb));
        } else if (g_GameData->language == 1) {
            chr = self->firstChr + 0x104;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x7, s_Txt_PlayerRecordMenu_BuildLines_2_EN);
            chr = self->firstChr + 0x138;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x9, s_Txt_PlayerRecordMenu_BuildLines_21);
            chr = self->firstChr + 0x16c;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xb, s_Txt_PlayerRecordMenu_BuildLines_22, GameVar_Get(0xba));
            chr = self->firstChr + 0x1a0;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xd, s_Txt_PlayerRecordMenu_BuildLines_23, GameVar_Get(0xbc));
            chr = self->firstChr + 0x1d4;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0xf, s_Txt_PlayerRecordMenu_BuildLines_24, GameVar_Get(0xbd));
            chr = self->firstChr + 0x208;
            TextRenderer_PrintAt(&self->text, chr, &self->window, 4, row + 0x11, s_Txt_PlayerRecordMenu_BuildLines_25, GameVar_Get(0xbb));
        }
    }
    if (type == 0x17 || type == 0xf) {
        row = 1;
        PlayerRecordMenu_DrawToolLevel(self, 0, row + 0xa, 3, 0xb);
        PlayerRecordMenu_DrawToolLevel(self, 0xd, row + 0xa, 4, 0xc);
        PlayerRecordMenu_DrawToolLevel(self, 0, row + 0xc, 0, 0xd);
        PlayerRecordMenu_DrawToolLevel(self, 0xd, row + 0xc, 2, 0xe);
        row += 0xe;
        PlayerRecordMenu_DrawToolLevel(self, 0, row, 5, 0xf);
        if (self->eventFlag287) {
            PlayerRecordMenu_DrawToolLevel(self, 0xd, row, 1, 0x10);
        }
        if (self->hasItem7 || self->hasItem6) {
            row += 3;
        }
        if (self->hasItem7) {
            PlayerRecordMenu_DrawToolExpBar(self, 0, row, 7);
        }
        if (self->hasItem6) {
            PlayerRecordMenu_DrawToolExpBar(self, 0xd, row, 6);
        }
        chr = self->firstChr + 0xd0;
        TextRenderer_PrintAt(&self->text, chr, &self->window, 6, row + 4, s_Fmt_PlayerRecordMenu_BuildLines_0, GetMedals());
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char s_Fmt_PlayerRecordMenu_DrawTitle_0[] = "%s";
char s_Txt_PlayerRecordMenu_BuildLines_0[] = "Titre";
char s_Txt_PlayerRecordMenu_BuildLines_DE[] = "Titel";
char s_Txt_PlayerRecordMenu_BuildLines_IT[] = "Grado raggiunto:";
char s_Txt_PlayerRecordMenu_BuildLines_ES[] = "T\xc5tulo de";
char s_Txt_PlayerRecordMenu_BuildLines_EN[] = "Title";
char s_Txt_PlayerRecordMenu_BuildLines_FR[] = "Anniversaire %s %2d";
char s_Txt_PlayerRecordMenu_BuildLines_1_DE[] = "Geburtstag %2d. %s";
char s_Txt_PlayerRecordMenu_BuildLines_2_DE[] = "Geburtstag %d. %s";
char s_Txt_PlayerRecordMenu_BuildLines_1_IT[] = "Compleanno %2d %s";
char s_Txt_PlayerRecordMenu_BuildLines_2_IT[] = "Compleanno %d %s";
char s_Txt_PlayerRecordMenu_BuildLines_1_ES[] = "Cumplea\xc8os %2d de %s";
char s_Txt_PlayerRecordMenu_BuildLines_2_ES[] = "Cumplea\xc8os %d de %s";
char s_Txt_PlayerRecordMenu_BuildLines_1_EN[] = "Birthday %s %2d";
char s_Txt_PlayerRecordMenu_BuildLines_1_FR[] = "    Score \xc2" "cran tactile";
char s_Txt_PlayerRecordMenu_BuildLines_1[] = "         animaux";
char s_Txt_PlayerRecordMenu_BuildLines_2[] = "Caresser %10d points";
char s_Txt_PlayerRecordMenu_BuildLines_3[] = "Traire   %10d points";
char s_Txt_PlayerRecordMenu_BuildLines_4[] = "Tondre   %10d points";
char s_Txt_PlayerRecordMenu_BuildLines_5[] = "Brosser  %10d points";
char s_Txt_PlayerRecordMenu_BuildLines_3_DE[] = "        Bestenliste ";
char s_Txt_PlayerRecordMenu_BuildLines_6[] = "      Tier-Touchscreen";
char s_Txt_PlayerRecordMenu_BuildLines_7[] = "Streicheln %8d Punkte";
char s_Txt_PlayerRecordMenu_BuildLines_8[] = "Melken     %8d Punkte";
char s_Txt_PlayerRecordMenu_BuildLines_9[] = "Scheren    %8d Punkte";
char s_Txt_PlayerRecordMenu_BuildLines_10[] = "B\xd0rsten    %8d Punkte";
char s_Txt_PlayerRecordMenu_BuildLines_3_IT[] = "    Record touch screen";
char s_Txt_PlayerRecordMenu_BuildLines_11[] = "         Animale";
char s_Txt_PlayerRecordMenu_BuildLines_12[] = "Carezze      %7d punti";
char s_Txt_PlayerRecordMenu_BuildLines_13[] = "Mungitura    %7d punti";
char s_Txt_PlayerRecordMenu_BuildLines_14[] = "Tosatura     %7d punti";
char s_Txt_PlayerRecordMenu_BuildLines_15[] = "Spazzolatura %7d punti";
char s_Txt_PlayerRecordMenu_BuildLines_3_ES[] = "  R\xc2" "cord pantalla t\xbd" "ctil";
char s_Txt_PlayerRecordMenu_BuildLines_16[] = "         animales";
char s_Txt_PlayerRecordMenu_BuildLines_17[] = "Caricias %10d puntos";
char s_Txt_PlayerRecordMenu_BuildLines_18[] = "Orde\xc8" "ar  %10d puntos";
char s_Txt_PlayerRecordMenu_BuildLines_19[] = "Esquilar %10d puntos";
char s_Txt_PlayerRecordMenu_BuildLines_20[] = "Cepillar %10d puntos";
char s_Txt_PlayerRecordMenu_BuildLines_2_EN[] = " Animal Touch Screen High";
char s_Txt_PlayerRecordMenu_BuildLines_21[] = "          Score";
char s_Txt_PlayerRecordMenu_BuildLines_22[] = "Petting  %10d Points";
char s_Txt_PlayerRecordMenu_BuildLines_23[] = "Milking  %10d Points";
char s_Txt_PlayerRecordMenu_BuildLines_24[] = "Shearing %10d Points";
char s_Txt_PlayerRecordMenu_BuildLines_25[] = "Brushing %10d Points";
char s_Fmt_PlayerRecordMenu_BuildLines_0[] = "%20d";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
