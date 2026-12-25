#include "game/UiScreen.h"
#include "game/MenuState.h"
#include "game/GameData.h"

BOOL GetEventFlag(u32 id);

extern "C" {
void MenuState_Construct(void *self, StateMachine *owner, int id, int screen);
void TextWindow_Construct(void *self, int main);
void TextRenderer_Construct(void *self, int main);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(void *win, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(void *win, int a1, int a2);
void TextRenderer_SetArea1Chr(void *self, u16 chr);
void TextRenderer_UseArea1(void *self);
int TextRenderer_Print(void *self, void *screen, int x, int y, const char *fmt, ...);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void Fade_Start(int a0, int a1, int a2);
extern char vtbl_FarmTutorialMenu[];
extern char s_Txt_FarmTutorialMenu_Construct_0[];
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
extern const char s_Txt_FarmTutorialMenu_Construct_FR[];
extern const char s_Txt_FarmTutorialMenu_Construct_1_FR[];
extern const char s_Txt_FarmTutorialMenu_Construct_2_FR[];
extern const char s_Txt_FarmTutorialMenu_Construct_1[];
extern const char s_Txt_FarmTutorialMenu_Construct_2[];
extern const char s_Txt_FarmTutorialMenu_Construct_3[];
extern const char s_Txt_FarmTutorialMenu_Construct_DE[];
extern const char s_Txt_FarmTutorialMenu_Construct_1_DE[];
extern const char s_Txt_FarmTutorialMenu_Construct_2_DE[];
extern const char s_Txt_FarmTutorialMenu_Construct_4[];
extern const char s_Txt_FarmTutorialMenu_Construct_5[];
extern const char s_Txt_FarmTutorialMenu_Construct_6[];
extern const char s_Txt_FarmTutorialMenu_Construct_IT[];
extern const char s_Txt_FarmTutorialMenu_Construct_1_IT[];
extern const char s_Txt_FarmTutorialMenu_Construct_2_IT[];
extern const char s_Txt_FarmTutorialMenu_Construct_7[];
extern const char s_Txt_FarmTutorialMenu_Construct_8[];
extern const char s_Txt_FarmTutorialMenu_Construct_9[];
extern const char s_Txt_FarmTutorialMenu_Construct_ES[];
extern const char s_Txt_FarmTutorialMenu_Construct_1_ES[];
extern const char s_Txt_FarmTutorialMenu_Construct_2_ES[];
extern const char s_Txt_FarmTutorialMenu_Construct_10[];
extern const char s_Txt_FarmTutorialMenu_Construct_11[];
extern const char s_Txt_FarmTutorialMenu_Construct_12[];
extern const char s_Txt_FarmTutorialMenu_Construct_EN[];
extern const char s_Txt_FarmTutorialMenu_Construct_1_EN[];
extern const char s_Txt_FarmTutorialMenu_Construct_2_EN[];
extern const char s_Txt_FarmTutorialMenu_Construct_13[];
extern const char s_Txt_FarmTutorialMenu_Construct_14[];
extern const char s_Txt_FarmTutorialMenu_Construct_15[];
extern const char s_Txt_FarmTutorialMenu_Construct_16[];
extern const char s_Txt_FarmTutorialMenu_Construct_17[];
extern const char s_Txt_FarmTutorialMenu_Construct_18[];
extern const char s_Txt_FarmTutorialMenu_Construct_19[];
extern const char s_Txt_FarmTutorialMenu_Construct_20[];
extern const char s_Txt_FarmTutorialMenu_Construct_21[];
extern char s_TextBoxScreen[];
extern char s_WindowMode1Cells[];

void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void MenuState_DtorBody(void *self);

// 0x02051854
TutorialMenu *FarmTutorialMenu_Construct(TutorialMenu *self, StateMachine *owner) {
    MenuState_Construct(self, owner, 0x3e, 1);
    self->vtable = vtbl_FarmTutorialMenu;
    ConsObj_Construct(&self->res23B4);
    UI_BUTTON_CONSTRUCT(b, self->button23C0, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    TextWindow_Construct(self->obj240C, 0);
    TextRenderer_Construct(&self->obj29E4, 0);
    StateMachine_PostText(owner, s_Txt_FarmTutorialMenu_Construct_0, 0, 0, 0);
    ConsObj_Load(&self->res23B4, 5, 0x20, 3, 0);
    CellSprite_LoadCells(&self->button23C0, &self->res23B4, 0);
    self->button23C0.pos.x = 0x1000;
    self->button23C0.pos.y = 0xb400;
    self->button23C0.touch.x = -0x10;
    self->button23C0.touch.y = -0xc;
    self->button23C0.touch.w = 0x20;
    self->button23C0.touch.h = 0x18;
    self->scriptCount = GetEventFlag(0xb7) ? 6 : 5;
    TextWindow_Setup(self->obj240C, 4, 8, 0x1c, 0x10, 0x10);
    TextWindow_FillFrame(self->obj240C, &((MenuState *)self)->screen.arr.At(0), 1);
    TextWindow_SetScrollSpeed(self->obj240C, 0x10, 0);
    TextRenderer_SetArea1Chr(&self->obj29E4, g_VramFreeOffset >> 5);
    TextRenderer_UseArea1(&self->obj29E4);
    if (g_GameData->language == 2) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, s_Txt_FarmTutorialMenu_Construct_FR);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, s_Txt_FarmTutorialMenu_Construct_1_FR);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, s_Txt_FarmTutorialMenu_Construct_2_FR);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, s_Txt_FarmTutorialMenu_Construct_1);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, s_Txt_FarmTutorialMenu_Construct_2);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, s_Txt_FarmTutorialMenu_Construct_3);
        }
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, s_Txt_FarmTutorialMenu_Construct_DE);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, s_Txt_FarmTutorialMenu_Construct_1_DE);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, s_Txt_FarmTutorialMenu_Construct_2_DE);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, s_Txt_FarmTutorialMenu_Construct_4);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, s_Txt_FarmTutorialMenu_Construct_5);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, s_Txt_FarmTutorialMenu_Construct_6);
        }
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, s_Txt_FarmTutorialMenu_Construct_IT);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, s_Txt_FarmTutorialMenu_Construct_1_IT);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, s_Txt_FarmTutorialMenu_Construct_2_IT);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, s_Txt_FarmTutorialMenu_Construct_7);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, s_Txt_FarmTutorialMenu_Construct_8);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, s_Txt_FarmTutorialMenu_Construct_9);
        }
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, s_Txt_FarmTutorialMenu_Construct_ES);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, s_Txt_FarmTutorialMenu_Construct_1_ES);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, s_Txt_FarmTutorialMenu_Construct_2_ES);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, s_Txt_FarmTutorialMenu_Construct_10);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, s_Txt_FarmTutorialMenu_Construct_11);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 11, s_Txt_FarmTutorialMenu_Construct_12);
        }
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, s_Txt_FarmTutorialMenu_Construct_EN);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, s_Txt_FarmTutorialMenu_Construct_1_EN);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, s_Txt_FarmTutorialMenu_Construct_2_EN);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, s_Txt_FarmTutorialMenu_Construct_13);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, s_Txt_FarmTutorialMenu_Construct_14);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, s_Txt_FarmTutorialMenu_Construct_15);
        }
    } else {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 1, s_Txt_FarmTutorialMenu_Construct_16);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 3, s_Txt_FarmTutorialMenu_Construct_17);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 5, s_Txt_FarmTutorialMenu_Construct_18);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 7, s_Txt_FarmTutorialMenu_Construct_19);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 9, s_Txt_FarmTutorialMenu_Construct_20);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, s_Txt_FarmTutorialMenu_Construct_21);
        }
    }
    MIi_CpuCopyFast(s_TextBoxScreen, &((IArray<u16> *)((u8 *)self + 0x1DB0))->At(0), s_WindowMode1Cells - s_TextBoxScreen);
    self->selected = -1;
    self->closing = 0;
    Fade_Start(2, 1, 0);
    return self;
}

