#include "game/ListState.h"
#include "game/TalkState.h"


extern "C" {

extern char s_Txt_ReadingList_OpenEntry_0[];
extern u32 g_VramFreeOffset;
extern TextStyle g_TextStyle;
extern TextStyle g_TextStyle2;
void ReadingList_Highlight(ReadingList *self, int sel);
void ReadingList_SplitLines(ReadingList *self, char *p);
void ReadingList_DrawLines(ReadingList *self, int start);
void WindowText_ExpandToBuffer(const void *src, void *dst);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *text);
void TextRenderer_PrintAt(void *self, u16 chr, void *win, int x, int y, const char *text);
void ScreenBuf_SetPalette(void *win, int x, int y, int w, int h, int pal);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_InitFrame(void *win, int);
void TextWindow_FillFrame(void *win, u16 *screen, int);
void TextWindow_SetScrollSpeed(void *win, int, int);
void TextWindow_SetFramePalette(void *win, int x, int y, int w, int h, int pal);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

/* Opens the selected entry (loads its text, splits it into lines, draws the title and the first page). */
#define RL_TEXT(self) ((TextRenderer *)(self)->textRenderer)
}  // extern "C"
/* TextRenderer_UseArea0 / UseArea1 seen as returning their renderer: +2 pcodes put the [SH2] block split between
   word 0 and word 1 of the second SetStyle copy, as in the ROM (see DvdList_ShowEntries). */
namespace rlview {
extern "C" TextRenderer *TextRenderer_UseArea0(TextRenderer *self);
extern "C" TextRenderer *TextRenderer_UseArea1(TextRenderer *self);
}
extern "C" {
// 0x02008118
void ReadingList_OpenEntry(ReadingList *self) {
    switch (self->id) {
    case 0x6e:
        ConsMsg_LoadBlock(&self->texts, 1, self->selectedId);
        WindowText_ExpandToBuffer(self->texts.data, &self->text);
        break;
    case 0x6f:
    case 0x72: {
        int id = self->selectedId;
        int block;
        if (id < 0x77) {
            block = 2;
        } else if (id < 0x108) {
            id -= 0x77;
            block = 3;
        } else {
            id -= 0x108;
            block = 4;
        }
        ConsMsg_LoadBlock(&self->texts, 0, block);
        WindowText_ExpandToBuffer(ConsMsg_Get(&self->texts, id), &self->text);
        break;
    }
    case 0x70:
    case 0x73:
        WindowText_ExpandToBuffer(ConsMsg_Get(&self->texts, self->selectedId), &self->text);
        break;
    }
    ReadingList_SplitLines(self, (char *)&self->text.At(0));
    int rows = self->lineCount * 2 + 2;
    if (rows <= 0x14) {
        rows = 0x14;
    }
    TextWindow_Setup(self->textWindow, 4, 4, 0x1c, 0x14, rows);
    TextWindow_InitFrame(self->textWindow, 1);
    TextWindow_FillFrame(self->textWindow, &((IArray<u16> *)self->screenArr)->At(0), 1);
    TextWindow_SetScrollSpeed(self->textWindow, 0x10, 0);
    u32 chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(RL_TEXT(self), chr);
    TextRenderer_SetArea1Chr(RL_TEXT(self), chr);
    rlview::TextRenderer_UseArea0(RL_TEXT(self));
    RL_TEXT(self)->SetStyle(g_TextStyle2);
    TextRenderer_Print(RL_TEXT(self), self->screen, 5, 1, s_Txt_ReadingList_OpenEntry_0);
    TextRenderer_Print(RL_TEXT(self), self->screen, 5, 1, self->title);
    rlview::TextRenderer_UseArea1(RL_TEXT(self));
    RL_TEXT(self)->SetStyle(g_TextStyle);
    self->firstChr = RL_TEXT(self)->chr;
    ReadingList_DrawLines(self, 0);
    self->selected = -1;
}
/* Moves the highlight to row `sel` (-1 = none). */
// 0x020083f8
void ReadingList_Highlight(ReadingList *self, int sel) {
    if (self->selected != -1) {
        ScreenBuf_SetPalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 0);
        TextWindow_SetFramePalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 0);
    }
    self->selected = sel;
    if (sel == -1) {
        return;
    }
    ScreenBuf_SetPalette(self->textWindow, 4, sel * 2 + 1, 0x1a, 2, 1);
    TextWindow_SetFramePalette(self->textWindow, 4, self->selected * 2 + 1, 0x1a, 2, 1);
}

/* Splits `text` into lines (at every control character) and stores them in `lines`. */
// 0x020084fc
void ReadingList_SplitLines(ReadingList *self, char *p) {
    int n = 0;
    while (*p != '\0') {
        self->lines[n++] = p;
while ((u8)*p >= 0x20u) {
            p++;
        }
        *p = '\0';
        p++;
    }
    self->lineCount = n;
}

/* Selects row `sel` and remembers its entry, name and scroll position. */
// 0x02008554
void ReadingList_Select(ReadingList *self, int sel) {
    ReadingList_Highlight(self, sel);
    self->selectedId = self->entries[sel].id;
    switch (self->id) {
    case 0x6e:
    case 0x6f:
    case 0x72:
        MI_CpuCopy8(ConsMsg_Get(&self->titles, self->selectedId), self->title, 0x20);
        break;
    case 0x70:
    case 0x73:
        MI_CpuCopy8(self->lines[sel], self->title, 0x20);
        break;
    }
    self->savedScrollY = self->scrollY;
    self->savedSelected = self->selected;
}

/* Number of rows to scroll up to the previous heading (line starting with SJIS 0x8199). */
// 0x02008600
void ReadingList_RowsToPrevHeading(ReadingList *self) {
    int top = (s32)(u32)self->scrollY / 16;
    int i;
    for (i = top - 1; i > 0; i--) {
        u8 *s = (u8 *)self->lines[i];
        if (s[0] == 0x81 && s[1] == 0x99) {
            break;
        }
    }
    if (i < 0) {
        i = 0;
    }
    self->unk3076 = top - i;
}

/* Number of rows to scroll down to the next heading. */
// 0x02008664
void ReadingList_RowsToNextHeading(ReadingList *self) {
    int count = self->lineCount;
    int top = (s32)(u32)self->scrollY / 16;
    int i = top + 1;
    int end = count - 9;
    for (; i < end; i++) {
        u8 *s = (u8 *)self->lines[i];
        if (s[0] == 0x81 && s[1] == 0x99) {
            break;
        }
    }
    if (i >= end) {
        i = end;
    }
    self->unk3076 = i - top;
}

/* Draws up to 12 lines from line `start` (rows wrap every 12 lines in the character area). */
// 0x020086d8
void ReadingList_DrawLines(ReadingList *self, int start) {
    int n = self->lineCount < 12 ? self->lineCount : 12;
    for (int i = 0; i < n; i++, start++) {
        if (start >= 0 && start < self->lineCount) {
            TextRenderer_PrintAt(self->textRenderer, self->firstChr + (start % 12) * 64, self->textWindow, 4, start * 2 + 1,
                                 self->lines[start]);
        }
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
char s_Txt_ReadingList_OpenEntry_0[] = "\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
