#include "game/UiScreen.h"
#include "game/GameData.h"

/* Screen 0x0204DC10 (vtable vtbl_MusicChannel). */
struct MusicChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    ConsObj res1E74;  /* 0x1E74 */
    UiButton button1E80;  /* 0x1E80 */
    int state;            /* 0x1EC0 */
    u8 closing;           /* 0x1EC4 */
};

UI_GD_ASSERT_OFFSET(MusicChannel, closing, 0x1EC4);

extern "C" {
void Sound_PlaySeq(int a0, int a1);
void Fade_Start(int a0, int a1, int a2);
extern GameData *g_GameData;
extern char s_Txt_MusicChannel_Update_FR[];
extern char s_Txt_MusicChannel_Update_DE[];
extern char s_Txt_MusicChannel_Update_IT[];
extern char s_Txt_MusicChannel_Update_ES[];
extern char s_Txt_MusicChannel_Update_EN[];

extern char vtbl_MusicChannel[];
BOOL _Z12GetEventFlagj(int flag);
int GameCounter_Get(int id);
void GameCounter_Set(int id, u8 value);

// 0x0204dbd8
void FarmKingChannel_DailyUpdate(void) {
    if (!_Z12GetEventFlagj(0xb0)) {
        return;
    }
    int v = GameCounter_Get(5) + 1;
    if (v >= 0x78) {
        v = 0;
    }
    GameCounter_Set(5, v);
}

}  // extern "C"
/* ConsObj_Construct seen as returning its object (+2 result-copy pcodes): the 100-pcode block split then
   falls before the touch-area stores as in the ROM (scheduling.md [SH2]/[MID2]). */
namespace mcview {
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
}
extern "C" {

// 0x0204dc10
MusicChannel *MusicChannel_Construct(MusicChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x38, 5, 0);
    self->vtable = vtbl_MusicChannel;
    mcview::ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    mcview::ConsObj_Construct(&self->res1E74);
    UI_BUTTON_CONSTRUCT(b, self->button1E80, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    ConsObj_LoadSub(&self->res1E38, 0x17, 8, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 1);
    self->obj1E44.pos.x = 0x5000;
    self->obj1E44.pos.y = 0x5000;
    ConsObj_Load(&self->res1E74, 2, self->res1E38.NextTileSlot(), 6, 0);
    CellSprite_LoadCells(&self->button1E80, &self->res1E74, 0);
    self->button1E80.pos.x = 0x1000;
    self->button1E80.pos.y = 0x9c00;
    self->button1E80.touch.x = -0x10;
    self->button1E80.touch.y = -0xc;
    self->button1E80.touch.w = 0x20;
    self->button1E80.touch.h = 0x18;
    self->state = 0;
    self->closing = 0;
    return self;
}
// 0x0204ddb0
MusicChannel *MusicChannel_Dtor(MusicChannel *self) {
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0204ddfc
MusicChannel *MusicChannel_DeletingDtor(MusicChannel *self) {
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x0204de50
BOOL MusicChannel_Update(MusicChannel *self, int arg) {
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    self->button1E80.VCall3();
    if (self->button1E80.touch.state == 1) {
        Sound_PlaySeq(0x6d, 2);
        Fade_Start(7, 1, 0);
        self->closing = 1;
        return FALSE;
    }
    if (StationProgram_Update(self, arg)) {
        return FALSE;
    }
    switch (self->state) {
    case 0:
        if (g_GameData->language == 2) {
            StateMachine_PostText(self->owner, s_Txt_MusicChannel_Update_FR, 2, 1, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->owner, s_Txt_MusicChannel_Update_DE, 2, 1, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->owner, s_Txt_MusicChannel_Update_IT, 2, 1, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->owner, s_Txt_MusicChannel_Update_ES, 2, 1, 0);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(self->owner, s_Txt_MusicChannel_Update_EN, 2, 1, 0);
        }
        self->state++;
        return FALSE;
    }
    return FALSE;
}

// 0x0204e164
void MusicChannel_Draw(MusicChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
    self->button1E80.VCall2();
}

// 0x0204e198
void MusicChannel_Load(MusicChannel *self) {
    StationProgram_Load(self);
}

// 0x0204e1a4
void MusicChannel_PostVBlank(MusicChannel *self, int arg) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        StateArg a;
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x3d, &a, 0);
        return;
    }
    StationProgram_PostVBlank(self, arg);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void MusicChannel_Dtor(void);
void MusicChannel_DeletingDtor(void);
void MusicChannel_Update(void);
void MusicChannel_Draw(void);
void State_DefaultDrawMain(void);
void MusicChannel_Load(void);
void MusicChannel_PostVBlank(void);
void StationProgram_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void StationProgram_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
void _ZN12UiButtonBaseD1Ev(void);
void _ZN12UiButtonBaseD0Ev(void);
void _ZN12UiButtonBase4DrawEv(void);
void _ZN12UiButtonBase6UpdateEv(void);
void _ZN12UiButtonBase7VFunc10Ev(void);
void _ZThn48_N12UiButtonBaseD1Ev(void);
void _ZThn48_N12UiButtonBaseD0Ev(void);
void _ZN11UiTouchBaseD1Ev(void);
void _ZN11UiTouchBaseD0Ev(void);
#pragma explicit_zero_data on
u32 data_021816f0[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_MusicChannel[] = {
    (void *)MusicChannel_Dtor, (void *)MusicChannel_DeletingDtor, (void *)MusicChannel_Update,
    (void *)MusicChannel_Draw, (void *)State_DefaultDrawMain, (void *)MusicChannel_Load,
    (void *)MusicChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev,
};
char s_Txt_MusicChannel_Update_FR[] = "La musique c'est\nfantastique !\n\x05\nLa musique me donne la p\xc3" "che !\n";
char s_Txt_MusicChannel_Update_DE[] = "Musik ist wunderbar!\n\x05\nMusik baut mich auf!\n";
char s_Txt_MusicChannel_Update_IT[] = "La musica \xc1 fantastica!\n\x05\nMi d\xbc la carica!\n";
char s_Txt_MusicChannel_Update_ES[] = "\xd4La m\xcesica es maravillosa!\n\x05\n\xd4La m\xcesica me hace vibrar!\n";
char s_Txt_MusicChannel_Update_EN[] = "Music is wonderful!!\n\x05\nMusic pumps me up!\n";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
