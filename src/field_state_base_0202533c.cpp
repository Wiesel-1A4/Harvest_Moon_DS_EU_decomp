/*
 * The field-state base class (FieldStateBase, game/BottomWindow.h; vtable vtbl_FieldStateBase): its
 * message handler, slots and destructors. A TU of its own: the code follows the this-adjusting
 * thunks of unk_0202258c's vtables (0x020252DC..0x0202533C), its data is the {4, 2} TU marker and
 * the vtable vtbl_FieldStateBase (0x02179534..0x02179590) [T2].
 */

#include "game/BottomWindow.h"

/* Copies of the message argument blocks (bottom_window_0202258c.cpp). */
struct WinU32x8 {
    u32 w[8];
};

struct WinU32x7 {
    u32 w[7];
};

struct WinU32x2 {
    u32 w[2];
};

extern "C" {

BOOL BottomWindow_ShowText(BottomWindow *self, const StateMsgArg &text);
BOOL BottomWindow_OpenMode3(BottomWindow *self, const WindowMode3Data &data);
BOOL BottomWindow_OpenMode4(BottomWindow *self, const WindowMode4Data &data);
int BottomWindow_Update(BottomWindow *self);
void BottomWindow_Draw(BottomWindow *self);
void BottomWindow_LoadScreen(BottomWindow *self);
void _ZdlPv(void *p);

// 0x0202533c
int FieldStateBase_OnMessage(FieldStateBase *self, StateMsg *msg) {
    switch (msg->type) {
    case 0:
        BottomWindow_ChangeMode(&self->window, 0, WindowNoneMsg());
        return 0;
    case 1:
        BottomWindow_ChangeMode(&self->window, 5, WindowNoneMsg());
        return 0;
    case 2:
        return self->window.unk4;
    case 8:
        BottomWindow_ShowText(&self->window, (const StateMsgArg &)WinU32x2(*(const WinU32x2 *)&msg->arg));
        return 0;
    case 9: {
        WinU32x8 d = *(const WinU32x8 *)&msg->arg;
        BottomWindow_OpenMode3(&self->window, (const WindowMode3Data &)d);
        return 0;
    }
    case 10: {
        WinU32x7 d = *(const WinU32x7 *)&msg->arg;
        BottomWindow_OpenMode4(&self->window, (const WindowMode4Data &)d);
        return 0;
    }
    }
    return -1;
}

/* Field-state base D1 */
// 0x0202549c
FieldStateBase *FieldStateBase_Dtor(FieldStateBase *self) {
    FieldStateBase_Destroy(self);
    return self;
}

/* Field-state base slot 2 */
// 0x02025518
int FieldStateBase_Update(FieldStateBase *self) {
    return BottomWindow_Update(&self->window);
}

/* Field-state base slot 3 */
// 0x02025528
void FieldStateBase_Draw(FieldStateBase *self) {
    BottomWindow_Draw(&self->window);
}

/* Field-state base slot 5 */
// 0x02025538
void FieldStateBase_Load(FieldStateBase *self) {
    BottomWindow_LoadScreen(&self->window);
}

/* Field-state base D0 */
// 0x02025548
FieldStateBase *FieldStateBase_DeletingDtor(FieldStateBase *self) {
    FieldStateBase_Destroy(self);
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
void FieldStateBase_Dtor(void);
void FieldStateBase_DeletingDtor(void);
void FieldStateBase_Update(void);
void FieldStateBase_Draw(void);
void State_DefaultDrawMain(void);
void FieldStateBase_Load(void);
void BuildPlacement_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void FieldStateBase_OnMessage(void);
void WindowModeMsg_Dtor(void);
void WindowModeMsg_DeletingDtor(void);
void BottomWindow_Dtor(void);
void BottomWindow_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_02179534[] = {
    0x00000004, 0x00000002, 0x00000000, 0x00000000,
};
void *vtbl_FieldStateBase[] = {
    (void *)FieldStateBase_Dtor, (void *)FieldStateBase_DeletingDtor, (void *)FieldStateBase_Update,
    (void *)FieldStateBase_Draw, (void *)State_DefaultDrawMain, (void *)FieldStateBase_Load,
    (void *)BuildPlacement_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)FieldStateBase_OnMessage, NULL,
    NULL, (void *)WindowModeMsg_Dtor, (void *)WindowModeMsg_DeletingDtor,
    NULL, NULL, (void *)BottomWindow_Dtor,
    (void *)BottomWindow_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
