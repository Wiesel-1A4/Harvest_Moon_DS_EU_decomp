// Harvest Sprite "Helpers' Rules" screen (SpriteHelpers.h).

#include "game/SpriteHelpers.h"
#include "game/GameData.h"
#include "game/PhoneMenu.h"

#define REG_BG0CNT (*(vu16 *)0x04000008)

extern "C" {

extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern u32 g_VramFreeOffset;
extern char data_02185350[];
extern char data_02185428[];
extern char data_02185440[];
extern char data_02185454[];
extern char data_0218546c[];
extern char data_02185480[];
extern char data_02185490[];
extern char data_021854a0[];
extern char data_021854b0[];
extern char data_021854c0[];
extern char data_021854d4[];
extern char data_021854dc[];
extern char data_021854ec[];
extern char data_021854f8[];
extern char data_0218550c[];
extern char data_02185518[];
extern char data_02185524[];
extern char data_02185534[];
extern char data_02185540[];
extern char data_02185554[];
extern char data_02185560[];
extern char data_02185568[];
extern char data_02185578[];
extern char data_0218558c[];
extern char data_021855a8[];
extern char data_021855bc[];
extern char data_021855d0[];
extern char data_021855e0[];
extern char data_021855f0[];
extern char data_02185604[];
extern char data_0218560c[];
extern char data_02185614[];
extern char data_02185628[];
extern char data_02185640[];
extern char data_02185654[];
extern char data_0218566c[];
extern char data_02185680[];
extern char data_02185694[];
extern char data_021856a4[];
extern char data_021856b4[];
extern char data_021856c0[];
extern char data_021856c8[];
extern char data_021856d8[];
extern char data_021856e8[];
extern char data_021856f4[];
extern char data_02185704[];
extern char data_02185714[];
extern char data_02185724[];
extern char data_02185734[];
extern char data_02185744[];
extern char data_02185750[];
TalkScreenState *TalkScreenMain_Construct(TalkScreenState *self, StateMachine *owner, int id, TalkArg *arg, int screen);
TalkScreenState *TalkScreenMain_DtorBody(TalkScreenState *self);
int TalkScreenMain_Update(TalkScreenState *self, PhoneMenuScene *scene);
void TalkScreenMain_DrawMain(TalkScreenState *self);
void TalkScreenMain_VBlank(TalkScreenState *self);
void TalkScreenMain_PostVBlank(TalkScreenState *self, int arg);
void TextRenderer_Construct(TextRenderer *self, int a1);
void TextRenderer_SetArea0Chr(TextRenderer *self, u16 chr);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
void TextRenderer_UseArea0(TextRenderer *self);
void TextRenderer_UseArea1(TextRenderer *self);
void TextWindow_Construct(TextWindow *self, int a1);
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);
void TextWindow_SetRows(TextWindow *self, int rows);
void TextWindow_Update(TextWindow *self, int a1);
void TextWindow_Draw(TextWindow *self, int a1);
void TextWindow_LoadVram(TextWindow *self);
void Fade_Start(int a0, int a1, int a2);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);
extern GameData *g_GameData;

/* Inline destructor body. */
static inline void SpriteRulesScreen_Destroy(SpriteRulesScreen *self) {
    SPRITE_TEXT_DESTROY(self);
    self->res2510.Destroy();
    TalkScreenMain_DtorBody(self);
}

/* Views of the callees as this constructor calls them ([SH2] block split): ConstructAt without a
   result, TextRenderer_Print returning its renderer. */
namespace rlview {
extern "C" void UiButtonSprite_ConstructAt(void *self, int a1, int a2, int a3, int x, int y);
extern "C" TextRenderer *TextRenderer_Print(TextRenderer *self, void *screen, int x, int y, const char *fmt, ...);
}

