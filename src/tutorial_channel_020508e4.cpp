#include "game/UiScreen.h"
#include "game/GameData.h"

/* Screen 0x020508E4: two buttons. */
struct TutorialChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    ConsObj res1E74;  /* 0x1E74 */
    UiButton button1E80;  /* 0x1E80 */
    UiButton button1EC0;  /* 0x1EC0 */
    int unk1F00;          /* 0x1F00 */
    u8 closeA;            /* 0x1F04 */
    u8 closeB;            /* 0x1F05 */
};

UI_GD_ASSERT_OFFSET(TutorialChannel, closeB, 0x1F05);


extern "C" {
extern char vtbl_TutorialChannel[];
extern GameData *g_GameData;
extern char *s_TutorialChannel_Construct_0[];

int Sound_PlaySeq(int bgm, int a1);
void Fade_Start(int a0, int a1, int a2);

// 0x020508e4
TutorialChannel *TutorialChannel_Construct(TutorialChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x3b, 8, 0);
    self->vtable = vtbl_TutorialChannel;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    ConsObj_Construct(&self->res1E74);
    UI_BUTTON_CONSTRUCT(b1, self->button1E80, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    /*
     * UI_BUTTON_CONSTRUCT written out: the message arguments are the touch state just zeroed by
     * InitBases (mwcc forwards the stored register, so the copy of the argument block reloads b4
     * with ldrsb and masks b5/b6 with `and #0xff` instead of folding the constant 0).
     */
    UiButton *b2 = &self->button1EC0;
    b2->InitBases();
    int z = b2->touch.state;
    *(void **)&self->button1EC0 = (_ZTV12UiButtonBase + 0x8);
    b2->touch.vtable = (_ZTV12UiButtonBase + 0x24);
    *(void **)&self->button1EC0 = (_ZTV13UiTouchButton + 0x8);
    b2->touch.vtable = (_ZTV13UiTouchButton + 0x24);
    StateMachine_Post(owner, 8, (u32)s_TutorialChannel_Construct_0[g_GameData->language - 1], z, z, z);
    ConsObj_LoadSub(&self->res1E38, 0x17, 0, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x2800;
    self->obj1E44.pos.y = 0x5000;
    ConsObj_Load(&self->res1E74, 3, self->res1E38.NextTileSlot(), 6, 0);
    CellSprite_LoadCells(&self->button1E80, &self->res1E74, 0);
    self->button1E80.pos.x = 0x1000;
    self->button1E80.pos.y = 0x8400;
    self->button1E80.touch.x = -0x10;
    self->button1E80.touch.y = -0xc;
    self->button1E80.touch.w = 0x20;
    self->button1E80.touch.h = 0x18;
    CellSprite_LoadCells(&self->button1EC0, &self->res1E74, 1);
    self->button1EC0.pos.x = 0x1000;
    self->button1EC0.pos.y = 0x9c00;
    self->button1EC0.touch.x = -0x10;
    self->button1EC0.touch.y = -0xc;
    self->button1EC0.touch.w = 0x20;
    self->button1EC0.touch.h = 0x18;
    self->unk1F00 = 0;
    self->closeA = 0;
    self->closeB = 0;
    return self;
}

// 0x02050bb8
TutorialChannel *TutorialChannel_Dtor(TutorialChannel *self) {
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x02050c04
TutorialChannel *TutorialChannel_DeletingDtor(TutorialChannel *self) {
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x02050c58
BOOL TutorialChannel_Update(TutorialChannel *self, int arg) {
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    self->button1E80.VCall3();
    if (self->button1E80.touch.state == 2) {
        Sound_PlaySeq(0x6d, 2);
        Fade_Start(7, 1, 0);
        self->closeA = 1;
        return FALSE;
    }
    self->button1EC0.VCall3();
    if (self->button1EC0.touch.state == 2) {
        Sound_PlaySeq(0x6d, 2);
        Fade_Start(7, 1, 0);
        self->closeB = 1;
        return FALSE;
    }
    StationProgram_Update(self, arg);
    return FALSE;
}

// 0x02050d2c
void TutorialChannel_Draw(TutorialChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
    self->button1E80.VCall2();
    self->button1EC0.VCall2();
}

// 0x02050d70
void TutorialChannel_Load(TutorialChannel *self) {
    StationProgram_Load(self);
}

// 0x02050d7c
void TutorialChannel_PostVBlank(TutorialChannel *self, int arg) {
    StateArg a;
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closeA) {
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x3e, &a, 0);
        return;
    }
    if (self->closeB) {
        a.unk0 = 0;
        StateMachine_ChangeState(self->owner, 0x3f, &a, 0);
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
void TutorialChannel_Dtor(void);
void TutorialChannel_DeletingDtor(void);
void TutorialChannel_Update(void);
void TutorialChannel_Draw(void);
void State_DefaultDrawMain(void);
void TutorialChannel_Load(void);
void TutorialChannel_PostVBlank(void);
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
extern char s_Txt_TutorialChannel_PostVBlank_0[];
extern char s_Txt_TutorialChannel_PostVBlank_1[];
extern char s_Txt_TutorialChannel_PostVBlank_2[];
extern char s_Txt_TutorialChannel_PostVBlank_3[];
extern char s_Txt_TutorialChannel_PostVBlank_4[];
extern char s_Txt_TutorialChannel_PostVBlank_5[];
extern char s_Txt_TutorialChannel_PostVBlank_6[];
extern char s_Txt_TutorialChannel_PostVBlank_7[];
extern char s_Txt_TutorialChannel_PostVBlank_8[];
#pragma explicit_zero_data on
u32 data_02181d48[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004,
};
void *s_TutorialChannel_Construct_0[] = {
    (void *)s_Txt_TutorialChannel_PostVBlank_1, (void *)s_Txt_TutorialChannel_PostVBlank_2, (void *)s_Txt_TutorialChannel_PostVBlank_0,
    (void *)s_Txt_TutorialChannel_PostVBlank_1, (void *)s_Txt_TutorialChannel_PostVBlank_3, (void *)s_Txt_TutorialChannel_PostVBlank_4,
    (void *)s_Txt_TutorialChannel_PostVBlank_5, (void *)s_Txt_TutorialChannel_PostVBlank_6, (void *)s_Txt_TutorialChannel_PostVBlank_7,
    (void *)s_Txt_TutorialChannel_PostVBlank_8, NULL, NULL,
};
void *vtbl_TutorialChannel[] = {
    (void *)TutorialChannel_Dtor, (void *)TutorialChannel_DeletingDtor, (void *)TutorialChannel_Update,
    (void *)TutorialChannel_Draw, (void *)State_DefaultDrawMain, (void *)TutorialChannel_Load,
    (void *)TutorialChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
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
char s_Txt_TutorialChannel_PostVBlank_0[] = "Lernkurs";
char s_Txt_TutorialChannel_PostVBlank_1[] = "Tutorial";
char s_Txt_TutorialChannel_PostVBlank_2[] = "Tutoriel";
char s_Txt_TutorialChannel_PostVBlank_3[] = "Lecci\xcan pr\xbd" "ctica";
char s_Txt_TutorialChannel_PostVBlank_4[] = "See you next time!";
char s_Txt_TutorialChannel_PostVBlank_5[] = "A la prochaine fois !";
char s_Txt_TutorialChannel_PostVBlank_6[] = "Bis zum n\xbf" "chsten Mal!";
char s_Txt_TutorialChannel_PostVBlank_7[] = "Alla prossima!";
char s_Txt_TutorialChannel_PostVBlank_8[] = "\xd4Nos vemos!";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
