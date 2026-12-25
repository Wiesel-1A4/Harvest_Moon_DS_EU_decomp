// Harvest Sprite hiring screen (1 / 3 / 7 days; SpriteHelpers.h).

#include "game/SpriteHelpers.h"
#include "game/GameData.h"
#include "game/PhoneMenu.h"

/* Hiring option tables (.rodata of this file, one per language, 6 entries). */
struct SpriteDaysEntry {
    const char *name;  /* 0x0 */
    u8 unk4[6];        /* 0x4 */
    u16 days;          /* 0xA: days hired (1, 3, 7), 0 for the other options; the cost is days * team price */
    u8 unkC[4];        /* 0xC */
};

extern "C" {

extern char s_SpriteDaysScreen_Destroy_0[];
extern WindowMode4Data s_StateMachine_PostMenu4_0;
extern const SpriteDaysEntry s_SpriteHireDaysOptions_ES[];
extern const SpriteDaysEntry s_SpriteHireDaysOptions_IT[];
extern const SpriteDaysEntry s_SpriteHireDaysOptions_FR[];
extern const SpriteDaysEntry s_SpriteHireDaysOptions_DE[];
extern const SpriteDaysEntry s_SpriteHireDaysOptions_EN[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern const u32 s_HSprite_DaysScreenInit_0;
extern const u32 g_VramFreeOffset;
extern char s_HSprite_DaysScreenInit_1[];
extern char s_Txt_HSprite_DaysScreenUpdate_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_1_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_2_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_1_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_1_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_2_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_3_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_3_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_4_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_4_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_1_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_2_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_3_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_2_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_3_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_4_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_4_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_1_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_2_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_3_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_4_IT[];
extern char s_Txt_HSprite_DaysScreenInit_EN[];
extern char s_Txt_HSprite_DaysScreenInit_FR[];
extern char s_Txt_HSprite_DaysScreenInit_DE[];
extern char s_Txt_HSprite_DaysScreenInit_IT[];
extern char s_Txt_HSprite_DaysScreenInit_ES[];
extern char s_Fmt_SpriteDaysScreen_Destroy_0[];
extern char s_Txt_HSprite_DaysScreenUpdate_5_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_5_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_5_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_5_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_5_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_6_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_6_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_6_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_6_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_6_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_7_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_8_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_9_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_10_EN[];
extern char s_Txt_HSprite_DaysScreenUpdate_7_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_8_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_9_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_10_FR[];
extern char s_Txt_HSprite_DaysScreenUpdate_7_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_8_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_9_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_10_DE[];
extern char s_Txt_HSprite_DaysScreenUpdate_7_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_8_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_9_IT[];
extern char s_Txt_HSprite_DaysScreenUpdate_7_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_8_ES[];
extern char s_Txt_HSprite_DaysScreenUpdate_9_ES[];
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self);
int TalkScreenMain_Update(TalkScreenState *self, PhoneMenuScene *scene);
void TalkScreenMain_DrawMain(TalkScreenState *self);
void TalkScreenMain_VBlank(TalkScreenState *self);
void TalkScreenMain_PostVBlank(TalkScreenState *self, int arg);
int BottomWindow_GetMode(void *self);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_Construct(TextRenderer *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextWindow_Construct(TextWindow *self, int a1);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void TextWindow_Update(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
void SpriteWork_ClearPickedMaps(SpriteDaysScreen *self);
void Fade_Start(int a0, int a1, int a2);
void SpriteWork_HireTeam(void *self, s8 team, s8 days, BOOL a3);
int SpriteWork_GetTeamPrice(void *self, s8 team);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
int strcmp(const char *a, const char *b);
extern GameData *g_GameData;

/* Inline destructor body. */
static inline void SpriteDaysScreen_Destroy(SpriteDaysScreen *self) {
    SPRITE_TEXT_DESTROY(self);
    self->res2520.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* Views of the callees as this constructor calls them ([SH2] block split). */
namespace dyview {
extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
extern "C" TextRenderer *TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
}

/* The icon at 0x25CC (header: u8 unk25CC[0x1C], should be IconSpriteView). */
#define DAYS_ICON(self) (*(IconSpriteView *)(self)->unk25CC)
/* Window screen entry (x, 1) = v, the width read from the member directly. */
#define DAYS_SET(self, x, v)                                                    \
    do {                                                                        \
        int w_ = (self)->window.screen.width;                                   \
        (((u16 *)(self)->window.screen.Buf()->Data()) + w_)[x] = (v);           \
    } while (0)
#define REG_BG0CNT (*(vu16 *)0x04000008)

/* One language's option list: names at column 3, the price of options 0..2 at column 0x18. */
#define DAYS_LIST(off, tbl)                                                                      \
    do {                                                                                         \
        row = 2;                                                                                 \
        n = 0;                                                                                   \
        if (*(const char *const *)(s_SpriteDaysScreen_Destroy_0 + (off)) != 0) {                                \
            do {                                                                                 \
                dyview::TextRenderer_Print(&self->text, &self->window, 3, row, tbl[n].name);     \
                if (n < 3) {                                                                     \
                    dyview::TextRenderer_Print(&self->text, &self->window, 0x18, row, s_Fmt_SpriteDaysScreen_Destroy_0, \
                        tbl[n].days * SpriteWork_GetTeamPrice((void *)(self->prevState + 0x3314), self->value)); \
                }                                                                                \
                n++;                                                                             \
                row += 4;                                                                        \
            } while (tbl[n].name != 0);                                                          \
        }                                                                                        \
    } while (0)

// 0x02063d58
SpriteDaysScreen *HSprite_DaysScreenInit(SpriteDaysScreen *self, StateMachine *owner, int prevState, int value) {
    TalkArg arg;
    int j;
    u8 col;
    int i;
    u8 n;
    u8 row;

    arg.unk0 = 1;
    arg.sub = TalkArgSub(0xa7, -1, 0xa7, -1, 0, 0, 0x29);
    TalkScreenMain_Construct(self, owner, 0x51, &arg, 7);
    self->vtable = s_HSprite_DaysScreenInit_1;
    self->prevState = prevState;
    self->value = value;
    self->unk2516 = 0;
    ConsObj_Construct(&self->res2520);
    UI_BUTTON_CONSTRUCT(b, self->button252C, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    self->done = 0;
    {
        UiButton *b2 = &self->button2570;
        dyview::UiButtonSprite_ConstructAt(b2, 0, 0, 0, 0, 0);
        b2->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b2->touch.x = -16;
        b2->touch.y = -4;
        b2->touch.w = 16;
        b2->touch.h = 16;
        b2->touch.state = 0;
        *(void **)b2 = (_ZTV12UiButtonBase + 0x8);
        b2->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    UiIconSprite_Construct(&DAYS_ICON(self));
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->text, 1);
    self->cursor.unkC = self->prevState;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x48);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0, 0);
    ConsBg_Load(0x17, (void *)((*(u32 *)&g_VramFreeOffset & ~0x1f) + 0x6018000), 0, s_HSprite_DaysScreenInit_0 >> 5, 1);
    TextRenderer_SetArea0Chr(&self->text, (g_GameData->language != 0 ? 0x74 : 0x57) + (g_VramFreeOffset >> 5));
    TextRenderer_UseArea0(&self->text);
    Icon_LoadGraphic(&DAYS_ICON(self), 0x33, 0, 0x20, 0, 1);
    DAYS_ICON(self).pos.x = 0x1800;
    DAYS_ICON(self).pos.y = 0x800;
    DAYS_ICON(self).pos.unkC = 1;
    UiPos_SetVisible((UiPos *)&self->unk25CC[4], 1);
    if (g_GameData->language == 1) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_DaysScreenInit_EN, g_GameData->medals);
    } else if (g_GameData->language == 2) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_DaysScreenInit_FR, g_GameData->medals);
    } else if (g_GameData->language == 3) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_DaysScreenInit_DE, g_GameData->medals);
    } else if (g_GameData->language == 4) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_DaysScreenInit_IT, g_GameData->medals);
    } else if (g_GameData->language == 5) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_DaysScreenInit_ES, g_GameData->medals);
    }
    TextRenderer_SetArea1Chr(&self->text, (g_GameData->language != 0 ? 0x74 : 0x57) + (g_VramFreeOffset >> 5));
    TextRenderer_UseArea1(&self->text);
    col = 3;
    if (g_GameData->language != 0) {
        for (i = 0; i < 9; i++) {
            DAYS_SET(self, col, (g_VramFreeOffset >> 5) + 0x5e + i);
            col++;
        }
        col = 0x13;
        for (j = 0; j < 13; j++) {
            DAYS_SET(self, col, (g_VramFreeOffset >> 5) + 0x67 + j);
            col++;
        }
    }
    if (g_GameData->language == 1) {
        DAYS_LIST(0x274, s_SpriteHireDaysOptions_EN);
    } else if (g_GameData->language == 2) {
        DAYS_LIST(0x1b4, s_SpriteHireDaysOptions_FR);
    } else if (g_GameData->language == 3) {
        DAYS_LIST(0x214, s_SpriteHireDaysOptions_DE);
    } else if (g_GameData->language == 4) {
        DAYS_LIST(0x154, s_SpriteHireDaysOptions_IT);
    } else if (g_GameData->language == 5) {
        DAYS_LIST(0xf4, s_SpriteHireDaysOptions_ES);
    }
    ListCursor_Init(&self->cursor, &self->button2570, 2, 7, n);
    self->cursor.step = 4;
    Fade_Start(1, 1, 1);
    return self;
}

