#include "game/RecordPage.h"

extern "C" {

extern char vtbl_ShipmentListMenu[];
extern int g_ItemRecordMenu_Construct_0;
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
void ShipmentListMenu_DrawRows(ShipmentListMenu *self);

// 0x02041710
ShipmentListMenu *ShipmentListMenu_Construct(ShipmentListMenu *self, StateMachine *owner, int id) {
    TextListMenu_Construct(self, owner, id, 1, TRUE);
    self->vtable = vtbl_ShipmentListMenu;
    return self;
}

/* Update: touching a row toggles count / name; an activated list button opens state 0x1D. */
// 0x02041740
int ShipmentListMenu_Update(ShipmentListMenu *self, int a) {
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (TextListMenu_Update(self, a)) {
        return 1;
    }
    if (g_TouchFlags & 8) {
        int tx = g_TouchX >> 3;
        if (tx >= 8 && tx < 0x1c) {
            int ty = (g_TouchY >> 3) - 4;
            if (SHIPMENT_ITEMS > ty >> 1) {
                s8 *p = &self->showName[self->window.scrollY >> 4];
                p[ty >> 1] ^= 1;
                ShipmentListMenu_DrawRows(self);
                return 1;
            }
        }
    }
    for (int i = 0; i < self->iconCount; i++) {
        if (self->buttons[i].touch.state == 1) {
            g_ItemRecordMenu_Construct_0 = self->ButtonItem(i);
            StateArg arg;
            arg.unk0 = 0;
            StateMachine_ChangeState(self->owner, 0x1d, &arg, 0);
            return 1;
        }
    }
    return 0;
}

// 0x02041894
int ShipmentListMenu_OnMessage(ShipmentListMenu *self, StateMsg *msg) {
    if (msg->type == 0x14) {
        ShipmentListMenu_DrawRows(self);
        return 0;
    }
    return MenuState_OnMessage(self, msg);
}

// 0x020418b8
void ShipmentListMenu_InitWindow(ShipmentListMenu *self) {
    TextWindow_Setup(&self->window, 4, 4, 0x1c, 0x14, 0x224);
    TextWindow_FillFrame(&self->window, ListMenu_Screen(self), self->screenId);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ShipmentListMenu_Dtor(void);
void ShipmentListMenu_DeletingDtor(void);
void ShipmentListMenu_Update(void);
void ListMenuBase_Draw(void);
void State_DefaultDrawMain(void);
void ListMenuBase_Load(void);
void ListMenuBase_PostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void ShipmentListMenu_OnMessage(void);
void ShipmentListMenu_InitWindow(void);
void ListMenuBase_InitCommands(void);
void ShipmentListMenu_DrawTitle(void);
void ShipmentListMenu_Refresh(void);
void ListMenuBase_Vfunc3C(void);
#pragma explicit_zero_data on
u32 data_0217ea60[] = {
    0xffff0000, 0x00000004, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_ShipmentListMenu[] = {
    (void *)ShipmentListMenu_Dtor, (void *)ShipmentListMenu_DeletingDtor, (void *)ShipmentListMenu_Update,
    (void *)ListMenuBase_Draw, (void *)State_DefaultDrawMain, (void *)ListMenuBase_Load,
    (void *)ListMenuBase_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)ShipmentListMenu_OnMessage, (void *)ShipmentListMenu_InitWindow,
    (void *)ListMenuBase_InitCommands, (void *)ShipmentListMenu_DrawTitle, (void *)ShipmentListMenu_Refresh,
    (void *)ListMenuBase_Vfunc3C,
};
u32 g_ItemRecordMenu_Construct_0[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
