// Out-of-line constructor of a message 10 (open a WindowMode4 menu) with its own template.

#include "types.h"
#include "game/StateMachine.h"
#include "game/WindowModeMsg.h"

extern "C" {


struct Msg0211f4f4 {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 10 */
    u32 unk0;      /* 0x08: WindowMode4Data */
    u32 unk4;      /* 0x0C */
    U32x4 unk8;    /* 0x10 */
    u32 unk18;     /* 0x20 */
};

// 0x0211f4f4
Msg0211f4f4 *StateMsg_InitWindowMode4(Msg0211f4f4 *self, u32 flag, u32 t1, u32 t2, u32 t3, u32 t4, u32 t5) {
    self->vtable = vtbl_StateMsg;
    self->type = 10;
    WindowMode4Data d = {t1, 4, {{t2, t3, t4, t5}}, flag};
    self->unk0 = d.unk0;
    self->unk4 = d.unk4;
    self->unk8 = d.unk8;
    self->unk18 = d.unk18;
    return self;
}

}  // extern "C"
