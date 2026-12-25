#include "game/StateMachine.h"

/*
 * States 0x2C / 0x2D (constructor BlankScreen_Construct), derived from the menu-like state base of
 * MenuState_Construct (D1 MenuState_DtorBody); vtable vtbl_BlankScreen. The base keeps a screen buffer
 * (IArray<u16>) at +0x1DB0.
 */
struct BlankScreen {
    void *vtable;            /* 0x0000 */
    int id;                  /* 0x0004 */
    StateMachine *owner;     /* 0x0008 */
    u8 unkC[0x1DA4];         /* 0x000C */
    u8 screen[0xC];          /* 0x1DB0: IArray<u16> object */

    IArray<u16> *Screen() { return (IArray<u16> *)screen; }
};

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)

extern "C" {

extern u16 data_02174eb0;  /* non-const: reloaded in the fill loop */
extern void *vtbl_BlankScreen[];
void MenuState_Construct(void *self, StateMachine *sm, int id, int);
void MenuState_DtorBody(void *self);
int MenuState_Update(void *self, int a);
void MenuState_Draw(void *self, int a);
void MenuState_Load(void *self);
void MenuState_PostVBlank(void *self, int a);
int MenuState_OnMessage(void *self, StateMsg *msg);
void BgChar_LoadSolid(void (*load)(const void *, u32, u32), int, int, int);
void Fade_Start(int, int, int);
void _ZdlPv(void *p);
void GXS_LoadBG0Char(const void *src, u32 offset, u32 size);

/* sub != 0: state 0x2C (fade 1), else 0x2D (fade 2); the BG0 characters filled with one colour. */
// 0x02006f2c
BlankScreen *BlankScreen_Construct(BlankScreen *self, StateMachine *sm, int sub) {
    MenuState_Construct(self, sm, sub ? 0x2c : 0x2d, 0);
    self->vtable = vtbl_BlankScreen;
    BgChar_LoadSolid(GXS_LoadBG0Char, 0x13, 1, sub ? 1 : 9);
    int n = self->Screen()->Size();
    u16 *p = self->Screen()->Begin();
    for (; n != 0; n--) {
        *p++ = data_02174eb0;
    }
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 1;
    Fade_Start((s16)(sub ? 1 : 2), 1, 0);
    return self;
}
// 0x02007004
BlankScreen *BlankScreen_Dtor(BlankScreen *self) {
    MenuState_DtorBody(self);
    return self;
}

// 0x02007018
BlankScreen *BlankScreen_DeletingDtor(BlankScreen *self) {
    MenuState_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x02007034
int BlankScreen_Update(BlankScreen *self, int a) {
    return MenuState_Update(self, a);
}

// 0x02007040
void BlankScreen_Draw(BlankScreen *self, int a) {
    MenuState_Draw(self, a);
}

// 0x0200704c
void BlankScreen_Load(BlankScreen *self) {
    MenuState_Load(self);
}

// 0x02007058
void BlankScreen_PostVBlank(BlankScreen *self, int a) {
    MenuState_PostVBlank(self, a);
}

// 0x02007064
int BlankScreen_OnMessage(BlankScreen *self, StateMsg *msg) {
    return MenuState_OnMessage(self, msg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void BlankScreen_Dtor(void);
void BlankScreen_DeletingDtor(void);
void BlankScreen_Update(void);
void BlankScreen_Draw(void);
void State_DefaultDrawMain(void);
void BlankScreen_Load(void);
void BlankScreen_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void BlankScreen_OnMessage(void);
#pragma explicit_zero_data on
u16 data_02174eb0[] = {
    19,  0,  2,  0,  4,  0,  0,  0,  0,  0,
};
void *vtbl_BlankScreen[] = {
    (void *)BlankScreen_Dtor, (void *)BlankScreen_DeletingDtor, (void *)BlankScreen_Update,
    (void *)BlankScreen_Draw, (void *)State_DefaultDrawMain, (void *)BlankScreen_Load,
    (void *)BlankScreen_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)BlankScreen_OnMessage,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
