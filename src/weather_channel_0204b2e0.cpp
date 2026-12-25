#include "game/GameData.h"
#include "game/GameClock.h"
#include "game/UiScreen.h"
#include "game/WindowModeMsg.h"

/* Member at +0xC of the screen base classes (vtable vtbl_WindowModeMsg, dtor body 0x02022974). */
/* Member at +0xC of the screen base classes (vtable vtbl_WindowModeMsg, dtor body 0x02022974). */
struct BottomWindowHead {
    void *vtable;
    u8 unk4[8];
};

/* Parent class of StationProgram (vtable vtbl_FieldStateBase; dtor body 0x02003F7C of its own base). */
struct FieldStateBaseView {
    void *vtable;
    u8 unk4[8];
    BottomWindowHead unkC;
};

/* Screen with a clock greeting (0x0204B3C0). */
struct WeatherChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    ConsObj res1E74;  /* 0x1E74 */
    ButtonSpriteView obj1E80;  /* 0x1E80 */
    int state;            /* 0x1EB0 */
    ConsMsgObj unk1EB4;  /* 0x1EB4 */
};

UI_GD_ASSERT_OFFSET(WeatherChannel, state, 0x1EB0);

extern "C" {

extern const u8 s_WeatherChannel_Update_0;
extern char vtbl_BottomWindow[];
extern char vtbl_WindowModeMsg[];
extern char vtbl_FieldStateBase[];
extern const char *s_WeatherChannel_Update_1[];
extern char vtbl_WeatherChannel[];
extern GameData *g_GameData;
void State_Dtor(void *self);

void BottomWindow_DestroyMode(BottomWindow *self);
void WeatherChannel_ShowText(WeatherChannel *self, int index);
int Weather_GetTomorrow(void);

/* Destructor chain of the field-state base without its screen members (inlined into D1 / D0). */
static inline void FieldStateBase_DestroyInline(FieldStateBaseView *self) {
    self->vtable = vtbl_FieldStateBase;
    BottomWindow_ChangeMode((BottomWindow *)&self->unkC, 0, WindowNoneMsg());
    self->unkC.vtable = vtbl_BottomWindow;
    BottomWindow_DestroyMode((BottomWindow *)&self->unkC);
    State_Dtor(self);
}

/* D1 */
// 0x0204b2e0
FieldStateBaseView *CookResult_Dtor(FieldStateBaseView *self) {
    FieldStateBase_DestroyInline(self);
    return self;
}

/* D0 */
// 0x0204b34c
FieldStateBaseView *CookResult_DeletingDtor(FieldStateBaseView *self) {
    FieldStateBase_DestroyInline(self);
    _ZdlPv(self);
    return self;
}
// 0x0204b3c0
WeatherChannel *WeatherChannel_Construct(WeatherChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x34, 1, 0);
    self->vtable = vtbl_WeatherChannel;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    ConsObj_Construct(&self->res1E74);
    UiButtonSprite_Construct2(&self->obj1E80);
    ConsMsg_Init(&self->unk1EB4);
    ConsMsg_LoadBlock(&self->unk1EB4, 3, 0);
    ConsObj_LoadSub(&self->res1E38, 0x17, 6, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x2800;
    self->obj1E44.pos.y = 0x5000;
    ConsObj_Load(&self->res1E74, 0x18, self->res1E38.NextTileSlot(), 6, 0);
    CellSprite_LoadCells(&self->obj1E80, &self->res1E74, 0);
    self->obj1E80.pos.x = 0x9400;
    self->obj1E80.pos.y = 0x4c00;
    self->obj1E80.pos.flagsE &= ~1;
    self->state = 0;
    return self;
}

// 0x0204b514
WeatherChannel *WeatherChannel_Dtor(WeatherChannel *self) {
    self->unk1EB4.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0204b57c
WeatherChannel *WeatherChannel_DeletingDtor(WeatherChannel *self) {
    self->unk1EB4.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x0204b5ec
BOOL WeatherChannel_Update(WeatherChannel *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return FALSE;
    }
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    switch (self->state) {
    case 0: {
        GameClockObj clock;
        int hour = clock->GetTime() / 1500 % 24;
        const char *text;
        if (hour < 12) {
            text = s_WeatherChannel_Update_1[g_GameData->language * 3 - 3];
        } else if (hour < 19) {
            text = s_WeatherChannel_Update_1[g_GameData->language * 3 - 2];
        } else {
            text = s_WeatherChannel_Update_1[g_GameData->language * 3 - 1];
        }
        TextSlot_Set(0, text);
        WeatherChannel_ShowText(self, 0);
        self->state++;
        return FALSE;
    }
    case 1: {
        int n = Weather_GetTomorrow();
        SpriteAnim_Play(self->obj1E80.unk14, n, 0);
        self->obj1E80.pos.flagsE |= 1;
        TextSlot_Set(0, ConsMsg_Get(&self->unk1EB4, n + 2));
        WeatherChannel_ShowText(self, 1);
        self->state++;
        return FALSE;
    }
    case 2: {
        GameClockObj clock1;
        u32 season = clock1->GetTime() / 1080000 % 4;
        GameClockObj clock2;
        if (clock2->GetDay() == 29) {
            season = (season + 1) % 4;
        }
        int base = Rand_UpTo(4);
        int index;
        switch (Weather_GetTomorrow()) {
        case 0:
            index = base + (season * 5 + 7);
            break;
        case 1:
        case 2:
            index = base + (season * 5 + 0x1b);
            break;
        case 3:
        case 4:
            index = (((int)season >> 1) * 3 + 0x2f) + Rand_UpTo(2);
            break;
        }
        SpriteAnim_Play(self->obj1E44.unk14, s_WeatherChannel_Update_0, 0);
        WeatherChannel_ShowText(self, index);
        self->state++;
        return FALSE;
    }
    }
    return FALSE;
}

// 0x0204b8e4
void WeatherChannel_Draw(WeatherChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
    self->obj1E80.VCall2();
}

// 0x0204b918
void WeatherChannel_Load(WeatherChannel *self) {
    StationProgram_Load(self);
}

// 0x0204b924
void WeatherChannel_PostVBlank(WeatherChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

extern char vtbl_StateMsg[];

// 0x0204b930
void WeatherChannel_ShowText(WeatherChannel *self, int index) {
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->unk1EB4, index), 2, 1, 0);
}

}  // extern "C"
