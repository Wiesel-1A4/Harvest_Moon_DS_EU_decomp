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
extern char data_02182210[];
extern char data_021822f8[];
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
extern const char data_021822fc[];
extern const char data_02182308[];
extern const char data_02182318[];
extern const char data_02182324[];
extern const char data_02182338[];
extern const char data_02182350[];
extern const char data_0218235c[];
extern const char data_02182368[];
extern const char data_02182378[];
extern const char data_02182384[];
extern const char data_02182390[];
extern const char data_021823a8[];
extern const char data_021823b0[];
extern const char data_021823bc[];
extern const char data_021823cc[];
extern const char data_021823d8[];
extern const char data_021823ec[];
extern const char data_02182404[];
extern const char data_0218240c[];
extern const char data_02182414[];
extern const char data_02182428[];
extern const char data_02182434[];
extern const char data_02182448[];
extern const char data_0218245c[];
extern const char data_02182464[];
extern const char data_02182470[];
extern const char data_02182480[];
extern const char data_02182488[];
extern const char data_02182494[];
extern const char data_021824a8[];
extern const char data_021824b4[];
extern const char data_021824c4[];
extern const char data_021824d4[];
extern const char data_021824e4[];
extern const char data_021824f4[];
extern const char data_02182508[];
extern char data_02191dfc[];
extern char data_02191ffc[];

void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void MenuState_DtorBody(void *self);

// 0x02051854
TutorialMenu *FarmTutorialMenu_Construct(TutorialMenu *self, StateMachine *owner) {
    MenuState_Construct(self, owner, 0x3e, 1);
    self->vtable = data_02182210;
    ConsObj_Construct(&self->res23B4);
    UI_BUTTON_CONSTRUCT(b, self->button23C0, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    TextWindow_Construct(self->obj240C, 0);
    TextRenderer_Construct(&self->obj29E4, 0);
    StateMachine_PostText(owner, data_021822f8, 0, 0, 0);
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
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, data_021822fc);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, data_02182308);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, data_02182318);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, data_02182324);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, data_02182338);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, data_02182350);
        }
    } else if (g_GameData->language == 3) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, data_0218235c);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, data_02182368);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, data_02182378);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, data_02182384);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, data_02182390);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, data_021823a8);
        }
    } else if (g_GameData->language == 4) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, data_021823b0);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, data_021823bc);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, data_021823cc);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, data_021823d8);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, data_021823ec);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, data_02182404);
        }
    } else if (g_GameData->language == 5) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, data_0218240c);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, data_02182414);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, data_02182428);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, data_02182434);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, data_02182448);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 11, data_0218245c);
        }
    } else if (g_GameData->language == 1) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, data_02182464);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, data_02182470);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, data_02182480);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, data_02182488);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 9, data_02182494);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, data_021824a8);
        }
    } else {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 1, data_021824b4);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 3, data_021824c4);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 5, data_021824d4);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 7, data_021824e4);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 9, data_021824f4);
        if (self->scriptCount == 6) {
            TextRenderer_Print(&self->obj29E4, self->obj240C, 6, 11, data_02182508);
        }
    }
    MIi_CpuCopyFast(data_02191dfc, &((IArray<u16> *)((u8 *)self + 0x1DB0))->At(0), data_02191ffc - data_02191dfc);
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
