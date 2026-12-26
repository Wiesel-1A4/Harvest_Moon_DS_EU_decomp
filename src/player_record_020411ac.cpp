#include "game/RecordPage.h"
#include "game/data_table.h"

extern "C" {

extern const int s_ToolLevelLimits[];  /* = s_ToolLevelNextLimits - 1 */
extern const int s_ToolLevelNextLimits[];  /* tool experience thresholds {0, 6000, 18000, 36000, ...} */
extern u32 g_VramFreeOffset;
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_FR[];
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_DE[];
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_IT[];
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_ES[];
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_EN[];
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_1_EN[];
extern char s_Txt_PlayerRecordMenu_DrawToolLevel_0[];
extern GameData *g_GameData;
void TextRenderer_PrintTiles(TextRenderer *text, TextWindow *win, int x, int y, const char *fmt, ...);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a);
void TextRenderer_DrawGauge(TextRenderer *text, TextWindow *win, int x, int y, int w, u32 a, u32 b);
int PlayerRecordMenu_GetToolExpIndex(PlayerRecordMenu *self, int key);
int GameVar_Get(int id);
int ToolExp_Get(int index);
int ToolLevel_Get(int tool);

/*
 * Experience bar and level stars of tool `tool` ("Upgrading" while the tool is at the
 * blacksmith: variable 0x80 set and variable 0x9F == tool), with the percentage below level 4.
 * The stars are written with ScreenBuf::SetTile (palette 3).
 */
// 0x020411ac
void PlayerRecordMenu_DrawToolLevel(PlayerRecordMenu *self, int x, int y, int tool, u16 row) {
    int level = ToolLevel_Get(tool);
    if (GameVar_Get(0x80) && tool == GameVar_Get(0x9f)) {
        u16 chr = self->firstChr + row * 0x34;
        if (g_GameData->language == 2) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, s_Txt_PlayerRecordMenu_DrawToolLevel_FR);
        } else if (g_GameData->language == 3) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, s_Txt_PlayerRecordMenu_DrawToolLevel_DE);
        } else if (g_GameData->language == 4) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, s_Txt_PlayerRecordMenu_DrawToolLevel_IT);
        } else if (g_GameData->language == 5) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, s_Txt_PlayerRecordMenu_DrawToolLevel_ES);
        } else if (g_GameData->language == 1) {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, s_Txt_PlayerRecordMenu_DrawToolLevel_EN);
        } else {
            TextRenderer_PrintAt(&self->text, chr, &self->window, x + 7, y, s_Txt_PlayerRecordMenu_DrawToolLevel_1_EN);
        }
        return;
    }
    int exp = ToolExp_Get(PlayerRecordMenu_GetToolExpIndex(self, tool));
    int stage = 0;
    for (u32 i = 1; i < 5; i++) {
        if (exp <= s_ToolLevelNextLimits[i]) {
            stage = i;
            break;
        }
    }
    int den;
    int num;
    num = exp - s_ToolLevelLimits[stage];
    den = s_ToolLevelNextLimits[stage] - s_ToolLevelLimits[stage];
    float ratio = (float)num / (float)den;
    u32 tiles = g_VramFreeOffset;
    TextRenderer_SetGaugeTiles(&self->text, tiles >> 5, stage + 4);
    TextRenderer_DrawGauge(&self->text, &self->window, x + 6, y, 9, (u32)(72.0f * ratio), 0);
    int stars = 0;
    for (u32 i = 0; i < 5; i++) {
        if (s_ToolLevelNextLimits[i] <= exp) {
            stars = i;
        }
    }
    for (int j = 0; j < stars; j++) {
        ((ScreenBuf *)&self->window)->SetTile(x + 7 + j, y + 1, 3, j + ((tiles >> 5) + 10));
    }
    if (level >= 4) {
        return;
    }
    float pct = (float)num / (float)den * 100.0f;
    float b = (float)((stage - 1) * 100);
    TextRenderer_PrintTiles(&self->text, &self->window, x + 0xb, y + 1, s_Txt_PlayerRecordMenu_DrawToolLevel_0, (int)(b + pct));
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* Tool experience: level i covers (s_ToolLevelLimits[i], s_ToolLevelNextLimits[i]]; the first of these two
   symbols is one entry before the second in the same table. */
extern const int s_ToolLevelLimits[] = {
    0,
};
extern const int s_ToolLevelNextLimits[] = {
        0,  6000, 18000, 36000, 65535,
};
char s_Txt_PlayerRecordMenu_DrawToolLevel_FR[] = "Chantier";
char s_Txt_PlayerRecordMenu_DrawToolLevel_DE[] = "In Arbeit";
char s_Txt_PlayerRecordMenu_DrawToolLevel_IT[] = "Lavori...";
char s_Txt_PlayerRecordMenu_DrawToolLevel_ES[] = "Trabajando";
char s_Txt_PlayerRecordMenu_DrawToolLevel_EN[] = "Upgrading";
U8Table<8> s_Txt_PlayerRecordMenu_DrawToolLevel_1_EN = { {
    -119,   -4, -111,  -94, -110, -122,    0,    0,
} };
char s_Txt_PlayerRecordMenu_DrawToolLevel_0[] = "&4d%";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
