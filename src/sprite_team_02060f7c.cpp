// Harvest Sprite helper teams screen (SpriteHelpers.h).

#include "game/SpriteHelpers.h"
#include "game/GameData.h"
#include "game/PhoneMenu.h"
#include "game/SpriteWork.h"
#include "game/StateMachine.h"
#include "game/data_table.h"

/* Helper team table (.bss of this file, 7 entries, filled by the constructor). */
struct SpriteTeamEntry {
    const char *name;  /* 0x0 */
    int kind;          /* 0x4 */
    u16 unk8;          /* 0x8 */
    u16 unkA;          /* 0xA */
    int unkC;          /* 0xC */
};

extern "C" {

extern char s_HSprite_TeamScreenInit_0[];
extern SpriteTeamEntry s_SpriteTeamScreen_Destroy_DE[];
extern SpriteTeamEntry s_SpriteTeamScreen_Destroy_ES[];
extern SpriteTeamEntry s_SpriteTeamScreen_Destroy_IT[];
extern SpriteTeamEntry s_SpriteTeamScreen_Destroy_FR[];
extern SpriteTeamEntry s_SpriteTeamScreen_Destroy_EN[];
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
extern char s_HSprite_TeamScreenInit_1[];
extern char s_Txt_HSprite_TeamScreenUpdate_EN[];
extern char s_Txt_HSprite_TeamScreenUpdate_IT[];
extern char s_Txt_HSprite_TeamScreenUpdate_ES[];
extern char s_Txt_HSprite_TeamScreenUpdate_DE[];
extern char s_Txt_HSprite_TeamScreenUpdate_FR[];
extern char s_Txt_HSprite_TeamScreenInit_EN[];
extern char s_Txt_HSprite_TeamScreenInit_FR[];
extern char s_Txt_HSprite_TeamScreenInit_DE[];
extern char s_Txt_HSprite_TeamScreenInit_IT[];
extern char s_Txt_HSprite_TeamScreenInit_ES[];
extern char s_Fmt_HSprite_TeamScreenInit_ES[];
extern char s_Fmt_HSprite_TeamScreenInit_0[];
extern char s_Txt_HSprite_TeamScreenUpdate_1_FR[];
extern char s_Txt_HSprite_TeamScreenUpdate_1_DE[];
extern char s_Txt_HSprite_TeamScreenUpdate_1_IT[];
extern char s_Txt_HSprite_TeamScreenUpdate_1_ES[];
extern char s_Txt_HSprite_TeamScreenUpdate_1_EN[];
extern char s_Txt_HSprite_TeamScreenUpdate_0[];
extern char s_Txt_HSprite_TeamScreenUpdate_1[];
extern char s_Txt_HSprite_TeamScreenUpdate_2[];
extern char s_Txt_HSprite_TeamScreenUpdate_3[];
extern char s_Txt_HSprite_TeamScreenUpdate_2_EN[];
extern char s_Txt_HSprite_TeamScreenUpdate_4[];
extern SpriteTeamEntry g_SpriteTeams[];
extern char data_021bf95c[];
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self);
int TalkScreenMain_Update(TalkScreenState *self, PhoneMenuScene *scene);
void TalkScreenMain_DrawMain(TalkScreenState *self);
void TalkScreenMain_VBlank(TalkScreenState *self);
void TalkScreenMain_PostVBlank(TalkScreenState *self, int arg);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_Construct(TextRenderer *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a2);
void TextRenderer_DrawGauge(TextRenderer *text, TextWindow *win, int x, int y, int w, u32 a, u32 b);
void TextWindow_Construct(TextWindow *self, int a1);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void TextWindow_SetRows(TextWindow *self, int rows);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
BOOL Shop_IsGoodsAvailable(void *self, int item);
void Fade_Start(int a0, int a1, int a2);
s16 SpriteWork_SumTeamExperience(void *self, s8 kind, int a2);
int SpriteWork_GetTeamPrice(void *self, s8 team);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
int strcmp(const char *a, const char *b);
extern GameData *g_GameData;

