#include "game/UiScreen.h"
#include "game/ScriptVM.h"
#include "game/TextPrinter.h"
#include "game/MenuState.h"
#include "game/GameData.h"



/* Player object of the scene (+0x7A0; layout unknown), as in src/tutorial_menu_0205226c.cpp. */
struct SceneMap {
    u8 unk0[0x10];
    s16 map;  /* 0x10 */
};

/* The in-game scene passed to the states' frame functions (src/tutorial_menu_0205226c.cpp). */
struct GameScene {
    u8 unk0[8];                 /* 0x0000 */
    ScriptRunner runner;        /* 0x0008 */
    u8 unk38C[0x440 - 0x38C];
    u8 unk440;                  /* 0x0440 */
    u8 unk441[0x51C - 0x441];
    u8 unk51C;                  /* 0x051C */
    u8 unk51D[0x7A0 - 0x51D];
    SceneMap *unk7A0;           /* 0x07A0 */
    u8 unk7A4[0xC8C - 0x7A4];
    u8 unkC8C;                  /* 0x0C8C */
};

/* obj240C + obj2418 of TutorialMenu: the list's TextWindow (game/TextPrinter.h). */
static inline TextWindow *GetList(TutorialMenu *self) {
    return (TextWindow *)self->obj240C;
}

/* The animal tutorial menu: TutorialMenu (text renderer at 0x29E4, 0x30 bytes) + the script id per list row. */
struct AnimalTutorialMenu : TutorialMenu {
    u8 unk29F0[0x24];   /* 0x29F0: rest of the text renderer */
    u16 scripts[8];     /* 0x2A14 */
};

/* Script id of list row i. */
static inline u16 *AtmScripts(TutorialMenu *self) {
    return ((AnimalTutorialMenu *)self)->scripts;
}

extern "C" {
void AnimalTutorialMenu_SelectRow(TutorialMenu *self, int index);
void MenuState_Construct(void *self, StateMachine *owner, int id, int screen);
void TextWindow_Construct(void *self, int main);
void TextRenderer_Construct(void *self, int main);
extern "C++" BOOL GetEventFlag(u32 id);
void TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
void TextWindow_FillFrame(void *win, u16 *screen, int a2);
void TextWindow_SetScrollSpeed(void *win, int a1, int a2);
void TextRenderer_SetArea1Chr(void *self, u16 chr);
void TextRenderer_UseArea1(void *self);
int TextRenderer_Print(void *self, void *screen, int x, int y, const char *fmt, ...);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
void Fade_Start(int a0, int a1, int a2);
extern char vtbl_AnimalTutorialMenu[];
extern char s_AnimalTutorialMenu_Construct_1[];
extern u32 g_VramFreeOffset;
extern GameData *g_GameData;
extern const char *const s_AnimalTutorialMenu_Construct_0[];  /* 9 texts per language */
extern char s_TalkState_Construct_1[];
extern char s_WindowMode1_Construct_0[];
int Sound_PlaySeq(int se, int a1);
int MenuState_Update(void *self, GameScene *scene);
void TextWindow_Update(void *self, int a1);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);
BOOL Horse_IsRidden(void);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5,
                         int a6);
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchX;
extern volatile u16 g_TouchY;