// 0x02064698
SpriteDaysScreen *HSprite_DaysScreenDestroy(SpriteDaysScreen *self) {
    SpriteDaysScreen_Destroy(self);
    return self;
}

// 0x0206473c
SpriteDaysScreen *HSprite_DaysScreenDelete(SpriteDaysScreen *self) {
    SpriteDaysScreen_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * Draft of HSprite_DaysScreenUpdate (SpriteDaysScreen Update), 91.1% (fmatch): control flow, stack slots,
 * literal pools and the state messages match; two differences remain:
 *  - callee-saved registers: `GameData *const gd` [M9] gives the ROM's scene r4 / self r5;
 *    left is a rotation sel r4 / gd r6 / name r7 where the ROM has sel r7 / gd r4 / name r6
 *    (with one block-shared `name` sel r7 / name r6 come right but self/scene swap, 78.3%).
 *    Declaration order/scope of sel/gd/name (all 24 orders), int/const sel, an index copy, a
 *    shared gd, a TalkScreenState* parameter, const parameters, a member function, early returns
 *    and the condition forms do not change it; an inline instead of the HIRE_OPTION macro stops
 *    the inlining of the menu message (frame changes);
 *  - message 10 (StateMenu4Msg): after the template block copy the ROM loads t1, t3, t2, d.unk4
 *    and then the vptr (r3, r2, r0, r1, r2); every fill order / vptr position tried loads the
 *    vptr before t2 or t3 (same problem as the NameEntry_Update draft in unk_020191c8.cpp).
 */

// 0x020647e8
/* Message 10: opens a WindowMode4 menu (template with three texts, as in unk_0205457c.cpp). */
struct StateMenu4Msg {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
    u8 pad24[4];

    StateMenu4Msg(const WindowMode4Data &tmpl, const char *t1, const char *t2, const char *t3) {
        WindowMode4Data d = tmpl;
        u32 x3 = (u32)t3;
        d.unk8.w[0] = (u32)t2;
        d.unk0 = (u32)t1;
        vtable = vtbl_StateMsg;
        type = 10;
        d.unk8.w[1] = x3;
        d.unk8.w[1] = (int)x3;
        d.unk18 = 0;
        unk0 = d.unk0;
        unk4 = d.unk4;
        unk8 = d.unk8;
        unk18 = d.unk18;
    }
};

inline int StateMachine_PostMenu4(StateMachine *sm, const WindowMode4Data &tmpl, const char *t1,
                                  const char *t2, const char *t3) {
    StateMenu4Msg msg(tmpl, t1, t2, t3);
    return StateMachine_Message(sm, (StateMsg *)&msg);
}

/* Message 8 with a constant text through a local (text loaded before the vptr, see
   StateMachine_PostText; one inline level shallower, like the direct posts here). */
#define POST_TEXT(sm, t, a, b, c)                    \
    do {                                             \
        u32 text = (u32)(t);                         \
        StateMachine_Post(sm, 8, text, a, b, c);     \
    } while (0)

/* One language of the option handling: options a/b/c hire for 1/3/7 days (cost tbl[sel].days
   per day, from GameData::medals; menu message 10 with t1..t3, `fail` when too expensive),
   option d leaves to the team/map screen, option e cancels with text et. */
#define HIRE_OPTION(tbl, a, b, c, t1, t2, t3, fail, d, e, et)                                     \
    do {                                                                                          \
        if (strcmp(tbl[sel].name, a) == 0 || strcmp(tbl[sel].name, b) == 0 || strcmp(tbl[sel].name, c) == 0) {               \
            if (tbl[sel].days * SpriteWork_GetTeamPrice((void *)(self->prevState + 0x3314), self->value) <= \
                gd->medals) {                                                                     \
                StateMachine_PostMenu4(self->owner, s_StateMachine_PostMenu4_0, t1, t2, t3);                   \
                if (strcmp(tbl[sel].name, a) == 0) {                                                       \
                    self->days = 1;                                                               \
                } else if (strcmp(tbl[sel].name, b) == 0) {                                                \
                    self->days = 3;                                                               \
                } else if (strcmp(tbl[sel].name, c) == 0) {                                                \
                    self->days = 7;                                                               \
                }                                                                                 \
            } else {                                                                              \
                POST_TEXT(self->owner, fail, 2, 1, 1);                                            \
                self->cursor.selected = -1;                                                       \
            }                                                                                     \
            return 1;                                                                             \
        }                                                                                         \
        if (strcmp(tbl[sel].name, d) == 0) {                                                               \
            if (self->value == 2 || self->value == 0) {                                           \
                self->nextState = 0x4f;                                                           \
            } else {                                                                              \
                self->nextState = 0x50;                                                           \
            }                                                                                     \
            self->unk2516 = 1;                                                                    \
            SpriteWork_ClearPickedMaps(self);                                                                  \
            return 1;                                                                             \
        }                                                                                         \
        if (strcmp(tbl[sel].name, e) == 0) {                                                               \
            self->unk2516 = 1;                                                                    \
            self->nextState = 1;                                                                  \
            POST_TEXT(self->owner, et, 2, 1, 1);                                                  \
            SpriteWork_ClearPickedMaps(self);                                                                  \
            return 1;                                                                             \
        }                                                                                         \
    } while (0)

int HSprite_DaysScreenUpdate(SpriteDaysScreen *self, PhoneMenuScene *scene) {
    s8 sel;
    GameData *gd;
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    TextWindow_Update(&self->window, 1);
    if (self->unk2516 != 0 && !ScriptRunner_IsRunning(&scene->runner)) {
        self->done = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        return 1;
    }
    sel = self->cursor.selected;
    if (StateMachine_Post(self->owner, 2) == 0) {
        if (g_GameData->language == 1) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_5_EN, 2, 1, 1);
        } else if (g_GameData->language == 2) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_5_FR, 2, 1, 1);
        } else if (g_GameData->language == 3) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_5_DE, 2, 1, 1);
        } else if (g_GameData->language == 4) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_5_IT, 2, 1, 1);
        } else if (g_GameData->language == 5) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_5_ES, 2, 1, 1);
        }
        self->unk2516 = 1;
        self->nextState = 1;
        SpriteWork_HireTeam((void *)(self->prevState + 0x3314), self->value, self->days,
                      ((s8 *)g_GameData->unk5A34)[2] == -1);
        self->cursor.selected = -1;
        return 1;
    }
    StateMachine_Post(self->owner, 1);
    self->cursor.selected = -1;
    if (ListCursor_Update(&self->cursor, &self->window, 1) == -1) {
        int one = 1;
        self->unk2516 = one;
        self->nextState = one;
        if (g_GameData->language == 1) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_6_EN, 2, one, one);
        } else if (g_GameData->language == 2) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_6_FR, 2, one, one);
        } else if (g_GameData->language == 3) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_6_DE, 2, one, one);
        } else if (g_GameData->language == 4) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_6_IT, 2, one, one);
        } else if (g_GameData->language == 5) {
            POST_TEXT(self->owner, s_Txt_HSprite_DaysScreenUpdate_6_ES, 2, one, one);
        }
        SpriteWork_ClearPickedMaps(self);
        return 1;
    }
    if (sel != -1 && (u32)(BottomWindow_GetMode(self->unkC) - 2) > 2) {
        gd = g_GameData;
        if (gd->language == 1) {
            HIRE_OPTION(s_SpriteHireDaysOptions_EN, s_Txt_HSprite_DaysScreenUpdate_2_EN, s_Txt_HSprite_DaysScreenUpdate_3_EN, s_Txt_HSprite_DaysScreenUpdate_4_EN, s_Txt_HSprite_DaysScreenUpdate_9_EN,
                        s_Txt_HSprite_DaysScreenUpdate_8_EN, s_Txt_HSprite_DaysScreenUpdate_7_EN, s_Txt_HSprite_DaysScreenUpdate_10_EN, s_Txt_HSprite_DaysScreenUpdate_EN, s_Txt_HSprite_DaysScreenUpdate_1_EN,
                        s_Txt_HSprite_DaysScreenUpdate_6_EN);
        } else if (gd->language == 2) {
            HIRE_OPTION(s_SpriteHireDaysOptions_FR, s_Txt_HSprite_DaysScreenUpdate_FR, s_Txt_HSprite_DaysScreenUpdate_2_FR, s_Txt_HSprite_DaysScreenUpdate_3_FR, s_Txt_HSprite_DaysScreenUpdate_9_FR,
                        s_Txt_HSprite_DaysScreenUpdate_8_FR, s_Txt_HSprite_DaysScreenUpdate_7_FR, s_Txt_HSprite_DaysScreenUpdate_10_FR, s_Txt_HSprite_DaysScreenUpdate_1_FR, s_Txt_HSprite_DaysScreenUpdate_4_FR,
                        s_Txt_HSprite_DaysScreenUpdate_6_FR);
        } else if (gd->language == 3) {
            HIRE_OPTION(s_SpriteHireDaysOptions_DE, s_Txt_HSprite_DaysScreenUpdate_DE, s_Txt_HSprite_DaysScreenUpdate_3_DE, s_Txt_HSprite_DaysScreenUpdate_2_DE, s_Txt_HSprite_DaysScreenUpdate_9_DE,
                        s_Txt_HSprite_DaysScreenUpdate_8_DE, s_Txt_HSprite_DaysScreenUpdate_7_DE, s_Txt_HSprite_DaysScreenUpdate_10_DE, s_Txt_HSprite_DaysScreenUpdate_1_DE, s_Txt_HSprite_DaysScreenUpdate_4_DE,
                        s_Txt_HSprite_DaysScreenUpdate_6_DE);
        } else if (gd->language == 4) {
            HIRE_OPTION(s_SpriteHireDaysOptions_IT, s_Txt_HSprite_DaysScreenUpdate_2_IT, s_Txt_HSprite_DaysScreenUpdate_3_IT, s_Txt_HSprite_DaysScreenUpdate_4_IT, s_Txt_HSprite_DaysScreenUpdate_8_IT,
                        s_Txt_HSprite_DaysScreenUpdate_7_IT, s_Txt_HSprite_DaysScreenUpdate_7_EN, s_Txt_HSprite_DaysScreenUpdate_9_IT, s_Txt_HSprite_DaysScreenUpdate_1_IT, s_Txt_HSprite_DaysScreenUpdate_IT,
                        s_Txt_HSprite_DaysScreenUpdate_6_IT);
        } else if (gd->language == 5) {
            HIRE_OPTION(s_SpriteHireDaysOptions_ES, s_Txt_HSprite_DaysScreenUpdate_ES, s_Txt_HSprite_DaysScreenUpdate_2_ES, s_Txt_HSprite_DaysScreenUpdate_3_ES, s_Txt_HSprite_DaysScreenUpdate_8_ES,
                        s_Txt_HSprite_DaysScreenUpdate_7_ES, s_Txt_HSprite_DaysScreenUpdate_7_EN, s_Txt_HSprite_DaysScreenUpdate_9_ES, s_Txt_HSprite_DaysScreenUpdate_4_ES, s_Txt_HSprite_DaysScreenUpdate_1_ES,
                        s_Txt_HSprite_DaysScreenUpdate_6_ES);
        }
    }
    return 0;
}