/* Inline destructor body. */
static inline void SpriteTeamScreen_Destroy(SpriteTeamScreen *self) {
    SPRITE_TEXT_DESTROY(self);
    self->res2524.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* Views of the callees as this constructor calls them ([SH2] block split). Print's `u8 y` [UX]: the
   u8 `row` passed without a conversion, so no CSE'd `(int)row` temp replaces it - row is spilled to
   its own (named) home like in the ROM (regalloc.md [UX]). */
namespace tmview {
extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
extern "C" TextRenderer *TextRenderer_Print(TextRenderer *self, void *screen, int x, u8 y, const char *fmt, ...);
}

#define REG_BG0CNT (*(vu16 *)0x04000008)

/* Character widths of the gauge texts (English / other languages). */
#define TEAM_LA TeamW(0x12, 0xe)
#define TEAM_LB TeamW(0x17, 0x15)
#define TEAM_LC TeamW(0xd, 0xa)
#define TEAM_LD TeamW(0x17, 0x11)
#define TEAM_CHR (g_VramFreeOffset >> 5)

/* Window screen entry (x, y) = v, the width read from the member directly. */
#define TEAM_SET(self, x, y, v)                                                 \
    do {                                                                        \
        TeamSetTile(self, x, y, v);                                             \
    } while (0)

/* Name of team i from the table of the current language. */
#define TEAM_NAME()                                                                              \
    do {                                                                                         \
        if (g_GameData->language == 1) {                                                         \
            tmview::TextRenderer_Print(&self->text, &self->window, 3, row, s_SpriteTeamScreen_Destroy_EN[i].name); \
        } else if (g_GameData->language == 2) {                                                  \
            tmview::TextRenderer_Print(&self->text, &self->window, 3, row, s_SpriteTeamScreen_Destroy_FR[i].name); \
        } else if (g_GameData->language == 3) {                                                  \
            tmview::TextRenderer_Print(&self->text, &self->window, 3, row, s_SpriteTeamScreen_Destroy_DE[i].name); \
        } else if (g_GameData->language == 4) {                                                  \
            tmview::TextRenderer_Print(&self->text, &self->window, 3, row, s_SpriteTeamScreen_Destroy_IT[i].name); \
        } else if (g_GameData->language == 5) {                                                  \
            tmview::TextRenderer_Print(&self->text, &self->window, 3, row, s_SpriteTeamScreen_Destroy_ES[i].name); \
        }                                                                                        \
    } while (0)

#define TEAM_COPY(tbl)                                          \
    do {                                                        \
        g_SpriteTeams[n].name = tbl[i].name;                    \
        g_SpriteTeams[n].kind = tbl[i].kind;                    \
        g_SpriteTeams[n].unk8 = tbl[i].unk8;                    \
        g_SpriteTeams[n].unkA = tbl[i].unkA;                    \
        g_SpriteTeams[n].unkC = tbl[i].unkC;                    \
    } while (0)

static inline int TeamW(int a, int b) { return g_GameData->language != 0 ? a : b; }

static inline void TeamSetTile(SpriteTeamScreen *self, int x, int y, u16 v) {
    int w = self->window.screen.width;
    (((u16 *)self->window.screen.Buf()->Data()) + y * w)[x] = v;
}

// 0x02060f7c
SpriteTeamScreen *HSprite_TeamScreenInit(SpriteTeamScreen *self, StateMachine *owner, int prevState) {
    TalkArg arg;
    u8 row;
    u8 col;
    u8 i;
    int j;
    int kind0;
    int kind;
    int j2;
    u8 n;
    u8 count;
    s16 k;
    s16 k2;
    int x;
    int x2;

    arg.unk0 = 1;
    arg.sub = TalkArgSub(0xa7, -1, 0xa7, -1, 0, 0, 0x29);
    TalkScreenMain_Construct(self, owner, 0x4f, &arg, 7);
    self->vtable = s_HSprite_TeamScreenInit_1;
    self->prevState = prevState;
    self->unk251E = 0;
    ConsObj_Construct(&self->res2524);
    UI_BUTTON_CONSTRUCT(b, self->button2530, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    self->done = 0;
    {
        UiButton *b2 = &self->button2574;
        tmview::UiButtonSprite_ConstructAt(b2, 0, 0, 0, 0, 0);
        b2->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b2->touch.x = -16;
        b2->touch.y = -4;
        b2->touch.w = 16;
        b2->touch.h = 16;
        b2->touch.state = 0;
        *(void **)b2 = (_ZTV12UiButtonBase + 0x8);
        b2->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    UiIconSprite_Construct(&self->icon25D0);
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->text, 1);
    self->cursor.unkC = self->prevState;
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x80);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x20, 0);
    ConsBg_Load(0x17, (void *)((*(u32 *)&g_VramFreeOffset & ~0x1f) + 0x6018000), 0, s_HSprite_DaysScreenInit_0 >> 5, 1);
    ConsBg_Load(0x19, (void *)(((TEAM_CHR + TEAM_LB + TEAM_LA + TEAM_LC + TEAM_LD + 0x20) << 5) + 0x6018000), 0, 0, 1);
    TextRenderer_SetGaugeTiles(&self->text, TEAM_CHR + TEAM_LB + TEAM_LA + TEAM_LC + TEAM_LD + 0x20, (s_HSprite_DaysScreenInit_0 >> 5) + 4);
    TextRenderer_SetArea0Chr(&self->text, TEAM_CHR + TEAM_LB + TEAM_LA + TEAM_LC + TEAM_LD + 0x2a);
    TextRenderer_UseArea0(&self->text);
    Icon_LoadGraphic(&self->icon25D0, 0x33, 0, 0x20, 0, 1);
    self->icon25D0.pos.x = 0x1800;
    self->icon25D0.pos.y = 0x800;
    self->icon25D0.pos.unkC = 1;
    UiPos_SetVisible(&self->icon25D0.pos, 1);
    if (g_GameData->language == 1) {
        tmview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_TeamScreenInit_EN, g_GameData->medals);
    } else if (g_GameData->language == 2) {
        tmview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_TeamScreenInit_FR, g_GameData->medals);
    } else if (g_GameData->language == 3) {
        tmview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_TeamScreenInit_DE, g_GameData->medals);
    } else if (g_GameData->language == 4) {
        tmview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_TeamScreenInit_IT, g_GameData->medals);
    } else if (g_GameData->language == 5) {
        tmview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Txt_HSprite_TeamScreenInit_ES, g_GameData->medals);
    } else {
        tmview::TextRenderer_Print(&self->text, &self->screen, 6, 1, s_Fmt_HSprite_TeamScreenInit_ES, g_GameData->medals);
    }
    TextRenderer_SetArea1Chr(&self->text, TEAM_CHR + TEAM_LB + TEAM_LA + TEAM_LC + TEAM_LD + 0x2a);
    TextRenderer_UseArea1(&self->text);
    col = 3;
    for (j = 0; j < 6; j++) {
        ((u16 *)self->window.screen.Buf()->Data())[col] = TEAM_CHR + j;
        col++;
    }
    col = 0xe;
    for (j2 = 6; j2 < 0x17; j2++) {
        ((u16 *)self->window.screen.Buf()->Data())[col] = TEAM_CHR + j2;
        col++;
    }
    i = 0;
    n = 0;
    row = 2;
    if (*(const char *const *)(s_HSprite_TeamScreenInit_0 + 0x334) != 0) {
        do {
            if (!Shop_IsGoodsAvailable(&self->cursor, s_SpriteTeamScreen_Destroy_EN[i].unkC)) {
                row = row - 4;
                self->enabled[i] = 0;
            } else {
                kind0 = s_SpriteTeamScreen_Destroy_EN[i].kind;
                if (kind0 != -1) {
                    self->enabled[i] = 1;
                    TEAM_NAME();
                    kind = s_SpriteTeamScreen_Destroy_EN[i].kind;
                    tmview::TextRenderer_Print(&self->text, &self->window, 0x1b, row, s_Fmt_HSprite_TeamScreenInit_0,
                        SpriteWork_GetTeamPrice((void *)(self->prevState + 0x3314), kind));
                    count = 0;
                    if (kind == 0) {
                        for (k = 0x53; k < 0x5f; k++) {
                            if (SpriteRecOf(k)->rescued == 1) {
                                count++;
                            }
                        }
                        x = 0;
                        if (count < 7) {
                            for (; x < TeamW(0x11, 0xb); x++) {
                                TEAM_SET(self, x + 2, row + 2, TEAM_CHR + TEAM_LB + TEAM_LA + TEAM_LC + TEAM_LD + x);
                            }
                        } else {
                            for (; x < TeamW(0x17, 0x11); x++) {
                                TEAM_SET(self, x + 2, row + 2, TEAM_CHR + TEAM_LB + TEAM_LA + TEAM_LC + x);
                            }
                        }
                    } else if (kind0 == 2) {
                        for (k2 = 0x6b; k2 < 0x77; k2++) {
                            if (SpriteRecOf(k2)->rescued == 1) {
                                count++;
                            }
                        }
                        x2 = 0;
                        if (count < 7) {
                            for (; x2 < TeamW(0xd, 0xa); x2++) {
                                TEAM_SET(self, x2 + 2, row + 2, TEAM_CHR + TEAM_LB + TEAM_LA + x2);
                            }
                        } else {
                            for (; x2 < TeamW(0x12, 0xe); x2++) {
                                TEAM_SET(self, x2 + 2, row + 2, TEAM_CHR + TEAM_LB + x2);
                            }
                        }
                    }
                } else {
                    TEAM_NAME();
                }
                if (g_GameData->language == 1) {
                    TEAM_COPY(s_SpriteTeamScreen_Destroy_EN);
                } else if (g_GameData->language == 2) {
                    TEAM_COPY(s_SpriteTeamScreen_Destroy_FR);
                } else if (g_GameData->language == 3) {
                    TEAM_COPY(s_SpriteTeamScreen_Destroy_DE);
                } else if (g_GameData->language == 4) {
                    TEAM_COPY(s_SpriteTeamScreen_Destroy_IT);
                } else if (g_GameData->language == 5) {
                    TEAM_COPY(s_SpriteTeamScreen_Destroy_ES);
                }
                n++;
            }
            i++;
            row = row + 4;
        } while (s_SpriteTeamScreen_Destroy_EN[i].name != 0);
    }
    TextWindow_SetRows(&self->window, n * 4);
    UiPos_SetShown((UiPos *)&self->window.up.x, 0);
    UiPos_SetShown((UiPos *)&self->window.down.x, 0);
    ListCursor_Init(&self->cursor, &self->button2574, 2, 7, n);
    self->cursor.step = 4;
    ConsObj_Load(&self->res2524, 0, 1, 1, 1);
    CellSprite_LoadCells(&self->button2530, &self->res2524, 4);
    self->button2530.pos.x = 0x1000;
    self->button2530.pos.y = 0x1000;
    self->button2530.touch.x = -16;
    self->button2530.touch.y = -12;
    self->button2530.touch.w = 0x20;
    self->button2530.touch.h = 0x18;
    {
        StateMsg msg(5);
        msg.arg.value = 1;
        *(u32 *)&msg.arg.b4 = 0;
        StateMachine_Message(self->owner, &msg);
    }
    Fade_Start(1, 1, 1);
    return self;
}

