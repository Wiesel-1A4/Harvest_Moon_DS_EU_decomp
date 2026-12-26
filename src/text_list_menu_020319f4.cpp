/* Constructor of TextListMenu (include/game/ListMenu.h), the base of ~19 menu screens. */

#include "game/ListMenu.h"

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 0, 2, 4}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(2);
    TuRef(0);
    TuRef((int)0xFFFF0000);
    TuRef(4);
}

extern "C" {

extern void *s_TextListMenu_Construct_0[];  /* defined at the end of the file */
void TextWindow_SetScrollSpeed(TextWindow *self, int a1, int a2);

// 0x020319f4
TextListMenu *TextListMenu_Construct(TextListMenu *self, StateMachine *owner, int id, int screen, bool scroll) {
    ListMenuBase_Construct(self, owner, id, screen, true, false);
    self->vtable = s_TextListMenu_Construct_0;
    self->listIconCount = 0;
    self->bank = 0;
    self->firstIcon = 0;
    self->lastIcon = 0x13;
    for (int i = 0; i < LIST_MAX_LINES; i++) {
        self->lines[i].changed = 0;
        self->lines[i].text[0] = 0;
    }
    if (scroll) {
        TextWindow_SetScrollSpeed(&self->window, 0x10, 0);
    }
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void TextListMenu_Dtor(void);
extern "C" void TextListMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void MenuState_OnMessage(void);
extern "C" void ListMenuBase_InitWindow(void);
extern "C" void ListMenuBase_InitCommands(void);
extern "C" void ListMenuBase_DrawTitle(void);
extern "C" void ListMenuBase_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
extern "C" void StateMsg_Dtor(void);
extern "C" void StateMsg_DeletingDtor(void);
}
#pragma explicit_zero_data on
static void *s_unk0217b144[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_TextListMenu_Construct_0[] = {
    (void *)vtfn::TextListMenu_Dtor, (void *)vtfn::TextListMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::MenuState_OnMessage, (void *)vtfn::ListMenuBase_InitWindow,
    (void *)vtfn::ListMenuBase_InitCommands, (void *)vtfn::ListMenuBase_DrawTitle, (void *)vtfn::ListMenuBase_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
#pragma explicit_zero_data on
static void *s_unk0217b18c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0217b194[] = {
    (void *)vtfn::StateMsg_Dtor, (void *)vtfn::StateMsg_DeletingDtor,
};  /* unreferenced copy */