void SizeBase_Dtor(void *self);
void HeapArrayU16_Dtor2(void *self);
void MenuState_DtorBody(void *self);
void MenuState_Draw(void *self);
void MenuState_Load(void *self);
void MenuState_PostVBlank(void *self, int arg);
void ScreenBuf_SetPalette(void *self, int a1, int a2, int a3, int a4, int a5);
void TextWindow_Draw(void *self, int a1);
void TextWindow_LoadVram(void *self);


}  // extern "C"
namespace atmret {
extern "C" TextWindow *TextWindow_Setup(void *win, int x, int y, int w, int h, int rows);
}
extern "C" {
// 0x02050e10
/* `(1 - lang) * -9` is the ROM's rsb/mvn/mul; that spelling has one pcode less, so the atmret:: return view puts
   the 100-pcode block split back in its place (scheduling.md [DR3]). */
AnimalTutorialMenu *AnimalTutorialMenu_Construct(AnimalTutorialMenu *self, StateMachine *owner) {
    MenuState_Construct(self, owner, 0x3f, 1);
    self->vtable = vtbl_AnimalTutorialMenu;
    ConsObj_Construct(&self->res23B4);
    UI_BUTTON_CONSTRUCT(b, self->button23C0, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    TextWindow_Construct(self->obj240C, 0);
    TextRenderer_Construct(&self->obj29E4, 0);
    StateMachine_PostText(owner, s_AnimalTutorialMenu_Construct_1, 0, 0, 0);
    ConsObj_Load(&self->res23B4, 5, 0x20, 3, 0);
    CellSprite_LoadCells(&self->button23C0, &self->res23B4, 0);
    self->button23C0.pos.x = 0x1000;
    self->button23C0.pos.y = 0xb400;
    self->button23C0.touch.x = -0x10;
    self->button23C0.touch.y = -0xc;
    self->button23C0.touch.w = 0x20;
    self->button23C0.touch.h = 0x18;
    BOOL f1 = GetEventFlag(0xb6);
    BOOL f2 = GetEventFlag(0xb8);
    self->scriptCount = 4;
    self->scripts[0] = 0xa3;
    self->scripts[1] = 0x9f;
    self->scripts[2] = 0xa6;
    self->scripts[3] = 0xa2;
    if (f1) {
        self->scripts[4] = 0xa0;
        self->scriptCount++;
    }
    if (f2) {
        self->scripts[self->scriptCount] = 0xa5;
        self->scripts[self->scriptCount + 1] = 0x9e;
        self->scripts[self->scriptCount + 2] = 0xa4;
        self->scripts[self->scriptCount + 3] = 0xa1;
        self->scriptCount += 4;
    }
    u32 n = self->scriptCount;
    if (n <= 7) {
        n = 7;
    }
    atmret::TextWindow_Setup(self->obj240C, 4, 8, 0x1c, 0x10, n * 2 + 2);
    TextWindow_FillFrame(self->obj240C, &((MenuState *)self)->screen.arr.At(0), 1);
    TextWindow_SetScrollSpeed(self->obj240C, 0x10, 0);
    TextRenderer_SetArea1Chr(&self->obj29E4, g_VramFreeOffset >> 5);
    TextRenderer_UseArea1(&self->obj29E4);
    TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 1, s_AnimalTutorialMenu_Construct_0[(1 - g_GameData->language) * -9]);
    TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 3, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 8]);
    TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 5, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 7]);
    TextRenderer_Print(&self->obj29E4, self->obj240C, 4, 7, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 6]);
    int y = 9;
    if (f1) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, y, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 5]);
        y += 2;
    }
    if (f2) {
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, y, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 4]);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, y + 2, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 3]);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, y + 4, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 2]);
        TextRenderer_Print(&self->obj29E4, self->obj240C, 4, y + 6, s_AnimalTutorialMenu_Construct_0[g_GameData->language * 9 - 1]);
    }
    MIi_CpuCopyFast(s_TalkState_Construct_1, &((IArray<u16> *)((u8 *)self + 0x1DB0))->At(0), s_WindowMode1_Construct_0 - s_TalkState_Construct_1);
    self->selected = -1;
    self->closing = 0;
    Fade_Start(2, 1, 0);
    return self;
}

// 0x020513d4
TutorialMenu *AnimalTutorialMenu_Dtor(TutorialMenu *self) {
    HeapArrayU8_Destroy(&self->obj29E4);
    HeapArrayU16_Dtor2(self->obj29D8);
    SizeBase_Dtor(self->obj29CC);
    HeapArrayU16_Dtor2(self->obj2418);
    SizeBase_Dtor(self->obj240C);
    self->res23B4.Destroy();
    MenuState_DtorBody(self);
    return self;
}

// 0x0205147c
TutorialMenu *AnimalTutorialMenu_DeletingDtor(TutorialMenu *self) {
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

// 0x0205152c
int AnimalTutorialMenu_Update(TutorialMenu *self, GameScene *scene) {
    if (Fade_IsActive(0)) {
        return 0;
    }
    self->button23C0.VCall3();
    if (self->button23C0.touch.state == 1) {
        Sound_PlaySeq(0x6d, 2);
        self->closing = 1;
        Fade_Start(7, 1, 0);
        return 0;
    }
    if (MenuState_Update(self, scene)) {
        return 0;
    }
    TextWindow_Update(self->obj240C, 1);
    int x;
    int row;
    if ((g_TouchFlags & 8) && (x = g_TouchX >> 3) >= 4 && x < 0x1d &&
        (u32)(row = ((g_TouchY >> 3) - 9) >> 1) < 7 && (u32)row < self->scriptCount) {
        int index = row + (GetList(self)->scrollY >> 4);
        AnimalTutorialMenu_SelectRow(self, index);
        if (scene->runner.context != 0 || ScriptRunner_IsRunning(&scene->runner)) {
            return 0;
        }
        s16 map = scene->unk7A0->map;
        if (map != 0x191 && map != 0x190 && map != 0x192 && map != 0x193 && map != 0x194 && map != 0x195) {
            if (!Horse_IsRidden()) {
                scene->unk51C = 0;
                scene->unk440 = 0;
            }
        }
        if (scene->unkC8C != 1) {
            ScriptMgr_RunScript(&scene->runner, AtmScripts(self)[index], 0, 0, 0, 0, 0, 0, 0);
            return 0;
        }
    } else {
        return 0;
    }
}

// 0x02051710
void AnimalTutorialMenu_Draw(TutorialMenu *self) {
    MenuState_Draw(self);
    self->button23C0.VCall2();
    TextWindow_Draw(self->obj240C, 1);
}

// 0x02051740
void AnimalTutorialMenu_Load(TutorialMenu *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(self->obj240C);
}

// 0x0205175c
void AnimalTutorialMenu_PostVBlank(TutorialMenu *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x3b, &a, 0);
        return;
    }
    MenuState_PostVBlank(self, arg);
}

// 0x020517c4
void AnimalTutorialMenu_SelectRow(TutorialMenu *self, int index) {
    if (self->selected != -1) {
        ScreenBuf_SetPalette(self->obj240C, 4, self->selected * 2 + 1, 0x1c, 2, 0);
    }
    self->selected = index;
    ScreenBuf_SetPalette(self->obj240C, 4, self->selected * 2 + 1, 0x1c, 2, 1);
}

}  // extern "C"