// 0x02052114
TutorialMenu *FarmTutorialMenu_Dtor(TutorialMenu *self) {
    HeapArrayU8_Destroy(&self->obj29E4);
    HeapArrayU16_Dtor2(self->obj29D8);
    SizeBase_Dtor(self->obj29CC);
    HeapArrayU16_Dtor2(self->obj2418);
    SizeBase_Dtor(self->obj240C);
    self->res23B4.Destroy();
    MenuState_DtorBody(self);
    return self;
}

// 0x020521bc
TutorialMenu *FarmTutorialMenu_DeletingDtor(TutorialMenu *self) {
    HeapArrayU8_Destroy(&self->obj29E4);
    HeapArrayU16_Dtor2(self->obj29D8);
    SizeBase_Dtor(self->obj29CC);
    HeapArrayU16_Dtor2(self->obj2418);
    SizeBase_Dtor(self->obj240C);
    self->res23B4.Destroy();
    MenuState_DtorBody(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void FarmTutorialMenu_Dtor(void);
void FarmTutorialMenu_DeletingDtor(void);
void FarmTutorialMenu_Update(void);
void FarmTutorialMenu_Draw(void);
void State_DefaultDrawMain(void);
void FarmTutorialMenu_Load(void);
void FarmTutorialMenu_PostVBlank(void);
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
#pragma explicit_zero_data on
u32 data_021821f8[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_FarmTutorialMenu[] = {
    (void *)FarmTutorialMenu_Dtor, (void *)FarmTutorialMenu_DeletingDtor, (void *)FarmTutorialMenu_Update,
    (void *)FarmTutorialMenu_Draw, (void *)State_DefaultDrawMain, (void *)FarmTutorialMenu_Load,
    (void *)FarmTutorialMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_FarmTutorialMenu_Construct_0[] = "";
char s_Txt_FarmTutorialMenu_Construct_FR[] = "Cultiver";
char s_Txt_FarmTutorialMenu_Construct_1_FR[] = "Terre cultiv\xc2" "e";
char s_Txt_FarmTutorialMenu_Construct_2_FR[] = "R\xc2" "coltes";
char s_Txt_FarmTutorialMenu_Construct_1[] = "Arbres fruitiers";
char s_Txt_FarmTutorialMenu_Construct_2[] = "Am\xc2lioration qualit\xc2";
char s_Txt_FarmTutorialMenu_Construct_3[] = "Champignons";
char s_Txt_FarmTutorialMenu_Construct_DE[] = "Beackern";
char s_Txt_FarmTutorialMenu_Construct_1_DE[] = "Beackertes Land";
char s_Txt_FarmTutorialMenu_Construct_2_DE[] = "Feldfr\xd0" "chte";
char s_Txt_FarmTutorialMenu_Construct_4[] = "Obstb\xbfume";
char s_Txt_FarmTutorialMenu_Construct_5[] = "Qualit\xbftsverbesserung";
char s_Txt_FarmTutorialMenu_Construct_6[] = "Pilze";
char s_Txt_FarmTutorialMenu_Construct_IT[] = "Coltivare";
char s_Txt_FarmTutorialMenu_Construct_1_IT[] = "Terra coltivata";
char s_Txt_FarmTutorialMenu_Construct_2_IT[] = "Raccolti";
char s_Txt_FarmTutorialMenu_Construct_7[] = "Alberi da frutto";
char s_Txt_FarmTutorialMenu_Construct_8[] = "Miglioramento qualit\xbc";
char s_Txt_FarmTutorialMenu_Construct_9[] = "Funghi";
char s_Txt_FarmTutorialMenu_Construct_ES[] = "Cultivo";
char s_Txt_FarmTutorialMenu_Construct_1_ES[] = "Tierra cultivada";
char s_Txt_FarmTutorialMenu_Construct_2_ES[] = "Cosechas";
char s_Txt_FarmTutorialMenu_Construct_10[] = "\xa7rboles frutales";
char s_Txt_FarmTutorialMenu_Construct_11[] = "Mejora de calidad";
char s_Txt_FarmTutorialMenu_Construct_12[] = "Setas";
char s_Txt_FarmTutorialMenu_Construct_EN[] = "Cultivating";
char s_Txt_FarmTutorialMenu_Construct_1_EN[] = "Cultivated Land";
char s_Txt_FarmTutorialMenu_Construct_2_EN[] = "Crops";
char s_Txt_FarmTutorialMenu_Construct_13[] = "Fruit Trees";
char s_Txt_FarmTutorialMenu_Construct_14[] = "Quality Improvement";
char s_Txt_FarmTutorialMenu_Construct_15[] = "Mushrooms";
char s_Txt_FarmTutorialMenu_Construct_16[] = "\x90\xae\x92n\x82\xcc\x82\xb5\x82\xa9\x82\xbd";
char s_Txt_FarmTutorialMenu_Construct_17[] = "\x8dk\x8d\xec\x92n\x82\xc9\x82\xc2\x82\xa2\x82\xc4";
char s_Txt_FarmTutorialMenu_Construct_18[] = "\x8d\xec\x95\xa8\x82\xc9\x82\xc2\x82\xa2\x82\xc4";
char s_Txt_FarmTutorialMenu_Construct_19[] = "\x89\xca\x8e\xf7\x82\xc9\x82\xc2\x82\xa2\x82\xc4";
char s_Txt_FarmTutorialMenu_Construct_20[] = "\x95i\x8e\xbf\x89\xfc\x97\xc7\x82\xc9\x82\xc2\x82\xa2\x82\xc4";
char s_Txt_FarmTutorialMenu_Construct_21[] = "\x82\xab\x82\xcc\x82\xb1\x82\xc9\x82\xc2\x82\xa2\x82\xc4";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
