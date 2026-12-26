#include "game/UiScreen.h"
#include "game/TextPrinter.h"
#include "game/GameData.h"
#include "game/HSpriteGive.h"

#define REG_BG0CNT (*(volatile u16 *)0x04000008)

/* Talk window parameters passed to the TalkScreenState constructor (StateArg layout). */
struct TalkArgSub {
    s16 unk0;   /* 0x0 */
    s16 unk2;   /* 0x2 */
    s16 unk4;   /* 0x4 */
    s16 unk6;   /* 0x6 */
    u8 unk8;    /* 0x8 */
    u8 unk9;    /* 0x9 */
    u8 unkA;    /* 0xA */
    s8 unkB;    /* 0xB */
    int unkC;   /* 0xC */

    TalkArgSub() {}
    TalkArgSub(u8 a) {
        u32 *p = (u32 *)this;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        unk0 = -1;
        unk2 = -1;
        unk4 = -1;
        unk6 = -1;
        unk8 = 0;
        unk9 = 0;
        unkA = a;
    }
};

struct TalkArg {
    int unk0;         /* 0x0 */
    TalkArgSub sub;   /* 0x4 */
};

/* The in-game scene passed to the update. */
struct Scene02020820 {
    u8 unk0[8];                 /* 0x0000 */
    u8 runner[0xC84];           /* 0x0008: ScriptRunner */
};

