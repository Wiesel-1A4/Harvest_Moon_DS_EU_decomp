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
extern char s_TalkState_Construct_1[];
extern char s_WindowMode1_Construct_0[];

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
    MIi_CpuCopyFast(s_TalkState_Construct_1, &((IArray<u16> *)((u8 *)self + 0x1DB0))->At(0), s_WindowMode1_Construct_0 - s_TalkState_Construct_1);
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