// 0x02062d94
SpriteRulesScreen *HSprite_RulesScreenInit(SpriteRulesScreen *self, StateMachine *owner) {
    TalkArg arg;
    u32 chr;

    arg.unk0 = 1;
    arg.sub = TalkArgSub(-1, -1, -1, -1, 0, 0, 0x29);
    TalkScreenMain_Construct(self, owner, 0x52, &arg, 3);
    self->vtable = data_02185350;
    ConsObj_Construct(&self->res2510);
    UI_BUTTON_CONSTRUCT(b, self->button251C, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    {
        UiButton *b2 = &self->button2560;
        rlview::UiButtonSprite_ConstructAt(b2, 0, 0, 0, 0, 0);
        b2->touch.vtable = (_ZTV11UiTouchBase + 0x8);
        b2->touch.x = -16;
        b2->touch.y = -4;
        b2->touch.w = 16;
        b2->touch.h = 16;
        b2->touch.state = 0;
        *(void **)b2 = (_ZTV12UiButtonBase + 0x8);
        b2->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    }
    TextWindow_Construct(&self->window, 1);
    TextRenderer_Construct(&self->text, 1);
    REG_BG0CNT = (REG_BG0CNT & ~3) | 2;
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x40);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), 3);
    TextWindow_SetScrollSpeed(&self->window, 0x30, 0);
    chr = g_VramFreeOffset >> 5;
    TextRenderer_SetArea0Chr(&self->text, chr);
    TextRenderer_UseArea0(&self->text);
    TextRenderer_SetArea1Chr(&self->text, chr);
    TextRenderer_UseArea1(&self->text);
    if (g_GameData->language == 2) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, data_02185428);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, data_02185440);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, data_02185454);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, data_0218546c);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, data_02185480);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, data_02185490);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, data_021854a0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, data_021854b0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, data_021854c0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, data_021854d4);
    } else if (g_GameData->language == 3) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, data_021854dc);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, data_021854ec);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, data_021854f8);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, data_0218550c);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, data_02185518);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, data_02185524);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, data_02185534);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, data_02185540);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, data_02185554);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, data_02185560);
    } else if (g_GameData->language == 4) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, data_02185568);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, data_02185578);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, data_0218558c);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, data_021855a8);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, data_021855bc);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, data_021855d0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, data_021855e0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, data_021855f0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, data_02185604);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, data_0218560c);
    } else if (g_GameData->language == 5) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, data_02185614);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, data_02185628);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, data_02185640);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, data_02185654);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, data_0218566c);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, data_02185680);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, data_02185694);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, data_021856a4);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, data_021856b4);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, data_021856c0);
    } else if (g_GameData->language == 1) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, data_021856c8);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, data_021856d8);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, data_021856e8);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, data_021856f4);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, data_02185704);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, data_02185714);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, data_02185724);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, data_02185734);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, data_02185744);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, data_02185750);
    }
    self->done = 0;
    TextWindow_SetRows(&self->window, 0x28);
    ListCursor_Init(&self->cursor, &self->button2560, 2, 7, 10);
    self->cursor.step = 4;
    Fade_Start(1, 1, 1);
    return self;
}

// 0x02063880
SpriteRulesScreen *HSprite_RulesScreenDestroy(SpriteRulesScreen *self) {
    SpriteRulesScreen_Destroy(self);
    return self;
}

// 0x02063928
SpriteRulesScreen *HSprite_RulesScreenDelete(SpriteRulesScreen *self) {
    SpriteRulesScreen_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x020639d8
int HSprite_RulesScreenUpdate(SpriteRulesScreen *self, PhoneMenuScene *scene) {
    s8 sel;
    if (TalkScreenMain_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    TextWindow_Update(&self->window, 0);
    sel = self->cursor.selected;
    if (ListCursor_Update(&self->cursor, (TextWindow *)&self->window, 1) == -1) {
        self->done = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        return 1;
    }
    if (sel != -1) {
        switch (sel) {
        case 0:
            ScriptMgr_RunScript(&scene->runner, 0x1f6, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 1:
            ScriptMgr_RunScript(&scene->runner, 0x1f4, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 2:
            ScriptMgr_RunScript(&scene->runner, 0x1fa, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 3:
            ScriptMgr_RunScript(&scene->runner, 0x1f8, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 4:
            ScriptMgr_RunScript(&scene->runner, 0x1fb, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 5:
            ScriptMgr_RunScript(&scene->runner, 0x1f5, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 6:
            ScriptMgr_RunScript(&scene->runner, 0x1fc, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 7:
            ScriptMgr_RunScript(&scene->runner, 0x1f7, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 8:
            ScriptMgr_RunScript(&scene->runner, 0x1f9, 0, 0, 0, 0, 0, 0, 0);
            break;
        case 9:
            self->done = 1;
            Fade_Start(6, 1, 1);
            Fade_Start(6, 1, 0);
            return 1;
        }
        self->cursor.selected = -1;
    }
    return 0;
}

// 0x02063ca0
void HSprite_RulesScreenDrawMain(SpriteRulesScreen *self) {
    TalkScreenMain_DrawMain(self);
    ListCursor_DrawSprite(&self->cursor, &self->button2560);
    TextWindow_Draw(&self->window, 1);
}

// 0x02063cd4
void HSprite_RulesScreenLoad(SpriteRulesScreen *self) {
    TalkScreenMain_VBlank(self);
    TextWindow_LoadVram(&self->window);
}

// 0x02063cf0
void HSprite_RulesScreenPostVBlank(SpriteRulesScreen *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->done) {
        StateArg sa;
        sa.unk0 = 0;
        StateMachine_ChangeState(self->owner, 1, &sa, 0);
        return;
    }
    TalkScreenMain_PostVBlank(self, arg);
}

}  // extern "C"
