// State 0x3E (TutorialMenu layout, ctor FarmTutorialMenu_Construct): touch list of scripts; update, draw
// and leaving.

#include "game/UiScreen.h"
#include "game/ScriptVM.h"
#include "game/TextPrinter.h"

/* Player object of the scene (+0x7A0; layout unknown). */
struct SceneMap {
    u8 unk0[0x10];
    s16 map;  /* 0x10 */
};

/* The in-game scene (Scene 2, constructor FieldScene_Construct) passed to the states' frame functions. */
struct GameScene {
    u8 unk0[8];                 /* 0x0000 */
    ScriptRunner runner;        /* 0x0008 */
    u8 unk38C[0x440 - 0x38C];
    u8 unk440;                  /* 0x0440 */
    u8 unk441[0x51C - 0x441];
    u8 unk51C;                  /* 0x051C */
    u8 unk51D[0x7A0 - 0x51D];
    SceneMap *unk7A0;           /* 0x07A0 */
    u8 unk7A4[0xC8C - 0x7A4];
    u8 unkC8C;                  /* 0x0C8C */
};

typedef char __check_GameScene_unkC8C[((unsigned long)&((GameScene *)0)->unkC8C == 0xC8C) ? 1 : -1];

/* obj240C + obj2418 of TutorialMenu: the list's TextWindow (game/TextPrinter.h). */
static inline TextWindow *GetList(TutorialMenu *self) {
    return (TextWindow *)self->obj240C;
}

extern "C" {

extern const u16 s_FarmTutorialMenu_Update_0[] = {0xac, 0xa9, 0xab, 0xa8, 0xa7, 0xaa};
extern volatile u8 g_TouchFlags;
extern volatile u16 g_TouchY;
extern volatile u16 g_TouchX;
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
int MenuState_Update(void *self, GameScene *scene);
void MenuState_Draw(void *self);
void MenuState_Load(void *self);
void MenuState_PostVBlank(void *self, GameScene *scene);
void ScreenBuf_SetPalette(void *self, int a1, int a2, int a3, int a4, int a5);
void TextWindow_Update(void *self, int a1);
void TextWindow_Draw(void *self, int a1);
void TextWindow_LoadVram(void *self);
void FarmTutorialMenu_SelectRow(TutorialMenu *self, int index);
BOOL Horse_IsRidden(void);
void Fade_Start(int a0, int a1, int a2);
int Sound_PlaySeq(int se, int a1);
void ScriptMgr_RunScript(ScriptRunner *self, int index, int a0, int a1, int a2, int a3, int a4, int a5,
                         int a6);
BOOL ScriptRunner_IsRunning(ScriptRunner *self);

// 0x0205226c
int FarmTutorialMenu_Update(TutorialMenu *self, GameScene *scene) {
    if (Fade_IsActive(0)) {
        return 0;
    }
    self->button23C0.VCall3();
    if (self->button23C0.touch.state == 1) {
        Sound_PlaySeq(0x6d, 2);
        self->closing = 1;
        Fade_Start(7, 1, 0);
        return 0;
    }
    if (MenuState_Update(self, scene)) {
        return 0;
    }
    TextWindow_Update(self->obj240C, 1);
    int x;
    int row;
    if ((g_TouchFlags & 8) && (x = g_TouchX >> 3) >= 4 && x < 0x1d &&
        (u32)(row = ((g_TouchY >> 3) - 9) >> 1) < self->scriptCount) {
        int index = row + (GetList(self)->scrollY >> 4);
        FarmTutorialMenu_SelectRow(self, index);
        if (scene->runner.context != 0 || ScriptRunner_IsRunning(&scene->runner)) {
            return 0;
        }
        s16 map = scene->unk7A0->map;
        if (map != 0x191 && map != 0x190 && map != 0x192 && map != 0x193 && map != 0x194 && map != 0x195) {
            if (!Horse_IsRidden()) {
                scene->unk51C = 0;
                scene->unk440 = 0;
            }
        }
        if (scene->unkC8C != 1) {
            ScriptMgr_RunScript(&scene->runner, s_FarmTutorialMenu_Update_0[index], 0, 0, 0, 0, 0, 0, 0);
            return 0;
        }
    } else {
        return 0;
    }
}

// 0x02052450
void FarmTutorialMenu_Draw(TutorialMenu *self) {
    MenuState_Draw(self);
    self->button23C0.VCall2();
    TextWindow_Draw(self->obj240C, 1);
}

// 0x02052480
void FarmTutorialMenu_Load(TutorialMenu *self) {
    MenuState_Load(self);
    TextWindow_LoadVram(self->obj240C);
}

// 0x0205249c
void FarmTutorialMenu_PostVBlank(TutorialMenu *self, GameScene *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x3b, &a, 0);
        return;
    }
    MenuState_PostVBlank(self, scene);
}

// 0x02052504
void FarmTutorialMenu_SelectRow(TutorialMenu *self, int index) {
    if (self->selected != -1) {
        ScreenBuf_SetPalette(self->obj240C, 4, self->selected * 2 + 1, 0x1c, 2, 0);
    }
    self->selected = index;
    ScreenBuf_SetPalette(self->obj240C, 4, self->selected * 2 + 1, 0x1c, 2, 1);
}

}  // extern "C"
