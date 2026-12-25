// ConsMsgObj string accessor; pause-menu tab screen base (MenuTabState, game/MenuTab.h).

#include "game/cons_msg.h"
#include "game/MenuTab.h"

extern "C" {

void _ZdlPv(void *p);

/* String `index` of the loaded block (u16 offsets from the block start). */
// 0x020267f8
const char *ConsMsg_Get(ConsMsgObj *self, int index) {
    return (const char *)self->data + ((u16 *)self->data)[index];
}

/* D0 of a class with an empty destructor (vtable not yet identified). */
// 0x0202680c
void *Vt0217963c_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* Its D1 (empty). */
// 0x02026820
void *Vt0217963c_Dtor(void *self) {
    return self;
}

// 0x02026824
MenuTabState *MenuTabState_Construct(MenuTabState *self, StateMachine *owner, int id, int bg) {
    MenuState_Construct(self, owner, id, bg);
    self->vtable = vtbl_MenuTabState;
    ConsObj_Construct(&self->tabCells);
    MENU_BUTTON_CONSTRUCT(b0, self->tabs[0], 0x10, 0x54, -0x10, -0xc, 0x20, 0x18, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    MENU_BUTTON_CONSTRUCT(b1, self->tabs[1], 0x10, 0x6c, -0x10, -0xc, 0x20, 0x18, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    MENU_BUTTON_CONSTRUCT_P(b2, self->tabs[2], 0x10, 0x84, -0x10, -0xc, 0x20, 0x18, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    MENU_BUTTON_CONSTRUCT(b3, self->tabs[3], 0x10, 0x9c, -0x10, -0xc, 0x20, 0x18, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    MENU_BUTTON_CONSTRUCT(b4, self->tabs[4], 0x10, 0xb4, -0x10, -0xc, 0x20, 0x18, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    self->nextState = id;
    ConsObj_Construct(&self->toggleCells);
    MENU_BUTTON_CONSTRUCT_P(b5, self->toggle, 0x24, 0xac, 0, 0, 0x10, 0x10, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    UiButtonSprite_Construct2(&self->toggleIcon);
    ConsObj_Load(&self->tabCells, 0, 1, 1, 0);
    CellSprite_LoadCells(&self->tabs[0], &self->tabCells, 0);
    CellSprite_LoadCells(&self->tabs[1], &self->tabCells, 1);
    CellSprite_LoadCells(&self->tabs[2], &self->tabCells, 2);
    CellSprite_LoadCells(&self->tabs[3], &self->tabCells, 3);
    CellSprite_LoadCells(&self->tabs[4], &self->tabCells, 4);
    self->hasToggle = 0;
    self->tabsEnabled = 1;
    if (self->id == 2 || self->id == 0x32) {
        self->hasToggle = 1;
        g_MenuTabState_Construct_0 = self->owner->unkC;
    }
    ConsObj_Load(&self->toggleCells, 0x31, 0x384, 3, 0);
    CellSprite_LoadCells(&self->toggle, &self->toggleCells, g_MenuTabState_Construct_0 ? 2 : 1);
    CellSprite_LoadCells(&self->toggleIcon, &self->toggleCells, 0);
    self->toggleIcon.SetPos(0x8000, 0);
    UiPos_SetShown(&self->toggleIcon.pos, g_MenuTabState_Construct_0);
    return self;
}

/* D1 */
// 0x02026ca0
MenuTabState *MenuTabState_Dtor(MenuTabState *self) {
    MenuTabState_Destroy(self);
    return self;
}

/* D0 */
// 0x02026d28
MenuTabState *MenuTabState_DeletingDtor(MenuTabState *self) {
    MenuTabState_Destroy(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void MenuTabState_Dtor(void);
void MenuTabState_DeletingDtor(void);
void MenuTabState_Update(void);
void MenuTabState_Draw(void);
void State_DefaultDrawMain(void);
void MenuTabState_Load(void);
void MenuTabState_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
#pragma explicit_zero_data on
u32 data_02179868[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_MenuTabState[] = {
    (void *)MenuTabState_Dtor, (void *)MenuTabState_DeletingDtor, (void *)MenuTabState_Update,
    (void *)MenuTabState_Draw, (void *)State_DefaultDrawMain, (void *)MenuTabState_Load,
    (void *)MenuTabState_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
    NULL, NULL, (void *)_ZN12UiButtonBaseD1Ev,
    (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv,
    (void *)_ZN12UiButtonBase7VFunc10Ev, NULL, NULL,
    (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL,
    NULL, (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
