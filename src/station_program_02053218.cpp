// Base class of the Harvest Sprite Station programs, states 0x33..0x40 (StationProgram, game/UiScreen.h):
// a field state with the channel picture, a close button and a title sprite; closing changes to `nextState`.

#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/UiScreen.h"
#include "game/BottomWindow.h"
#include "game/UiScreenMsg.h"

extern "C" {

extern const void *s_WindowFrameTemplates[];
extern char vtbl_State[];
extern char vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern char vtbl_FieldStateBase[];
extern char vtbl_StationProgram[];
extern char vtbl_ClockVar[];
extern char s_TalkState_Construct_1[];
extern char s_WindowMode1_Construct_0[];
extern GameData *g_GameData;
extern char g_SubOamBuffer[];
void State_Dtor(void *self);
void IArrayU16_DtorBody(void *self);
void SizeBase_Dtor(void *self);
ButtonSpriteView *UiButtonSprite_Construct(ButtonSpriteView *self);
void BottomWindow_Construct(BottomWindow *self);
void BottomWindow_ChangeMode(BottomWindow *self, int mode, const WindowModeMsg &msg);
void BottomWindow_DestroyMode(BottomWindow *self);
int BottomWindow_Update(BottomWindow *self);
void BottomWindow_Draw(BottomWindow *self);
void BottomWindow_LoadScreen(BottomWindow *self);
void BottomWindow_ModeVfunc14(BottomWindow *self);
int FieldStateBase_OnMessage(void *self, StateMsg *msg);
void SubScreen_InitDisplay(void);
void Oam_SetDefaultAffine(void *p);
void ConsBg_Load(int index, void *tileDst, void *mapDst, int palSlot, u8 mainScreen);
void Fade_Start(int a0, int a1, int a2);
int Sound_PlaySeq(int se, int a1);
void MIi_CpuClear32(u32 data, void *dest, u32 size);
void MIi_CpuCopyFast(const void *src, void *dest, u32 size);

// 0x02053218
StationProgram *StationProgram_Construct(StationProgram *self, StateMachine *owner, int id, int a3, u8 a4) {
    self->vtable = vtbl_State;
    self->id = id;
    self->owner = owner;
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_Construct(self->Window());
    self->vtable = vtbl_StationProgram;
    ConsObj_Construct(&self->res1DAC);
    UI_BUTTON_CONSTRUCT(p, self->button1DB8, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    ConsObj_Construct(&self->res1DF8);
    UiButtonSprite_Construct2(&self->obj1E04);
    self->noCloseButton = a4;
    self->stateArg = a3;
    SubScreen_InitDisplay();
    int bg;
    int title = a3 - 1;
    bg = title;
    if (self->id == 0x33) {
        bg = 9;
    }
    MIi_CpuCopyFast(s_WindowFrameTemplates[1], (void *)0x06200000, 0x600);
    u16 *p = (u16 *)0x06200208;
    for (int y = 8; y < 0x18; y++) {
        MIi_CpuClear32(0, p, 0x38);
        p += 32;
    }
    MIi_CpuCopyFast(s_TalkState_Construct_1, (void *)0x06200000, s_WindowMode1_Construct_0 - s_TalkState_Construct_1);
    ConsBg_Load(bg, (void *)0x06210000, (void *)0x06202200, 4, 0);
    ConsObj_Load(&self->res1DAC, 0, 1, 1, 0);
    CellSprite_LoadCells(&self->button1DB8, &self->res1DAC, 4);
    self->button1DB8.pos.x = 0x1000;
    self->button1DB8.pos.y = 0xb400;
    self->button1DB8.touch.x = -0x10;
    self->button1DB8.touch.y = -0xc;
    self->button1DB8.touch.w = 0x20;
    self->button1DB8.touch.h = 0x18;
    ConsObj_Load(&self->res1DF8, 0x16, self->res1DAC.NextTileSlot(), 3, 0);
    CellSprite_LoadCells(&self->obj1E04, &self->res1DF8, title);
    if (g_GameData->language == 3) {
        self->obj1E04.SetPos(0xb800, 0xa800);
    } else {
        self->obj1E04.SetPos(0xc000, 0xa800);
    }
    self->obj1E04.pos.unkC = 1;
    self->closing = 0;
    self->nextState = 0x32;
    Fade_Start(2, 1, 0);
    return self;
}

/* Inline destructor body. */
static inline void StationProgram_DestroyInline(StationProgram *self) {
    self->res1DF8.Destroy();
    self->res1DAC.Destroy();
    FieldStateBase_Destroy((FieldStateBase *)self);
}

// 0x020534b4
StationProgram *StationProgram_Dtor(StationProgram *self) {
    StationProgram_DestroyInline(self);
    return self;
}

// 0x02053564
StationProgram *StationProgram_DeletingDtor(StationProgram *self) {
    StationProgram_DestroyInline(self);
    _ZdlPv(self);
    return self;
}

// 0x0205361c
StationProgram *StationProgram_DtorBody(StationProgram *self) {
    StationProgram_DestroyInline(self);
    return self;
}

// 0x020536cc
BOOL StationProgram_Update(StationProgram *self, int arg) {
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (!self->noCloseButton) {
        self->button1DB8.VCall3();
        if (self->button1DB8.touch.state == 1) {
            Sound_PlaySeq(0x6d, 2);
            self->closing = 1;
            Fade_Start(7, 1, 0);
            return 1;
        }
        int id = self->id;
        if (id != 0x33 && id != 0x38 && id != 0x3b) {
            GameClockObj clock;
            if ((int)(clock->GetTime() / 1500 % 24) < 6) {
                self->nextState = 0x33;
                self->closing = 1;
                Fade_Start(7, 1, 0);
            }
        }
    }
    return BottomWindow_Update(self->Window());
}

// 0x020537ec
void StationProgram_Draw(StationProgram *self) {
    Oam_SetDefaultAffine(g_SubOamBuffer);
    BottomWindow_Draw(self->Window());
    self->obj1E04.VCall2();
    if (self->noCloseButton) {
        return;
    }
    self->button1DB8.VCall2();
}

// 0x02053844
void StationProgram_Load(StationProgram *self) {
    BottomWindow_LoadScreen(self->Window());
}

// 0x02053854
void StationProgram_PostVBlank(StationProgram *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        ScreenStateArg next(4, ScreenArg(self->stateArg));
        StateMachine_ChangeState(self->owner, self->nextState, (StateArg *)&next, 0);
        return;
    }
    BottomWindow_ModeVfunc14(self->Window());
}

// 0x020538ec
void StationProgram_OnNewDay(StationProgram *self) {
    if (self->noCloseButton) {
        return;
    }
    self->nextState = 0x32;
    self->closing = 1;
}

// 0x02053914
int StationProgram_OnMessage(StationProgram *self, StateMsg *msg) {
    return FieldStateBase_OnMessage(self, msg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void StationProgram_Dtor(void);
void StationProgram_DeletingDtor(void);
void StationProgram_Update(void);
void StationProgram_Draw(void);
void State_DefaultDrawMain(void);
void StationProgram_Load(void);
void StationProgram_PostVBlank(void);
void StationProgram_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void StationProgram_OnMessage(void);
void State_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultOnMessage(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
#pragma explicit_zero_data on
void *data_021825e4[] = {
    (void *)0xffff0000, (void *)0x2, NULL,
    (void *)0x4, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL, NULL, NULL,
};
void *vtbl_StationProgram[] = {
    (void *)StationProgram_Dtor, (void *)StationProgram_DeletingDtor, (void *)StationProgram_Update,
    (void *)StationProgram_Draw, (void *)State_DefaultDrawMain, (void *)StationProgram_Load,
    (void *)StationProgram_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, NULL, (void *)State_DeletingDtor,
    (void *)State_DefaultUpdate, (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain,
    (void *)State_DefaultVBlank, (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay,
    (void *)State_DefaultVfunc20, (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor, NULL, NULL,
    (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev, NULL,
    NULL, (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
