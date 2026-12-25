/* List menu: Harvest Sprites (SpriteListMenu, vtable s_SpriteListMenu_Construct_0) - constructor, window. */

#include "game/ListMenu.h"

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 2, 4, 0xae, 0x53, 0xa6, 0x53, 0}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(0x53);
    TuRef(0xa6);
    TuRef(0x53);
    TuRef(0xae);
    TuRef(4);
    TuRef(2);
    TuRef((int)0xFFFF0000);
    TuRef(0);
}

extern "C" {

extern void *s_SpriteListMenu_Construct_0[];  /* defined at the end of the file */
void HSprite_CollectExisting(int *ids, int *count, int *flagCount);

// 0x02034d58
SpriteListMenu *SpriteListMenu_Construct(SpriteListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, 0);
    self->vtable = s_SpriteListMenu_Construct_0;
    return self;
}

/* Text window tall enough for all lines. */
// 0x02034d8c
void SpriteListMenu_InitWindow(SpriteListMenu *self) {
    int flagCount;
    HSprite_CollectExisting(self->ids, &self->count, &flagCount);
    int h = (self->count + flagCount) * 4 + 2;
    if (h < 0x14) {
        h = 0x14;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, h);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), self->screenId);
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void SpriteListMenu_Dtor(void);
extern "C" void SpriteListMenu_DeletingDtor(void);
extern "C" void TextListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void MenuState_OnMessage(void);
extern "C" void SpriteListMenu_InitWindow(void);
extern "C" void ListMenuBase_InitCommands(void);
extern "C" void SpriteListMenu_DrawTitle(void);
extern "C" void SpriteListMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
}
#pragma explicit_zero_data on
static void *s_unk0217b95c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_SpriteListMenu_Construct_0[] = {
    (void *)vtfn::SpriteListMenu_Dtor, (void *)vtfn::SpriteListMenu_DeletingDtor, (void *)vtfn::TextListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::MenuState_OnMessage, (void *)vtfn::SpriteListMenu_InitWindow,
    (void *)vtfn::ListMenuBase_InitCommands, (void *)vtfn::SpriteListMenu_DrawTitle, (void *)vtfn::SpriteListMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
