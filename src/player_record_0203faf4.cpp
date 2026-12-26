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

extern void *s_PlayerRecordMenu_Construct_0[];  /* defined at the end of the file */
void PlayerRecordMenu_BuildLines(PlayerRecordMenu *self, int type);
BOOL Inventory_HasItemAnyVariant(u16 item);
int Marriage_GetSpouse(void);
BOOL Child_Exists(void);

/* Player page (PlayerRecordMenu: title, birthday, touch-screen high scores ...). */
// 0x0203faf4
PlayerRecordMenu *PlayerRecordMenu_Construct(PlayerRecordMenu *self, StateMachine *owner, int id) {
    ListMenuBase_Construct(self, owner, id, 1, 1, 0);
    self->vtable = s_PlayerRecordMenu_Construct_0;
    return self;
}

// 0x0203fb2c
int PlayerRecordMenu_OnMessage(PlayerRecordMenu *self, StateMsg *msg) {
    if (msg->type == 0xf) {
        PlayerRecordMenu_BuildLines(self, msg->type);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x0203fb54
void PlayerRecordMenu_InitWindow(PlayerRecordMenu *self) {
    int rows;
    if (Inventory_HasItemAnyVariant(7) || Inventory_HasItemAnyVariant(6)) {
        rows = 0x27;
    } else {
        rows = 0x22;
    }
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, rows);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

// 0x0203fbe8
void PlayerRecordMenu_InitCommands(PlayerRecordMenu *self) {
    ListMenuBase_LoadCommandCells(self, 8);
    ListMenuBase_AddCommand(self, 3, 5);
    if (Child_Exists()) {
        ListMenuBase_AddCommand(self, 2, 0xb);
    }
    if (Marriage_GetSpouse() != -1) {
        ListMenuBase_AddCommand(self, 1, 0xa);
    }
    ListMenuBase_AddCommand(self, 0, 9);
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void PlayerRecordMenu_Dtor(void);
extern "C" void PlayerRecordMenu_DeletingDtor(void);
extern "C" void ListMenuBase_Update(void);
extern "C" void ListMenuBase_Draw(void);
extern "C" void State_DefaultDrawMain(void);
extern "C" void ListMenuBase_Load(void);
extern "C" void ListMenuBase_PostVBlank(void);
extern "C" void State_DefaultOnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void PlayerRecordMenu_OnMessage(void);
extern "C" void PlayerRecordMenu_InitWindow(void);
extern "C" void PlayerRecordMenu_InitCommands(void);
extern "C" void PlayerRecordMenu_DrawTitle(void);
extern "C" void PlayerRecordMenu_Refresh(void);
extern "C" void ListMenuBase_Vfunc3C(void);
}
#pragma explicit_zero_data on
static void *s_unk0217e61c[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_PlayerRecordMenu_Construct_0[] = {
    (void *)vtfn::PlayerRecordMenu_Dtor, (void *)vtfn::PlayerRecordMenu_DeletingDtor, (void *)vtfn::ListMenuBase_Update,
    (void *)vtfn::ListMenuBase_Draw, (void *)vtfn::State_DefaultDrawMain, (void *)vtfn::ListMenuBase_Load,
    (void *)vtfn::ListMenuBase_PostVBlank, (void *)vtfn::State_DefaultOnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::PlayerRecordMenu_OnMessage, (void *)vtfn::PlayerRecordMenu_InitWindow,
    (void *)vtfn::PlayerRecordMenu_InitCommands, (void *)vtfn::PlayerRecordMenu_DrawTitle, (void *)vtfn::PlayerRecordMenu_Refresh,
    (void *)vtfn::ListMenuBase_Vfunc3C,
};
