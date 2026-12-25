// State 0x7C constructor: the item picking screen (game/IngredientMenu.h) with its own vtable.

#include "game/ItemPickMenu.h"

/*
 * Unreferenced .data words {0xFFFF0000, 2, 0, 4} at the start of the TU: const-ref temporaries of an
 * unused static function (code dropped by mwcc, docs/idioms/globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0);
    TuRef(2);
    TuRef((int)0xFFFF0000);
    TuRef(4);
}

extern "C" {

extern void *s_RecipeIngredientMenu_Construct_0[];  /* vtable (written out at the end of the file) */
extern CookSession g_CookSession;
IngredientMenu *_ZN14ItemPickScreenC2EP12StateMachinei(IngredientMenu *self, StateMachine *owner);

// 0x02046f1c
IngredientMenu *RecipeIngredientMenu_Construct(IngredientMenu *self, StateMachine *owner) {
    _ZN14ItemPickScreenC2EP12StateMachinei(self, owner);
    self->vtable = s_RecipeIngredientMenu_Construct_0 + 2;
    g_CookSession.unk0 = 0;
    return self;
}

}  // extern "C"

/* The screen's vtable ({0, 0} header, then the slots) and an unreferenced copy of a two-slot vtable. */
namespace vtfn {
extern "C" void RecipeIngredientMenu_Dtor(void);
extern "C" void RecipeIngredientMenu_DeletingDtor(void);
extern "C" void RecipeIngredientMenu_Update(void);
extern "C" void IngredientMenu_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void IngredientMenu_Load(void);
extern "C" void IngredientMenu_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void MenuState_OnMessage(void);
extern "C" void StateMsg_Dtor(void);
extern "C" void StateMsg_DeletingDtor(void);
}
extern "C" void *s_RecipeIngredientMenu_Construct_0[] = {
    NULL, NULL, (void *)vtfn::RecipeIngredientMenu_Dtor,
    (void *)vtfn::RecipeIngredientMenu_DeletingDtor, (void *)vtfn::RecipeIngredientMenu_Update, (void *)vtfn::IngredientMenu_Draw,
    (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::IngredientMenu_Load, (void *)vtfn::IngredientMenu_PostVBlank,
    (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20, (void *)vtfn::State_DefaultVfunc24,
    (void *)vtfn::MenuState_OnMessage,
};
static void *s_unk0217fac0[] = {
    NULL, NULL, (void *)vtfn::StateMsg_Dtor, (void *)vtfn::StateMsg_DeletingDtor,
};