// 0x02061f30
SpriteTeamScreen *HSprite_TeamScreenDestroy(SpriteTeamScreen *self) {
    SpriteTeamScreen_Destroy(self);
    return self;
}

// 0x02061fd8
SpriteTeamScreen *HSprite_TeamScreenDelete(SpriteTeamScreen *self) {
    SpriteTeamScreen_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x02062088
int HSprite_TeamScreenUpdate(SpriteTeamScreen *self, PhoneMenuScene *scene) {
    s8 sel;
    u8 i;
    u8 n;
    u8 row;
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    sel = self->cursor.selected;
    if (ListCursor_Update(&self->cursor, &self->window, 1) == -1) {
        int one = 1;
        self->unk251E = one;
        self->nextState = one;
        if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_FR, 2, one, one);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_DE, 2, one, one);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_IT, 2, one, one);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_ES, 2, one, one);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_EN, 2, one, one);
        }
        return 1;
    }
    if (self->unk251E != 0 && !ScriptRunner_IsRunning(&scene->runner)) {
        self->done = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
    }
    if (sel != -1 && self->unk251E == 0) {
        GameData *gd = g_GameData;
        if (gd->language == 2) {
            if (strcmp(g_SpriteTeams[sel].name, s_Txt_HSprite_TeamScreenUpdate_FR) == 0) {
                self->unk251E = 1;
                self->nextState = 1;
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_FR, 2, 1, 1);
                return 1;
            }
            s8 *rec = (s8 *)gd->unk5A34;
            if (rec[2] != -1 && rec[0xc] != -1) {
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_0, 2, 1, 1);
                return 1;
            }
        } else if (gd->language == 3) {
            if (strcmp(g_SpriteTeams[sel].name, s_Txt_HSprite_TeamScreenUpdate_DE) == 0) {
                self->unk251E = 1;
                self->nextState = 1;
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_DE, 2, 1, 1);
                return 1;
            }
            s8 *rec = (s8 *)gd->unk5A34;
            if (rec[2] != -1 && rec[0xc] != -1) {
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1, 2, 1, 1);
                return 1;
            }
        } else if (gd->language == 4) {
            if (strcmp(g_SpriteTeams[sel].name, s_Txt_HSprite_TeamScreenUpdate_IT) == 0) {
                self->unk251E = 1;
                self->nextState = 1;
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_IT, 2, 1, 1);
                return 1;
            }
            s8 *rec = (s8 *)gd->unk5A34;
            if (rec[2] != -1 && rec[0xc] != -1) {
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_2, 2, 1, 1);
                return 1;
            }
        } else if (gd->language == 5) {
            if (strcmp(g_SpriteTeams[sel].name, s_Txt_HSprite_TeamScreenUpdate_ES) == 0) {
                self->unk251E = 1;
                self->nextState = 1;
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_1_ES, 2, 1, 1);
                return 1;
            }
            s8 *rec = (s8 *)gd->unk5A34;
            if (rec[2] != -1 && rec[0xc] != -1) {
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_3, 2, 1, 1);
                return 1;
            }
        } else if (gd->language == 1) {
            if (strcmp(g_SpriteTeams[sel].name, s_Txt_HSprite_TeamScreenUpdate_EN) == 0) {
                self->unk251E = 1;
                self->nextState = 1;
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_2_EN, 2, 1, 1);
                return 1;
            }
            s8 *rec = (s8 *)gd->unk5A34;
            if (rec[2] != -1 && rec[0xc] != -1) {
                StateMachine_PostText(self->owner, s_Txt_HSprite_TeamScreenUpdate_4, 2, 1, 1);
                return 1;
            }
        }
        self->value = (s8)g_SpriteTeams[sel].kind;
        self->nextState = 0x50;
        switch (self->value) {
        case 6:
            ScriptMgr_RunScript(&scene->runner, 0x405, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 3:
            ScriptMgr_RunScript(&scene->runner, 0x408, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 1:
            ScriptMgr_RunScript(&scene->runner, 0x407, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 5:
            ScriptMgr_RunScript(&scene->runner, 0x404, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 0:
            self->nextState = 0x51;
            ScriptMgr_RunScript(&scene->runner, 0x403, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 2:
            self->nextState = 0x51;
            ScriptMgr_RunScript(&scene->runner, 0x406, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 4:
            ScriptMgr_RunScript(&scene->runner, 0x409, 0, 0, 0, 0, 0, 0, 0);
            break;
        }
        self->unk251E = 1;
        return 1;
    }
    for (i = 0, n = 0, row = 4; i < 7; i++) {
        if (self->enabled[i] == 0) {
            self->enabled[i] = 0;
        } else {
            int kind = g_SpriteTeams[n].kind;
            if (kind == 0 || kind == 2) {
                TextRenderer_DrawGauge(&self->text, &self->window, 2, row + 1, 10,
                              SpriteWork_SumTeamExperience((void *)(self->prevState + 0x3314), kind, 0) * 80 / 3060,
                              g_SpriteTeams[n].unkA);
            } else {
                TextRenderer_DrawGauge(&self->text, &self->window, 2, row, 10,
                              SpriteWork_SumTeamExperience((void *)(self->prevState + 0x3314), kind, 0) * 80 / 3060,
                              g_SpriteTeams[n].unkA);
            }
            row += 4;
            n++;
        }
    }
    return 0;
}

// 0x02062ccc
void HSprite_TeamScreenDrawMain(SpriteTeamScreen *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->cursor, &self->button2574);
    TextWindow_Draw(&self->window, 1);
}

// 0x02062d00
void HSprite_TeamScreenLoad(SpriteTeamScreen *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

// 0x02062d1c
void HSprite_TeamScreenPostVBlank(SpriteTeamScreen *self, int arg) {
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

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void HSprite_TeamScreenDestroy(void);
void HSprite_TeamScreenDelete(void);
void HSprite_TeamScreenUpdate(void);
void TalkScreenMain_Draw(void);
void HSprite_TeamScreenDrawMain(void);
void HSprite_TeamScreenLoad(void);
void HSprite_TeamScreenPostVBlank(void);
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
extern char s_Txt_HSprite_TeamScreenUpdate_EN[];
extern char s_Txt_HSprite_TeamScreenUpdate_IT[];
extern char s_Txt_HSprite_TeamScreenUpdate_ES[];
extern char s_Txt_HSprite_TeamScreenUpdate_DE[];
extern char s_Txt_HSprite_TeamScreenUpdate_FR[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_5_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_3_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_1_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_2_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_0_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_3_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_4_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_4_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_5_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_5_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_4_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_5_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_0_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_6_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_EN_2_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_3_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_5_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_6_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_4_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_6_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_6_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_3_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_0_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_2_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_0_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_2_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_3_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_4_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_1_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_6_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_DE_1_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_0_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_ES_2_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_FR_1_0[];
extern char s_Txt_SpriteTeamScreen_Destroy_IT_1_0[];
#pragma explicit_zero_data on
extern const MenuTemplates s_HSprite_TeamScreenInit_0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
extern const SpriteTeamEntry s_SpriteTeamScreen_Destroy_DE[] = {
    { s_Txt_SpriteTeamScreen_Destroy_DE_0_0,  0, 0, 2, 93 },
    { s_Txt_SpriteTeamScreen_Destroy_DE_1_0,  1, 0, 4, 91 },
    { s_Txt_SpriteTeamScreen_Destroy_DE_2_0,  2, 0, 0, 94 },
    { s_Txt_SpriteTeamScreen_Destroy_DE_3_0,  3, 0, 5, 90 },
    { s_Txt_SpriteTeamScreen_Destroy_DE_4_0,  5, 0, 3, 92 },
    { s_Txt_SpriteTeamScreen_Destroy_DE_5_0,  4, 0, 6, 95 },
    { s_Txt_SpriteTeamScreen_Destroy_DE_6_0,  6, 0, 1, 89 },
    { s_Txt_HSprite_TeamScreenUpdate_DE,     -1, 0, 0, -1 },
    { NULL,                                  -1, 0, 0, -1 },
};
extern const SpriteTeamEntry s_SpriteTeamScreen_Destroy_ES[] = {
    { s_Txt_SpriteTeamScreen_Destroy_ES_0_0,  0, 0, 2, 93 },
    { s_Txt_SpriteTeamScreen_Destroy_ES_1_0,  1, 0, 4, 91 },
    { s_Txt_SpriteTeamScreen_Destroy_ES_2_0,  2, 0, 0, 94 },
    { s_Txt_SpriteTeamScreen_Destroy_ES_3_0,  3, 0, 5, 90 },
    { s_Txt_SpriteTeamScreen_Destroy_ES_4_0,  5, 0, 3, 92 },
    { s_Txt_SpriteTeamScreen_Destroy_ES_5_0,  4, 0, 6, 95 },
    { s_Txt_SpriteTeamScreen_Destroy_ES_6_0,  6, 0, 1, 89 },
    { s_Txt_HSprite_TeamScreenUpdate_ES,     -1, 0, 0, -1 },
    { NULL,                                  -1, 0, 0, -1 },
};
extern const SpriteTeamEntry s_SpriteTeamScreen_Destroy_IT[] = {
    { s_Txt_SpriteTeamScreen_Destroy_IT_0_0,  0, 0, 2, 93 },
    { s_Txt_SpriteTeamScreen_Destroy_IT_1_0,  1, 0, 4, 91 },
    { s_Txt_SpriteTeamScreen_Destroy_IT_2_0,  2, 0, 0, 94 },
    { s_Txt_SpriteTeamScreen_Destroy_IT_3_0,  3, 0, 5, 90 },
    { s_Txt_SpriteTeamScreen_Destroy_IT_4_0,  5, 0, 3, 92 },
    { s_Txt_SpriteTeamScreen_Destroy_IT_5_0,  4, 0, 6, 95 },
    { s_Txt_SpriteTeamScreen_Destroy_IT_6_0,  6, 0, 1, 89 },
    { s_Txt_HSprite_TeamScreenUpdate_IT,     -1, 0, 0, -1 },
    { NULL,                                  -1, 0, 0, -1 },
};
extern const SpriteTeamEntry s_SpriteTeamScreen_Destroy_FR[] = {
    { s_Txt_SpriteTeamScreen_Destroy_FR_0_0,  0, 0, 2, 93 },
    { s_Txt_SpriteTeamScreen_Destroy_FR_1_0,  1, 0, 4, 91 },
    { s_Txt_SpriteTeamScreen_Destroy_FR_2_0,  2, 0, 0, 94 },
    { s_Txt_SpriteTeamScreen_Destroy_FR_3_0,  3, 0, 5, 90 },
    { s_Txt_SpriteTeamScreen_Destroy_FR_4_0,  5, 0, 3, 92 },
    { s_Txt_SpriteTeamScreen_Destroy_FR_5_0,  4, 0, 6, 95 },
    { s_Txt_SpriteTeamScreen_Destroy_FR_6_0,  6, 0, 1, 89 },
    { s_Txt_HSprite_TeamScreenUpdate_FR,     -1, 0, 0, -1 },
    { NULL,                                  -1, 0, 0, -1 },
};
extern const SpriteTeamEntry s_SpriteTeamScreen_Destroy_EN[] = {
    { s_Txt_SpriteTeamScreen_Destroy_EN_0_0,  0, 0, 2, 93 },
    { s_Txt_SpriteTeamScreen_Destroy_EN_1_0,  1, 0, 4, 91 },
    { s_Txt_SpriteTeamScreen_Destroy_EN_2_0,  2, 0, 0, 94 },
    { s_Txt_SpriteTeamScreen_Destroy_EN_3_0,  3, 0, 5, 90 },
    { s_Txt_SpriteTeamScreen_Destroy_EN_4_0,  5, 0, 3, 92 },
    { s_Txt_SpriteTeamScreen_Destroy_EN_5_0,  4, 0, 6, 95 },
    { s_Txt_SpriteTeamScreen_Destroy_EN_6_0,  6, 0, 1, 89 },
    { s_Txt_HSprite_TeamScreenUpdate_EN,     -1, 0, 0, -1 },
    { NULL,                                  -1, 0, 0, -1 },
};
u32 data_02184e18[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *s_HSprite_TeamScreenInit_1[] = {
    (void *)HSprite_TeamScreenDestroy, (void *)HSprite_TeamScreenDelete, (void *)HSprite_TeamScreenUpdate,
    (void *)TalkScreenMain_Draw, (void *)HSprite_TeamScreenDrawMain, (void *)HSprite_TeamScreenLoad,
    (void *)HSprite_TeamScreenPostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_HSprite_TeamScreenUpdate_EN[] = "Quit";
char s_Txt_HSprite_TeamScreenUpdate_IT[] = "Esci";
char s_Txt_HSprite_TeamScreenUpdate_ES[] = "Salir";
char s_Txt_HSprite_TeamScreenUpdate_DE[] = "Beenden";
char s_Txt_HSprite_TeamScreenUpdate_FR[] = "Quitter";
char s_Txt_SpriteTeamScreen_Destroy_DE_5_0[] = "Angel-Team";
char s_Txt_SpriteTeamScreen_Destroy_DE_3_0[] = "Ernte-Team";
char s_Txt_SpriteTeamScreen_Destroy_EN_1_0[] = "Lumber Team";
char s_Txt_SpriteTeamScreen_Destroy_DE_2_0[] = "Tier-Team 2";
char s_Txt_SpriteTeamScreen_Destroy_DE_0_0[] = "Tier-Team 1";
char s_Txt_SpriteTeamScreen_Destroy_EN_3_0[] = "Harvest Team";
char s_Txt_SpriteTeamScreen_Destroy_IT_4_0[] = "Squadra cure";
char s_Txt_SpriteTeamScreen_Destroy_EN_4_0[] = "Healing Team";
char s_Txt_SpriteTeamScreen_Destroy_EN_5_0[] = "Fishing Team";
char s_Txt_SpriteTeamScreen_Destroy_FR_5_0[] = "Equipe p\xc3" "che";
char s_Txt_SpriteTeamScreen_Destroy_DE_4_0[] = "Medizin-Team";
char s_Txt_SpriteTeamScreen_Destroy_IT_5_0[] = "Squadra pesca";
char s_Txt_SpriteTeamScreen_Destroy_EN_0_0[] = "Animal Team 1";
char s_Txt_SpriteTeamScreen_Destroy_EN_6_0[] = "Watering Team";
char s_Txt_SpriteTeamScreen_Destroy_EN_2_0[] = "Animal Team 2";
char s_Txt_SpriteTeamScreen_Destroy_FR_3_0[] = "Equipe r\xc2" "colte";
char s_Txt_SpriteTeamScreen_Destroy_ES_5_0[] = "Equipo de pesca";
char s_Txt_SpriteTeamScreen_Destroy_ES_6_0[] = "Equipo de riego";
char s_Txt_SpriteTeamScreen_Destroy_FR_4_0[] = "Equipe gu\xc2rison";
char s_Txt_SpriteTeamScreen_Destroy_FR_6_0[] = "Equipe arrosage";
char s_Txt_SpriteTeamScreen_Destroy_DE_6_0[] = "Bew\xbfsserungsteam";
char s_Txt_SpriteTeamScreen_Destroy_IT_3_0[] = "Squadra raccolto";
char s_Txt_SpriteTeamScreen_Destroy_FR_0_0[] = "Equipe animaux 1";
char s_Txt_SpriteTeamScreen_Destroy_FR_2_0[] = "Equipe animaux 2";
char s_Txt_SpriteTeamScreen_Destroy_IT_0_0[] = "Squadra animali 1";
char s_Txt_SpriteTeamScreen_Destroy_IT_2_0[] = "Squadra animali 2";
char s_Txt_SpriteTeamScreen_Destroy_ES_3_0[] = "Equipo de cosecha";
char s_Txt_SpriteTeamScreen_Destroy_ES_4_0[] = "Equipo de curaci\xcan";
char s_Txt_SpriteTeamScreen_Destroy_ES_1_0[] = "Equipo de limpieza";
char s_Txt_SpriteTeamScreen_Destroy_IT_6_0[] = "Squadra irrigazione";
char s_Txt_SpriteTeamScreen_Destroy_DE_1_0[] = "Holz- und Steinteam";
char s_Txt_SpriteTeamScreen_Destroy_ES_0_0[] = "Equipo de animales 1";
char s_Txt_SpriteTeamScreen_Destroy_ES_2_0[] = "Equipo de animales 2";
char s_Txt_SpriteTeamScreen_Destroy_FR_1_0[] = "Equipe bois et pierres";
char s_Txt_SpriteTeamScreen_Destroy_IT_1_0[] = "Squadra legname e pietre";
char s_Txt_HSprite_TeamScreenInit_EN[] = "Medal %9d";
char s_Txt_HSprite_TeamScreenInit_FR[] = "M\xc2" "daille(s) %9d";
char s_Txt_HSprite_TeamScreenInit_DE[] = "Medaillen %9d";
char s_Txt_HSprite_TeamScreenInit_IT[] = "Medaglie %9d";
char s_Txt_HSprite_TeamScreenInit_ES[] = "Medalla %9d";
char s_Fmt_HSprite_TeamScreenInit_ES[] = "\x83\x81\x83_\x83\x8b\x81@%9d\x96\x87";
char s_Fmt_HSprite_TeamScreenInit_0[] = "%4d";
char s_Txt_HSprite_TeamScreenUpdate_1_FR[] = "Reviens quand tu veux ! \x81\x99\x05";
char s_Txt_HSprite_TeamScreenUpdate_1_DE[] = "Komm bald mal wieder\nvorbei! \x81\x99\x05";
char s_Txt_HSprite_TeamScreenUpdate_1_IT[] = "Torna quando vuoi.\x05";
char s_Txt_HSprite_TeamScreenUpdate_1_ES[] = "Vuelve cuando quieras.\x81\x99\x05";
char s_Txt_HSprite_TeamScreenUpdate_1_EN[] = "Come back anytime.\x81\x99\x05";
char s_Txt_HSprite_TeamScreenUpdate_0[] = "Tu ne peux plus demander !\x05";
char s_Txt_HSprite_TeamScreenUpdate_1[] = "Du kannst nicht mehr fragen!\x05";
char s_Txt_HSprite_TeamScreenUpdate_2[] = "Non puoi chiedere altro!\x05";
char s_Txt_HSprite_TeamScreenUpdate_3[] = "\xd4Ya no puedes preguntar m\xbds!\x05";
char s_Txt_HSprite_TeamScreenUpdate_2_EN[] = "Come back anytime\x81\x99\x05";
char s_Txt_HSprite_TeamScreenUpdate_4[] = "You can't ask anymore!\x05";
u32 g_SpriteTeams[1];
u32 data_021bf95c[27];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
