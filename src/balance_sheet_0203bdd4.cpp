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

extern void *s_BalanceSheetMenu_Construct_0[];  /* defined at the end of the file */

// 0x0203bdd4
TextListMenu *BalanceSheetMenu_Construct(TextListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, FALSE);
    self->vtable = s_BalanceSheetMenu_Construct_0;
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void BalanceSheetMenu_Dtor(void);
extern "C" void BalanceSheetMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void BalanceSheetMenu_OnMessage(void);
extern "C" void BalanceSheetMenu_InitWindow(void);
extern "C" void BalanceSheetMenu_InitCommands(void);
extern "C" void BalanceSheetMenu_DrawTitle(void);
extern "C" void BalanceSheetMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
}
#pragma explicit_zero_data on
static void *s_unk0217d140[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_BalanceSheetMenu_Construct_0[] = {
    (void *)vtfn::BalanceSheetMenu_Dtor, (void *)vtfn::BalanceSheetMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::BalanceSheetMenu_OnMessage, (void *)vtfn::BalanceSheetMenu_InitWindow,
    (void *)vtfn::BalanceSheetMenu_InitCommands, (void *)vtfn::BalanceSheetMenu_DrawTitle, (void *)vtfn::BalanceSheetMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
