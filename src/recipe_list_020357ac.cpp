/* List menu: recipes of a category (RecipeListMenu, vtable s_RecipeListMenu_Construct_0). */

#include "game/ListMenu.h"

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

extern void *s_RecipeListMenu_Construct_0[];  /* defined at the end of the file */
extern int g_RecipeShown;  /* recipe shown by state 0x1A */
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
int Recipe_GetCategoryStart(int category);
BOOL Recipe_IsCategoryKnown(int category);
void Fade_Start(int, int, int);
BOOL Fade_IsActive(int);
void Sound_PlaySeq(int, int);

}  // extern "C"

int Recipe_CountForUtensil(int category);
bool Recipe_IsKnown(u32 recipe);

extern "C" {

// 0x020357ac
RecipeListMenu *RecipeListMenu_Construct(RecipeListMenu *self, StateMachine *owner, int id, int category) {
    TextListMenu_Construct(self, owner, id, 1, 1);
    self->vtable = s_RecipeListMenu_Construct_0;
    self->unkBAC0 = -1;
    self->category = category;
    self->count = Recipe_CountForUtensil(category);
    return self;
}

// 0x020357f8
RecipeListMenu *RecipeListMenu_ConstructAlt(RecipeListMenu *self, StateMachine *owner, int id, int category) {
    TextListMenu_Construct(self, owner, id, 1, 1);
    self->vtable = s_RecipeListMenu_Construct_0;
    self->unkBAC0 = -1;
    self->category = category;
    self->count = Recipe_CountForUtensil(category);
    return self;
}

// 0x02035844
int RecipeListMenu_Update(RecipeListMenu *self, int arg) {
    if (TextListMenu_Update(self, arg)) {
        return 1;
    }
    if (g_TouchFlags & 8) {
        int tx = g_TouchX >> 3;
        if (tx >= 5 && tx < 0x1c) {
            u16 scroll;
            int ty = g_TouchY >> 3;
            int row = ty - 4;
            if (ty >= 4) {
                scroll = self->window.scrollY;
                self->selected = Recipe_GetCategoryStart(self->category) + (scroll >> 4) + (row >> 1);
                if (Recipe_IsKnown(self->selected)) {
                    g_RecipeShown = self->selected;
                    Sound_PlaySeq(0x6d, 2);
                    self->nextState = 0x1a;
                    Fade_Start(6, 1, 0);
                }
                return 1;
            }
        }
    }
    return 0;
}

// 0x02035928
void RecipeListMenu_PostVBlank(RecipeListMenu *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->nextState != self->id) {
        StateArg a;
        a.sub.unk0 = self->selected;
        a.unk0 = 3;
        StateMachine_ChangeState(self->owner, self->nextState, &a, 0);
    }
    MenuState_PostVBlank(self, arg);
}

// 0x0203599c
void RecipeListMenu_InitWindow(RecipeListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, self->count * 2);
    TextWindow_FillFrame(&self->window, &self->screen.arr.At(0), self->screenId);
}

/* One command per category that has a known recipe. */
// 0x02035a10
void RecipeListMenu_InitCommands(RecipeListMenu *self) {
    ListMenuBase_LoadCommandCells(self, 10);
    ListMenuBase_AddCommand(self, 6, 5);
    if (Recipe_IsCategoryKnown(5)) {
        ListMenuBase_AddCommand(self, 5, 0x19);
    }
    if (Recipe_IsCategoryKnown(4)) {
        ListMenuBase_AddCommand(self, 4, 0x18);
    }
    if (Recipe_IsCategoryKnown(3)) {
        ListMenuBase_AddCommand(self, 3, 0x17);
    }
    if (Recipe_IsCategoryKnown(2)) {
        ListMenuBase_AddCommand(self, 2, 0x16);
    }
    if (Recipe_IsCategoryKnown(1)) {
        ListMenuBase_AddCommand(self, 1, 0x15);
    }
    if (Recipe_IsCategoryKnown(0)) {
        ListMenuBase_AddCommand(self, 0, 0x14);
    }
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void RecipeListMenu_Dtor(void);
extern "C" void RecipeListMenu_DeletingDtor(void);
extern "C" void RecipeListMenu_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void RecipeListMenu_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void MenuState_OnMessage(void);
extern "C" void RecipeListMenu_InitWindow(void);
extern "C" void RecipeListMenu_InitCommands(void);
extern "C" void RecipeListMenu_DrawTitle(void);
extern "C" void RecipeListMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
}
#pragma explicit_zero_data on
static void *s_unk0217bb60[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_RecipeListMenu_Construct_0[] = {
    (void *)vtfn::RecipeListMenu_Dtor, (void *)vtfn::RecipeListMenu_DeletingDtor, (void *)vtfn::RecipeListMenu_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::RecipeListMenu_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::MenuState_OnMessage, (void *)vtfn::RecipeListMenu_InitWindow,
    (void *)vtfn::RecipeListMenu_InitCommands, (void *)vtfn::RecipeListMenu_DrawTitle, (void *)vtfn::RecipeListMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
