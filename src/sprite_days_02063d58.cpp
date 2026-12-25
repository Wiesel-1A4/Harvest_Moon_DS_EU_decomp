// Harvest Sprite hiring screen (1 / 3 / 7 days; SpriteHelpers.h).

#include "game/SpriteHelpers.h"
#include "game/GameData.h"
#include "game/PhoneMenu.h"

/* Hiring option tables (.rodata of this file, one per language, 6 entries). */
struct SpriteDaysEntry {
    const char *name;  /* 0x0 */
    u8 unk4[6];        /* 0x4 */
    u16 price;         /* 0xA: medals per sprite and day */
    u8 unkC[4];        /* 0xC */
};

extern "C" {

extern char data_0214dc68[];
extern WindowMode4Data data_0214dca0;
extern const SpriteDaysEntry data_0214dd5c[];
extern char data_0214dd66[];
extern const SpriteDaysEntry data_0214ddbc[];
extern char data_0214ddc6[];
extern const SpriteDaysEntry data_0214de1c[];
extern char data_0214de26[];
extern const SpriteDaysEntry data_0214de7c[];
extern char data_0214de86[];
extern const SpriteDaysEntry data_0214dedc[];
extern char data_0214dee6[];
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern const u32 data_021795a4;
extern const u32 g_VramFreeOffset;
extern char data_02185770[];
extern char data_02185858[];
extern char data_02185860[];
extern char data_02185868[];
extern char data_02185870[];
extern char data_02185878[];
extern char data_02185880[];
extern char data_02185888[];
extern char data_02185890[];
extern char data_02185898[];
extern char data_021858a0[];
extern char data_021858a8[];
extern char data_021858b0[];
extern char data_021858b8[];
extern char data_021858c0[];
extern char data_021858c8[];
extern char data_021858d0[];
extern char data_021858d8[];
extern char data_021858e0[];
extern char data_021858e8[];
extern char data_021858f0[];
extern char data_021858f8[];
extern char data_02185900[];
extern char data_0218590c[];
extern char data_02185918[];
extern char data_02185924[];
extern char data_02185930[];
extern char data_0218593c[];
extern char data_02185950[];
extern char data_02185960[];
extern char data_02185970[];
extern char data_02185980[];
extern char data_02185984[];
extern char data_021859a8[];
extern char data_021859c8[];
extern char data_021859ec[];
extern char data_02185a08[];
extern char data_02185a2c[];
extern char data_02185a44[];
extern char data_02185a60[];
extern char data_02185a84[];
extern char data_02185a98[];
extern char data_02185ab4[];
extern char data_02185ab8[];
extern char data_02185abc[];
extern char data_02185acc[];
extern char data_02185afc[];
extern char data_02185b00[];
extern char data_02185b04[];
extern char data_02185b10[];
extern char data_02185b4c[];
extern char data_02185b54[];
extern char data_02185b58[];
extern char data_02185b68[];
extern char data_02185ba4[];
extern char data_02185ba8[];
extern char data_02185bb4[];
extern char data_02185bec[];
extern char data_02185bf0[];
extern char data_02185c00[];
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
        if (*(const char *const *)(data_0214dc68 + (off)) != 0) {                                \
            do {                                                                                 \
                dyview::TextRenderer_Print(&self->text, &self->window, 3, row, tbl[n].name);     \
                if (n < 3) {                                                                     \
                    dyview::TextRenderer_Print(&self->text, &self->window, 0x18, row, data_02185980, \
                        tbl[n].price * SpriteWork_GetTeamPrice((void *)(self->prevState + 0x3314), self->value)); \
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
    self->vtable = data_02185770;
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
    ConsBg_Load(0x17, (void *)((*(u32 *)&g_VramFreeOffset & ~0x1f) + 0x6018000), 0, data_021795a4 >> 5, 1);
    TextRenderer_SetArea0Chr(&self->text, (g_GameData->language != 0 ? 0x74 : 0x57) + (g_VramFreeOffset >> 5));
    TextRenderer_UseArea0(&self->text);
    Icon_LoadGraphic(&DAYS_ICON(self), 0x33, 0, 0x20, 0, 1);
    DAYS_ICON(self).pos.x = 0x1800;
    DAYS_ICON(self).pos.y = 0x800;
    DAYS_ICON(self).pos.unkC = 1;
    UiPos_SetVisible((UiPos *)&self->unk25CC[4], 1);
    if (g_GameData->language == 1) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, data_02185930, g_GameData->medals);
    } else if (g_GameData->language == 2) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, data_0218593c, g_GameData->medals);
    } else if (g_GameData->language == 3) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, data_02185950, g_GameData->medals);
    } else if (g_GameData->language == 4) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, data_02185960, g_GameData->medals);
    } else if (g_GameData->language == 5) {
        dyview::TextRenderer_Print(&self->text, &self->screen, 6, 1, data_02185970, g_GameData->medals);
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
        DAYS_LIST(0x274, data_0214dedc);
    } else if (g_GameData->language == 2) {
        DAYS_LIST(0x1b4, data_0214de1c);
    } else if (g_GameData->language == 3) {
        DAYS_LIST(0x214, data_0214de7c);
    } else if (g_GameData->language == 4) {
        DAYS_LIST(0x154, data_0214ddbc);
    } else if (g_GameData->language == 5) {
        DAYS_LIST(0xf4, data_0214dd5c);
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

/* One language of the option handling: options a/b/c hire for 1/3/7 days (cost tbl[sel].price
   per day, from GameData::medals; menu message 10 with t1..t3, `fail` when too expensive),
   option d leaves to the team/map screen, option e cancels with text et. */
#define HIRE_OPTION(tbl, a, b, c, t1, t2, t3, fail, d, e, et)                                     \
    do {                                                                                          \
        if (strcmp(tbl[sel].name, a) == 0 || strcmp(tbl[sel].name, b) == 0 || strcmp(tbl[sel].name, c) == 0) {               \
            if (tbl[sel].price * SpriteWork_GetTeamPrice((void *)(self->prevState + 0x3314), self->value) <= \
                gd->medals) {                                                                     \
                StateMachine_PostMenu4(self->owner, data_0214dca0, t1, t2, t3);                   \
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
            POST_TEXT(self->owner, data_02185984, 2, 1, 1);
        } else if (g_GameData->language == 2) {
            POST_TEXT(self->owner, data_021859a8, 2, 1, 1);
        } else if (g_GameData->language == 3) {
            POST_TEXT(self->owner, data_021859c8, 2, 1, 1);
        } else if (g_GameData->language == 4) {
            POST_TEXT(self->owner, data_021859ec, 2, 1, 1);
        } else if (g_GameData->language == 5) {
            POST_TEXT(self->owner, data_02185a08, 2, 1, 1);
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
            POST_TEXT(self->owner, data_02185a2c, 2, one, one);
        } else if (g_GameData->language == 2) {
            POST_TEXT(self->owner, data_02185a44, 2, one, one);
        } else if (g_GameData->language == 3) {
            POST_TEXT(self->owner, data_02185a60, 2, one, one);
        } else if (g_GameData->language == 4) {
            POST_TEXT(self->owner, data_02185a84, 2, one, one);
        } else if (g_GameData->language == 5) {
            POST_TEXT(self->owner, data_02185a98, 2, one, one);
        }
        SpriteWork_ClearPickedMaps(self);
        return 1;
    }
    if (sel != -1 && (u32)(BottomWindow_GetMode(self->unkC) - 2) > 2) {
        gd = g_GameData;
        if (gd->language == 1) {
            HIRE_OPTION(data_0214dedc, data_02185878, data_021858b0, data_021858b8, data_02185abc,
                        data_02185ab8, data_02185ab4, data_02185acc, data_02185858, data_02185860,
                        data_02185a2c);
        } else if (gd->language == 2) {
            HIRE_OPTION(data_0214de1c, data_02185890, data_021858e0, data_021858e8, data_02185b04,
                        data_02185b00, data_02185afc, data_02185b10, data_02185898, data_021858f0,
                        data_02185a44);
        } else if (gd->language == 3) {
            HIRE_OPTION(data_0214de7c, data_02185880, data_021858d8, data_021858d0, data_02185b58,
                        data_02185b54, data_02185b4c, data_02185b68, data_021858c8, data_021858f8,
                        data_02185a60);
        } else if (gd->language == 4) {
            HIRE_OPTION(data_0214ddbc, data_0218590c, data_02185918, data_02185924, data_02185ba8,
                        data_02185ba4, data_02185ab4, data_02185bb4, data_02185900, data_02185868,
                        data_02185a84);
        } else if (gd->language == 5) {
            HIRE_OPTION(data_0214dd5c, data_02185870, data_021858a0, data_021858a8, data_02185bf0,
                        data_02185bec, data_02185ab4, data_02185c00, data_021858c0, data_02185888,
                        data_02185a98);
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
