// State 0x7D (game/UtensilMenu.h): constructor and update.

#include "game/ListMenu7D.h"
#include "game/GameData.h"

extern "C" {
extern char vtbl_UtensilMenu[];
extern char s_Txt_UtensilMenu_Construct_FR[];
extern char s_Txt_UtensilMenu_Construct_DE[];
extern char s_Txt_UtensilMenu_Construct_IT[];
extern char s_Txt_UtensilMenu_Construct_ES[];
extern char s_Txt_UtensilMenu_Construct_EN[];
extern GameData *g_GameData;

// 0x0204743c
UtensilMenu *UtensilMenu_Construct(UtensilMenu *self, StateMachine *owner, int id) {
    ListMenuBase_Construct(self, owner, id, 1, 1, 0);
    self->vtable = vtbl_UtensilMenu;
    self->phase = 0;
    self->step = 0;
    self->busy = 0;
    self->numRows = 0;
    if (g_GameData->language == 2) {
        StateMachine_PostText(self->owner, s_Txt_UtensilMenu_Construct_FR, 0, 0, 0);
    } else if (g_GameData->language == 3) {
        StateMachine_PostText(self->owner, s_Txt_UtensilMenu_Construct_DE, 0, 0, 0);
    } else if (g_GameData->language == 4) {
        StateMachine_PostText(self->owner, s_Txt_UtensilMenu_Construct_IT, 0, 0, 0);
    } else if (g_GameData->language == 5) {
        StateMachine_PostText(self->owner, s_Txt_UtensilMenu_Construct_ES, 0, 0, 0);
    } else if (g_GameData->language == 1) {
        StateMachine_PostText(self->owner, s_Txt_UtensilMenu_Construct_EN, 0, 0, 0);
    }
    return self;
}

// 0x020476d0
int UtensilMenu_Update(UtensilMenu *self, int arg) {
    if (self->busy) {
        return 0;
    }
    return ListMenuBase_Update(self, arg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void UtensilMenu_Dtor(void);
void UtensilMenu_DeletingDtor(void);
void UtensilMenu_Update(void);
void UtensilMenu_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void MenuState_OnMessage(void);
void ListMenuBase_InitWindow(void);
void UtensilMenu_InitCommands(void);
void ListMenuBase_DrawTitle(void);
void UtensilMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
#pragma explicit_zero_data on
u32 data_0217fae4[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_UtensilMenu[] = {
    (void *)UtensilMenu_Dtor, (void *)UtensilMenu_DeletingDtor, (void *)UtensilMenu_Update,
    (void *)UtensilMenu_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, (void *)ListMenuBase_InitWindow,
    (void *)UtensilMenu_InitCommands, (void *)ListMenuBase_DrawTitle, (void *)UtensilMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C, NULL, NULL,
    (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
};
char s_Txt_UtensilMenu_Construct_FR[] = "Choisis les ustensiles.";
char s_Txt_UtensilMenu_Construct_DE[] = "Kochutensilie ausw\xbfhlen!";
char s_Txt_UtensilMenu_Construct_IT[] = "Seleziona gli utensili\nda cucina.";
char s_Txt_UtensilMenu_Construct_ES[] = "Selecciona los utensilios.";
char s_Txt_UtensilMenu_Construct_EN[] = "Select cooking tools.";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