// 0x02065e1c
void SpriteDaysScreen_DrawMain(SpriteDaysScreen *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->cursor, &self->button2570);
}

// 0x02065e40
void SpriteDaysScreen_VBlank(SpriteDaysScreen *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

// 0x02065e5c
void SpriteDaysScreen_PostVBlank(SpriteDaysScreen *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->done) {
        StateArg sa;
        sa.sub.unk0 = self->value;
        sa.unk0 = 3;
        StateMachine_ChangeState(self->owner, self->nextState, &sa, 0);
        return;
    }
    TalkScreenMain_PostVBlank(self, arg);
}

// 0x02065ed4
void SpriteWork_ClearPickedMaps(SpriteDaysScreen *self) {
    u8 i;
    if ((s8)g_GameData->unk5A34[2] == -1) {
        for (i = 0; i < 7; i++) {
            ((s8 *)g_GameData->unk5A34)[5 + i] = -1;
        }
    } else {
        for (i = 0; i < 7; i++) {
            ((s8 *)g_GameData->unk5A34)[0xe + i] = -1;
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
void HSprite_DaysScreenDestroy(void);
void HSprite_DaysScreenDelete(void);
void HSprite_DaysScreenUpdate(void);
void TalkScreenMain_Draw(void);
void SpriteDaysScreen_DrawMain(void);
void SpriteDaysScreen_VBlank(void);
void SpriteDaysScreen_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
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
#pragma explicit_zero_data on
extern const u32 s_SpriteDaysScreen_Destroy_0[] = {
    0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern const u32 s_StateMachine_PostMenu4_0[] = {
    0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
/* Options of the hiring screen per language: three periods, then Back and Quit; a NULL name ends the list. */
extern const SpriteDaysEntry s_SpriteHireDaysOptions_ES[] = {
    { s_Txt_HSprite_DaysScreenUpdate_ES,   { 255, 255, 255, 255, 0, 0 }, 1, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_2_ES, { 255, 255, 255, 255, 0, 0 }, 3, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_3_ES, { 255, 255, 255, 255, 0, 0 }, 7, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_4_ES, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_1_ES, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { NULL,                                { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
};
extern const SpriteDaysEntry s_SpriteHireDaysOptions_IT[] = {
    { s_Txt_HSprite_DaysScreenUpdate_2_IT, { 255, 255, 255, 255, 0, 0 }, 1, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_3_IT, { 255, 255, 255, 255, 0, 0 }, 3, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_4_IT, { 255, 255, 255, 255, 0, 0 }, 7, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_1_IT, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_IT,   { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { NULL,                                { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
};
extern const SpriteDaysEntry s_SpriteHireDaysOptions_FR[] = {
    { s_Txt_HSprite_DaysScreenUpdate_FR,   { 255, 255, 255, 255, 0, 0 }, 1, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_2_FR, { 255, 255, 255, 255, 0, 0 }, 3, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_3_FR, { 255, 255, 255, 255, 0, 0 }, 7, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_1_FR, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_4_FR, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { NULL,                                { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
};
extern const SpriteDaysEntry s_SpriteHireDaysOptions_DE[] = {
    { s_Txt_HSprite_DaysScreenUpdate_DE,   { 255, 255, 255, 255, 0, 0 }, 1, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_3_DE, { 255, 255, 255, 255, 0, 0 }, 3, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_2_DE, { 255, 255, 255, 255, 0, 0 }, 7, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_1_DE, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_4_DE, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { NULL,                                { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
};
extern const SpriteDaysEntry s_SpriteHireDaysOptions_EN[] = {
    { s_Txt_HSprite_DaysScreenUpdate_2_EN, { 255, 255, 255, 255, 0, 0 }, 1, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_3_EN, { 255, 255, 255, 255, 0, 0 }, 3, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_4_EN, { 255, 255, 255, 255, 0, 0 }, 7, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_EN,   { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { s_Txt_HSprite_DaysScreenUpdate_1_EN, { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
    { NULL,                                { 255, 255, 255, 255, 0, 0 }, 0, { 255, 255, 255, 255 } },
};
extern const u32 data_0214df3c[] = {
    0, 4, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0,
};
u32 data_02185758[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *s_HSprite_DaysScreenInit_1[] = {
    (void *)HSprite_DaysScreenDestroy, (void *)HSprite_DaysScreenDelete, (void *)HSprite_DaysScreenUpdate,
    (void *)TalkScreenMain_Draw, (void *)SpriteDaysScreen_DrawMain, (void *)SpriteDaysScreen_VBlank,
    (void *)SpriteDaysScreen_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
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
char s_Txt_HSprite_DaysScreenUpdate_EN[] = "Back";
char s_Txt_HSprite_DaysScreenUpdate_1_EN[] = "Quit";
char s_Txt_HSprite_DaysScreenUpdate_IT[] = "Esci";
char s_Txt_HSprite_DaysScreenUpdate_ES[] = "1 d\xc5" "a";
char s_Txt_HSprite_DaysScreenUpdate_2_EN[] = "1 Day";
char s_Txt_HSprite_DaysScreenUpdate_DE[] = "1 Tag";
char s_Txt_HSprite_DaysScreenUpdate_1_ES[] = "Salir";
char s_Txt_HSprite_DaysScreenUpdate_FR[] = "1 jour";
char s_Txt_HSprite_DaysScreenUpdate_1_FR[] = "Retour";
char s_Txt_HSprite_DaysScreenUpdate_2_ES[] = "3 d\xc5" "as";
char s_Txt_HSprite_DaysScreenUpdate_3_ES[] = "7 d\xc5" "as";
char s_Txt_HSprite_DaysScreenUpdate_3_EN[] = "3 Days";
char s_Txt_HSprite_DaysScreenUpdate_4_EN[] = "7 Days";
char s_Txt_HSprite_DaysScreenUpdate_4_ES[] = "Volver";
char s_Txt_HSprite_DaysScreenUpdate_1_DE[] = "Zur\xd0" "ck";
char s_Txt_HSprite_DaysScreenUpdate_2_DE[] = "7 Tage";
char s_Txt_HSprite_DaysScreenUpdate_3_DE[] = "3 Tage";
char s_Txt_HSprite_DaysScreenUpdate_2_FR[] = "3 jours";
char s_Txt_HSprite_DaysScreenUpdate_3_FR[] = "7 jours";
char s_Txt_HSprite_DaysScreenUpdate_4_FR[] = "Quitter";
char s_Txt_HSprite_DaysScreenUpdate_4_DE[] = "Beenden";
char s_Txt_HSprite_DaysScreenUpdate_1_IT[] = "Indietro";
char s_Txt_HSprite_DaysScreenUpdate_2_IT[] = "1 giorno";
char s_Txt_HSprite_DaysScreenUpdate_3_IT[] = "3 giorni";
char s_Txt_HSprite_DaysScreenUpdate_4_IT[] = "7 giorni";
char s_Txt_HSprite_DaysScreenInit_EN[] = "Medal %10d";
char s_Txt_HSprite_DaysScreenInit_FR[] = "M\xc2" "daille(s) %10d";
char s_Txt_HSprite_DaysScreenInit_DE[] = "Medaillen %10d";
char s_Txt_HSprite_DaysScreenInit_IT[] = "Medaglie %10d";
char s_Txt_HSprite_DaysScreenInit_ES[] = "Medalla %10d";
char s_Fmt_SpriteDaysScreen_Destroy_0[] = "%4d";
char s_Txt_HSprite_DaysScreenUpdate_5_EN[] = "Okay\x81\x99\nThanks for your business!\x05";
char s_Txt_HSprite_DaysScreenUpdate_5_FR[] = "OK ! \x81\x99\nMerci de ta visite !\x05";
char s_Txt_HSprite_DaysScreenUpdate_5_DE[] = "Okay. \x81\x99\nDanke f\xd0r das Gesch\xbf" "ft!\x05";
char s_Txt_HSprite_DaysScreenUpdate_5_IT[] = "Ok.\nGrazie degli acquisti!\x05";
char s_Txt_HSprite_DaysScreenUpdate_5_ES[] = "Vale.\x81\x99\n\xd4Gracias por visitarnos!\x05";
char s_Txt_HSprite_DaysScreenUpdate_6_EN[] = "Come back anytime\x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_6_FR[] = "Reviens quand tu veux. \x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_6_DE[] = "Komm bald mal wieder\nvorbei! \x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_6_IT[] = "Torna quando vuoi.\x05";
char s_Txt_HSprite_DaysScreenUpdate_6_ES[] = "Vuelve cuando quieras.\x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_7_EN[] = "No";
char s_Txt_HSprite_DaysScreenUpdate_8_EN[] = "Yes";
char s_Txt_HSprite_DaysScreenUpdate_9_EN[] = "Are you sure?";
char s_Txt_HSprite_DaysScreenUpdate_10_EN[] = "Not enough medals\x81" "c\nSelect the days again\x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_7_FR[] = "Non";
char s_Txt_HSprite_DaysScreenUpdate_8_FR[] = "Oui";
char s_Txt_HSprite_DaysScreenUpdate_9_FR[] = "Confirmer ?";
char s_Txt_HSprite_DaysScreenUpdate_10_FR[] = "Pas assez de m\xc2" "dailles\x81" "c\nChoisis les jours \xbc\nnouveau. \x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_7_DE[] = "Nein";
char s_Txt_HSprite_DaysScreenUpdate_8_DE[] = "Ja";
char s_Txt_HSprite_DaysScreenUpdate_9_DE[] = "Bist du sicher?";
char s_Txt_HSprite_DaysScreenUpdate_10_DE[] = "Nicht genug Medaillen\x81" "c\nW\xbfhle nochmals die Tage\naus! \x81\x99\x05";
char s_Txt_HSprite_DaysScreenUpdate_7_IT[] = "S\xc4";
char s_Txt_HSprite_DaysScreenUpdate_8_IT[] = "Sei sicuro?";
char s_Txt_HSprite_DaysScreenUpdate_9_IT[] = "Medaglie insufficienti\nSeleziona di nuovo i giorni.\x05";
char s_Txt_HSprite_DaysScreenUpdate_7_ES[] = "S\xc5";
char s_Txt_HSprite_DaysScreenUpdate_8_ES[] = "\xd3" "Est\xbds seguro?";
char s_Txt_HSprite_DaysScreenUpdate_9_ES[] = "No tienes suficientes medallas\nSelecciona los d\xc5" "as otra vez\x81\x99\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
