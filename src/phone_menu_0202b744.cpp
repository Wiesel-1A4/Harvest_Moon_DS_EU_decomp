// Telephone menu (state 0x41, game/PhoneMenu.h): leaving the menu, input, empty vfunc1C.

#include "game/PhoneMenu.h"
#include "game/data_table.h"

BOOL GetEventFlag(u32 id);

extern "C" {

extern const int s_PhoneMenuScripts[];             /* script per entry */
extern const PhoneMenuRect s_PhoneMenuRects[];   /* touch rectangle per entry */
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
    int script = s_PhoneMenuScripts[self->selected];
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
            if (g_TouchX >= s_PhoneMenuRects[i].x * 8 &&
                g_TouchX <= (s_PhoneMenuRects[i].x + s_PhoneMenuRects[i].w) * 8 &&
                g_TouchY >= s_PhoneMenuRects[i].y * 8 &&
                g_TouchY >= (s_PhoneMenuRects[i].y + s_PhoneMenuRects[i].h) * 8) {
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
        ScriptMgr_RunScript(&scene->runner, s_PhoneMenuScripts[self->selected], 0, 0, 0, 0, 0, 0, 0);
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
/* First seven words: script id per telephone menu entry; MenuTemplates follow. */
extern const int s_PhoneMenuScripts[] = {
     934, 1065,  967, 1006, 1040,  959, 1039,    0,    3,    0,    0,    0,    0,    0,    0,    2,
       0,    0,    0,    0,    0,    0,    4,    0,    0,    0,    0,    0,
};
/* {x, y, width, height} in tiles of the seven entries; the rows after them are not rectangles. */
extern const PhoneMenuRect s_PhoneMenuRects[] = {
    { 6,  4, 12, 2 },
    { 6,  6, 12, 2 },
    { 6,  8, 12, 2 },
    { 6, 10, 12, 2 },
    { 6, 12, 12, 2 },
    { 6, 14, 12, 2 },
    { 6, 16, 12, 2 },
    { 6,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 5,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 2,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 4,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 3,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
    { 0,  0,  0, 0 },
};
extern const MenuTemplates s_MenuTemplates_0214a1c0 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