extern "C" {

void TalkScreenMain_DrawMain(void *self);
void TalkScreenMain_VBlank(void *self);
void TalkScreenMain_PostVBlank(void *self, int arg);
void ListCursor_DrawSprite(void *a, void *b);
void TextWindow_Draw(void *window, int arg);
void TextWindow_LoadVram(void *window);
void HSprite_GiveScreenDrawMain(HSpriteGiveScreen *self);
void HSprite_GiveScreenLoad(HSpriteGiveScreen *self);
void HSprite_GiveScreenPostVBlank(HSpriteGiveScreen *self, int arg);

extern char s_HSprite_GiveScreenInit_0[];
extern char s_Txt_HSprite_GiveScreenInit_FR[];
extern char s_Txt_HSprite_GiveScreenInit_1_FR[];
extern char s_Txt_HSprite_GiveScreenInit_0[];
extern char s_Txt_HSprite_GiveScreenInit_1[];
extern char s_Txt_HSprite_GiveScreenInit_2[];
extern char s_Txt_HSprite_GiveScreenInit_3[];
extern char s_Txt_HSprite_GiveScreenInit_4[];
extern char s_Txt_HSprite_GiveScreenInit_DE[];
extern char s_Txt_HSprite_GiveScreenInit_1_DE[];
extern char s_Txt_HSprite_GiveScreenInit_5[];
extern char s_Txt_HSprite_GiveScreenInit_6[];
extern char s_Txt_HSprite_GiveScreenInit_7[];
extern char s_Txt_HSprite_GiveScreenInit_8[];
extern char s_Txt_HSprite_GiveScreenInit_9[];
extern char s_Txt_HSprite_GiveScreenInit_IT[];
extern char s_Txt_HSprite_GiveScreenInit_1_IT[];
extern char s_Txt_HSprite_GiveScreenInit_10[];
extern char s_Txt_HSprite_GiveScreenInit_11[];
extern char s_Txt_HSprite_GiveScreenInit_12[];
extern char s_Txt_HSprite_GiveScreenInit_13[];
extern char s_Txt_HSprite_GiveScreenInit_14[];
extern char s_Txt_HSprite_GiveScreenInit_ES[];
extern char s_Txt_HSprite_GiveScreenInit_1_ES[];
extern char s_Txt_HSprite_GiveScreenInit_15[];
extern char s_Txt_HSprite_GiveScreenInit_16[];
extern char s_Txt_HSprite_GiveScreenInit_17[];
extern char s_Txt_HSprite_GiveScreenInit_18[];
extern char s_Txt_HSprite_GiveScreenInit_19[];
extern char s_Txt_HSprite_GiveScreenInit_EN[];
extern char s_Txt_HSprite_GiveScreenInit_1_EN[];
extern char s_Txt_HSprite_GiveScreenInit_20[];
extern char s_Txt_HSprite_GiveScreenInit_21[];
extern char s_Txt_HSprite_GiveScreenInit_22[];
extern char s_Txt_HSprite_GiveScreenInit_23[];
extern char s_Txt_HSprite_GiveScreenInit_24[];
extern char s_Txt_HSprite_GiveScreenInit_25[];
extern char s_Txt_HSprite_GiveScreenInit_26[];
extern char s_Txt_HSprite_GiveScreenInit_2_FR[];
extern char s_Txt_HSprite_GiveScreenInit_2_DE[];
extern char s_Txt_HSprite_GiveScreenInit_2_IT[];
extern char s_Txt_HSprite_GiveScreenInit_2_ES[];
extern char s_Txt_HSprite_GiveScreenInit_2_EN[];
extern char s_Txt_HSprite_GiveScreenUpdate_0[];
extern const u32 s_HSprite_DaysScreenInit_0;
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void *TalkScreenMain_Construct(HSpriteGiveScreen *self, StateMachine *owner, int id, void *arg, int screen);
void TalkScreenMain_DtorBody(void *self);
int TalkScreenMain_Update(HSpriteGiveScreen *self, Scene02020820 *scene);
void *UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
void *_ZN12UiIconSpriteD1Ev(void *self);
void HSprite_GiveScreenBuildList(HSpriteGiveScreen *self);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
int TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_PrintTiles(TextRenderer *renderer, void *screen, int x, int y, const char *fmt, ...);
void TextRenderer_SetGaugeTiles(TextRenderer *self, u32 chr, int a);
void TextWindow_Construct(TextWindow *self, int main);
void TextWindow_Setup(TextWindow *self, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(TextWindow *self, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(TextWindow *self, u16 step, u16 slowStep);
void TextWindow_Update(TextWindow *self, int a1);
int ListCursor_Update(Cursor02020820 *self, TextWindow *window, int pageKeys);
void ListCursor_SetQtyLayout(Cursor02020820 *self, u8 a, u8 b, u8 c, u8 d);
void ListCursor_SetChr(Cursor02020820 *self, u16 chr);
int ListCursor_UpdateQuantity(Cursor02020820 *self, TextWindow *window, TextRenderer *renderer, int unused, u8 max, u8 redraw);
void ListCursor_ClearQuantity(Cursor02020820 *self, TextWindow *window, TextRenderer *renderer);
void Fade_Start(int a0, int a1, int a2);
void ScriptMgr_RunScript(void *runner, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
BOOL ScriptRunner_IsRunning(void *runner);
void *__cxa_vec_ctor(void *array, u32 count, u32 size, void *ctor, void *dtor);
void __cxa_vec_cleanup(void *array, u32 count, u32 size, void *dtor);

/* Shows/hides an icon sprite (the element address stays unfolded). */
static inline void ShowIcon(IconSpriteView *icon, int show) {
    UiPos_SetVisible(&icon->pos, show);
}

/*
 * Constructor (base id 0x53; the state id 0x54..0x5A comes in `type`): talk window on the
 * main screen, item icons, list cursor, text window; draws the title for `type` and the count of
 * the tool in hand, then posts the language's help text. The locals are declared up front in this
 * order for the register allocation; s_HSprite_DaysScreenInit_0 must be const (the load is scheduled after
 * the stack argument).
 */
// 0x02020820
HSpriteGiveScreen *HSprite_GiveScreenInit(HSpriteGiveScreen *self, StateMachine *owner, int a2, int type) {
    u32 chr2;
    u32 pal;
    u32 chr3;
    u32 chr;
    Item *tool;
    TalkArg arg;
    arg.unk0 = 1;
    arg.sub = TalkArgSub(0x29);
    TalkScreenMain_Construct(self, owner, 0x53, &arg, 7);
    self->vtable = s_HSprite_GiveScreenInit_0;
    self->unk2510 = a2;
    self->redraw = 0;
    self->type = type;
    ConsObj_Construct(&self->res2560);
    UI_BUTTON_CONSTRUCT(p, self->button, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    self->done = 0;
    UiIconSprite_Construct(&self->sprite25B0);
    __cxa_vec_ctor(self->icons, 0x10, sizeof(IconSpriteView), UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev);
    __cxa_vec_ctor(self->icons2, 0x10, sizeof(IconSpriteView), UiIconSprite_Construct, _ZN12UiIconSpriteD1Ev);
    self->iconTile = 0x20;
    self->iconPalette = 0;
    {
        UiButton *b = &self->button2954;
        UiButtonSprite_ConstructAt(b, 0, 0, 0, 0, 0);
        b->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b->touch.x = -16;
        b->touch.y = -4;
        b->touch.w = 16;
        b->touch.h = 16;
        b->touch.state = 0;
        *(void **)&self->button2954 = (_ZTV12UiButtonBase + 0x8);
        b->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    UiIconSprite_Construct(&self->sprite29B0);
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->renderer, 1);
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x60);
    TextWindow_FillFrame(&self->window, &((IArray<u16> *)(self->screen + 0xC))->At(0), 7);
    TextWindow_SetScrollSpeed(&self->window, 0x30, 0);
    chr = g_VramFreeOffset >> 5;
    chr2 = chr + 0x81;
    TextRenderer_SetArea0Chr(&self->renderer, chr2);
    TextRenderer_UseArea0(&self->renderer);
    if (g_GameData->language == 2) {
        switch (self->type) {
        case 0x54: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_FR); break;
        case 0x55: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_1_FR); break;
        case 0x56: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_0); break;
        case 0x57: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_1); break;
        case 0x58: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_2); break;
        case 0x59: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_3); break;
        case 0x5a: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_4); break;
        }
    } else if (g_GameData->language == 3) {
        switch (self->type) {
        case 0x54: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_DE); break;
        case 0x55: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_1_DE); break;
        case 0x56: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_5); break;
        case 0x57: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_6); break;
        case 0x58: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_7); break;
        case 0x59: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_8); break;
        case 0x5a: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_9); break;
        }
    } else if (g_GameData->language == 4) {
        switch (self->type) {
        case 0x54: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_IT); break;
        case 0x55: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_1_IT); break;
        case 0x56: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_10); break;
        case 0x57: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_11); break;
        case 0x58: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_12); break;
        case 0x59: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_13); break;
        case 0x5a: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_14); break;
        }
    } else if (g_GameData->language == 5) {
        switch (self->type) {
        case 0x54: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_ES); break;
        case 0x55: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_1_ES); break;
        case 0x56: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_15); break;
        case 0x57: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_16); break;
        case 0x58: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_17); break;
        case 0x59: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_18); break;
        case 0x5a: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_19); break;
        }
    } else if (g_GameData->language == 1) {
        switch (self->type) {
        case 0x54: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_EN); break;
        case 0x55: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_1_EN); break;
        case 0x56: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_20); break;
        case 0x57: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_21); break;
        case 0x58: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_22); break;
        case 0x59: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_23); break;
        case 0x5a: TextRenderer_Print(&self->renderer, self->screen, 8, 1, s_Txt_HSprite_GiveScreenInit_24); break;
        }
    }
    TextRenderer_SetArea1Chr(&self->renderer, chr2);
    TextRenderer_UseArea1(&self->renderer);
    chr3 = chr + 0x77;
    self->done = 0;
    ConsBg_Load(0x19, (void *)(chr3 * 0x20 + 0x6018000), 0, 0, 1);
    pal = s_HSprite_DaysScreenInit_0 >> 5;
    ConsBg_Load(0x17, (void *)((g_VramFreeOffset >> 5) * 0x20 + 0x6018000), 0, pal, 1);
    TextRenderer_SetGaugeTiles(&self->renderer, chr3, pal + 4);
    for (int i = 0; i < 12; i++) {
        self->scripts[i] = -1;
    }
    HSprite_GiveScreenBuildList(self);
    tool = &g_GameData->item1C;
    self->iconTile = 400;
    Icon_LoadGraphic(&self->sprite25B0, tool->id, 0, 0x80, 0x18, 1);
    self->sprite25B0.pos.x = 0x1000;
    self->sprite25B0.pos.y = 0x3000;
    self->sprite25B0.pos.unkC = 1;
    UiPos_SetVisible(&self->sprite25B0.pos, 1);
    self->count = tool->unk3;
    self->unk2521 = 0;
    self->unk2522 = 0;
    self->sel = -1;
    TextRenderer_PrintTiles(&self->renderer, self->screen, 3, 6, s_Txt_HSprite_GiveScreenInit_25);
    if (tool->unk3 >= 10) {
        TextRenderer_PrintTiles(&self->renderer, self->screen, 4, 6, s_Txt_HSprite_GiveScreenInit_26, tool->unk3 / 10);
        TextRenderer_PrintTiles(&self->renderer, self->screen, 5, 6, s_Txt_HSprite_GiveScreenInit_26, tool->unk3 - tool->unk3 / 10 * 10);
    } else {
        TextRenderer_PrintTiles(&self->renderer, self->screen, 4, 6, s_Txt_HSprite_GiveScreenInit_26, tool->unk3);
    }
    ListCursor_SetQtyLayout(&self->cursor, 0xc, 0, 4, 1);
    ListCursor_SetChr(&self->cursor, chr + 0x57);
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_IT, 3, 1, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_EN, 0, 0, 0);
    }
    Fade_Start(1, 1, 1);
    return self;
}

