// State 0x40 constructor (game/ScreenGame.h).

#include "game/ScreenGame.h"

extern "C" {

/* Graphic id per screen; the first three bytes are not read by this code (dsd split the table at +3). */
extern const u8 s_ScriptedProgram_Construct_0[] = {2, 0, 2, 0, 6, 2, 3, 4, 8, 5, 1, 0, 7};
extern char s_ScriptedProgram_Construct_1[];
int State_GetReturnState(int id);

// 0x02052ddc
ScriptedProgram *ScriptedProgram_Construct(ScriptedProgram *self, StateMachine *owner, int screen) {
    StationProgram_Construct(self, owner, 0x40, screen, 1);
    self->vtable = s_ScriptedProgram_Construct_1;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    self->nextState = State_GetReturnState(owner->prevState);
    ConsObj_LoadSub(&self->res1E38, 0x17, (s_ScriptedProgram_Construct_0 + 3)[screen], self->res1DF8.tileSlot + self->res1DF8.tileBlocks,
                  4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.SetPos(0x5000, 0x5000);
    self->game = NULL;
    return self;
}

}  // extern "C"
