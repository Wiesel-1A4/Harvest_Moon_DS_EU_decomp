// Out-of-line constructor of a message 9 (open a WindowMode3 menu) with its own template.

#include "types.h"
#include "game/StateMachine.h"
#include "game/WindowModeMsg.h"

extern "C" {

extern const WindowMode3Data s_StateMsg_InitWindowMode3_0;

struct Msg0211f590 {
    void *vtable;  /* 0x00: vtbl_StateMsg */
    int type;      /* 0x04: 9 */
    u32 unk0;      /* 0x08: WindowMode3Data */
    U32x6 unk4;    /* 0x0C */
    u32 unk1C;     /* 0x24 */
};

// 0x0211f590
Msg0211f590 *StateMsg_InitWindowMode3(Msg0211f590 *self, u32 t0, u32 t1, u32 t2, u32 t3, u32 t4, u32 t5, u32 last) {
    self->vtable = vtbl_StateMsg;
    self->type = 9;
    WindowMode3Data d = s_StateMsg_InitWindowMode3_0;
    d.unk4.w[0] = t0;
    d.unk4.w[1] = t1;
    d.unk4.w[2] = t2;
    d.unk4.w[3] = t3;
    d.unk4.w[4] = t4;
    d.unk4.w[5] = t5;
    d.unk1C = last;
    self->unk0 = d.unk0;
    self->unk4 = d.unk4;
    self->unk1C = d.unk1C;
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
// { number of rows, up to 6 rows (filled in), last argument }: template of StateMsg_InitWindowMode3
extern const WindowMode3Data s_StateMsg_InitWindowMode3_0 = {
    {                    6 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
// the menus of 5, 4, 3 and 2 rows, posted by script_native_game.cpp
extern const WindowMode3Data s_MenuTemplate5 = {
    {                    5 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
extern const WindowMode3Data s_MenuTemplate4 = {
    {                    4 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
extern const WindowMode3Data s_MenuTemplate3 = {
    {                    3 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
extern const WindowMode3Data s_MenuTemplate2 = {
    {                    2 },
    { { 0, 0, 0, 0, 0, 0 } },
    {                    0 },
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
