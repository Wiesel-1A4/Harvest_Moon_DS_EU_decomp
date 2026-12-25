#ifndef GAME_SCREENGAME_H
#define GAME_SCREENGAME_H

#include "types.h"
#include "game/UiScreen.h"

/*
 * Object run by screen 0x40 (ScriptedProgram), created with operator new by ScriptedProgram_StartGame on
 * message 0xD {0, kind}: kind 0 ConsoleScreenGameA_Construct (0x93E0 bytes), 1 ConsoleScreenGameC_Construct (0x951C),
 * 2 ConsoleScreenGameB_Construct (0xD5AC), 3 ConsoleScreenGameD_Construct (0x71A0). Only the virtual interface is known;
 * the vtables are original data, so the class is never constructed by the compiler.
 */
class ScreenGame {
public:
    virtual ~ScreenGame();
    virtual void Start();      /* slot 2 (0x08): right after creation */
    virtual int Update();      /* slot 3 (0x0C): returned by the screen's Update */
    virtual void Draw();       /* slot 4 (0x10): the screen's vfunc10 */
    virtual void vfunc14();    /* slot 5 (0x14): the screen's vfunc14 */
    virtual BOOL IsBusy();     /* slot 6 (0x18): message 0xD {1}: destroyed when 0 */
};

/*
 * State 0x40 (ctor ScriptedProgram_Construct(self, owner, screen), vtable s_ScriptedProgram_Construct_1 = {D1 ScriptedProgram_Dtor,
 * D0 ScriptedProgram_DeletingDtor, Update ScriptedProgram_Update, Draw ScriptedProgram_Draw, ScriptedProgram_DrawMain, ScriptedProgram_Load,
 * ScriptedProgram_PostVBlank, base StationProgram_OnNewDay, State defaults, OnMessage ScriptedProgram_OnMessage}).
 */
struct ScriptedProgram : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    ScreenGame *game;     /* 0x1E74 */
};

UI_GD_ASSERT_OFFSET(ScriptedProgram, game, 0x1E74);

#endif
