/* List menu: fishing list (FishListMenu, vtable s_FishListMenu_Construct_0) - constructor. */

#include "game/ListMenu.h"

/*
 * Unreferenced .data words {(int)0xFFFF0000, 2, 0, 4} at the start of the TU: const-ref temporaries of an unused
 * static function (code dropped by mwcc, docs/idioms/globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0);
    TuRef(2);
    TuRef((int)0xFFFF0000);
    TuRef(4);
}

extern "C" {

extern void *s_FishListMenu_Construct_0[];  /* defined at the end of the file */

// 0x02039408
FishListMenu *FishListMenu_Construct(FishListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, 0);
    self->vtable = s_FishListMenu_Construct_0;
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void FishListMenu_Dtor(void);
extern "C" void FishListMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void FishListMenu_OnMessage(void);
extern "C" void FishListMenu_InitWindow(void);
extern "C" void ListMenuBase_InitCommands(void);
extern "C" void FishListMenu_DrawTitle(void);
extern "C" void FishListMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
}
#pragma explicit_zero_data on
static void *s_unk0217cc2c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_FishListMenu_Construct_0[] = {
    (void *)vtfn::FishListMenu_Dtor, (void *)vtfn::FishListMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update, (void *)vtfn::ListMenuBase_Draw,
    (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load, (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay,
    (void *)vtfn::State_DefaultVfunc20, (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::FishListMenu_OnMessage, (void *)vtfn::FishListMenu_InitWindow,
    (void *)vtfn::ListMenuBase_InitCommands, (void *)vtfn::FishListMenu_DrawTitle, (void *)vtfn::FishListMenu_Refresh, (void *)vtfn::ListMenuBase_Vfunc3C,
};
