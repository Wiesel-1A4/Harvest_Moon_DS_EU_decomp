/* List menu: child status (ChildRecordMenu, vtable s_ChildRecordMenu_Construct_0) - constructor. */

#include "game/ListMenu.h"

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 1, 4, 0, 0x33, 2}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0x33);
    TuRef(0);
    TuRef(4);
    TuRef(1);
    TuRef((int)0xFFFF0000);
    TuRef(2);
}

extern "C" {

extern void *s_ChildRecordMenu_Construct_0[];  /* defined at the end of the file */

// 0x02034754
ChildRecordMenu *ChildRecordMenu_Construct(ChildRecordMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, 0);
    self->vtable = s_ChildRecordMenu_Construct_0;
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void ChildRecordMenu_Dtor(void);
extern "C" void ChildRecordMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void ChildRecordMenu_OnMessage(void);
extern "C" void ListMenuBase_InitWindow(void);
extern "C" void ChildRecordMenu_InitCommands(void);
extern "C" void ChildRecordMenu_DrawTitle(void);
extern "C" void ChildRecordMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
extern "C" void DayStamp_Dtor(void);
extern "C" void DayStamp_DeletingDtor(void);
}
#pragma explicit_zero_data on
static void *s_unk0217b80c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_ChildRecordMenu_Construct_0[] = {
    (void *)vtfn::ChildRecordMenu_Dtor, (void *)vtfn::ChildRecordMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::ChildRecordMenu_OnMessage, (void *)vtfn::ListMenuBase_InitWindow,
    (void *)vtfn::ChildRecordMenu_InitCommands, (void *)vtfn::ChildRecordMenu_DrawTitle, (void *)vtfn::ChildRecordMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
#pragma explicit_zero_data on
static void *s_unk0217b854[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b85c[] = {
    (void *)vtfn::DayStamp_Dtor, (void *)vtfn::DayStamp_DeletingDtor,
};  /* unreferenced copy */
