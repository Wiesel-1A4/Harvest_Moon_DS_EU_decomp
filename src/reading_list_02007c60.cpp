// Reading list (states 0x6E..0x73): rebuilds the list page (entry names or newspaper headlines).

#include "game/ListState.h"
#include "game/TalkState.h"
#include "game/GameData.h"

extern "C" {

extern char s_Txt_ReadingList_RebuildPage_FR[];
extern char s_Txt_ReadingList_RebuildPage_DE[];
extern char s_Txt_ReadingList_RebuildPage_IT[];
extern char s_Txt_ReadingList_RebuildPage_ES[];
extern char s_Txt_ReadingList_RebuildPage_EN[];
extern char s_Txt_ReadingList_RebuildPage_1_FR[];
extern char s_Txt_ReadingList_RebuildPage_1_DE[];
extern char s_Txt_ReadingList_RebuildPage_1_IT[];
extern char s_Txt_ReadingList_RebuildPage_1_ES[];
extern char s_Txt_ReadingList_RebuildPage_1_EN[];
extern char s_Txt_ReadingList_RebuildPage_2_FR[];
extern char s_Txt_ReadingList_RebuildPage_2_DE[];
extern char s_Txt_ReadingList_RebuildPage_2_IT[];
extern char s_Txt_ReadingList_RebuildPage_2_ES[];
extern char s_Txt_ReadingList_RebuildPage_2_EN[];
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
            title = s_Txt_ReadingList_RebuildPage_FR;
            break;
        }
        if (g_GameData->language == 3) {
            title = s_Txt_ReadingList_RebuildPage_DE;
            break;
        }
        if (g_GameData->language == 4) {
            title = s_Txt_ReadingList_RebuildPage_IT;
            break;
        }
        if (g_GameData->language == 5) {
            title = s_Txt_ReadingList_RebuildPage_ES;
            break;
        }
        if (g_GameData->language == 1) {
            title = s_Txt_ReadingList_RebuildPage_EN;
            break;
        }
    case 0x6f:
    case 0x72:
        if (g_GameData->language == 2) {
            title = s_Txt_ReadingList_RebuildPage_1_FR;
            break;
        }
        if (g_GameData->language == 3) {
            title = s_Txt_ReadingList_RebuildPage_1_DE;
            break;
        }
        if (g_GameData->language == 4) {
            title = s_Txt_ReadingList_RebuildPage_1_IT;
            break;
        }
        if (g_GameData->language == 5) {
            title = s_Txt_ReadingList_RebuildPage_1_ES;
            break;
        }
        if (g_GameData->language == 1) {
            title = s_Txt_ReadingList_RebuildPage_1_EN;
            break;
        }
    case 0x70:
    case 0x73:
        if (g_GameData->language == 2) {
            title = s_Txt_ReadingList_RebuildPage_2_FR;
            break;
        }
        if (g_GameData->language == 3) {
            title = s_Txt_ReadingList_RebuildPage_2_DE;
            break;
        }
        if (g_GameData->language == 4) {
            title = s_Txt_ReadingList_RebuildPage_2_IT;
            break;
        }
        if (g_GameData->language == 5) {
            title = s_Txt_ReadingList_RebuildPage_2_ES;
            break;
        }
        if (g_GameData->language == 1) {
            title = s_Txt_ReadingList_RebuildPage_2_EN;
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

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char s_Txt_ReadingList_RebuildPage_FR[] = "Liste de livres          ";
char s_Txt_ReadingList_RebuildPage_DE[] = "B\xd0" "cherliste              ";
char s_Txt_ReadingList_RebuildPage_IT[] = "Elenco libri     \x81@\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_ES[] = "Lista de libros\x81@\x81@\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_EN[] = "Book List                 ";
char s_Txt_ReadingList_RebuildPage_1_FR[] = "Liste de lettres\x81@\x81@\x81@\x81@ ";
char s_Txt_ReadingList_RebuildPage_1_DE[] = "Briefliste     \x81@\x81@\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_1_IT[] = "Elenco lettere\x81@\x81@\x81@\x81@\x81@ ";
char s_Txt_ReadingList_RebuildPage_1_ES[] = "Lista de cartas\x81@\x81@\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_1_EN[] = "Letter List               ";
char s_Txt_ReadingList_RebuildPage_2_FR[] = "Liste de journaux\x81@\x81@\x81@  ";
char s_Txt_ReadingList_RebuildPage_2_DE[] = "Zeitungsliste    \x81@\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_2_IT[] = "Elenco giornali  \x81@\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_2_ES[] = "Lista de peri\xca" "dicos\x81@\x81@\x81@";
char s_Txt_ReadingList_RebuildPage_2_EN[] = "Newspaper List            ";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