/* Destructor body (inlined into D1 / D0): renderer buffer, window screens, icon arrays, cells, base. */
static inline void HSprite_GiveScreenDestroyBody(HSpriteGiveScreen *self) {
    *(void **)&self->renderer.buf = vtbl_HeapArrayU8;
    if (self->renderer.buf.Offset() == 0) {
        _ZdaPv(self->renderer.buf.data);
        self->renderer.buf.count = 0;
    }
    HeapArrayU16_Dtor2(&self->window.frame.arr);
    SizeBase_Dtor(&self->window.frame);
    HeapArrayU16_Dtor2(&self->window.screen.arr);
    SizeBase_Dtor(&self->window.screen);
    __cxa_vec_cleanup(self->icons2, 0x10, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    __cxa_vec_cleanup(self->icons, 0x10, sizeof(IconSpriteView), (void *)_ZN12UiIconSpriteD1Ev);
    self->res2560.vtable = vtbl_ConsObj;
    ConsObj_Free(&self->res2560);
    TalkScreenMain_DtorBody(self);
}

/* D1 */
// 0x02021660
HSpriteGiveScreen *HSprite_GiveScreenDestroy(HSpriteGiveScreen *self) {
    HSprite_GiveScreenDestroyBody(self);
    return self;
}

/* D0 */
// 0x0202173c
HSpriteGiveScreen *HSprite_GiveScreenDelete(HSpriteGiveScreen *self) {
    HSprite_GiveScreenDestroyBody(self);
    _ZdlPv(self);
    return self;
}
// 0x02021820
BOOL HSprite_GiveScreenUpdate(HSpriteGiveScreen *self, Scene02020820 *scene) {
    Item *tool = &g_GameData->item1C;
    if (TalkScreenMain_Update(self, scene)) {
        return TRUE;
    }
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    if (ScriptRunner_IsRunning(scene->runner)) {
        return FALSE;
    }
    if (self->redraw) {
        if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_FR, 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_DE, 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_IT, 3, 1, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_ES, 0, 0, 0);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, s_Txt_HSprite_GiveScreenInit_2_EN, 0, 0, 0);
        }
        ListCursor_ClearQuantity(&self->cursor, &self->window, &self->renderer);
        ShowIcon(&self->icons[self->sel], 0);
        TextRenderer_PrintTiles(&self->renderer, self->screen, 3, 6, s_Txt_HSprite_GiveScreenInit_25);
        if (tool->unk3 >= 10) {
            TextRenderer_PrintTiles(&self->renderer, self->screen, 4, 6, s_Txt_HSprite_GiveScreenInit_26, tool->unk3 / 10);
            TextRenderer_PrintTiles(&self->renderer, self->screen, 5, 6, s_Txt_HSprite_GiveScreenInit_26, tool->unk3 - tool->unk3 / 10 * 10);
        } else {
            TextRenderer_PrintTiles(&self->renderer, self->screen, 4, 6, s_Txt_HSprite_GiveScreenInit_26, tool->unk3);
            TextRenderer_PrintTiles(&self->renderer, self->screen, 5, 6, s_Txt_HSprite_GiveScreenUpdate_0);
        }
        self->redraw = 0;
    }
    TextWindow_Update(&self->window, 0);
    s8 sel = self->cursor.selected;
    if (ListCursor_Update(&self->cursor, &self->window, 0) == -1) {
        self->done = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        return TRUE;
    }
    if (g_GameData->item1C.unk3 == 0) {
        return FALSE;
    }
    if (sel != -1 && tool->unk3 > 0) {
        self->sel = sel;
        ShowIcon(&self->icons[sel], 1);
        if (ListCursor_UpdateQuantity(&self->cursor, &self->window, &self->renderer, tool->id, tool->unk3, 0)) {
            switch (self->type) {
            case 0x54:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            case 0x55:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            case 0x56:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            case 0x57:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            case 0x58:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            case 0x59:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            case 0x5a:
                ScriptMgr_RunScript(scene->runner, 0x1fd, self->scripts[sel],
                                    (u16)(self->cursor.tens * 10 + self->cursor.ones), 0, 0, 0, 0, 0);
                break;
            }
            self->redraw = 1;
        }
    } else if (self->sel != -1) {
        ShowIcon(&self->icons[self->sel], 0);
    }
    self->button.VCall3();
    if (self->button.touch.state == 1) {
        self->done = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        return TRUE;
    }
    return FALSE;
}

