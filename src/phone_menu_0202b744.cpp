// Telephone menu (state 0x41, game/PhoneMenu.h): leaving the menu, input, empty vfunc1C.

#include "game/PhoneMenu.h"

BOOL GetEventFlag(u32 id);

extern "C" {

extern const int s_PhoneMenu_PostVBlank_0[];             /* script per entry */
extern const PhoneMenuRect s_PhoneMenu_Update_0[];   /* touch rectangle per entry */
extern u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_KeysRepeated;
extern u16 g_TouchX;
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
int MenuState_Update(void *self, void *arg);
u8 GameCounter_Get(int id);
void Fade_Start(int a0, int a1, int a2);
BOOL Fade_IsActive(int a0);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5,
                         int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);

/*
 * Leaves the menu once A or B was handled (one frame later): B goes back to state 1 (and may start
 * script 0xAE), A waits for the entry's script, then goes to state 1 (Temple, TV Shopping) or to
 * state 0x42 + entry.
 */
// 0x0202b744
void PhoneMenu_PostVBlank(PhoneMenuState *self, PhoneMenuScene *scene) {
    StateArg arg;
    if (Fade_IsActive(0)) {
        return;
    }
    if (!self->leaving) {
        return;
    }
    if (self->cancelled) {
        if (!self->waited) {
            self->waited = 1;
            return;
        }
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, 1, &arg, 0);
        if (GameCounter_Get(0x22) < 10) {
            return;
        }
        if (GetEventFlag(0xae)) {
            return;
        }
        ScriptMgr_RunScript(&scene->runner, 0xae, 0, 0, 0, 0, 0, 0, 0);
        return;
    }
    if (!self->scriptIdle) {
        return;
    }
    if (!self->waited) {
        self->waited = 1;
        return;
    }
    int script = s_PhoneMenu_PostVBlank_0[self->selected];
    if (script == 0x3bf || script == 0x40f) {
        arg.unk0 = 0;
        StateMachine_ChangeState(self->owner, 1, &arg, 0);
        return;
    }
    arg.unk0 = 0;
    StateMachine_ChangeState(self->owner, self->selected + 0x42, &arg, 0);
}

/* Update: touch / up / down select an entry, B cancels, A calls (runs the entry's script). */
// 0x0202b8a4
int PhoneMenu_Update(PhoneMenuState *self, PhoneMenuScene *scene) {
    MenuState_Update(self, scene);
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(&scene->runner)) {
        return 0;
    }
    self->scriptIdle = 1;
    u16 keys = g_KeysPressed | g_KeysRepeated;
    if (g_TouchFlags & 0x10) {
        int i;
        for (i = 0; i < 7; i++) {
            if (g_TouchX >= s_PhoneMenu_Update_0[i].x * 8 &&
                g_TouchX <= (s_PhoneMenu_Update_0[i].x + s_PhoneMenu_Update_0[i].w) * 8 &&
                g_TouchY >= s_PhoneMenu_Update_0[i].y * 8 &&
                g_TouchY >= (s_PhoneMenu_Update_0[i].y + s_PhoneMenu_Update_0[i].h) * 8) {
                /* (the original tests the bottom edge with >=) */
                self->cursorY = i * 2 + 6;
                self->selected = i;
            }
        }
    }
    if (keys & 0x40) {
        self->cursorY -= 2;
        self->selected--;
        if (self->selected < 0) {
            self->cursorY = 0x12;
            self->selected = 6;
        }
    }
    if (keys & 0x80) {
        self->cursorY += 2;
        self->selected++;
        if (self->selected == 7) {
            self->cursorY = 6;
            self->selected = 0;
        }
    }
    if ((g_KeysPressed & 2) && !self->pressed) {
        self->leaving = 1;
        self->cancelled = 1;
        self->scriptIdle = 0;
        self->pressed = 1;
        Fade_Start(6, 1, 0);
    }
    if ((g_KeysPressed & 1) && !self->pressed) {
        self->leaving = 1;
        self->cancelled = 0;
        self->scriptIdle = 0;
        self->pressed = 1;
        Fade_Start(6, 1, 1);
        Fade_Start(6, 1, 0);
        ScriptMgr_RunScript(&scene->runner, s_PhoneMenu_PostVBlank_0[self->selected], 0, 0, 0, 0, 0, 0, 0);
    }
    return 0;
}

/* vfunc1C (empty) */
// 0x0202bafc
void PhoneMenu_OnNewDay(PhoneMenuState *self, int arg) {
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u32 s_PhoneMenu_PostVBlank_0[] = {
    0x000003a6, 0x00000429, 0x000003c7, 0x000003ee, 0x00000410, 0x000003bf, 0x0000040f, 0x00000000,
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
extern const u32 s_PhoneMenu_Update_0[] = {
    0x020c0406, 0x020c0606, 0x020c0806, 0x020c0a06, 0x020c0c06, 0x020c0e06, 0x020c1006, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
