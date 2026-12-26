/* Menu state of NameEntry_Construct (base MenuState, see MenuState.h). */

#include "game/MenuState.h"
#include "game/UiScreen.h"
#include "game/TextPrinter.h"
#include "game/BottomWindow.h"
#include "game/GameData.h"

#include "game/ConsObj.h"

/* Constructor view of NameEntry: six {cell resource, touch button} pairs from 0x23E4. */
struct NameEntryPair {
    ConsObj res;  /* 0x00 */
    UiButton btn;     /* 0x0C */
};

struct NameEntryView : MenuState {
    int unk23B4;          /* 0x23B4 */
    u32 unk23B8;          /* 0x23B8: character after the last row */
    int unk23BC;          /* 0x23BC: number of rows + 1 */
    u32 unk23C0;          /* 0x23C0 */
    int unk23C4;          /* 0x23C4 */
    u8 cursor;            /* 0x23C8 */
    u8 scrollUp;          /* 0x23C9 */
    u8 scrollDown;        /* 0x23CA */
    u8 scrollCount;       /* 0x23CB */
    s8 scrollStep;        /* 0x23CC */
    u8 unk23CD;
    s8 pageDelta;         /* 0x23CE */
    u8 page;              /* 0x23CF */
    int id23D0;           /* 0x23D0 */
    int mode23D4;         /* 0x23D4 */
    u8 unk23D8[4];
    int entity;           /* 0x23DC */
    u8 unk23E0;           /* 0x23E0 */
    u8 unk23E1;           /* 0x23E1 */
    u8 unk23E2[2];
    NameEntryPair pairs[6];  /* 0x23E4 */
    TextWindow text;      /* 0x25AC */
    TextRenderer renderer;   /* 0x2B84 */
};

/* Only the fields used by the decompiled functions are named. */
struct NameEntry : MenuState {
    int unk23B4;              /* 0x23B4: first character of the text window rows */
    u8 unk23B8[0x23C0 - 0x23B8];
    u32 unk23C0;              /* 0x23C0: scroll position the rows were drawn for */
    int unk23C4;              /* 0x23C4: first character of the name */
    u8 cursor;                /* 0x23C8: name cursor (0..5) */
    u8 scrollUp;              /* 0x23C9 */
    u8 scrollDown;            /* 0x23CA */
    u8 scrollCount;           /* 0x23CB */
    s8 scrollStep;            /* 0x23CC */
    u8 unk23CD;
    s8 pageDelta;             /* 0x23CE: pages left to scroll */
    u8 page;                  /* 0x23CF: character page (0..2) */
    u8 unk23D0[0x23DC - 0x23D0];
    int entity;               /* 0x23DC */
    u8 unk23E0;               /* 0x23E0: name confirmation asked */
    u8 unk23E1;               /* 0x23E1 */
    u8 unk23E2[0x23F0 - 0x23E2];
    u8 buttons[5][0x4C];      /* 0x23F0: drawables (slot 2 = draw) */
    u8 obj256C[0x40];         /* 0x256C: drawable */
    TextWindow text;          /* 0x25AC: scrolling text window */
    TextRenderer renderer;    /* 0x2B84 */
};

MS_ASSERT_OFFSET(NameEntry, cursor, 0x23C8);
MS_ASSERT_OFFSET(NameEntry, entity, 0x23DC);
MS_ASSERT_OFFSET(NameEntry, buttons, 0x23F0);
MS_ASSERT_OFFSET(NameEntry, text, 0x25AC);
MS_ASSERT_OFFSET(NameEntry, renderer, 0x2B84);

#define DRAW(obj) ((UiDrawable *)(obj))->VCall2()
#define UPDATE(obj) ((UiDrawable *)(obj))->VCall3()
#define BUTTON_STATE(obj) (((UiButton *)(obj))->touch.state)

/* Message 0xA (name entry confirmation?): a WindowMode4Data template copied and filled in
   inside the constructor, then copied member-wise into the message (like StateMenuMsg). */
