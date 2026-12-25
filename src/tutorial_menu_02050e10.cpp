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
extern char s_TextBoxScreen[];
extern char s_WindowMode1Cells[];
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
    MIi_CpuCopyFast(s_TextBoxScreen, &((IArray<u16> *)((u8 *)self + 0x1DB0))->At(0), s_WindowMode1Cells - s_TextBoxScreen);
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

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void AnimalTutorialMenu_Dtor(void);
void AnimalTutorialMenu_DeletingDtor(void);
void AnimalTutorialMenu_Update(void);
void AnimalTutorialMenu_Draw(void);
void State_DefaultDrawMain(void);
void AnimalTutorialMenu_Load(void);
void AnimalTutorialMenu_PostVBlank(void);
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
extern char s_Txt_AnimalTutorialMenu_Construct_0_19[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_0[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_1[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_18[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_22[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_40[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_4[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_2[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_37[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_13[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_16[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_17[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_20[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_43[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_21[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_35[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_25[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_9[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_11[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_10[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_28[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_12[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_29[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_38[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_31[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_15[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_34[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_24[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_5[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_26[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_7[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_27[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_30[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_39[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_41[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_3[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_6[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_8[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_14[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_32[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_44[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_36[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_42[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_33[];
extern char s_Txt_AnimalTutorialMenu_Construct_0_23[];
#pragma explicit_zero_data on
u32 data_02181ea8[] = {
    0xffff0000, 0x00000004, 0x00000002, 0x00000000,
};
const char *s_AnimalTutorialMenu_Construct_0[] = {
     s_Txt_AnimalTutorialMenu_Construct_0_0,  s_Txt_AnimalTutorialMenu_Construct_0_1,
     s_Txt_AnimalTutorialMenu_Construct_0_2,  s_Txt_AnimalTutorialMenu_Construct_0_3,
     s_Txt_AnimalTutorialMenu_Construct_0_4,  s_Txt_AnimalTutorialMenu_Construct_0_5,
     s_Txt_AnimalTutorialMenu_Construct_0_6,  s_Txt_AnimalTutorialMenu_Construct_0_7,
     s_Txt_AnimalTutorialMenu_Construct_0_8,  s_Txt_AnimalTutorialMenu_Construct_0_9,
    s_Txt_AnimalTutorialMenu_Construct_0_10, s_Txt_AnimalTutorialMenu_Construct_0_11,
    s_Txt_AnimalTutorialMenu_Construct_0_12, s_Txt_AnimalTutorialMenu_Construct_0_13,
    s_Txt_AnimalTutorialMenu_Construct_0_14, s_Txt_AnimalTutorialMenu_Construct_0_15,
    s_Txt_AnimalTutorialMenu_Construct_0_16, s_Txt_AnimalTutorialMenu_Construct_0_17,
    s_Txt_AnimalTutorialMenu_Construct_0_18, s_Txt_AnimalTutorialMenu_Construct_0_19,
    s_Txt_AnimalTutorialMenu_Construct_0_20, s_Txt_AnimalTutorialMenu_Construct_0_21,
    s_Txt_AnimalTutorialMenu_Construct_0_22, s_Txt_AnimalTutorialMenu_Construct_0_23,
    s_Txt_AnimalTutorialMenu_Construct_0_24, s_Txt_AnimalTutorialMenu_Construct_0_25,
    s_Txt_AnimalTutorialMenu_Construct_0_26, s_Txt_AnimalTutorialMenu_Construct_0_27,
    s_Txt_AnimalTutorialMenu_Construct_0_28, s_Txt_AnimalTutorialMenu_Construct_0_29,
    s_Txt_AnimalTutorialMenu_Construct_0_30, s_Txt_AnimalTutorialMenu_Construct_0_31,
    s_Txt_AnimalTutorialMenu_Construct_0_32, s_Txt_AnimalTutorialMenu_Construct_0_33,
    s_Txt_AnimalTutorialMenu_Construct_0_34, s_Txt_AnimalTutorialMenu_Construct_0_35,
    s_Txt_AnimalTutorialMenu_Construct_0_36, s_Txt_AnimalTutorialMenu_Construct_0_37,
    s_Txt_AnimalTutorialMenu_Construct_0_38, s_Txt_AnimalTutorialMenu_Construct_0_39,
    s_Txt_AnimalTutorialMenu_Construct_0_40, s_Txt_AnimalTutorialMenu_Construct_0_41,
    s_Txt_AnimalTutorialMenu_Construct_0_42, s_Txt_AnimalTutorialMenu_Construct_0_43,
    s_Txt_AnimalTutorialMenu_Construct_0_44,                                    NULL,
                                       NULL,
};
void *vtbl_AnimalTutorialMenu[] = {
    (void *)AnimalTutorialMenu_Dtor, (void *)AnimalTutorialMenu_DeletingDtor, (void *)AnimalTutorialMenu_Update,
    (void *)AnimalTutorialMenu_Draw, (void *)State_DefaultDrawMain, (void *)AnimalTutorialMenu_Load,
    (void *)AnimalTutorialMenu_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_AnimalTutorialMenu_Construct_0_19[] = "K\xd0he";
char s_Txt_AnimalTutorialMenu_Construct_0_0[] = "Shed";
char s_Txt_AnimalTutorialMenu_Construct_0_1[] = "Cows";
char s_Txt_AnimalTutorialMenu_Construct_0_18[] = "Stall";
char s_Txt_AnimalTutorialMenu_Construct_0_22[] = "Enten";
char s_Txt_AnimalTutorialMenu_Construct_0_40[] = "Patos";
char s_Txt_AnimalTutorialMenu_Construct_0_4[] = "Ducks";
char s_Txt_AnimalTutorialMenu_Construct_0_2[] = "Sheep";
char s_Txt_AnimalTutorialMenu_Construct_0_37[] = "Vacas";
char s_Txt_AnimalTutorialMenu_Construct_0_13[] = "Canes";
char s_Txt_AnimalTutorialMenu_Construct_0_16[] = "Traire";
char s_Txt_AnimalTutorialMenu_Construct_0_17[] = "Tondre";
char s_Txt_AnimalTutorialMenu_Construct_0_20[] = "Schafe";
char s_Txt_AnimalTutorialMenu_Construct_0_43[] = "Orde\xc8o";
char s_Txt_AnimalTutorialMenu_Construct_0_21[] = "H\xd0hner";
char s_Txt_AnimalTutorialMenu_Construct_0_35[] = "Tosare";
char s_Txt_AnimalTutorialMenu_Construct_0_25[] = "Melken";
char s_Txt_AnimalTutorialMenu_Construct_0_9[] = "Etable";
char s_Txt_AnimalTutorialMenu_Construct_0_11[] = "Brebis";
char s_Txt_AnimalTutorialMenu_Construct_0_10[] = "Vaches";
char s_Txt_AnimalTutorialMenu_Construct_0_28[] = "Mucche";
char s_Txt_AnimalTutorialMenu_Construct_0_12[] = "Poules";
char s_Txt_AnimalTutorialMenu_Construct_0_29[] = "Pecore";
char s_Txt_AnimalTutorialMenu_Construct_0_38[] = "Ovejas";
char s_Txt_AnimalTutorialMenu_Construct_0_31[] = "Anatre";
char s_Txt_AnimalTutorialMenu_Construct_0_15[] = "Brosser";
char s_Txt_AnimalTutorialMenu_Construct_0_34[] = "Mungere";
char s_Txt_AnimalTutorialMenu_Construct_0_24[] = "B\xd0rsten";
char s_Txt_AnimalTutorialMenu_Construct_0_5[] = "Petting";
char s_Txt_AnimalTutorialMenu_Construct_0_26[] = "Scheren";
char s_Txt_AnimalTutorialMenu_Construct_0_7[] = "Milking";
char s_Txt_AnimalTutorialMenu_Construct_0_27[] = "Capanni";
char s_Txt_AnimalTutorialMenu_Construct_0_30[] = "Pollame";
char s_Txt_AnimalTutorialMenu_Construct_0_39[] = "Gallinas";
char s_Txt_AnimalTutorialMenu_Construct_0_41[] = "Caricias";
char s_Txt_AnimalTutorialMenu_Construct_0_3[] = "Chickens";
char s_Txt_AnimalTutorialMenu_Construct_0_6[] = "Brushing";
char s_Txt_AnimalTutorialMenu_Construct_0_8[] = "Shearing";
char s_Txt_AnimalTutorialMenu_Construct_0_14[] = "Caresser";
char s_Txt_AnimalTutorialMenu_Construct_0_32[] = "Coccolare";
char s_Txt_AnimalTutorialMenu_Construct_0_44[] = "Esquilado";
char s_Txt_AnimalTutorialMenu_Construct_0_36[] = "Cobertizo";
char s_Txt_AnimalTutorialMenu_Construct_0_42[] = "Cepillado";
char s_Txt_AnimalTutorialMenu_Construct_0_33[] = "Spazzolare";
char s_Txt_AnimalTutorialMenu_Construct_0_23[] = "Streicheln";
char s_AnimalTutorialMenu_Construct_1[] = "";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