/* State 0x53 slot 4 */
// 0x02021ff4
void HSprite_GiveScreenDrawMain(HSpriteGiveScreen *self) {
    TalkScreenMain_DrawMain(self);
    self->Obj25B0()->VCall2();
    ListCursor_DrawSprite(self->obj2994, &self->button2954);
    TextWindow_Draw(&self->window, 1);
}

/* State 0x53 slot 5 */
// 0x0202203c
void HSprite_GiveScreenLoad(HSpriteGiveScreen *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

/* State 0x53 slot 6: returns to state 1 when done. */
// 0x02022058
void HSprite_GiveScreenPostVBlank(HSpriteGiveScreen *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->done) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 1, &a, 0);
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
void HSprite_GiveScreenDestroy(void);
void HSprite_GiveScreenDelete(void);
void HSprite_GiveScreenUpdate(void);
void TalkScreenMain_Draw(void);
void HSprite_GiveScreenDrawMain(void);
void HSprite_GiveScreenLoad(void);
void HSprite_GiveScreenPostVBlank(void);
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
u32 data_02178944[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *s_HSprite_GiveScreenInit_0[] = {
    (void *)HSprite_GiveScreenDestroy, (void *)HSprite_GiveScreenDelete, (void *)HSprite_GiveScreenUpdate,
    (void *)TalkScreenMain_Draw, (void *)HSprite_GiveScreenDrawMain, (void *)HSprite_GiveScreenLoad,
    (void *)HSprite_GiveScreenPostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_HSprite_GiveScreenInit_FR[] = "Equipe animale 1";
char s_Txt_HSprite_GiveScreenInit_1_FR[] = "Equipe bois et pierres";
char s_Txt_HSprite_GiveScreenInit_0[] = "Equipe animale 2";
char s_Txt_HSprite_GiveScreenInit_1[] = "Equipe r\xc2" "colte";
char s_Txt_HSprite_GiveScreenInit_2[] = "Equipe p\xc3" "che";
char s_Txt_HSprite_GiveScreenInit_3[] = "Equipe gu\xc2rison";
char s_Txt_HSprite_GiveScreenInit_4[] = "Equipe arrosage";
char s_Txt_HSprite_GiveScreenInit_DE[] = "Tier-Team 1";
char s_Txt_HSprite_GiveScreenInit_1_DE[] = "Holz- und Steinteam";
char s_Txt_HSprite_GiveScreenInit_5[] = "Tier-Team 2";
char s_Txt_HSprite_GiveScreenInit_6[] = "Ernte-Team";
char s_Txt_HSprite_GiveScreenInit_7[] = "Angel-Team";
char s_Txt_HSprite_GiveScreenInit_8[] = "Medizin-Team";
char s_Txt_HSprite_GiveScreenInit_9[] = "Bew\xbfsserungsteam";
char s_Txt_HSprite_GiveScreenInit_IT[] = "Squadra animali 1";
char s_Txt_HSprite_GiveScreenInit_1_IT[] = "Squadra legname e pietre";
char s_Txt_HSprite_GiveScreenInit_10[] = "Squadra animali 2";
char s_Txt_HSprite_GiveScreenInit_11[] = "Squadra raccolto";
char s_Txt_HSprite_GiveScreenInit_12[] = "Squadra pesca";
char s_Txt_HSprite_GiveScreenInit_13[] = "Squadra cure";
char s_Txt_HSprite_GiveScreenInit_14[] = "Squadra irrigazione";
char s_Txt_HSprite_GiveScreenInit_ES[] = "Equipo de animales 1";
char s_Txt_HSprite_GiveScreenInit_1_ES[] = "Equipo de limpieza";
char s_Txt_HSprite_GiveScreenInit_15[] = "Equipo de animales 2";
char s_Txt_HSprite_GiveScreenInit_16[] = "Equipo de cosecha";
char s_Txt_HSprite_GiveScreenInit_17[] = "Equipo de pesca";
char s_Txt_HSprite_GiveScreenInit_18[] = "Equipo de curaci\xcan";
char s_Txt_HSprite_GiveScreenInit_19[] = "Equipo de riego";
char s_Txt_HSprite_GiveScreenInit_EN[] = "Animal Team 1";
char s_Txt_HSprite_GiveScreenInit_1_EN[] = "Lumber Team";
char s_Txt_HSprite_GiveScreenInit_20[] = "Animal Team 2";
char s_Txt_HSprite_GiveScreenInit_21[] = "Harvest Team";
char s_Txt_HSprite_GiveScreenInit_22[] = "Fishing Team";
char s_Txt_HSprite_GiveScreenInit_23[] = "Healing Team";
char s_Txt_HSprite_GiveScreenInit_24[] = "Watering Team";
char s_Txt_HSprite_GiveScreenInit_25[] = "x";
char s_Txt_HSprite_GiveScreenInit_26[] = "&d";
char s_Txt_HSprite_GiveScreenInit_2_FR[] = "Choisis un lutin de r\xc2" "colte\navec le bouton A et le\nnombre avec la manette +.";
char s_Txt_HSprite_GiveScreenInit_2_DE[] = "Mit dem A-Knopf einen Wichtel\nund mit dem Steuerkreuz\neine Zahl w\xbfhlen.";
char s_Txt_HSprite_GiveScreenInit_2_IT[] = "Seleziona un Folletto del\nraccolto con il pulsante A e\nstabilisci il numero con la\npulsantiera di comando +.";
char s_Txt_HSprite_GiveScreenInit_2_ES[] = "Selecciona un duende de cose-\ncha con el bot\xcan A y decide el\nn\xcem. con el Panel de Control.";
char s_Txt_HSprite_GiveScreenInit_2_EN[] = "Select a Harvest Sprite with\nthe A Button, and decide the\nnumber with the Control Pad.";
char s_Txt_HSprite_GiveScreenUpdate_0[] = " ";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
