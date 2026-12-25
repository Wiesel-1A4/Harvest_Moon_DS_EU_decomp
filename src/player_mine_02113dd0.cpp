#include "game/Player.h"

/* Mine floor events of the player (part of the player code). */

extern "C" {

/* per mine (Mine_GetId): floor of its event (flags 0xF61.., scripts 0x328..) */
extern const u16 s_MineBottom_1;
extern const u16 s_MineBottom_2;
extern const u16 s_MineBottom_3;
extern const u16 s_MineBottom_4;
BOOL _Z12GetEventFlagj(u32 id);
BOOL GameFlag_Test(int flag);
void GameFlag_Set(int flag);
u8 Mine_GetId(void);
u16 Mine_GetFloor(void);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5, int a6);

/*
 * Runs the event script of the current mine floor once: the per-mine floor of s_MineBottom_1
 * (scripts 0x328..0x32B), then floors 100..500 (0x32C..), 1000..5000 (0x331..) and
 * 10000..60000 (0x336..) unless their event flag is set. TRUE when a script was started.
 */
// 0x02113dd0
BOOL Mine_RunFloorEvent(Player *self) {
    int mine = Mine_GetId();
    int floor = Mine_GetFloor();
    if (self->scene->runner.context != 0) {
        return FALSE;
    }
    switch (mine) {
    case 0:
        if (floor == s_MineBottom_1 && !GameFlag_Test(0xf61)) {
            GameFlag_Set(0xf61);
            ScriptMgr_RunScript(&self->scene->runner, 0x328, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        break;
    case 1:
        if (floor == s_MineBottom_2 && !GameFlag_Test(0xf62)) {
            GameFlag_Set(0xf62);
            ScriptMgr_RunScript(&self->scene->runner, 0x329, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        break;
    case 2:
        if (floor == s_MineBottom_3 && !GameFlag_Test(0xf63)) {
            GameFlag_Set(0xf63);
            ScriptMgr_RunScript(&self->scene->runner, 0x32a, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        break;
    case 3:
        if (floor == s_MineBottom_4 && !GameFlag_Test(0xf64)) {
            GameFlag_Set(0xf64);
            ScriptMgr_RunScript(&self->scene->runner, 0x32b, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
        break;
    }
    int f;
    int script;
    for (script = 0x32c, f = 100; f < 600; f += 100, script++) {
        if (floor == f && !_Z12GetEventFlagj(script)) {
            ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
    }
    for (script = 0x331, f = 1000; f < 6000; f += 1000, script++) {
        if (floor == f && !_Z12GetEventFlagj(script)) {
            ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
    }
    for (script = 0x336, f = 10000; f < 70000; f += 10000, script++) {
        if (floor == f && !_Z12GetEventFlagj(script)) {
            ScriptMgr_RunScript(&self->scene->runner, script, 0, 0, 0, 0, 0, 0, 0);
            return TRUE;
        }
    }
    return FALSE;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u16 s_MineBottom_1[] = {
    0x000a,
};
extern const u16 s_MineBottom_2[] = {
    0x00ff,
};
extern const u16 s_MineBottom_3[] = {
    0x03e7,
};
extern const u16 s_MineBottom_4[] = {
    0xffff, 0x0006, 0x0000, 0x0007, 0x0000, 0x0008, 0x0000, 0x0300, 0x0000, 0x0200, 0x0000, 0x0100,
    0x0000, 0x0100, 0x0000,
};
extern const u32 s_Player_UpdateAction_0[] = {
    0x02040408, 0x00000101, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
