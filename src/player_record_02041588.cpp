#include "game/RecordPage.h"

extern "C" {

extern u32 g_VramFreeOffset;
void TextRenderer_PrintTiles(TextRenderer *text, TextWindow *win, int x, int y, const char *fmt, ...);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a);
void TextRenderer_DrawGauge(TextRenderer *text, TextWindow *win, int x, int y, int w, u32 a, u32 b);
int PlayerRecordMenu_GetToolExpIndex(PlayerRecordMenu *self, int key);
int Tool7Level_Get(void);
int Tool6Level_Get(void);
int ToolExp_Get(int index);

/* Bar of the value ToolExp_Get (0..65535) of tool `tool` and its level "L&2d". */
// 0x02041588
void PlayerRecordMenu_DrawToolExpBar(PlayerRecordMenu *self, int x, int y, int tool) {
    TextRenderer_SetGaugeTiles(&self->text, g_VramFreeOffset >> 5, 9);
    float bar = (float)ToolExp_Get(PlayerRecordMenu_GetToolExpIndex(self, tool)) / 65535.0f * 72.0f;
    TextRenderer_DrawGauge(&self->text, &self->window, x + 6, y, 9, (u32)bar, 0);
    int level;
    if (tool == 7) {
        level = Tool7Level_Get();
    } else {
        level = Tool6Level_Get();
    }
    TextRenderer_PrintTiles(&self->text, &self->window, x + 0xd, y + 1, "L&2d", level);
}

}  // extern "C"