struct StateMenu4Msg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 0xA */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    StateMenu4Msg(const WindowMode4Data &tmpl, const char *t0, const char *t1, const char *t2) {
        WindowMode4Data d = tmpl;
        u32 x = (u32)t2;
        d.unk8.w[0] = (u32)t1;
        u32 vp = (u32)vtbl_StateMsg;
        d.unk0 = (u32)t0;
        vtable = (void *)vp;
        vtable = (void *)(int)vp;
        type = 0xa;
        d.unk8.w[1] = x;
        d.unk8.w[1] = (int)x;
        d.unk18 = 1;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

inline int StateMachine_PostMenu4(StateMachine *sm, const WindowMode4Data &tmpl, const char *t0,
                                  const char *t1, const char *t2) {
    StateMenu4Msg msg(tmpl, t0, t1, t2);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

extern "C" {

void NameEntry_PostVBlank(NameEntry *self, int arg);

void NameEntry_Load(NameEntry *self);

void NameEntry_Draw(NameEntry *self);

extern WindowMode4Data s_NameEntry_Update_EN;
extern const char *const s_NameEntry_Construct_FR[11];
extern const char *const s_NameEntry_Construct_DE[11];
extern const char *const s_NameEntry_Construct_IT[11];
extern const char *const s_NameEntry_Construct_ES[11];
extern const char *const s_NameEntry_Construct_EN[11];
extern char *s_NameEntry_Update_IT[];
extern char *s_NameEntry_Update_FR[];
extern char *s_NameEntry_Update_DE[];
extern char *s_NameEntry_Update_1_IT[];
extern char *s_NameEntry_Update_1_EN[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char vtbl_StateMsg[];
extern char s_StateMachine_PostMenu4_1[];
#define NAMEBUF(n) (((char **)s_StateMachine_PostMenu4_1)[n])
extern char *s_NameEntry_Construct_0[6];
extern char vtbl_NameEntry[];
extern char s_Txt_NameEntry_Construct_0[];
extern char s_Txt_NameEntry_Update_0[];
extern char s_Fmt_NameEntry_Construct_0[];
extern char s_Txt_NameEntry_Update_1[];
extern char s_Txt_NameEntry_Update_EN[];
extern char s_Txt_NameEntry_Update_1_EN[];
extern char s_Txt_NameEntry_Update_FR[];
extern char s_Txt_NameEntry_Update_1_FR[];
extern char s_Txt_NameEntry_Update_DE[];
extern char s_Txt_NameEntry_Update_1_DE[];
extern char s_Txt_NameEntry_Update_IT[];
extern char s_Txt_NameEntry_Update_ES[];
extern char s_Txt_NameEntry_Update_1_ES[];
extern char s_Txt_NameEntry_Update_2_ES[];
extern char s_Txt_NameEntry_Update_3_ES[];
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern u16 g_TouchY;
extern u16 g_TouchX;
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
MenuState *MenuState_Construct(MenuState *self, StateMachine *owner, int id, int screen);
void MenuState_DtorBody(void *self);
int MenuState_Update(MenuState *self, void *arg);
void MenuState_Draw(MenuState *self);
void MenuState_Load(MenuState *self);
void MenuState_PostVBlank(MenuState *self, int arg);
void NameEntry_DeleteChar(NameEntry *self);
void TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintAt(TextRenderer *self, u16 chr, void *win, int x, int y, const char *fmt, ...);
void ScreenBuf_SetPalette(void *win, int x, int y, int w, int h, int pal);
void TextWindow_Construct(TextWindow *self, int main);
void TextWindow_Setup(TextWindow *win, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *win, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(TextWindow *win, int a1, int a2);
void TextWindow_ScrollTo(TextWindow *win, int y);
void TextWindow_Draw(void *text, int a1);
void TextWindow_LoadVram(void *text);
void EntityName_Get(int id);
void Fade_Start(int a0, int a1, int a2);
void _Z14Entity_SetNameiPKc(void);
int Sound_PlaySeq(int se, int arg);
void G2x_SetBlendBrightness_(vu16 *reg, int plane, int brightness);

}  // extern "C"
/*
 * Member constructors seen as returning their object (one result-copy pcode each): with them the
 * 100-pcode block splits fall where the ROM's do (scheduling.md [SH2]) [MID].
 */
namespace neview {
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
extern "C" TextWindow *TextWindow_Construct(TextWindow *self, int main);
extern "C" TextRenderer *TextRenderer_Construct(TextRenderer *self, int main);
}
extern "C" {
// 0x020191c8
/* Constructor: six touch buttons with their cell resources, the text window with the character rows. */
NameEntryView *NameEntry_Construct(NameEntryView *self, StateMachine *owner, int id, int mode, int entity) {
    MenuState_Construct(self, owner, id, 1);
    self->vtable = vtbl_NameEntry;
    self->id23D0 = id;
    self->mode23D4 = mode;
    self->entity = entity;
    neview::ConsObj_Construct(&self->pairs[0].res);
    UI_BUTTON_CONSTRUCT(b0, self->pairs[0].btn, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    neview::ConsObj_Construct(&self->pairs[1].res);
    UI_BUTTON_CONSTRUCT(b1, self->pairs[1].btn, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    neview::ConsObj_Construct(&self->pairs[2].res);
    UI_BUTTON_CONSTRUCT(b2, self->pairs[2].btn, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    neview::ConsObj_Construct(&self->pairs[3].res);
    UI_BUTTON_CONSTRUCT(b3, self->pairs[3].btn, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    neview::ConsObj_Construct(&self->pairs[4].res);
    UI_BUTTON_CONSTRUCT(b4, self->pairs[4].btn, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    neview::ConsObj_Construct(&self->pairs[5].res);
    UI_BUTTON_CONSTRUCT(b5, self->pairs[5].btn, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    neview::TextWindow_Construct(&self->text, 0);
    neview::TextRenderer_Construct(&self->renderer, 0);
    TextWindow_Setup(&self->text, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->text, &self->screen.arr.At(0), 1);
    TextWindow_SetScrollSpeed(&self->text, 0, 0);
    EntityName_Get(1);
    NAMEBUF(20) = s_Txt_NameEntry_Construct_0;
    NAMEBUF(21) = s_Txt_NameEntry_Construct_0;
    NAMEBUF(22) = s_Txt_NameEntry_Construct_0;
    NAMEBUF(23) = s_Txt_NameEntry_Construct_0;
    NAMEBUF(24) = s_Txt_NameEntry_Construct_0;
    NAMEBUF(25) = s_Txt_NameEntry_Construct_0;
    int chr = (g_VramFreeOffset >> 5) + 0x20;
    TextRenderer_SetArea0Chr(&self->renderer, chr);
    TextRenderer_UseArea0(&self->renderer);
    self->unk23C4 = self->renderer.chr;
    for (int k = 0; k < 6; k++) {
        TextRenderer_Print(&self->renderer, &self->screen, k + 6, 1, s_Fmt_NameEntry_Construct_0, s_NameEntry_Construct_0[k]);
    }
    ScreenBuf_SetPalette(&self->screen, 6, 1, 1, 2, 1);
    TextRenderer_SetArea1Chr(&self->renderer, chr);
    TextRenderer_UseArea1(&self->renderer);
    u32 c = self->renderer.chr;
    self->unk23B4 = c;
    int i;
    for (i = 0; i < 12; i++) {
        u8 lang = g_GameData->language;
        if (lang == 1) {
            TextRenderer_PrintAt(&self->renderer, c, &self->text, 6, i * 2 + 1, s_NameEntry_Construct_EN[i]);
        } else if (lang == 2) {
            TextRenderer_PrintAt(&self->renderer, c, &self->text, 6, i * 2 + 1, s_NameEntry_Construct_FR[i]);
        } else if (lang == 3) {
            TextRenderer_PrintAt(&self->renderer, c, &self->text, 6, i * 2 + 1, s_NameEntry_Construct_DE[i]);
        } else if (lang == 4) {
            TextRenderer_PrintAt(&self->renderer, c, &self->text, 6, i * 2 + 1, s_NameEntry_Construct_IT[i]);
        } else if (lang == 5) {
            TextRenderer_PrintAt(&self->renderer, c, &self->text, 6, i * 2 + 1, s_NameEntry_Construct_ES[i]);
        }
        c += 0x30;
    }
    self->unk23B8 = c;
    self->unk23BC = i + 1;
    self->unk23C0 = 0;
    self->unk23E1 = 0;
    u16 y = 0x3c;
    y += 0x48;
    ConsObj_Load(&self->pairs[3].res, 6, 1, 1, 0);
    CellSprite_LoadCells(&self->pairs[3].btn, &self->pairs[3].res, 3);
    self->pairs[3].btn.pos.x = 0x1000;
    self->pairs[3].btn.pos.y = y << 8;
    self->pairs[3].btn.touch.x = -0x10;
    self->pairs[3].btn.touch.y = -0xc;
    self->pairs[3].btn.touch.w = 0x20;
    self->pairs[3].btn.touch.h = 0x18;
    y += 0x18;
    ConsObj_Load(&self->pairs[4].res, 6, 1, 1, 0);
    CellSprite_LoadCells(&self->pairs[4].btn, &self->pairs[4].res, 4);
    self->pairs[4].btn.pos.x = 0x1000;
    self->pairs[4].btn.pos.y = y << 8;
    self->pairs[4].btn.touch.x = -0x10;
    self->pairs[4].btn.touch.y = -0xc;
    self->pairs[4].btn.touch.w = 0x20;
    self->pairs[4].btn.touch.h = 0x18;
    y += 0x18;
    ConsObj_Load(&self->pairs[5].res, 6, 1, 1, 0);
    CellSprite_LoadCells(&self->pairs[5].btn, &self->pairs[5].res, 5);
    self->pairs[5].btn.pos.x = 0x1000;
    self->pairs[5].btn.pos.y = y << 8;
    self->pairs[5].btn.touch.x = -0x10;
    self->pairs[5].btn.touch.y = -0xc;
    self->pairs[5].btn.touch.w = 0x20;
    self->pairs[5].btn.touch.h = 0x18;
    Fade_Start(1, 1, 0);
    if ((u32)(self->mode23D4 - 0x42) <= 1) {
        *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (0 << 8);
        G2x_SetBlendBrightness_((vu16 *)0x04000050, 0x30, -0x10);
    }
    self->cursor = 0;
    self->scrollUp = 0;
    self->scrollDown = 0;
    self->scrollCount = 0;
    self->scrollStep = 0x10;
    self->unk23CD = 2;
    self->pageDelta = 0;
    self->page = 2;
    self->unk23E0 = 0;
    return self;
}

/* Destructor body (inlined into D1 / D0): renderer buffer, window screens, the six cell resources. */
static inline void NameEntry_Destroy(NameEntryView *self) {
    *(void **)&self->renderer.buf = vtbl_HeapArrayU8;
    if (self->renderer.buf.Offset() == 0) {
        _ZdaPv(self->renderer.buf.data);
        self->renderer.buf.count = 0;
    }
    HeapArrayU16_Dtor2(&self->text.frame.arr);
    SizeBase_Dtor(&self->text.frame);
    HeapArrayU16_Dtor2(&self->text.screen.arr);
    SizeBase_Dtor(&self->text.screen);
    self->pairs[5].res.Destroy();
    self->pairs[4].res.Destroy();
    self->pairs[3].res.Destroy();
    self->pairs[2].res.Destroy();
    self->pairs[1].res.Destroy();
    self->pairs[0].res.Destroy();
    MenuState_DtorBody(self);
}

/* D1 */
// 0x0201994c
NameEntryView *NameEntry_Dtor(NameEntryView *self) {
    NameEntry_Destroy(self);
    return self;
}

/* D0 */
// 0x02019a6c
NameEntryView *NameEntry_DeletingDtor(NameEntryView *self) {
    NameEntry_Destroy(self);
    _ZdlPv(self);
    return self;
}
/*
 * Draft of NameEntry_Update (name entry Update), 93.4% (fmatch): everything matches except the six
 * message-0xA posts (StateMachine_PostMenu4 / StateMenu4Msg above): after the template block
 * copy the ROM loads d.unk4, the name text t0, t1, t2 and then the vptr (registers r1, r2, r0, r5,
 * r3); this source loads t1 first (r2, r3, r1, r5, r0). Every fill/copy order and vptr position
 * gives <= 93.4%. Needed for the rest: char-typed name table s_StateMachine_PostMenu4_1 (NAMEBUF, the ROM
 * reloads it after each char store), const format tables s_NameEntry_Construct_FR.. (`const char *const`),
 * per-loop counters, `(u32)scrollY >> 4`, `int chr` hoisted in the first row block.
 */

// 0x02019b94
}  // extern "C"
void Entity_SetName(int entity, const char *name);
extern "C" {

int NameEntry_Update(NameEntry *self, void *arg) {
    if (MenuState_Update(self, arg) != 0) {
        return 1;
    }
    if (Fade_IsActive(0) != 0) {
        return 1;
    }
    if (self->unk23E1 != 0) {
        return 0;
    }
    if (self->unk23E0 != 0) {
        s8 res = StateMachine_Post(self->owner, 2);
        StateMachine_Post(self->owner, 0);
        if (res == 0) {
            Entity_SetName(self->entity, NAMEBUF(2));
            self->unk23E0 = 0;
            self->unk23E1 = 1;
            return 0;
        }
        if (res == 1) {
            TextRenderer_UseArea0(&self->renderer);
            ScreenBuf_SetPalette(&self->screen, self->cursor + 6, 1, 1, 2, 1);
            TextRenderer_UseArea1(&self->renderer);
            for (int i = 0; i < 6; i++) {
                if (s_NameEntry_Construct_0[i] == s_Txt_NameEntry_Update_1) {
                    s_NameEntry_Construct_0[i] = s_Txt_NameEntry_Construct_0;
                }
            }
        }
    }
    if (g_TouchFlags & 8) {
        if (g_TouchX >= 0x30 && g_TouchX < 0x60 && g_TouchY <= 0x20) {
            ScreenBuf_SetPalette(&self->screen, self->cursor + 6, 1, 1, 2, 0);
            self->cursor = (g_TouchX - 0x30) >> 3;
            TextRenderer_UseArea0(&self->renderer);
            ScreenBuf_SetPalette(&self->screen, self->cursor + 6, 1, 1, 2, 1);
            TextRenderer_UseArea1(&self->renderer);
        }
        if (g_TouchX >= 0x2c && g_TouchX <= 0xd8 && g_TouchY >= 0x28 &&
            g_TouchY <= 0xb4) {
            TextRenderer_UseArea0(&self->renderer);
            if (self->page == 2) {
                int idx = ((g_TouchY - 0x28) >> 4) * 22 + ((g_TouchX - 0x2c) >> 3);
                u8 lang = g_GameData->language;
                if (lang == 1) {
                    s_NameEntry_Construct_0[self->cursor] = s_NameEntry_Update_1_EN[idx];
                } else if (lang == 2) {
                    s_NameEntry_Construct_0[self->cursor] = s_NameEntry_Update_FR[idx];
                } else if (lang == 3) {
                    s_NameEntry_Construct_0[self->cursor] = s_NameEntry_Update_DE[idx];
                } else if (lang == 4) {
                    s_NameEntry_Construct_0[self->cursor] = s_NameEntry_Update_IT[idx];
                } else {
                    s_NameEntry_Construct_0[self->cursor] = s_NameEntry_Update_1_IT[idx];
                }
            }
            for (int i = 0; i < 6; i++) {
                TextRenderer_PrintAt(&self->renderer, self->unk23C4 + i * 4, &self->screen, i + 6, 1,
                              s_Fmt_NameEntry_Construct_0, s_NameEntry_Construct_0[i]);
            }
            if (self->cursor < 5) {
                self->cursor++;
            }
            ScreenBuf_SetPalette(&self->screen, self->cursor + 6, 1, 1, 2, 1);
            TextRenderer_UseArea1(&self->renderer);
        }
    }
    UPDATE(self->buttons[0]);
    UPDATE(self->buttons[1]);
    UPDATE(self->buttons[2]);
    UPDATE(self->buttons[3]);
    UPDATE(self->buttons[4]);
    UPDATE(self->obj256C);
    if (BUTTON_STATE(self->buttons[3]) == 1) {
        NameEntry_DeleteChar(self);
    }
    if (BUTTON_STATE(self->buttons[4]) == 1 && self->cursor != 0) {
        self->cursor--;
        NameEntry_DeleteChar(self);
    }
    if (BUTTON_STATE(self->obj256C) == 1) {
        s8 last;

        ScreenBuf_SetPalette(&self->screen, self->cursor + 6, 1, 1, 2, 0);
        last = -1;
        for (int i = 0; i < 6; i++) {
            if (s_NameEntry_Construct_0[i] != s_Txt_NameEntry_Construct_0) {
                last = i;
            }
        }
        if (last == -1) {
            ScreenBuf_SetPalette(&self->screen, 6, 1, 1, 2, 1);
            Sound_PlaySeq(0xd1, 0xdb);
            self->cursor = 0;
            return 1;
        }
        for (int i = 0; i < last + 1; i++) {
            if (s_NameEntry_Construct_0[i] == s_Txt_NameEntry_Construct_0) {
                s_NameEntry_Construct_0[i] = s_Txt_NameEntry_Update_0;
            }
        }
        if (last < 5) {
            s_NameEntry_Construct_0[last + 1] = s_Txt_NameEntry_Update_1;
        }
        for (int i = 0; i < 6; i++) {
            if (s_NameEntry_Construct_0[i] != s_Txt_NameEntry_Construct_0) {
                NAMEBUF(2)[i] = *s_NameEntry_Construct_0[i];
            }
        }
        for (int i = 0; i < 6; i++) {
            if (s_NameEntry_Construct_0[i] == s_Txt_NameEntry_Update_1) {
                break;
            }
            u8 lang = g_GameData->language;
            if (lang == 1) {
                NAMEBUF(8)[i + 4] = *s_NameEntry_Construct_0[i];
            } else if (lang == 2) {
                NAMEBUF(4)[i + 1] = *s_NameEntry_Construct_0[i];
            } else if (lang == 3) {
                NAMEBUF(5)[i + 0xe] = *s_NameEntry_Construct_0[i];
            } else if (lang == 4) {
                NAMEBUF(6)[i + 1] = *s_NameEntry_Construct_0[i];
            } else if (lang == 5) {
                NAMEBUF(7)[i + 0xc] = *s_NameEntry_Construct_0[i];
            }
        }
        {
            int i;
            int j;
            u8 lang = g_GameData->language;
            if (lang == 1) {
                for (i = 0, j = 0; j < 0x18; i++) {
                    if (i > last) {
                        NAMEBUF(8)[i + 4] = NAMEBUF(14)[j++];
                    }
                }
            } else if (lang == 2) {
                for (i = 0, j = 0; j < 0x1b; i++) {
                    if (i > last) {
                        NAMEBUF(4)[i + 1] = NAMEBUF(10)[j++];
                    }
                }
            } else if (lang == 3) {
                for (i = 0, j = 0; j < 0x13; i++) {
                    if (i > last) {
                        NAMEBUF(5)[i + 0xe] = NAMEBUF(11)[j++];
                    }
                }
            } else if (lang == 4) {
                for (i = 0, j = 0; j < 0x1b; i++) {
                    if (i > last) {
                        NAMEBUF(6)[i + 1] = NAMEBUF(12)[j++];
                    }
                }
            } else if (lang == 5) {
                for (i = 0, j = 0; j < 0x10; i++) {
                    if (i > last) {
                        NAMEBUF(7)[i + 0xc] = NAMEBUF(13)[j++];
                    }
                }
            } else {
                for (i = 0, j = 0; j < 0xc; i++) {
                    if (i > last) {
                        NAMEBUF(9)[i * 2 + 2] = NAMEBUF(15)[j * 2];
                        NAMEBUF(9)[i * 2 + 3] = NAMEBUF(15)[j * 2 + 1];
                        j++;
                    }
                }
            }
        }
        {
            u8 lang = g_GameData->language;
            if (lang == 1) {
                StateMachine_PostMenu4(self->owner, s_NameEntry_Update_EN, NAMEBUF(8), s_Txt_NameEntry_Update_1_EN, s_Txt_NameEntry_Update_EN);
            } else if (lang == 2) {
                StateMachine_PostMenu4(self->owner, s_NameEntry_Update_EN, NAMEBUF(4), s_Txt_NameEntry_Update_1_FR, s_Txt_NameEntry_Update_FR);
            } else if (lang == 3) {
                StateMachine_PostMenu4(self->owner, s_NameEntry_Update_EN, NAMEBUF(5), s_Txt_NameEntry_Update_1_DE, s_Txt_NameEntry_Update_DE);
            } else if (lang == 4) {
                StateMachine_PostMenu4(self->owner, s_NameEntry_Update_EN, NAMEBUF(6), s_Txt_NameEntry_Update_IT, s_Txt_NameEntry_Update_EN);
            } else if (lang == 5) {
                StateMachine_PostMenu4(self->owner, s_NameEntry_Update_EN, NAMEBUF(7), s_Txt_NameEntry_Update_1_ES, s_Txt_NameEntry_Update_ES);
            } else {
                StateMachine_PostMenu4(self->owner, s_NameEntry_Update_EN, NAMEBUF(9), s_Txt_NameEntry_Update_3_ES, s_Txt_NameEntry_Update_2_ES);
            }
        }
        self->unk23E0 = 1;
        return 1;
    }
    switch (self->page) {
    case 0:
        if (self->pageDelta == 0) {
            if (BUTTON_STATE(self->buttons[1]) == 1) {
                self->pageDelta = 1;
                self->page = 1;
            }
            if (BUTTON_STATE(self->buttons[2]) == 1) {
                self->pageDelta = 2;
                self->page = 2;
            }
        }
        break;
    case 1:
        if (self->pageDelta == 0) {
            if (BUTTON_STATE(self->buttons[0]) == 1) {
                self->pageDelta = -1;
                self->page = 0;
            }
            if (BUTTON_STATE(self->buttons[2]) == 1) {
                self->pageDelta = 1;
                self->page = 2;
            }
        }
        break;
    case 2:
        if (self->pageDelta == 0) {
            if (BUTTON_STATE(self->buttons[0]) == 1) {
                self->pageDelta = -2;
                self->page = 0;
            }
            if (BUTTON_STATE(self->buttons[1]) == 1) {
                self->pageDelta = -1;
                self->page = 1;
            }
        }
        break;
    }
    if (self->scrollUp == 0 && self->pageDelta < 0) {
        self->scrollUp = 1;
    }
    if (self->scrollUp != 0) {
        TextWindow_ScrollTo(&self->text, self->text.scrollY - self->scrollStep);
        self->scrollCount += self->scrollStep;
        if (self->scrollCount >= 0xa0) {
            self->scrollUp = 0;
            self->scrollCount = 0;
            self->pageDelta++;
        }
    }
    if (self->scrollDown == 0 && self->pageDelta > 0) {
        self->scrollDown = 1;
    }
    if (self->scrollDown != 0) {
        TextWindow_ScrollTo(&self->text, self->scrollStep + self->text.scrollY);
        self->scrollCount += self->scrollStep;
        if (self->scrollCount >= 0xa0) {
            self->scrollDown = 0;
            self->scrollCount = 0;
            self->pageDelta--;
        }
    }
    if (self->unk23C0 > self->text.scrollY + 0xf) {
        int row = ((u32)self->text.scrollY >> 4) - 1;
        if (row >= 0) {
            int chr = self->unk23B4 + (row % 12) * 0x30;
            u8 lang = g_GameData->language;
            if (lang == 1) {
                TextRenderer_PrintAt(&self->renderer, chr, &self->text, 6, row * 2 + 1, s_NameEntry_Construct_EN[row]);
            } else if (lang == 2) {
                TextRenderer_PrintAt(&self->renderer, chr, &self->text, 6, row * 2 + 1, s_NameEntry_Construct_FR[row]);
            } else if (lang == 3) {
                TextRenderer_PrintAt(&self->renderer, chr, &self->text, 6, row * 2 + 1, s_NameEntry_Construct_DE[row]);
            } else if (lang == 4) {
                TextRenderer_PrintAt(&self->renderer, chr, &self->text, 6, row * 2 + 1, s_NameEntry_Construct_IT[row]);
            } else if (lang == 5) {
                TextRenderer_PrintAt(&self->renderer, chr, &self->text, 6, row * 2 + 1, s_NameEntry_Construct_ES[row]);
            }
        }
        self->unk23C0 = self->text.scrollY;
    }
    if (self->unk23C0 < self->text.scrollY - 0xf) {
        int row = ((u32)self->text.scrollY >> 4) + 0xb;
        u8 lang = g_GameData->language;
        if (lang == 1) {
            if (row < 11u) {
                TextRenderer_PrintAt(&self->renderer, self->unk23B4 + (row % 12) * 0x30, &self->text, 6,
                              row * 2 + 1, s_NameEntry_Construct_EN[row]);
            }
        } else if (lang == 2) {
            if (row < 11u) {
                TextRenderer_PrintAt(&self->renderer, self->unk23B4 + (row % 12) * 0x30, &self->text, 6,
                              row * 2 + 1, s_NameEntry_Construct_FR[row]);
            }
        } else if (lang == 3) {
            if (row < 11u) {
                TextRenderer_PrintAt(&self->renderer, self->unk23B4 + (row % 12) * 0x30, &self->text, 6,
                              row * 2 + 1, s_NameEntry_Construct_DE[row]);
            }
        } else if (lang == 4) {
            if (row < 11u) {
                TextRenderer_PrintAt(&self->renderer, self->unk23B4 + (row % 12) * 0x30, &self->text, 6,
                              row * 2 + 1, s_NameEntry_Construct_IT[row]);
            }
        } else if (lang == 5) {
            if (row < 11u) {
                TextRenderer_PrintAt(&self->renderer, self->unk23B4 + (row % 12) * 0x30, &self->text, 6,
                              row * 2 + 1, s_NameEntry_Construct_ES[row]);
            }
        }
        self->unk23C0 = self->text.scrollY;
    }
    return 1;
}

// 0x0201ae0c
void NameEntry_Draw(NameEntry *self) {
    MenuState_Draw(self);
    TextWindow_Draw(&self->text, 0);
    DRAW(self->buttons[0]);
    DRAW(self->buttons[1]);
    DRAW(self->buttons[2]);
    DRAW(self->buttons[3]);
    DRAW(self->buttons[4]);
    DRAW(self->obj256C);
}

// 0x0201aea4
void NameEntry_Load(NameEntry *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(&self->text);
}

// 0x0201aec0
void NameEntry_PostVBlank(NameEntry *self, int arg) {
    if (Fade_IsActive(0) == 0 && self->unk23E1 == 0) {
        MenuState_PostVBlank(self, arg);
    }
}

/* Deletes the character at the cursor (the rest moves left, the last becomes the blank) and redraws. */
// 0x0201aef8
void NameEntry_DeleteChar(NameEntry *self) {
    TextRenderer_UseArea0(&self->renderer);
    for (int i = self->cursor; i < 5; i++) {
        s_NameEntry_Construct_0[i] = s_NameEntry_Construct_0[i + 1];
    }
    NAMEBUF(0x19) = NAMEBUF(0x10);
    for (int i = 0; i < 6; i++) {
        TextRenderer_PrintAt(&self->renderer, self->unk23C4 + i * 4, &self->screen, i + 6, 1, s_Fmt_NameEntry_Construct_0,
                             s_NameEntry_Construct_0[i]);
    }
    ScreenBuf_SetPalette(&self->screen, self->cursor + 6, 1, 1, 2, 1);
    TextRenderer_UseArea1(&self->renderer);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void NameEntry_Dtor(void);
void NameEntry_DeletingDtor(void);
void NameEntry_Update(void);
void NameEntry_Draw(void);
void State_DefaultDrawMain(void);
void NameEntry_Load(void);
void NameEntry_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void HeapArrayU16_Dtor(void);
void HeapArrayU16_DeletingDtor(void);
void _ZN9HeapArrayItE5BeginEv(void);
void _ZNK9HeapArrayItE5BeginEv(void);
void _ZN9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE3EndEv(void);
void _ZNK9HeapArrayItE4SizeEv(void);
void _ZN9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE2AtEi(void);
void _ZNK9HeapArrayItE6OffsetEv(void);
extern u32 s_Txt_NameEntry_Construct_FR_8[];
extern char s_Txt_NameEntry_Update_IT_140[];
extern char s_Txt_NameEntry_Update_IT_46[];
extern char s_Txt_NameEntry_Update_IT_22[];
extern char s_Txt_NameEntry_Update_IT_144[];
extern char s_Txt_NameEntry_Update_IT_18[];
extern char s_Txt_NameEntry_Update_IT_102[];
extern char s_Txt_NameEntry_Update_IT_48[];
extern char s_Txt_NameEntry_Update_IT_62[];
extern char s_Txt_NameEntry_Update_IT_58[];
extern char s_Txt_NameEntry_Update_IT_70[];
extern char s_Txt_NameEntry_Update_IT_42[];
extern char s_Txt_NameEntry_Update_IT_80[];
extern char s_Txt_NameEntry_Update_IT_100[];
extern char s_Txt_NameEntry_Update_IT_24[];
extern char s_Txt_NameEntry_Update_IT_146[];
extern char s_Txt_NameEntry_Update_IT_40[];
extern char s_Txt_NameEntry_Update_IT_108[];
extern char s_Txt_NameEntry_Update_IT_44[];
extern char s_Txt_NameEntry_Update_IT_132[];
extern char s_Txt_NameEntry_Update_IT_50[];
extern char s_Txt_NameEntry_Update_IT_66[];
extern char s_Txt_NameEntry_Update_IT_166[];
extern char s_Txt_NameEntry_Update_IT_136[];
extern char s_Txt_NameEntry_Update_IT_28[];
extern char s_Txt_NameEntry_Update_IT_74[];
extern char s_Txt_NameEntry_Update_IT_78[];
extern char s_Txt_NameEntry_Update_IT_36[];
extern char s_Txt_NameEntry_Update_IT_38[];
extern char s_Txt_NameEntry_Update_IT_52[];
extern char s_Txt_NameEntry_Update_IT_148[];
extern char s_Txt_NameEntry_Update_IT_90[];
extern char s_Txt_NameEntry_Update_IT_88[];
extern char s_Txt_NameEntry_Update_IT_86[];
extern char s_Txt_NameEntry_Update_IT_84[];
extern char s_Txt_NameEntry_Update_IT_82[];
extern char s_Txt_NameEntry_Update_IT_94[];
extern char s_Txt_NameEntry_Update_1_IT_124[];
extern char s_Txt_NameEntry_Update_IT_138[];
extern char s_Txt_NameEntry_Update_1_IT_126[];
extern char s_Txt_NameEntry_Update_IT_172[];
extern char s_Txt_NameEntry_Update_IT_106[];
extern char s_Txt_NameEntry_Update_IT_168[];
extern char s_Txt_NameEntry_Update_IT_110[];
extern char s_Txt_NameEntry_Update_IT_60[];
extern char s_Txt_NameEntry_Update_IT_122[];
extern char s_Txt_NameEntry_Update_IT_134[];
extern char s_Txt_NameEntry_Update_IT_170[];
extern char s_Txt_NameEntry_Update_IT_30[];
extern char s_Txt_NameEntry_Update_IT_56[];
extern char s_Txt_NameEntry_Update_1_IT_112[];
extern char s_Txt_NameEntry_Update_IT_68[];
extern char s_Txt_NameEntry_Update_IT_64[];
extern char s_Txt_NameEntry_Update_IT_104[];
extern char s_Txt_NameEntry_Update_IT_34[];
extern char s_Txt_NameEntry_Update_IT_72[];
extern char s_Txt_NameEntry_Construct_0[];
extern char s_Txt_NameEntry_Update_IT_174[];
extern char s_Txt_NameEntry_Update_1_IT_128[];
extern char s_Txt_NameEntry_Update_IT_152[];
extern char s_Txt_NameEntry_Update_IT_150[];
extern char s_Txt_NameEntry_Update_IT_20[];
extern char s_Txt_NameEntry_Update_IT_96[];
extern char s_Txt_NameEntry_Update_IT_26[];
extern char s_Txt_NameEntry_Update_IT_92[];
extern char s_Txt_NameEntry_Update_IT_16[];
extern char s_Txt_NameEntry_Update_IT_14[];
extern char s_Txt_NameEntry_Update_IT_12[];
extern char s_Txt_NameEntry_Update_0[];
extern char s_Txt_NameEntry_Update_IT_8[];
extern char s_Txt_NameEntry_Update_IT_6[];
extern char s_Txt_NameEntry_Update_IT_4[];
extern char s_Txt_NameEntry_Update_IT_2[];
extern char s_Txt_NameEntry_Update_IT_0[];
extern char data_02177b68[];
extern char s_Txt_StateMachine_PostMenu4_1_2_11[];
extern char s_Txt_StateMachine_PostMenu4_1_2_0[];
extern char s_Txt_StateMachine_PostMenu4_1_2_9[];
extern char s_Txt_StateMachine_PostMenu4_1_2_12[];
extern char s_Txt_StateMachine_PostMenu4_1_2_10[];
extern char s_Txt_StateMachine_PostMenu4_1_2_1[];
extern char s_Txt_NameEntry_Construct_FR_5[];
extern char s_Txt_StateMachine_PostMenu4_1_2_13[];
extern char s_Txt_StateMachine_PostMenu4_1_2_8[];
extern char s_Txt_NameEntry_Construct_ES_5[];
extern char s_Txt_NameEntry_Construct_FR_0[];
extern char s_Txt_NameEntry_Construct_FR_1[];
extern char s_Txt_NameEntry_Construct_FR_2[];
extern char s_Txt_NameEntry_Construct_FR_3[];
extern char s_Txt_NameEntry_Construct_FR_4[];
extern char s_Txt_NameEntry_Construct_FR_6[];
extern char s_Txt_NameEntry_Construct_FR_7[];
extern char s_Txt_StateMachine_PostMenu4_1_2_2[];
extern char s_Txt_StateMachine_PostMenu4_1_2_3[];
extern char s_Txt_StateMachine_PostMenu4_1_2_5[];
extern char s_Txt_StateMachine_PostMenu4_1_2_6[];
extern char s_Txt_StateMachine_PostMenu4_1_2_7[];
#pragma explicit_zero_data on
extern const u32 s_NameEntry_Update_EN[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern const char *const s_NameEntry_Construct_FR[] = {
                  s_Txt_NameEntry_Construct_FR_0,               s_Txt_NameEntry_Construct_FR_1,
                  s_Txt_NameEntry_Construct_FR_2,               s_Txt_NameEntry_Construct_FR_3,
                  s_Txt_NameEntry_Construct_FR_4,               s_Txt_NameEntry_Construct_FR_5,
                  s_Txt_NameEntry_Construct_FR_6,               s_Txt_NameEntry_Construct_FR_7,
    (const char *)s_Txt_NameEntry_Construct_FR_8, (const char *)s_Txt_NameEntry_Construct_FR_8,
    (const char *)s_Txt_NameEntry_Construct_FR_8,
};
extern const char *const s_NameEntry_Construct_DE[] = {
                  s_Txt_NameEntry_Construct_FR_0,               s_Txt_NameEntry_Construct_FR_1,
                  s_Txt_NameEntry_Construct_FR_2,               s_Txt_NameEntry_Construct_FR_3,
                  s_Txt_NameEntry_Construct_FR_4,               s_Txt_NameEntry_Construct_FR_5,
                  s_Txt_NameEntry_Construct_FR_6,               s_Txt_NameEntry_Construct_FR_7,
    (const char *)s_Txt_NameEntry_Construct_FR_8, (const char *)s_Txt_NameEntry_Construct_FR_8,
    (const char *)s_Txt_NameEntry_Construct_FR_8,
};
extern const char *const s_NameEntry_Construct_IT[] = {
                  s_Txt_NameEntry_Construct_FR_0,               s_Txt_NameEntry_Construct_FR_1,
                  s_Txt_NameEntry_Construct_FR_2,               s_Txt_NameEntry_Construct_FR_3,
                  s_Txt_NameEntry_Construct_FR_4,               s_Txt_NameEntry_Construct_FR_5,
                  s_Txt_NameEntry_Construct_FR_6,               s_Txt_NameEntry_Construct_FR_7,
    (const char *)s_Txt_NameEntry_Construct_FR_8, (const char *)s_Txt_NameEntry_Construct_FR_8,
    (const char *)s_Txt_NameEntry_Construct_FR_8,
};
extern const char *const s_NameEntry_Construct_ES[] = {
                  s_Txt_NameEntry_Construct_FR_0,               s_Txt_NameEntry_Construct_FR_1,
                  s_Txt_NameEntry_Construct_FR_2,               s_Txt_NameEntry_Construct_FR_3,
                  s_Txt_NameEntry_Construct_FR_4,               s_Txt_NameEntry_Construct_ES_5,
                  s_Txt_NameEntry_Construct_FR_6,               s_Txt_NameEntry_Construct_FR_7,
    (const char *)s_Txt_NameEntry_Construct_FR_8, (const char *)s_Txt_NameEntry_Construct_FR_8,
    (const char *)s_Txt_NameEntry_Construct_FR_8,
};
extern const char *const s_NameEntry_Construct_EN[] = {
                  s_Txt_NameEntry_Construct_FR_0,               s_Txt_NameEntry_Construct_FR_1,
                  s_Txt_NameEntry_Construct_FR_2,               s_Txt_NameEntry_Construct_FR_3,
                  s_Txt_NameEntry_Construct_FR_4,               s_Txt_NameEntry_Construct_FR_5,
                  s_Txt_NameEntry_Construct_FR_6,               s_Txt_NameEntry_Construct_FR_7,
    (const char *)s_Txt_NameEntry_Construct_FR_8, (const char *)s_Txt_NameEntry_Construct_FR_8,
    (const char *)s_Txt_NameEntry_Construct_FR_8,
};
extern void *const s_NameEntry_Update_IT[] = {
    (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_2,
    (void *)s_Txt_NameEntry_Update_IT_2, (void *)s_Txt_NameEntry_Update_IT_4, (void *)s_Txt_NameEntry_Update_IT_4,
    (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_8,
    (void *)s_Txt_NameEntry_Update_IT_8, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_14,
    (void *)s_Txt_NameEntry_Update_IT_14, (void *)s_Txt_NameEntry_Update_IT_16, (void *)s_Txt_NameEntry_Update_IT_16,
    (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_20,
    (void *)s_Txt_NameEntry_Update_IT_20, (void *)s_Txt_NameEntry_Update_IT_22, (void *)s_Txt_NameEntry_Update_IT_22,
    (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_26,
    (void *)s_Txt_NameEntry_Update_IT_26, (void *)s_Txt_NameEntry_Update_IT_28, (void *)s_Txt_NameEntry_Update_IT_28,
    (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_34, (void *)s_Txt_NameEntry_Update_IT_34,
    (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_38,
    (void *)s_Txt_NameEntry_Update_IT_38, (void *)s_Txt_NameEntry_Update_IT_40, (void *)s_Txt_NameEntry_Update_IT_40,
    (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_44,
    (void *)s_Txt_NameEntry_Update_IT_44, (void *)s_Txt_NameEntry_Update_IT_46, (void *)s_Txt_NameEntry_Update_IT_46,
    (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_50,
    (void *)s_Txt_NameEntry_Update_IT_50, (void *)s_Txt_NameEntry_Update_IT_52, (void *)s_Txt_NameEntry_Update_IT_52,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_56,
    (void *)s_Txt_NameEntry_Update_IT_56, (void *)s_Txt_NameEntry_Update_IT_58, (void *)s_Txt_NameEntry_Update_IT_58,
    (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_62,
    (void *)s_Txt_NameEntry_Update_IT_62, (void *)s_Txt_NameEntry_Update_IT_64, (void *)s_Txt_NameEntry_Update_IT_64,
    (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_68,
    (void *)s_Txt_NameEntry_Update_IT_68, (void *)s_Txt_NameEntry_Update_IT_70, (void *)s_Txt_NameEntry_Update_IT_70,
    (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_74,
    (void *)s_Txt_NameEntry_Update_IT_74, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_80,
    (void *)s_Txt_NameEntry_Update_IT_80, (void *)s_Txt_NameEntry_Update_IT_82, (void *)s_Txt_NameEntry_Update_IT_82,
    (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_86,
    (void *)s_Txt_NameEntry_Update_IT_86, (void *)s_Txt_NameEntry_Update_IT_88, (void *)s_Txt_NameEntry_Update_IT_88,
    (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_92,
    (void *)s_Txt_NameEntry_Update_IT_92, (void *)s_Txt_NameEntry_Update_IT_94, (void *)s_Txt_NameEntry_Update_IT_94,
    (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_100, (void *)s_Txt_NameEntry_Update_IT_100,
    (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_104,
    (void *)s_Txt_NameEntry_Update_IT_104, (void *)s_Txt_NameEntry_Update_IT_106, (void *)s_Txt_NameEntry_Update_IT_106,
    (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_110,
    (void *)s_Txt_NameEntry_Update_IT_110, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_122,
    (void *)s_Txt_NameEntry_Update_IT_122, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_134,
    (void *)s_Txt_NameEntry_Update_IT_134, (void *)s_Txt_NameEntry_Update_IT_136, (void *)s_Txt_NameEntry_Update_IT_136,
    (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_140,
    (void *)s_Txt_NameEntry_Update_IT_140, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_146,
    (void *)s_Txt_NameEntry_Update_IT_146, (void *)s_Txt_NameEntry_Update_IT_148, (void *)s_Txt_NameEntry_Update_IT_148,
    (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_152,
    (void *)s_Txt_NameEntry_Update_IT_152, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_166, (void *)s_Txt_NameEntry_Update_IT_166,
    (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_170,
    (void *)s_Txt_NameEntry_Update_IT_170, (void *)s_Txt_NameEntry_Update_IT_172, (void *)s_Txt_NameEntry_Update_IT_172,
    (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
};
extern void *const s_NameEntry_Update_FR[] = {
    (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_2,
    (void *)s_Txt_NameEntry_Update_IT_2, (void *)s_Txt_NameEntry_Update_IT_4, (void *)s_Txt_NameEntry_Update_IT_4,
    (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_8,
    (void *)s_Txt_NameEntry_Update_IT_8, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_14,
    (void *)s_Txt_NameEntry_Update_IT_14, (void *)s_Txt_NameEntry_Update_IT_16, (void *)s_Txt_NameEntry_Update_IT_16,
    (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_20,
    (void *)s_Txt_NameEntry_Update_IT_20, (void *)s_Txt_NameEntry_Update_IT_22, (void *)s_Txt_NameEntry_Update_IT_22,
    (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_26,
    (void *)s_Txt_NameEntry_Update_IT_26, (void *)s_Txt_NameEntry_Update_IT_28, (void *)s_Txt_NameEntry_Update_IT_28,
    (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_34, (void *)s_Txt_NameEntry_Update_IT_34,
    (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_38,
    (void *)s_Txt_NameEntry_Update_IT_38, (void *)s_Txt_NameEntry_Update_IT_40, (void *)s_Txt_NameEntry_Update_IT_40,
    (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_44,
    (void *)s_Txt_NameEntry_Update_IT_44, (void *)s_Txt_NameEntry_Update_IT_46, (void *)s_Txt_NameEntry_Update_IT_46,
    (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_50,
    (void *)s_Txt_NameEntry_Update_IT_50, (void *)s_Txt_NameEntry_Update_IT_52, (void *)s_Txt_NameEntry_Update_IT_52,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_56,
    (void *)s_Txt_NameEntry_Update_IT_56, (void *)s_Txt_NameEntry_Update_IT_58, (void *)s_Txt_NameEntry_Update_IT_58,
    (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_62,
    (void *)s_Txt_NameEntry_Update_IT_62, (void *)s_Txt_NameEntry_Update_IT_64, (void *)s_Txt_NameEntry_Update_IT_64,
    (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_68,
    (void *)s_Txt_NameEntry_Update_IT_68, (void *)s_Txt_NameEntry_Update_IT_70, (void *)s_Txt_NameEntry_Update_IT_70,
    (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_74,
    (void *)s_Txt_NameEntry_Update_IT_74, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_80,
    (void *)s_Txt_NameEntry_Update_IT_80, (void *)s_Txt_NameEntry_Update_IT_82, (void *)s_Txt_NameEntry_Update_IT_82,
    (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_86,
    (void *)s_Txt_NameEntry_Update_IT_86, (void *)s_Txt_NameEntry_Update_IT_88, (void *)s_Txt_NameEntry_Update_IT_88,
    (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_92,
    (void *)s_Txt_NameEntry_Update_IT_92, (void *)s_Txt_NameEntry_Update_IT_94, (void *)s_Txt_NameEntry_Update_IT_94,
    (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_100, (void *)s_Txt_NameEntry_Update_IT_100,
    (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_104,
    (void *)s_Txt_NameEntry_Update_IT_104, (void *)s_Txt_NameEntry_Update_IT_106, (void *)s_Txt_NameEntry_Update_IT_106,
    (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_110,
    (void *)s_Txt_NameEntry_Update_IT_110, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_122,
    (void *)s_Txt_NameEntry_Update_IT_122, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_134,
    (void *)s_Txt_NameEntry_Update_IT_134, (void *)s_Txt_NameEntry_Update_IT_136, (void *)s_Txt_NameEntry_Update_IT_136,
    (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_140,
    (void *)s_Txt_NameEntry_Update_IT_140, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_146,
    (void *)s_Txt_NameEntry_Update_IT_146, (void *)s_Txt_NameEntry_Update_IT_148, (void *)s_Txt_NameEntry_Update_IT_148,
    (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_152,
    (void *)s_Txt_NameEntry_Update_IT_152, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_166, (void *)s_Txt_NameEntry_Update_IT_166,
    (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_170,
    (void *)s_Txt_NameEntry_Update_IT_170, (void *)s_Txt_NameEntry_Update_IT_172, (void *)s_Txt_NameEntry_Update_IT_172,
    (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
};
extern void *const s_NameEntry_Update_DE[] = {
    (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_2,
    (void *)s_Txt_NameEntry_Update_IT_2, (void *)s_Txt_NameEntry_Update_IT_4, (void *)s_Txt_NameEntry_Update_IT_4,
    (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_8,
    (void *)s_Txt_NameEntry_Update_IT_8, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_14,
    (void *)s_Txt_NameEntry_Update_IT_14, (void *)s_Txt_NameEntry_Update_IT_16, (void *)s_Txt_NameEntry_Update_IT_16,
    (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_20,
    (void *)s_Txt_NameEntry_Update_IT_20, (void *)s_Txt_NameEntry_Update_IT_22, (void *)s_Txt_NameEntry_Update_IT_22,
    (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_26,
    (void *)s_Txt_NameEntry_Update_IT_26, (void *)s_Txt_NameEntry_Update_IT_28, (void *)s_Txt_NameEntry_Update_IT_28,
    (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_34, (void *)s_Txt_NameEntry_Update_IT_34,
    (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_38,
    (void *)s_Txt_NameEntry_Update_IT_38, (void *)s_Txt_NameEntry_Update_IT_40, (void *)s_Txt_NameEntry_Update_IT_40,
    (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_44,
    (void *)s_Txt_NameEntry_Update_IT_44, (void *)s_Txt_NameEntry_Update_IT_46, (void *)s_Txt_NameEntry_Update_IT_46,
    (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_50,
    (void *)s_Txt_NameEntry_Update_IT_50, (void *)s_Txt_NameEntry_Update_IT_52, (void *)s_Txt_NameEntry_Update_IT_52,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_56,
    (void *)s_Txt_NameEntry_Update_IT_56, (void *)s_Txt_NameEntry_Update_IT_58, (void *)s_Txt_NameEntry_Update_IT_58,
    (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_62,
    (void *)s_Txt_NameEntry_Update_IT_62, (void *)s_Txt_NameEntry_Update_IT_64, (void *)s_Txt_NameEntry_Update_IT_64,
    (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_68,
    (void *)s_Txt_NameEntry_Update_IT_68, (void *)s_Txt_NameEntry_Update_IT_70, (void *)s_Txt_NameEntry_Update_IT_70,
    (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_74,
    (void *)s_Txt_NameEntry_Update_IT_74, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_80,
    (void *)s_Txt_NameEntry_Update_IT_80, (void *)s_Txt_NameEntry_Update_IT_82, (void *)s_Txt_NameEntry_Update_IT_82,
    (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_86,
    (void *)s_Txt_NameEntry_Update_IT_86, (void *)s_Txt_NameEntry_Update_IT_88, (void *)s_Txt_NameEntry_Update_IT_88,
    (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_92,
    (void *)s_Txt_NameEntry_Update_IT_92, (void *)s_Txt_NameEntry_Update_IT_94, (void *)s_Txt_NameEntry_Update_IT_94,
    (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_100, (void *)s_Txt_NameEntry_Update_IT_100,
    (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_104,
    (void *)s_Txt_NameEntry_Update_IT_104, (void *)s_Txt_NameEntry_Update_IT_106, (void *)s_Txt_NameEntry_Update_IT_106,
    (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_110,
    (void *)s_Txt_NameEntry_Update_IT_110, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_122,
    (void *)s_Txt_NameEntry_Update_IT_122, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_134,
    (void *)s_Txt_NameEntry_Update_IT_134, (void *)s_Txt_NameEntry_Update_IT_136, (void *)s_Txt_NameEntry_Update_IT_136,
    (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_140,
    (void *)s_Txt_NameEntry_Update_IT_140, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_146,
    (void *)s_Txt_NameEntry_Update_IT_146, (void *)s_Txt_NameEntry_Update_IT_148, (void *)s_Txt_NameEntry_Update_IT_148,
    (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_152,
    (void *)s_Txt_NameEntry_Update_IT_152, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_166, (void *)s_Txt_NameEntry_Update_IT_166,
    (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_170,
    (void *)s_Txt_NameEntry_Update_IT_170, (void *)s_Txt_NameEntry_Update_IT_172, (void *)s_Txt_NameEntry_Update_IT_172,
    (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
};
extern void *const s_NameEntry_Update_1_IT[] = {
    (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_2,
    (void *)s_Txt_NameEntry_Update_IT_2, (void *)s_Txt_NameEntry_Update_IT_4, (void *)s_Txt_NameEntry_Update_IT_4,
    (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_8,
    (void *)s_Txt_NameEntry_Update_IT_8, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_14,
    (void *)s_Txt_NameEntry_Update_IT_14, (void *)s_Txt_NameEntry_Update_IT_16, (void *)s_Txt_NameEntry_Update_IT_16,
    (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_20,
    (void *)s_Txt_NameEntry_Update_IT_20, (void *)s_Txt_NameEntry_Update_IT_22, (void *)s_Txt_NameEntry_Update_IT_22,
    (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_26,
    (void *)s_Txt_NameEntry_Update_IT_26, (void *)s_Txt_NameEntry_Update_IT_28, (void *)s_Txt_NameEntry_Update_IT_28,
    (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_34, (void *)s_Txt_NameEntry_Update_IT_34,
    (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_38,
    (void *)s_Txt_NameEntry_Update_IT_38, (void *)s_Txt_NameEntry_Update_IT_40, (void *)s_Txt_NameEntry_Update_IT_40,
    (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_44,
    (void *)s_Txt_NameEntry_Update_IT_44, (void *)s_Txt_NameEntry_Update_IT_46, (void *)s_Txt_NameEntry_Update_IT_46,
    (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_50,
    (void *)s_Txt_NameEntry_Update_IT_50, (void *)s_Txt_NameEntry_Update_IT_52, (void *)s_Txt_NameEntry_Update_IT_52,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_56,
    (void *)s_Txt_NameEntry_Update_IT_56, (void *)s_Txt_NameEntry_Update_IT_58, (void *)s_Txt_NameEntry_Update_IT_58,
    (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_62,
    (void *)s_Txt_NameEntry_Update_IT_62, (void *)s_Txt_NameEntry_Update_IT_64, (void *)s_Txt_NameEntry_Update_IT_64,
    (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_68,
    (void *)s_Txt_NameEntry_Update_IT_68, (void *)s_Txt_NameEntry_Update_IT_70, (void *)s_Txt_NameEntry_Update_IT_70,
    (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_74,
    (void *)s_Txt_NameEntry_Update_IT_74, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_80,
    (void *)s_Txt_NameEntry_Update_IT_80, (void *)s_Txt_NameEntry_Update_IT_82, (void *)s_Txt_NameEntry_Update_IT_82,
    (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_86,
    (void *)s_Txt_NameEntry_Update_IT_86, (void *)s_Txt_NameEntry_Update_IT_88, (void *)s_Txt_NameEntry_Update_IT_88,
    (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_92,
    (void *)s_Txt_NameEntry_Update_IT_92, (void *)s_Txt_NameEntry_Update_IT_94, (void *)s_Txt_NameEntry_Update_IT_94,
    (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_100, (void *)s_Txt_NameEntry_Update_IT_100,
    (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_104,
    (void *)s_Txt_NameEntry_Update_IT_104, (void *)s_Txt_NameEntry_Update_IT_106, (void *)s_Txt_NameEntry_Update_IT_106,
    (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_110,
    (void *)s_Txt_NameEntry_Update_IT_110, (void *)s_Txt_NameEntry_Update_1_IT_112, (void *)s_Txt_NameEntry_Update_1_IT_112,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_122,
    (void *)s_Txt_NameEntry_Update_IT_122, (void *)s_Txt_NameEntry_Update_1_IT_124, (void *)s_Txt_NameEntry_Update_1_IT_124,
    (void *)s_Txt_NameEntry_Update_1_IT_126, (void *)s_Txt_NameEntry_Update_1_IT_126, (void *)s_Txt_NameEntry_Update_1_IT_128,
    (void *)s_Txt_NameEntry_Update_1_IT_128, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_134,
    (void *)s_Txt_NameEntry_Update_IT_134, (void *)s_Txt_NameEntry_Update_IT_136, (void *)s_Txt_NameEntry_Update_IT_136,
    (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_140,
    (void *)s_Txt_NameEntry_Update_IT_140, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_146,
    (void *)s_Txt_NameEntry_Update_IT_146, (void *)s_Txt_NameEntry_Update_IT_148, (void *)s_Txt_NameEntry_Update_IT_148,
    (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_152,
    (void *)s_Txt_NameEntry_Update_IT_152, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_166, (void *)s_Txt_NameEntry_Update_IT_166,
    (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_170,
    (void *)s_Txt_NameEntry_Update_IT_170, (void *)s_Txt_NameEntry_Update_IT_172, (void *)s_Txt_NameEntry_Update_IT_172,
    (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
};
extern void *const s_NameEntry_Update_1_EN[] = {
    (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_0, (void *)s_Txt_NameEntry_Update_IT_2,
    (void *)s_Txt_NameEntry_Update_IT_2, (void *)s_Txt_NameEntry_Update_IT_4, (void *)s_Txt_NameEntry_Update_IT_4,
    (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_6, (void *)s_Txt_NameEntry_Update_IT_8,
    (void *)s_Txt_NameEntry_Update_IT_8, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_12, (void *)s_Txt_NameEntry_Update_IT_14,
    (void *)s_Txt_NameEntry_Update_IT_14, (void *)s_Txt_NameEntry_Update_IT_16, (void *)s_Txt_NameEntry_Update_IT_16,
    (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_18, (void *)s_Txt_NameEntry_Update_IT_20,
    (void *)s_Txt_NameEntry_Update_IT_20, (void *)s_Txt_NameEntry_Update_IT_22, (void *)s_Txt_NameEntry_Update_IT_22,
    (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_24, (void *)s_Txt_NameEntry_Update_IT_26,
    (void *)s_Txt_NameEntry_Update_IT_26, (void *)s_Txt_NameEntry_Update_IT_28, (void *)s_Txt_NameEntry_Update_IT_28,
    (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_IT_30, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_34, (void *)s_Txt_NameEntry_Update_IT_34,
    (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_36, (void *)s_Txt_NameEntry_Update_IT_38,
    (void *)s_Txt_NameEntry_Update_IT_38, (void *)s_Txt_NameEntry_Update_IT_40, (void *)s_Txt_NameEntry_Update_IT_40,
    (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_42, (void *)s_Txt_NameEntry_Update_IT_44,
    (void *)s_Txt_NameEntry_Update_IT_44, (void *)s_Txt_NameEntry_Update_IT_46, (void *)s_Txt_NameEntry_Update_IT_46,
    (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_48, (void *)s_Txt_NameEntry_Update_IT_50,
    (void *)s_Txt_NameEntry_Update_IT_50, (void *)s_Txt_NameEntry_Update_IT_52, (void *)s_Txt_NameEntry_Update_IT_52,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_56,
    (void *)s_Txt_NameEntry_Update_IT_56, (void *)s_Txt_NameEntry_Update_IT_58, (void *)s_Txt_NameEntry_Update_IT_58,
    (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_60, (void *)s_Txt_NameEntry_Update_IT_62,
    (void *)s_Txt_NameEntry_Update_IT_62, (void *)s_Txt_NameEntry_Update_IT_64, (void *)s_Txt_NameEntry_Update_IT_64,
    (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_66, (void *)s_Txt_NameEntry_Update_IT_68,
    (void *)s_Txt_NameEntry_Update_IT_68, (void *)s_Txt_NameEntry_Update_IT_70, (void *)s_Txt_NameEntry_Update_IT_70,
    (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_72, (void *)s_Txt_NameEntry_Update_IT_74,
    (void *)s_Txt_NameEntry_Update_IT_74, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_78, (void *)s_Txt_NameEntry_Update_IT_80,
    (void *)s_Txt_NameEntry_Update_IT_80, (void *)s_Txt_NameEntry_Update_IT_82, (void *)s_Txt_NameEntry_Update_IT_82,
    (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_84, (void *)s_Txt_NameEntry_Update_IT_86,
    (void *)s_Txt_NameEntry_Update_IT_86, (void *)s_Txt_NameEntry_Update_IT_88, (void *)s_Txt_NameEntry_Update_IT_88,
    (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_90, (void *)s_Txt_NameEntry_Update_IT_92,
    (void *)s_Txt_NameEntry_Update_IT_92, (void *)s_Txt_NameEntry_Update_IT_94, (void *)s_Txt_NameEntry_Update_IT_94,
    (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_IT_96, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_100, (void *)s_Txt_NameEntry_Update_IT_100,
    (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_102, (void *)s_Txt_NameEntry_Update_IT_104,
    (void *)s_Txt_NameEntry_Update_IT_104, (void *)s_Txt_NameEntry_Update_IT_106, (void *)s_Txt_NameEntry_Update_IT_106,
    (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_108, (void *)s_Txt_NameEntry_Update_IT_110,
    (void *)s_Txt_NameEntry_Update_IT_110, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_122,
    (void *)s_Txt_NameEntry_Update_IT_122, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_132, (void *)s_Txt_NameEntry_Update_IT_134,
    (void *)s_Txt_NameEntry_Update_IT_134, (void *)s_Txt_NameEntry_Update_IT_136, (void *)s_Txt_NameEntry_Update_IT_136,
    (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_138, (void *)s_Txt_NameEntry_Update_IT_140,
    (void *)s_Txt_NameEntry_Update_IT_140, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_144, (void *)s_Txt_NameEntry_Update_IT_146,
    (void *)s_Txt_NameEntry_Update_IT_146, (void *)s_Txt_NameEntry_Update_IT_148, (void *)s_Txt_NameEntry_Update_IT_148,
    (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_150, (void *)s_Txt_NameEntry_Update_IT_152,
    (void *)s_Txt_NameEntry_Update_IT_152, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_IT_166, (void *)s_Txt_NameEntry_Update_IT_166,
    (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_168, (void *)s_Txt_NameEntry_Update_IT_170,
    (void *)s_Txt_NameEntry_Update_IT_170, (void *)s_Txt_NameEntry_Update_IT_172, (void *)s_Txt_NameEntry_Update_IT_172,
    (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_IT_174, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
    (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0, (void *)s_Txt_NameEntry_Update_0,
};
u32 s_Txt_NameEntry_Construct_FR_8[] = {
    0x00000000,
};
void *s_StateMachine_PostMenu4_1[] = {
    (void *)0xffff0000, (void *)0x2, (void *)s_Txt_StateMachine_PostMenu4_1_2_0,
    (void *)s_Txt_StateMachine_PostMenu4_1_2_1, (void *)s_Txt_StateMachine_PostMenu4_1_2_2, (void *)s_Txt_StateMachine_PostMenu4_1_2_3,
    (void *)s_Txt_StateMachine_PostMenu4_1_2_2, (void *)s_Txt_StateMachine_PostMenu4_1_2_5, (void *)s_Txt_StateMachine_PostMenu4_1_2_6,
    (void *)s_Txt_StateMachine_PostMenu4_1_2_7, (void *)s_Txt_StateMachine_PostMenu4_1_2_8, (void *)s_Txt_StateMachine_PostMenu4_1_2_9,
    (void *)s_Txt_StateMachine_PostMenu4_1_2_10, (void *)s_Txt_StateMachine_PostMenu4_1_2_11, (void *)s_Txt_StateMachine_PostMenu4_1_2_12,
    (void *)s_Txt_StateMachine_PostMenu4_1_2_13, (void *)s_Txt_NameEntry_Construct_0, (void *)data_02177b68,
    NULL, (void *)0x4,
};
char *s_NameEntry_Construct_0[] = {
    s_Txt_NameEntry_Construct_0, s_Txt_NameEntry_Construct_0, s_Txt_NameEntry_Construct_0,
    s_Txt_NameEntry_Construct_0, s_Txt_NameEntry_Construct_0, s_Txt_NameEntry_Construct_0,
                  data_02177b68,               data_02177b68,               data_02177b68,
                  data_02177b68,               data_02177b68,               data_02177b68,
                           NULL,                        NULL,
};
void *vtbl_NameEntry[] = {
    (void *)NameEntry_Dtor, (void *)NameEntry_DeletingDtor, (void *)NameEntry_Update,
    (void *)NameEntry_Draw, (void *)State_DefaultDrawMain, (void *)NameEntry_Load,
    (void *)NameEntry_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)HeapArrayU16_Dtor, (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv,
    (void *)_ZNK9HeapArrayItE5BeginEv, (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv,
    (void *)_ZNK9HeapArrayItE4SizeEv, (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi,
    (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_NameEntry_Update_IT_140[] = "!";
char s_Txt_NameEntry_Update_IT_46[] = "L";
char s_Txt_NameEntry_Update_IT_22[] = "F";
char s_Txt_NameEntry_Update_IT_144[] = "0";
char s_Txt_NameEntry_Update_IT_18[] = "d";
char s_Txt_NameEntry_Update_IT_102[] = "v";
char s_Txt_NameEntry_Update_IT_48[] = "M";
char s_Txt_NameEntry_Update_IT_62[] = "n";
char s_Txt_NameEntry_Update_IT_58[] = "l";
char s_Txt_NameEntry_Update_IT_70[] = "R";
char s_Txt_NameEntry_Update_IT_42[] = "j";
char s_Txt_NameEntry_Update_IT_80[] = "q";
char s_Txt_NameEntry_Update_IT_100[] = "u";
char s_Txt_NameEntry_Update_IT_24[] = "G";
char s_Txt_NameEntry_Update_IT_146[] = "1";
char s_Txt_NameEntry_Update_IT_40[] = "i";
char s_Txt_NameEntry_Update_IT_108[] = "y";
char s_Txt_NameEntry_Update_IT_44[] = "K";
char s_Txt_NameEntry_Update_IT_132[] = ",";
char s_Txt_NameEntry_Update_IT_50[] = "N";
char s_Txt_NameEntry_Update_IT_66[] = "P";
char s_Txt_NameEntry_Update_IT_166[] = "5";
char s_Txt_NameEntry_Update_IT_136[] = "-";
char s_Txt_NameEntry_Update_IT_28[] = "I";
char s_Txt_NameEntry_Update_IT_74[] = "T";
char s_Txt_NameEntry_Update_IT_78[] = "p";
char s_Txt_NameEntry_Update_IT_36[] = "g";
char s_Txt_NameEntry_Update_IT_38[] = "h";
char s_Txt_NameEntry_Update_IT_52[] = "O";
char s_Txt_NameEntry_Update_IT_148[] = "2";
char s_Txt_NameEntry_Update_IT_90[] = "V";
char s_Txt_NameEntry_Update_IT_88[] = "U";
char s_Txt_NameEntry_Update_IT_86[] = "t";
char s_Txt_NameEntry_Update_IT_84[] = "s";
char s_Txt_NameEntry_Update_IT_82[] = "r";
char s_Txt_NameEntry_Update_IT_94[] = "X";
char s_Txt_NameEntry_Update_1_IT_124[] = "\xc8";
char s_Txt_NameEntry_Update_IT_138[] = "?";
char s_Txt_NameEntry_Update_1_IT_126[] = "\xd4";
char s_Txt_NameEntry_Update_IT_172[] = "8";
char s_Txt_NameEntry_Update_IT_106[] = "x";
char s_Txt_NameEntry_Update_IT_168[] = "6";
char s_Txt_NameEntry_Update_IT_110[] = "Z";
char s_Txt_NameEntry_Update_IT_60[] = "m";
char s_Txt_NameEntry_Update_IT_122[] = "z";
char s_Txt_NameEntry_Update_IT_134[] = ".";
char s_Txt_NameEntry_Update_IT_170[] = "7";
char s_Txt_NameEntry_Update_IT_30[] = "J";
char s_Txt_NameEntry_Update_IT_56[] = "k";
char s_Txt_NameEntry_Update_1_IT_112[] = "\xb2";
char s_Txt_NameEntry_Update_IT_68[] = "Q";
char s_Txt_NameEntry_Update_IT_64[] = "o";
char s_Txt_NameEntry_Update_IT_104[] = "w";
char s_Txt_NameEntry_Update_IT_34[] = "f";
char s_Txt_NameEntry_Update_IT_72[] = "S";
char s_Txt_NameEntry_Construct_0[] = "_";
char s_Txt_NameEntry_Update_IT_174[] = "9";
char s_Txt_NameEntry_Update_1_IT_128[] = "\xd3";
char s_Txt_NameEntry_Update_IT_152[] = "4";
char s_Txt_NameEntry_Update_IT_150[] = "3";
char s_Txt_NameEntry_Update_IT_20[] = "e";
char s_Txt_NameEntry_Update_IT_96[] = "Y";
char s_Txt_NameEntry_Update_IT_26[] = "H";
char s_Txt_NameEntry_Update_IT_92[] = "W";
char s_Txt_NameEntry_Update_IT_16[] = "c";
char s_Txt_NameEntry_Update_IT_14[] = "b";
char s_Txt_NameEntry_Update_IT_12[] = "a";
char s_Txt_NameEntry_Update_0[] = " ";
char s_Txt_NameEntry_Update_IT_8[] = "E";
char s_Txt_NameEntry_Update_IT_6[] = "D";
char s_Txt_NameEntry_Update_IT_4[] = "C";
char s_Txt_NameEntry_Update_IT_2[] = "B";
char s_Txt_NameEntry_Update_IT_0[] = "A";
char data_02177b68[] = "\x81Q";
char s_Txt_StateMachine_PostMenu4_1_2_11[] = "\"?";
char s_Txt_StateMachine_PostMenu4_1_2_0[] = "      ";
char s_Txt_StateMachine_PostMenu4_1_2_9[] = "\" O.K.?";
char s_Txt_StateMachine_PostMenu4_1_2_12[] = "\" okay?";
char s_Txt_StateMachine_PostMenu4_1_2_10[] = "\" va bene?";
char s_Txt_StateMachine_PostMenu4_1_2_1[] = "\x81@\x81@\x81@\x81@\x81@\x81@";
char s_Txt_NameEntry_Construct_FR_5[] = "Z           z";
char s_Txt_StateMachine_PostMenu4_1_2_13[] = "\x81v\x82\xc5\x82\xa2\x82\xa2\x82\xc5\x82\xb7\x82\xa9\x81H";
char s_Txt_StateMachine_PostMenu4_1_2_8[] = "\", c'est correct ?";
char s_Txt_NameEntry_Construct_ES_5[] = "Z \xb2         z \xc8 \xd4 \xd3";
char s_Txt_NameEntry_Construct_FR_0[] = "A B C D E   a b c d e";
char s_Txt_NameEntry_Construct_FR_1[] = "F G H I J   f g h i j";
char s_Txt_NameEntry_Construct_FR_2[] = "K L M N O   k l m n o";
char s_Txt_NameEntry_Construct_FR_3[] = "P Q R S T   p q r s t";
char s_Txt_NameEntry_Construct_FR_4[] = "U V W X Y   u v w x y";
char s_Txt_NameEntry_Construct_FR_6[] = ", . - ? !   0 1 2 3 4";
char s_Txt_NameEntry_Construct_FR_7[] = "            5 6 7 8 9";
char s_Txt_StateMachine_PostMenu4_1_2_2[] = "\"                            ";
char s_Txt_StateMachine_PostMenu4_1_2_3[] = "Ist der Name \"               ";
char s_Txt_StateMachine_PostMenu4_1_2_5[] = "\xd3" "Est\xbd bien \"                 ";
char s_Txt_StateMachine_PostMenu4_1_2_6[] = "Is \"                         ";
char s_Txt_StateMachine_PostMenu4_1_2_7[] = "\x81u\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@\x81@";
char s_Fmt_NameEntry_Construct_0[] = "%s";
char s_Txt_NameEntry_Update_1[] = "";
char s_Txt_NameEntry_Update_EN[] = "No";
char s_Txt_NameEntry_Update_1_EN[] = "Yes";
char s_Txt_NameEntry_Update_FR[] = "Non";
char s_Txt_NameEntry_Update_1_FR[] = "Oui";
char s_Txt_NameEntry_Update_DE[] = "Nein";
char s_Txt_NameEntry_Update_1_DE[] = "Ja";
char s_Txt_NameEntry_Update_IT[] = "S\xc4";
char s_Txt_NameEntry_Update_ES[] = "No.";
char s_Txt_NameEntry_Update_1_ES[] = "S\xc5.";
char s_Txt_NameEntry_Update_2_ES[] = "\x82\xa2\x82\xa2\x82\xa6";
char s_Txt_NameEntry_Update_3_ES[] = "\x82\xcd\x82\xa2";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
