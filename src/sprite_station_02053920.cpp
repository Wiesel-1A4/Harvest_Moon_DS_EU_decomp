// State 0x32 (SpriteStation): the Harvest Sprite Station, pause-menu tab 5. Nine channel buttons
// (event flag 0xAD + i enables button i) lead to the channels 0x34 + i (s_Txt_SpriteStation_Update_0), or to 0x33
// ("no broadcast") before 6:00 for buttons 0, 1, 6 and always for buttons 2, 3, 5, 8; and the
// constructor of state 0x33.

#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/MenuTab.h"
#include "game/UiScreenMsg.h"
#include "game/data_table.h"

/*
 * State 0x32 (ctor SpriteStation_Construct(self, owner), vtable vtbl_SpriteStation = {D1 SpriteStation_Dtor, D0
 * SpriteStation_DeletingDtor, Update SpriteStation_Update, Draw SpriteStation_Draw, State_DefaultDrawMain, SpriteStation_Load,
 * SpriteStation_PostVBlank, State defaults, MenuState_OnMessage}).
 */
struct SpriteStation : MenuTabState {
    StateMachine *sm;         /* 0x2584 */
    ConsObj res2588;      /* 0x2588: cons_obj entry 0x15 */
    UiButton buttons[9];      /* 0x2594: ctor SpriteStation_ConstructButton, dtor _ZN13UiTouchButtonD1Ev */
    u8 enabled[9];            /* 0x27D4: event flag 0xAD + i */
    u8 titlePending;          /* 0x27DD: title text still to be shown (a script was running) */
    u8 closing;               /* 0x27DE */
    u8 pad27DF;
    int screen;               /* 0x27E0: button + 1 */
    int next;                 /* 0x27E4: state of the button (s_Txt_SpriteStation_Update_0) */
    HeapArray<u8> textBuf;    /* 0x27E8: TextRenderer (ctor TextRenderer_Construct) */
    u8 unk27F4[0x24];
};

#define S32_ASSERT_OFFSET(field, off) \
    typedef char __check_Screen02053920_##field[((unsigned long)&((SpriteStation *)0)->field == (off)) ? 1 : -1]
S32_ASSERT_OFFSET(buttons, 0x2594);
S32_ASSERT_OFFSET(enabled, 0x27D4);
S32_ASSERT_OFFSET(textBuf, 0x27E8);

struct TextRenderer;

/* Update argument (see src/rucksack_02026db8.cpp). */
struct GameScene {
    u8 unk0[8];        /* 0x0000 */
    u8 runner[0xC84];  /* 0x0008: ScriptRunner */
};

/* Objects returned by FieldScene_GetPlayer(scene) and FieldScene_GetEntity(scene, 0) (player entity). */
struct FieldPlayerView {
    u8 unk0[0x645];
    u8 unk645;  /* 0x645 */
};

struct FieldEntityView {
    u8 unk0[0x3C];
    int unk3C;  /* 0x3C */
};

/* Button position in pixels. */
struct StationButtonPos {
    u8 x;
    u8 y;
};

