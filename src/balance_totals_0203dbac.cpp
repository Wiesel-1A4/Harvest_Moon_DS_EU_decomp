#include "game/RecordPage.h"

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

extern void *s_BalanceTotalsMenu_Construct_0[];  /* defined at the end of the file */
void BalanceTotalsMenu_BuildLines(TextListMenu *self);

// 0x0203dbac
TextListMenu *BalanceTotalsMenu_Construct(TextListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, FALSE);
    self->vtable = s_BalanceTotalsMenu_Construct_0;
    return self;
}

// 0x0203dbe0
int BalanceTotalsMenu_OnMessage(TextListMenu *self, StateMsg *msg) {
    if (msg->type == 0xe) {
        BalanceTotalsMenu_BuildLines(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203dc04
void BalanceTotalsMenu_InitCommands(TextListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 7);
    ListMenuBase_AddCommand(self, 3, 5);
    ListMenuBase_AddCommand(self, 2, 8);
    ListMenuBase_AddCommand(self, 1, 7);
    ListMenuBase_AddCommand(self, 0, 6);
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void BalanceTotalsMenu_Dtor(void);
extern "C" void BalanceTotalsMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void BalanceTotalsMenu_OnMessage(void);
extern "C" void ListMenuBase_InitWindow(void);
extern "C" void BalanceTotalsMenu_InitCommands(void);
extern "C" void BalanceTotalsMenu_DrawTitle(void);
extern "C" void BalanceTotalsMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
extern "C" void _ZN2vt15PureVirtualBaseD1Ev(void);
extern "C" void _ZN2vt15PureVirtualBaseD0Ev(void);
}
#pragma explicit_zero_data on
static void *s_unk0217d5cc[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_BalanceTotalsMenu_Construct_0[] = {
    (void *)vtfn::BalanceTotalsMenu_Dtor, (void *)vtfn::BalanceTotalsMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::BalanceTotalsMenu_OnMessage, (void *)vtfn::ListMenuBase_InitWindow,
    (void *)vtfn::BalanceTotalsMenu_InitCommands, (void *)vtfn::BalanceTotalsMenu_DrawTitle, (void *)vtfn::BalanceTotalsMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
#pragma explicit_zero_data on
static void *s_unk0217d614[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217d61c[] = {
    (void *)vtfn::_ZN2vt15PureVirtualBaseD1Ev, (void *)vtfn::_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};  /* unreferenced copy */
