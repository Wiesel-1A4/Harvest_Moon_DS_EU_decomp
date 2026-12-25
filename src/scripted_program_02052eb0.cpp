// State 0x40 (game/ScreenGame.h): destructors, frame functions and messages.

#include "game/ScreenGame.h"

/* A message argument read as two words. */
struct MsgWords {
    int w0;
    int w1;
};

extern "C" {

extern void *s_ScriptedProgram_Construct_1[];  /* defined at the end of the file */
void StateMachine_RestoreFieldDisplay(StateMachine *self);
void *ConsoleScreenGameA_Construct(void *self);
void *ConsoleScreenGameB_Construct(void *self);
void *ConsoleScreenGameC_Construct(void *self);
void *ConsoleScreenGameD_Construct(void *self);
void *_Znwm(u32 size);
void ScriptedProgram_StartGame(ScriptedProgram *self, int kind);
int StationProgram_OnMessage(StationProgram *self, StateMsg *msg);

// 0x02052eb0
ScriptedProgram *ScriptedProgram_Dtor(ScriptedProgram *self) {
    self->vtable = s_ScriptedProgram_Construct_1;
    if (self->game != NULL) {
        delete self->game;
    }
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x02052f0c
ScriptedProgram *ScriptedProgram_DeletingDtor(ScriptedProgram *self) {
    self->vtable = s_ScriptedProgram_Construct_1;
    if (self->game != NULL) {
        delete self->game;
    }
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* D0 of a class with an empty inline destructor (vtable 0x02188A48, D1 Vt02188a48_Dtor). */
// 0x02052f70
void *Vt02188a48_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x02052f84
int ScriptedProgram_Update(ScriptedProgram *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (self->game == NULL) {
        return 0;
    }
    return self->game->Update();
}

// 0x02052fd4
void ScriptedProgram_Draw(ScriptedProgram *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
}

// 0x02052ff8
void ScriptedProgram_DrawMain(ScriptedProgram *self) {
    if (self->game == NULL) {
        return;
    }
    self->game->Draw();
}

// 0x0205301c
void ScriptedProgram_Load(ScriptedProgram *self) {
    StationProgram_Load(self);
    if (self->game == NULL) {
        return;
    }
    self->game->vfunc14();
}

// 0x02053048
void ScriptedProgram_PostVBlank(ScriptedProgram *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

// 0x02053054
int ScriptedProgram_OnMessage(ScriptedProgram *self, StateMsg *msg) {
    if (msg->type == 6) {
        MsgWords a = *(MsgWords *)&msg->arg;
        SpriteAnim_Play(self->obj1E44.unk14, a.w0, 0);
        return 0;
    }
    if (msg->type == 0xd) {
        /* (three copies of the argument on the stack in the ROM) */
        MsgWords a = *(MsgWords *)&msg->arg;
        MsgWords b = *(MsgWords *)&msg->arg;
        MsgWords c = *(MsgWords *)&msg->arg;
        switch (a.w0) {
        case 0:
            ScriptedProgram_StartGame(self, b.w1);
            break;
        case 1:
            if (!self->game->IsBusy()) {
                StateMachine_RestoreFieldDisplay(self->owner);
                delete self->game;
                self->game = NULL;
            }
            break;
        }
        return 0;
    }
    return StationProgram_OnMessage(self, msg);
}

// 0x02053144
void ScriptedProgram_StartGame(ScriptedProgram *self, int kind) {
    self->owner->unk28 = 1;
    switch (kind) {
    case 0: {
        void *p = _Znwm(0x93e0);
        if (p != NULL) {
            p = ConsoleScreenGameA_Construct(p);
        }
        self->game = (ScreenGame *)p;
        break;
    }
    case 1: {
        void *p = _Znwm(0x951c);
        if (p != NULL) {
            p = ConsoleScreenGameC_Construct(p);
        }
        self->game = (ScreenGame *)p;
        break;
    }
    case 2: {
        void *p = _Znwm(0xd5ac);
        if (p != NULL) {
            p = ConsoleScreenGameB_Construct(p);
        }
        self->game = (ScreenGame *)p;
        break;
    }
    case 3: {
        void *p = _Znwm(0x71a0);
        if (p != NULL) {
            p = ConsoleScreenGameD_Construct(p);
        }
        self->game = (ScreenGame *)p;
        break;
    }
    }
    self->game->Start();
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void ScriptedProgram_Dtor(void);
extern "C" void ScriptedProgram_DeletingDtor(void);
extern "C" void ScriptedProgram_Update(void);
extern "C" void ScriptedProgram_Draw(void);
extern "C" void ScriptedProgram_DrawMain(void);
extern "C" void ScriptedProgram_Load(void);
extern "C" void ScriptedProgram_PostVBlank(void);
extern "C" void StationProgram_OnNewDay(void);
extern "C" void State_DefaultVfunc20(void);
extern "C" void State_DefaultVfunc24(void);
extern "C" void ScriptedProgram_OnMessage(void);
extern "C" void ConsObj_Dtor(void);
extern "C" void ConsObj_DeletingDtor(void);
}
#pragma explicit_zero_data on
static void *s_unk021825a0[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *s_ScriptedProgram_Construct_1[] = {
    (void *)vtfn::ScriptedProgram_Dtor, (void *)vtfn::ScriptedProgram_DeletingDtor, (void *)vtfn::ScriptedProgram_Update,
    (void *)vtfn::ScriptedProgram_Draw, (void *)vtfn::ScriptedProgram_DrawMain, (void *)vtfn::ScriptedProgram_Load,
    (void *)vtfn::ScriptedProgram_PostVBlank, (void *)vtfn::StationProgram_OnNewDay, (void *)vtfn::State_DefaultVfunc20,
    (void *)vtfn::State_DefaultVfunc24, (void *)vtfn::ScriptedProgram_OnMessage,
};
#pragma explicit_zero_data on
static void *s_unk021825d4[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk021825dc[] = {
    (void *)vtfn::ConsObj_Dtor, (void *)vtfn::ConsObj_DeletingDtor,
};  /* unreferenced copy */
