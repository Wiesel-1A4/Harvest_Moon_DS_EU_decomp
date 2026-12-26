#include "game/RecordPage.h"

BOOL MoneyLog_HasEntryOver100000();

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 2, 0, 4}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0);
    TuRef(2);
    TuRef((int)0xFFFF0000);
    TuRef(4);
}

extern "C" {

extern void *s_BalanceGraphMenu_Construct_0[];  /* defined at the end of the file */

// 0x0203cc68
BalanceGraphMenu *BalanceGraphMenu_Construct(BalanceGraphMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, FALSE);
    self->vtable = s_BalanceGraphMenu_Construct_0;
    self->scale = !MoneyLog_HasEntryOver100000() ? 10000 : 100000;
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void BalanceGraphMenu_Dtor(void);
extern "C" void BalanceGraphMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void BalanceGraphMenu_OnMessage(void);
extern "C" void BalanceGraphMenu_InitWindow(void);
extern "C" void BalanceGraphMenu_InitCommands(void);
extern "C" void BalanceGraphMenu_DrawTitle(void);
extern "C" void BalanceGraphMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
extern "C" void _ZN2vt15PureVirtualBaseD1Ev(void);
extern "C" void _ZN2vt15PureVirtualBaseD0Ev(void);
}
#pragma explicit_zero_data on
static void *s_unk0217d3c8[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_BalanceGraphMenu_Construct_0[] = {
    (void *)vtfn::BalanceGraphMenu_Dtor, (void *)vtfn::BalanceGraphMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::BalanceGraphMenu_OnMessage, (void *)vtfn::BalanceGraphMenu_InitWindow,
    (void *)vtfn::BalanceGraphMenu_InitCommands, (void *)vtfn::BalanceGraphMenu_DrawTitle, (void *)vtfn::BalanceGraphMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
#pragma explicit_zero_data on
static void *s_unk0217d410[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217d418[] = {
    (void *)vtfn::_ZN2vt15PureVirtualBaseD1Ev, (void *)vtfn::_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};  /* unreferenced copy */
