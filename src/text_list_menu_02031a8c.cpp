/*
 * TextListMenu (include/game/ListMenu.h): update (scrolling the text lines and icons with
 * the window's scroll buttons), adding a text line and drawing the visible lines.
 */

#include "stdarg.h"
#include "game/ListMenu.h"
#include "game/data_table.h"

/* Template of a text line: 27 spaces. */
struct ListLineBuf {
    char s[28];
};

extern "C" {

extern const ListLineBuf s_TextListMenu_AddLine_0;
extern char vtbl_StateMsg[];
extern char s_Fmt_TextListMenu_Update_0[];  /* "%s" */
void TextWindow_SetItemPos(TextWindow *self, void *sprite, int x, int y);
int vsprintf(char *dst, const char *fmt, va_list va);
u32 strlen(const char *s);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, u32 n);
int strcmp(const char *a, const char *b);

/* Loads icon `idx` of the list into its sprite slot (idx % 32) and adds it to the window. */
static inline void PlaceIcon(TextListMenu *self, int idx) {
    int slot = idx % 32;
    ListIconEntry *e = &self->listIcons[idx];
    int tile = slot * 2 + 200;
    int bank = self->bank ? 0x40 : 0;
    if (e->big) {
        self->iconIds[slot] = e->icon;
        IconButton *b = &self->buttons[slot];
        if (e->kind == 0) {
            Icon_LoadGraphic(b, e->icon, e->format, tile + bank, slot, 0);
        } else {
            Icon_Load256(b, e->icon, tile + bank, slot, 0);
        }
        TextWindow_SetItemPos(&self->window, b, e->x, e->y);
    } else {
        IconSpriteView *s = &self->icons[slot];
        if (e->kind == 0) {
            Icon_LoadGraphic(s, e->icon, e->format, tile + bank, slot, 0);
        } else {
            Icon_Load256(s, e->icon, tile + bank, slot, 0);
        }
        TextWindow_SetItemPos(&self->window, s, e->x, e->y);
    }
}

// 0x02031a8c
int TextListMenu_Update(TextListMenu *self, int arg) {
    if (ListMenuBase_Update(self, arg)) {
        return 1;
    }
    int line = -1;
    if (self->window.up.touch.state & 2) {
        u16 scroll = self->window.scrollY;
        for (int i = self->lineCount - 1; i >= 0; i--) {
            if (self->lines[i].y < scroll / 8) {
                line = i;
                break;
            }
        }
    } else if (self->window.down.touch.state & 2) {
        int last = self->window.scrollY / 8 + 20;
        for (int i = 0; i < self->lineCount; i++) {
            if (last <= self->lines[i].y) {
                line = i;
                break;
            }
        }
    }
    if (line >= 0 && line != self->curLine) {
        ListLine *l = &self->lines[line];
        TextRenderer_PrintAt(&self->text, self->firstChr + (line % 13) * 64, &self->window, 4, l->y, s_Fmt_TextListMenu_Update_0,
                      l->text);
        self->curLine = line;
        StateMachine_Post(&((ListUpdateArg *)arg)->sm, 0xE);
    }
    if (self->window.up.touch.state & 2) {
        int top = self->window.scrollY - 16;
        while (self->firstIcon > 0 && top < self->listIcons[self->firstIcon - 1].y) {
            self->firstIcon--;
            self->lastIcon--;
            PlaceIcon(self, self->firstIcon);
        }
    } else if (self->window.down.touch.state & 2) {
        int bottom = self->window.scrollY + 0xB0;
        while (self->lastIcon < self->listIconCount - 1 && self->listIcons[self->lastIcon + 1].y < bottom) {
            self->lastIcon++;
            self->firstIcon++;
            PlaceIcon(self, self->lastIcon);
        }
    }
    return 0;
}

// 0x02031fb4
void TextListMenu_AddLine(TextListMenu *self, int x, int y, const char *fmt, ...) {
    char text[28];
    va_list va;
    va_start(va, fmt);
    vsprintf(text, fmt, va);
    ListLineBuf buf = s_TextListMenu_AddLine_0;
    strncpy(buf.s + x, text, strlen(text));
    ListLine *line = &self->lines[self->lineCount];
    line->x = x;
    line->y = y;
    if (strcmp(line->text, buf.s) == 0) {
        line->changed = 0;
    } else {
        line->changed = 1;
        strcpy(line->text, buf.s);
    }
    self->lineCount++;
}

// 0x020320a0
void TextListMenu_DrawLines(TextListMenu *self) {
    for (int i = 0; i < self->lineCount; i++) {
        ListLine *line = &self->lines[i];
        if (line->changed) {
            int row = self->window.scrollY / 8;
            int last = row + 22;
            if (line->y >= row) {
                if (last < line->y) {
                    return;
                }
                TextRenderer_PrintAt(&self->text, self->firstChr + (i % 13) * 64, &self->window, 4, line->y,
                              s_Fmt_TextListMenu_Update_0, line->text);
            }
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
extern const ListLineBuf s_TextListMenu_AddLine_0 = {
    { 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 0 },
};
extern const MenuTemplates s_MenuTemplates_0214a778 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
char s_Fmt_TextListMenu_Update_0[] = "%s";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
