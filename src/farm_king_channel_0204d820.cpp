#include "game/UiScreen.h"
#include "game/GameData.h"

extern "C" {
int GameCounter_Get(int id);
extern GameData *g_GameData;

// 0x0204d820
BOOL FarmKingChannel_Update(FarmKingChannel *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return FALSE;
    }
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    switch (self->state) {
    case 0: {
        int v = GameCounter_Get(5);
        SpriteAnim_Play(self->obj1E44.unk14, 0, 0);
        StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text1E78, v), 2, 1, 1);
        self->state++;
        return FALSE;
    }
    case 1:
        SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
        if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, "A la prochaine fois !", 2, 1, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, "Bis zum n\xbf" "chsten Mal!", 2, 1, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, "Alla prossima!", 2, 1, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, "\xd4Nos vemos!", 2, 1, 0);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, "See you next time!", 2, 1, 0);
        }
        self->state++;
        return FALSE;
    }
    return FALSE;
}

// 0x0204db9c
void FarmKingChannel_Draw(FarmKingChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
}

// 0x0204dbc0
void FarmKingChannel_Load(FarmKingChannel *self) {
    StationProgram_Load(self);
}

// 0x0204dbcc
void FarmKingChannel_PostVBlank(FarmKingChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

}  // extern "C"
