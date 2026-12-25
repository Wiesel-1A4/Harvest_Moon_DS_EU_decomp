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
extern char s_HSprite_RulesScreenInit_0[];
extern char s_Txt_HSprite_RulesScreenInit_FR[];
extern char s_Txt_HSprite_RulesScreenInit_1_FR[];
extern char s_Txt_HSprite_RulesScreenInit_2_FR[];
extern char s_Txt_HSprite_RulesScreenInit_0[];
extern char s_Txt_HSprite_RulesScreenInit_1[];
extern char s_Txt_HSprite_RulesScreenInit_2[];
extern char s_Txt_HSprite_RulesScreenInit_3[];
extern char s_Txt_HSprite_RulesScreenInit_4[];
extern char s_Txt_HSprite_RulesScreenInit_5[];
extern char s_Txt_HSprite_RulesScreenInit_6[];
extern char s_Txt_HSprite_RulesScreenInit_DE[];
extern char s_Txt_HSprite_RulesScreenInit_1_DE[];
extern char s_Txt_HSprite_RulesScreenInit_2_DE[];
extern char s_Txt_HSprite_RulesScreenInit_7[];
extern char s_Txt_HSprite_RulesScreenInit_8[];
extern char s_Txt_HSprite_RulesScreenInit_9[];
extern char s_Txt_HSprite_RulesScreenInit_10[];
extern char s_Txt_HSprite_RulesScreenInit_11[];
extern char s_Txt_HSprite_RulesScreenInit_12[];
extern char s_Txt_HSprite_RulesScreenInit_13[];
extern char s_Txt_HSprite_RulesScreenInit_IT[];
extern char s_Txt_HSprite_RulesScreenInit_1_IT[];
extern char s_Txt_HSprite_RulesScreenInit_2_IT[];
extern char s_Txt_HSprite_RulesScreenInit_14[];
extern char s_Txt_HSprite_RulesScreenInit_15[];
extern char s_Txt_HSprite_RulesScreenInit_16[];
extern char s_Txt_HSprite_RulesScreenInit_17[];
extern char s_Txt_HSprite_RulesScreenInit_18[];
extern char s_Txt_HSprite_RulesScreenInit_19[];
extern char s_Txt_HSprite_RulesScreenInit_20[];
extern char s_Txt_HSprite_RulesScreenInit_ES[];
extern char s_Txt_HSprite_RulesScreenInit_1_ES[];
extern char s_Txt_HSprite_RulesScreenInit_2_ES[];
extern char s_Txt_HSprite_RulesScreenInit_21[];
extern char s_Txt_HSprite_RulesScreenInit_22[];
extern char s_Txt_HSprite_RulesScreenInit_23[];
extern char s_Txt_HSprite_RulesScreenInit_24[];
extern char s_Txt_HSprite_RulesScreenInit_25[];
extern char s_Txt_HSprite_RulesScreenInit_26[];
extern char s_Txt_HSprite_RulesScreenInit_27[];
extern char s_Txt_HSprite_RulesScreenInit_EN[];
extern char s_Txt_HSprite_RulesScreenInit_1_EN[];
extern char s_Txt_HSprite_RulesScreenInit_2_EN[];
extern char s_Txt_HSprite_RulesScreenInit_28[];
extern char s_Txt_HSprite_RulesScreenInit_29[];
extern char s_Txt_HSprite_RulesScreenInit_30[];
extern char s_Txt_HSprite_RulesScreenInit_31[];
extern char s_Txt_HSprite_RulesScreenInit_32[];
extern char s_Txt_HSprite_RulesScreenInit_33[];
extern char s_Txt_HSprite_RulesScreenInit_34[];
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
    self->vtable = s_HSprite_RulesScreenInit_0;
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
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, s_Txt_HSprite_RulesScreenInit_FR);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, s_Txt_HSprite_RulesScreenInit_1_FR);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, s_Txt_HSprite_RulesScreenInit_2_FR);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, s_Txt_HSprite_RulesScreenInit_0);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, s_Txt_HSprite_RulesScreenInit_1);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, s_Txt_HSprite_RulesScreenInit_2);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, s_Txt_HSprite_RulesScreenInit_3);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, s_Txt_HSprite_RulesScreenInit_4);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, s_Txt_HSprite_RulesScreenInit_5);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, s_Txt_HSprite_RulesScreenInit_6);
    } else if (g_GameData->language == 3) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, s_Txt_HSprite_RulesScreenInit_DE);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, s_Txt_HSprite_RulesScreenInit_1_DE);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, s_Txt_HSprite_RulesScreenInit_2_DE);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, s_Txt_HSprite_RulesScreenInit_7);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, s_Txt_HSprite_RulesScreenInit_8);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, s_Txt_HSprite_RulesScreenInit_9);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, s_Txt_HSprite_RulesScreenInit_10);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, s_Txt_HSprite_RulesScreenInit_11);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, s_Txt_HSprite_RulesScreenInit_12);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, s_Txt_HSprite_RulesScreenInit_13);
    } else if (g_GameData->language == 4) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, s_Txt_HSprite_RulesScreenInit_IT);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, s_Txt_HSprite_RulesScreenInit_1_IT);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, s_Txt_HSprite_RulesScreenInit_2_IT);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, s_Txt_HSprite_RulesScreenInit_14);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, s_Txt_HSprite_RulesScreenInit_15);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, s_Txt_HSprite_RulesScreenInit_16);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, s_Txt_HSprite_RulesScreenInit_17);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, s_Txt_HSprite_RulesScreenInit_18);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, s_Txt_HSprite_RulesScreenInit_19);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, s_Txt_HSprite_RulesScreenInit_20);
    } else if (g_GameData->language == 5) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, s_Txt_HSprite_RulesScreenInit_ES);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, s_Txt_HSprite_RulesScreenInit_1_ES);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, s_Txt_HSprite_RulesScreenInit_2_ES);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, s_Txt_HSprite_RulesScreenInit_21);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, s_Txt_HSprite_RulesScreenInit_22);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, s_Txt_HSprite_RulesScreenInit_23);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, s_Txt_HSprite_RulesScreenInit_24);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, s_Txt_HSprite_RulesScreenInit_25);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, s_Txt_HSprite_RulesScreenInit_26);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, s_Txt_HSprite_RulesScreenInit_27);
    } else if (g_GameData->language == 1) {
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 2, s_Txt_HSprite_RulesScreenInit_EN);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 6, s_Txt_HSprite_RulesScreenInit_1_EN);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 10, s_Txt_HSprite_RulesScreenInit_2_EN);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 14, s_Txt_HSprite_RulesScreenInit_28);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 18, s_Txt_HSprite_RulesScreenInit_29);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 22, s_Txt_HSprite_RulesScreenInit_30);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 26, s_Txt_HSprite_RulesScreenInit_31);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 30, s_Txt_HSprite_RulesScreenInit_32);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 34, s_Txt_HSprite_RulesScreenInit_33);
        rlview::TextRenderer_Print(&self->text, &self->window, 6, 38, s_Txt_HSprite_RulesScreenInit_34);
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

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void HSprite_RulesScreenDestroy(void);
void HSprite_RulesScreenDelete(void);
void HSprite_RulesScreenUpdate(void);
void TalkScreenMain_Draw(void);
void HSprite_RulesScreenDrawMain(void);
void HSprite_RulesScreenLoad(void);
void HSprite_RulesScreenPostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void TalkState_OnMessage(void);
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
u32 data_02185338[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *s_HSprite_RulesScreenInit_0[] = {
    (void *)HSprite_RulesScreenDestroy, (void *)HSprite_RulesScreenDelete, (void *)HSprite_RulesScreenUpdate,
    (void *)TalkScreenMain_Draw, (void *)HSprite_RulesScreenDrawMain, (void *)HSprite_RulesScreenLoad,
    (void *)HSprite_RulesScreenPostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)TalkState_OnMessage, NULL,
    NULL, (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
    NULL, NULL, (void *)HeapArrayU8_Dtor,
    (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst,
    (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size,
    (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset,
    NULL, NULL, (void *)HeapArrayU16_Dtor,
    (void *)HeapArrayU16_DeletingDtor, (void *)_ZN9HeapArrayItE5BeginEv, (void *)_ZNK9HeapArrayItE5BeginEv,
    (void *)_ZN9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE3EndEv, (void *)_ZNK9HeapArrayItE4SizeEv,
    (void *)_ZN9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE2AtEi, (void *)_ZNK9HeapArrayItE6OffsetEv,
};
char s_Txt_HSprite_RulesScreenInit_FR[] = "R\xc1gles pour les aides";
char s_Txt_HSprite_RulesScreenInit_1_FR[] = "Equipe Animaux 1";
char s_Txt_HSprite_RulesScreenInit_2_FR[] = "Equipe Bois et pierres";
char s_Txt_HSprite_RulesScreenInit_0[] = "Equipe Animaux 2";
char s_Txt_HSprite_RulesScreenInit_1[] = "Equipe R\xc2" "colte";
char s_Txt_HSprite_RulesScreenInit_2[] = "Equipe Soins";
char s_Txt_HSprite_RulesScreenInit_3[] = "Equipe P\xc3" "che";
char s_Txt_HSprite_RulesScreenInit_4[] = "Equipe Arrosage";
char s_Txt_HSprite_RulesScreenInit_5[] = "Cadeau pour lutin";
char s_Txt_HSprite_RulesScreenInit_6[] = "Quitter";
char s_Txt_HSprite_RulesScreenInit_DE[] = "Helferregeln";
char s_Txt_HSprite_RulesScreenInit_1_DE[] = "Tier-Team 1";
char s_Txt_HSprite_RulesScreenInit_2_DE[] = "Holz- und Steinteam";
char s_Txt_HSprite_RulesScreenInit_7[] = "Tier-Team 2";
char s_Txt_HSprite_RulesScreenInit_8[] = "Ernte-Team";
char s_Txt_HSprite_RulesScreenInit_9[] = "Medizin-Team";
char s_Txt_HSprite_RulesScreenInit_10[] = "Angel-Team";
char s_Txt_HSprite_RulesScreenInit_11[] = "Bew\xbfsserungsteam";
char s_Txt_HSprite_RulesScreenInit_12[] = "Geschenke";
char s_Txt_HSprite_RulesScreenInit_13[] = "Beenden";
char s_Txt_HSprite_RulesScreenInit_IT[] = "Regole aiutanti";
char s_Txt_HSprite_RulesScreenInit_1_IT[] = "Squadra animali 1";
char s_Txt_HSprite_RulesScreenInit_2_IT[] = "Squadra legname e pietre";
char s_Txt_HSprite_RulesScreenInit_14[] = "Squadra animali 2";
char s_Txt_HSprite_RulesScreenInit_15[] = "Squadra raccolto";
char s_Txt_HSprite_RulesScreenInit_16[] = "Squadra cure";
char s_Txt_HSprite_RulesScreenInit_17[] = "Squadra pesca";
char s_Txt_HSprite_RulesScreenInit_18[] = "Squadra irrigazione";
char s_Txt_HSprite_RulesScreenInit_19[] = "Doni";
char s_Txt_HSprite_RulesScreenInit_20[] = "Esci";
char s_Txt_HSprite_RulesScreenInit_ES[] = "Reglas de ayudantes";
char s_Txt_HSprite_RulesScreenInit_1_ES[] = "Equipo de animales 1";
char s_Txt_HSprite_RulesScreenInit_2_ES[] = "Equipo de limpieza";
char s_Txt_HSprite_RulesScreenInit_21[] = "Equipo de animales 2";
char s_Txt_HSprite_RulesScreenInit_22[] = "Equipo de cosecha";
char s_Txt_HSprite_RulesScreenInit_23[] = "Equipo de curaci\xcan";
char s_Txt_HSprite_RulesScreenInit_24[] = "Equipo de pesca";
char s_Txt_HSprite_RulesScreenInit_25[] = "Equipo de riego";
char s_Txt_HSprite_RulesScreenInit_26[] = "Descripci\xcan";
char s_Txt_HSprite_RulesScreenInit_27[] = "Salir";
char s_Txt_HSprite_RulesScreenInit_EN[] = "Helpers' Rules";
char s_Txt_HSprite_RulesScreenInit_1_EN[] = "Animal Team 1";
char s_Txt_HSprite_RulesScreenInit_2_EN[] = "Lumber Team";
char s_Txt_HSprite_RulesScreenInit_28[] = "Animal Team 2";
char s_Txt_HSprite_RulesScreenInit_29[] = "Harvest Team";
char s_Txt_HSprite_RulesScreenInit_30[] = "Healing Team";
char s_Txt_HSprite_RulesScreenInit_31[] = "Fishing Team";
char s_Txt_HSprite_RulesScreenInit_32[] = "Watering Team";
char s_Txt_HSprite_RulesScreenInit_33[] = "Description";
char s_Txt_HSprite_RulesScreenInit_34[] = "Quit";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