extern "C" {
extern char g_SpriteMgr[];
void _ZN13UiTouchButtonD1Ev(void *self);
void ConsObj_Free(ConsObj *self);
void MenuTabState_Draw(MenuTabState *self);
void MenuTabState_Load(MenuTabState *self);
void MenuTabState_PostVBlank(MenuTabState *self, void *scene);
void SpriteMgr_Add(void *a0, int a1, int a2, UiPos *pos, int a4);
void __cxa_vec_cleanup(void *arr, u32 n, u32 size, void (*dtor)(void *));

extern const u8 s_Txt_SpriteStation_Update_0[];  /* state of each button */
extern const u8 s_SpriteStationButtonPos[][2];  /* button positions (x, y in pixels) */
extern char vtbl_HeapArrayU8[];
extern char vtbl_ConsObj[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV12UiButtonBase[];
extern char _ZTV11UiTouchBase[];
extern char vtbl_StateMsg[];
extern char _ZTV13UiTouchButton[];
extern char _ZTV13UiTouchButton[];
extern u32 g_VramFreeOffset;
extern char vtbl_StationOffAir[];
extern char vtbl_SpriteStation[];
extern char s_Txt_SpriteStation_Construct_FR[];
extern char s_Txt_SpriteStation_Construct_DE[];
extern char s_Txt_SpriteStation_Construct_IT[];
extern char s_Txt_SpriteStation_Construct_ES[];
extern char s_Txt_SpriteStation_Construct_EN[];
extern char s_Txt_SpriteStation_Construct_1_EN[];
extern char s_Txt_SpriteStation_Update_1[];
extern char s_Txt_StationOffAir_Construct_0[];
extern char vtbl_ClockVar[];
extern GameData *g_GameData;
extern char g_SpriteMgr[];
int MenuTabState_Update(MenuTabState *self, GameScene *scene);
void TextRenderer_Construct(TextRenderer *self, int main);
void TextRenderer_SetArea1Chr(TextRenderer *self, u16 chr);
UiButton *SpriteStation_ConstructButton(UiButton *self);
BOOL _Z12GetEventFlagj(u32 flag);
void Fade_Start(int a0, int a1, int a2);
void Sound_PlaySeq(int se, int a1);
FieldPlayerView *FieldScene_GetPlayer(GameScene *scene);
FieldEntityView *FieldScene_GetEntity(GameScene *scene, int which);
BOOL ScriptRunner_IsRunning(void *runner);
void *__cxa_vec_ctor(void *arr, u32 n, u32 size, UiButton *(*ctor)(UiButton *), void (*dtor)(void *));

// 0x02053920
SpriteStation *SpriteStation_Construct(SpriteStation *self, StateMachine *owner) {
    MenuTabState_Construct(self, owner, 0x32, 1);
    self->vtable = vtbl_SpriteStation;
    ConsObj_Construct(&self->res2588);
    __cxa_vec_ctor(self->buttons, 9, sizeof(UiButton), SpriteStation_ConstructButton, _ZN13UiTouchButtonD1Ev);
    TextRenderer_Construct((TextRenderer *)&self->textBuf, 0);
    self->sm = owner;
    if (!g_MenuTabState_Construct_0) {
        if (g_GameData->language == 2) {
            StateMachine_PostText(owner, s_Txt_SpriteStation_Construct_FR, 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(owner, s_Txt_SpriteStation_Construct_DE, 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(owner, s_Txt_SpriteStation_Construct_IT, 0, 0, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(owner, s_Txt_SpriteStation_Construct_ES, 0, 0, 0);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(owner, s_Txt_SpriteStation_Construct_EN, 0, 0, 0);
        } else {
            StateMachine_PostText(owner, s_Txt_SpriteStation_Construct_1_EN, 0, 0, 0);
        }
    }
    TextRenderer_SetArea1Chr((TextRenderer *)&self->textBuf, g_VramFreeOffset >> 5);
    ConsObj_Load(&self->res2588, 0x15, self->tabCells.NextTileSlot(), 4, 0);
    for (int i = 0; i < 9; i++) {
        self->enabled[i] = _Z12GetEventFlagj(0xad + i);
        /* cell 2 * i (+1 when enabled); the button address as a byte offset (the ROM keeps the
           array base and an i * 0x40 induction variable apart) */
        CellSprite_LoadCells((UiDrawable *)((u8 *)self->buttons + i * 0x40), &self->res2588, i * 2 + self->enabled[i]);
        self->buttons[i].pos.x = s_SpriteStationButtonPos[i][0] << 8;
        self->buttons[i].pos.y = s_SpriteStationButtonPos[i][1] << 8;
        self->buttons[i].touch.x = -0x10;
        self->buttons[i].touch.y = -0xc;
        self->buttons[i].touch.w = 0x20;
        self->buttons[i].touch.h = 0x18;
    }
    self->closing = 0;
    self->titlePending = 0;
    if (owner->prevState >= 0x32 && owner->prevState < 0x41) {
        Fade_Start(2, 1, 0);
    } else {
        Fade_Start(1, 1, 0);
    }
    return self;
}

// 0x02053d58
UiButton *SpriteStation_ConstructButton(UiButton *self) {
    UI_BUTTON_CONSTRUCT(p, *self, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    return self;
}

/* Inline destructor body. */
static inline void Screen02053920_Destroy(SpriteStation *self) {
    HeapArrayU8_Destroy(&self->textBuf);
    __cxa_vec_cleanup(self->buttons, 9, sizeof(UiButton), _ZN13UiTouchButtonD1Ev);
    self->res2588.Destroy();
    MenuTabState_DtorBody(self);
}

// 0x02053dc0
SpriteStation *SpriteStation_Dtor(SpriteStation *self) {
    Screen02053920_Destroy(self);
    return self;
}

// 0x02053e54
SpriteStation *SpriteStation_DeletingDtor(SpriteStation *self) {
    Screen02053920_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x02053ef0
int SpriteStation_Update(SpriteStation *self, GameScene *scene) {
    if (MenuTabState_Update(self, scene)) {
        return 1;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    if (ScriptRunner_IsRunning(scene->runner)) {
        self->titlePending = 1;
    } else if (self->titlePending) {
        if (g_GameData->language == 2) {
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Construct_FR, 0, 0, 0);
        } else if (g_GameData->language == 3) {
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Construct_DE, 0, 0, 0);
        } else if (g_GameData->language == 4) {
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Construct_IT, 0, 0, 0);
        } else if (g_GameData->language == 5) {
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Construct_ES, 0, 0, 0);
        } else if (g_GameData->language == 1) {
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Construct_EN, 0, 0, 0);
        } else {
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Construct_1_EN, 0, 0, 0);
        }
        self->titlePending = 0;
    }
    if (FieldScene_GetPlayer(scene)->unk645 != 0 && FieldScene_GetPlayer(scene)->unk645 != 1) {
        return 0;
    }
    if (FieldScene_GetEntity(scene, 0)->unk3C == 0x43 || FieldScene_GetEntity(scene, 0)->unk3C == 0x20 ||
        FieldScene_GetEntity(scene, 0)->unk3C == 0x1d || FieldScene_GetEntity(scene, 0)->unk3C == 0x2b) {
        return 0;
    }
    for (int i = 0; i < 9; i++) {
        self->buttons[i].VCall3();
        if (self->enabled[i] && self->buttons[i].touch.state == 1) {
            Sound_PlaySeq(0x6d, 2);
            self->closing = 1;
            self->next = s_Txt_SpriteStation_Update_0[i];
            self->screen = i + 1;
            GameClockObj clock;
            int hour = clock->GetTime() / 1500 % 24;
            if ((hour < 6 && (i == 0 || i == 1 || i == 6)) || i == 2 || i == 3 || i == 5 || i == 8) {
                self->next = 0x33;
            }
            StateMachine_PostText(self->sm, s_Txt_SpriteStation_Update_1, 0, 0, 0);
            Fade_Start(7, 1, 0);
            return 1;
        }
    }
    return 0;
}

/* Draws a sprite with the OBJ renderer g_SpriteMgr. */
static inline void DrawSprite(UiDrawable *obj) {
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &obj->pos, 0);
}

// 0x020543e0
void SpriteStation_Draw(SpriteStation *self) {
    MenuTabState_Draw(self);
    for (int i = 0; i < 9; i++) {
        DrawSprite(&self->buttons[i]);
    }
}

// 0x02054430
void SpriteStation_Load(SpriteStation *self) {
    MenuTabState_Load(self);
}

// 0x0205443c
void SpriteStation_PostVBlank(SpriteStation *self, void *scene) {
    if (Fade_IsActive(0)) {
        return;
    }
    if (self->closing) {
        ScreenStateArg next(4, ScreenArg(self->screen));
        StateMachine_ChangeState(self->owner, self->next, (StateArg *)&next, 0);
        return;
    }
    MenuTabState_PostVBlank(self, scene);
}

// 0x020544d8
StationProgram *StationOffAir_Construct(StationProgram *self, StateMachine *owner, int screen) {
    StationProgram_Construct(self, owner, 0x33, screen, 0);
    self->vtable = vtbl_StationOffAir;
    StateMachine_PostText(owner, s_Txt_StationOffAir_Construct_0, 2, 1, 1);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void StationOffAir_Dtor(void);
void StationOffAir_DeletingDtor(void);
void StationProgram_Update(void);
void StationProgram_Draw(void);
void State_DefaultDrawMain(void);
void StationProgram_Load(void);
void StationProgram_PostVBlank(void);
void StationProgram_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void StationProgram_OnMessage(void);
void SpriteStation_Dtor(void);
void SpriteStation_DeletingDtor(void);
void SpriteStation_Update(void);
void SpriteStation_Draw(void);
void SpriteStation_Load(void);
void SpriteStation_PostVBlank(void);
void State_DefaultOnNewDay(void);
void MenuState_OnMessage(void);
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
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
extern const char s_Txt_SpriteStation_Update_0[] = "456789:;<";
/* {x, y} in pixels of the nine buttons. */
extern const StationButtonPos s_SpriteStationButtonPos[] = {
    {  80,  88 },
    { 144,  88 },
    { 208,  88 },
    {  80, 128 },
    { 144, 128 },
    { 208, 128 },
    {  80, 168 },
    { 144, 168 },
    { 208, 168 },
    {   0,   0 },
};
extern const MenuTemplates s_MenuTemplates_0214d54c = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 6 }, { 5 }, { 2 }, { 4 }, { 3 } } };
u32 data_021826e0[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_StationOffAir[] = {
    (void *)StationOffAir_Dtor, (void *)StationOffAir_DeletingDtor, (void *)StationProgram_Update,
    (void *)StationProgram_Draw, (void *)State_DefaultDrawMain, (void *)StationProgram_Load,
    (void *)StationProgram_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL,
};
void *vtbl_SpriteStation[] = {
    (void *)SpriteStation_Dtor, (void *)SpriteStation_DeletingDtor, (void *)SpriteStation_Update,
    (void *)SpriteStation_Draw, (void *)State_DefaultDrawMain, (void *)SpriteStation_Load,
    (void *)SpriteStation_PostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)MenuState_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsObj_Dtor,
    (void *)ConsObj_DeletingDtor, NULL, NULL,
    (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev, (void *)_ZN12UiButtonBase4DrawEv,
    (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev, NULL,
    NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev, (void *)_ZThn48_N12UiButtonBaseD0Ev,
    NULL, NULL, (void *)_ZN11UiTouchBaseD1Ev,
    (void *)_ZN11UiTouchBaseD0Ev, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};
char s_Txt_SpriteStation_Construct_FR[] = "TV Lutins de r\xc2" "colte";
char s_Txt_SpriteStation_Construct_DE[] = "Erntewichtel-Sender";
char s_Txt_SpriteStation_Construct_IT[] = "Stazione Folletto del raccolto";
char s_Txt_SpriteStation_Construct_ES[] = "Cadena Duende de la Cosecha";
char s_Txt_SpriteStation_Construct_EN[] = "Harvest Sprite Station";
char s_Txt_SpriteStation_Construct_1_EN[] = "\x83R\x83\x8d\x83{\x83" "b\x83N\x83\x8b\x83X\x83" "e\x81[\x83V\x83\x87\x83\x93";
char s_Txt_SpriteStation_Update_1[] = "";
char s_Txt_StationOffAir_Construct_0[] = "Pi------------------\n--------------------\n--------------------\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
