// Reading list (states 0x6E..0x73): rebuilds the list page (entry names or newspaper headlines).

#include "game/ListState.h"
#include "game/TalkState.h"
#include "game/GameData.h"

extern "C" {

extern char data_02175050[];
extern char data_0217506c[];
extern char data_02175088[];
extern char data_021750a4[];
extern char data_021750c0[];
extern char data_021750dc[];
extern char data_021750f8[];
extern char data_02175114[];
extern char data_02175130[];
extern char data_0217514c[];
extern char data_02175168[];
extern char data_02175184[];
extern char data_021751a0[];
extern char data_021751bc[];
extern char data_021751d8[];
extern u32 g_VramFreeOffset;
extern TextStyle g_TextStyle;
extern TextStyle g_TextStyle2;
extern GameData *g_GameData;
void ReadingList_SplitLines(ReadingList *self, char *p);
void ReadingList_DrawLines(ReadingList *self, int start);
void WindowText_ExpandToBuffer(const void *src, void *dst);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16);
void TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *text);
void ScreenBuf_SetPalette(void *win, int x, int y, int w, int h, int pal);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_InitFrame(void *win, int);
void TextWindow_FillFrame(void *win, u16 *screen, int);
void TextWindow_SetScrollSpeed(void *win, int, int);
void TextWindow_ScrollTo(void *win, int y);
void TextWindow_SetFramePalette(void *win, int x, int y, int w, int h, int pal);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);

}  // extern "C"

#define RL_TEXT(self) ((TextRenderer *)(self)->textRenderer)

extern "C" {

/* Rebuilds the list page: lines = the entry names (books, letters) or the headlines (newspapers). */
// 0x02007c60
void ReadingList_RebuildPage(ReadingList *self) {
    switch (self->id) {
    case 0x6e:
    case 0x6f:
    case 0x72:
        for (int i = 0; i < self->count; i++) {
            self->lines[i] = (char *)ConsMsg_Get(&self->titles, self->entries[i].id);
        }
        break;
    case 0x70:
    case 0x73:
        WindowText_ExpandToBuffer(ConsMsg_Get(&self->titles, 0), &self->text);
        ReadingList_SplitLines(self, (char *)&self->text.At(0));
        for (int i = 0; i < self->count; i++) {
            self->lines[i] = self->lines[self->entries[i].id];
        }
        break;
    }
    int count = self->count;
    self->lineCount = count;
    int rows = count * 2 + 2;
    if (rows <= 0x14) {
        rows = 0x14;
    }
    TextWindow_Setup(self->textWindow, 4, 4, 0x1c, 0x14, rows);
    TextWindow_InitFrame(self->textWindow, 1);
    TextWindow_FillFrame(self->textWindow, &((IArray<u16> *)self->screenArr)->At(0), 1);
    TextWindow_SetScrollSpeed(self->textWindow, 0x10, 0);
    TextWindow_ScrollTo(self->textWindow, self->savedScrollY);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(RL_TEXT(self), chr);
    TextRenderer_SetArea1Chr(RL_TEXT(self), chr);
    TextRenderer_UseArea0(RL_TEXT(self));
    RL_TEXT(self)->SetStyle(g_TextStyle2);
    const char *title;
    switch (self->id) {
    case 0x6e:
        if (g_GameData->language == 2) {
            title = data_02175050;
            break;
        }
        if (g_GameData->language == 3) {
            title = data_0217506c;
            break;
        }
        if (g_GameData->language == 4) {
            title = data_02175088;
            break;
        }
        if (g_GameData->language == 5) {
            title = data_021750a4;
            break;
        }
        if (g_GameData->language == 1) {
            title = data_021750c0;
            break;
        }
    case 0x6f:
    case 0x72:
        if (g_GameData->language == 2) {
            title = data_021750dc;
            break;
        }
        if (g_GameData->language == 3) {
            title = data_021750f8;
            break;
        }
        if (g_GameData->language == 4) {
            title = data_02175114;
            break;
        }
        if (g_GameData->language == 5) {
            title = data_02175130;
            break;
        }
        if (g_GameData->language == 1) {
            title = data_0217514c;
            break;
        }
    case 0x70:
    case 0x73:
        if (g_GameData->language == 2) {
            title = data_02175168;
            break;
        }
        if (g_GameData->language == 3) {
            title = data_02175184;
            break;
        }
        if (g_GameData->language == 4) {
            title = data_021751a0;
            break;
        }
        if (g_GameData->language == 5) {
            title = data_021751bc;
            break;
        }
        if (g_GameData->language == 1) {
            title = data_021751d8;
            break;
        }
    }
    TextRenderer_Print(RL_TEXT(self), self->screen, 5, 1, title);
    TextRenderer_UseArea1(RL_TEXT(self));
    RL_TEXT(self)->SetStyle(g_TextStyle);
    self->firstChr = RL_TEXT(self)->chr;
    ReadingList_DrawLines(self, (self->savedScrollY - 8) / 16);
    self->selected = self->savedSelected;
    if (self->selected == -1) {
        return;
    }
    ScreenBuf_SetPalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 1);
    TextWindow_SetFramePalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 1);
}

}  // extern "C"
