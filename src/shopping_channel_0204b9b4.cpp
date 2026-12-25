#include "game/GameClock.h"
#include "game/UiScreen.h"
#include "game/data_table.h"

/* Screen 0x0204B9B4 (vtable vtbl_ShoppingChannel). */
struct ShoppingChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    ConsObj res1E74;  /* 0x1E74 */
    ButtonSpriteView obj1E80;  /* 0x1E80 */
    ConsObj res1EB0;  /* 0x1EB0 */
    ButtonSpriteView obj1EBC;  /* 0x1EBC */
    IconSpriteView obj1EEC;  /* 0x1EEC */
    UiDrawable *shown;    /* 0x1F08: &obj1EBC or &obj1EEC */
    int state;            /* 0x1F0C */
    int text1;            /* 0x1F10 */
    int text2;            /* 0x1F14 */
    int choice;           /* 0x1F18: 0x18 = none */
    ConsMsgObj unk1F1C;  /* 0x1F1C */
};

UI_GD_ASSERT_OFFSET(ShoppingChannel, unk1F1C, 0x1F1C);

extern "C" {

extern const u8 s_ShoppingProductTextIds[];
extern char vtbl_ShoppingChannel[];
void ShoppingChannel_PickProduct(ShoppingChannel *self);
void ShoppingChannel_ShowText(ShoppingChannel *self, int index);
BOOL Building_GetOwnedBit(int id);
int Building_GetHouseLevel(void);
int GameCounter_Get(int id);
void GameCounter_Set(int id, u8 value);
void GameCounter_Decrement(int id);

static inline void SetChoiceRes(ShoppingChannel *self, int a1, int x, int y) {
    ConsObj_Load(&self->res1EB0, a1, self->res1E74.NextTileSlot(), 7, 0);
    CellSprite_LoadCells(&self->obj1EBC, &self->res1EB0, 0);
    self->obj1EBC.pos.x = x;
    self->obj1EBC.pos.y = y;
    self->shown = &self->obj1EBC;
}

static inline void SetChoiceObj(ShoppingChannel *self, int a1) {
    Icon_LoadGraphic(&self->obj1EEC, a1, 0, self->res1E74.NextTileSlot(), 7, 0);
    self->shown = &self->obj1EEC;
}


}  // extern "C"
/*
 * Member constructors seen as returning their object (+1 result-copy pcode each, scheduling.md
 * [SH2]): they move the 100-pcode block split before the obj1E80.pos.y store, as in the ROM [MID].
 */
namespace shview {
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
extern "C" ConsMsgObj *ConsMsg_Init(ConsMsgObj *msg);
}
extern "C" {
// 0x0204b9b4
ShoppingChannel *ShoppingChannel_Construct(ShoppingChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x35, 2, 0);
    self->vtable = vtbl_ShoppingChannel;
    shview::ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    shview::ConsObj_Construct(&self->res1E74);
    UiButtonSprite_Construct2(&self->obj1E80);
    shview::ConsObj_Construct(&self->res1EB0);
    UiButtonSprite_Construct2(&self->obj1EBC);
    UiIconSprite_Construct(&self->obj1EEC);
    shview::ConsMsg_Init(&self->unk1F1C);
    ConsMsg_LoadBlock(&self->unk1F1C, 3, 1);
    ConsObj_LoadSub(&self->res1E38, 0x17, 2, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x2800;
    self->obj1E44.pos.y = 0x5000;
    ShoppingChannel_PickProduct(self);
    ConsObj_Load(&self->res1E74, 0x19, self->res1E38.NextTileSlot(), 6, 0);
    CellSprite_LoadCells(&self->obj1E80, &self->res1E74, 0);
    self->obj1E80.pos.x = 0x9800;
    self->obj1E80.pos.y = 0x9000;
    self->obj1E80.pos.unkC = 3;
    self->obj1EEC.pos.x = 0xb800;
    self->obj1EEC.pos.y = 0x9000;
    self->obj1EEC.pos.unkC = 3;
    UiPos_SetVisible(&self->obj1EEC.pos, 0);
    self->obj1EBC.pos.unkC = 3;
    UiPos_SetShown(&self->obj1EBC.pos, 0);
    switch (self->choice) {
    case 0:
        SetChoiceRes(self, 0x1a, 0xac00, 0x8000);
        break;
    case 1:
        SetChoiceRes(self, 0x1b, 0xac00, 0x8000);
        break;
    case 2:
        SetChoiceRes(self, 0x1c, 0xa800, 0x8000);
        break;
    case 5:
        SetChoiceRes(self, 0x1d, 0xb000, 0x7000);
        break;
    case 7:
        SetChoiceRes(self, 0x1f, 0xa800, 0x6800);
        break;
    case 8:
        SetChoiceRes(self, 0x1e, 0xa800, 0x7000);
        break;
    case 9:
        SetChoiceRes(self, 0x20, 0x9800, 0x5000);
        break;
    case 10:
        SetChoiceObj(self, 0xc5);
        break;
    case 11:
        SetChoiceObj(self, 0xc2);
        break;
    case 12:
        SetChoiceObj(self, 0xc3);
        break;
    case 13:
        SetChoiceObj(self, 0xc6);
        break;
    case 14:
        SetChoiceObj(self, 0xc4);
        break;
    case 15:
        SetChoiceRes(self, 0x21, 0xa000, 0x7800);
        break;
    default:
        CellSprite_LoadCells(&self->obj1EBC, &self->res1E74, 1);
        self->obj1EBC.pos.x = 0x9800;
        self->obj1EBC.pos.y = 0x9000;
        self->shown = &self->obj1EBC;
        break;
    }
    self->state = 0;
    return self;
}

// 0x0204c0f4
ShoppingChannel *ShoppingChannel_Dtor(ShoppingChannel *self) {
    self->unk1F1C.Destroy();
    self->res1EB0.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0204c174
ShoppingChannel *ShoppingChannel_DeletingDtor(ShoppingChannel *self) {
    self->unk1F1C.Destroy();
    self->res1EB0.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x0204c1fc
BOOL ShoppingChannel_Update(ShoppingChannel *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return FALSE;
    }
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    switch (self->state) {
    case 0:
        SpriteAnim_Play(self->obj1E44.unk14, 0, 0);
        ShoppingChannel_ShowText(self, self->text1);
        self->state++;
        return FALSE;
    case 1:
        if (self->choice != 0x18) {
            GameCounter_Set(0, self->choice);
        }
        if (self->shown == &self->obj1EEC) {
            UiPos_SetVisible(&self->obj1EEC.pos, 1);
        } else {
            UiPos_SetShown(&self->obj1EBC.pos, 1);
        }
        SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
        ShoppingChannel_ShowText(self, self->text2);
        self->state++;
        return FALSE;
    }
    return FALSE;
}

// 0x0204c30c
void ShoppingChannel_Draw(ShoppingChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
    self->shown->VCall2();
    self->obj1E80.VCall2();
}

// 0x0204c354
void ShoppingChannel_Load(ShoppingChannel *self) {
    StationProgram_Load(self);
}

// 0x0204c360
void ShoppingChannel_PostVBlank(ShoppingChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

// 0x0204c36c
void ShoppingChannel_PickProduct(ShoppingChannel *self) {
    int v = GameCounter_Get(1);
    self->text1 = 0;
    self->text2 = v % 12 + 1;
    self->choice = 0x18;
    if (GameCounter_Get(2)) {
        return;
    }
    int n = Building_GetHouseLevel();
    if (n < 0) {
        return;
    }
    int m4 = v & 3;
    int m2 = v & 1;
    int m5 = v % 5;
    do {
        switch (n) {
        case 0: {
            int tries = 0;
            int start = m4;
            do {
                switch (start) {
                case 0:
                    if (!Building_GetOwnedBit(0)) {
                        self->choice = 0;
                        break;
                    }
                case 1:
                    if (!Building_GetOwnedBit(1)) {
                        self->choice = 1;
                        break;
                    }
                case 2:
                    if (!Building_GetOwnedBit(2)) {
                        self->choice = 2;
                        break;
                    }
                case 3:
                    if (!Building_GetOwnedBit(5)) {
                        self->choice = 5;
                    } else {
                        start = 0;
                        tries++;
                    }
                    break;
                }
            } while (self->choice == 0x18 && tries < 2);
            break;
        }
        case 1: {
            int start = m2;
            int tries = 0;
            do {
                switch (start) {
                case 0:
                    if (!Building_GetOwnedBit(7)) {
                        self->choice = 7;
                        goto found;
                    }
                case 1:
                    if (!Building_GetOwnedBit(8)) {
                        self->choice = 8;
                        goto found;
                    }
                    start = 0;
                    tries++;
                    break;
                }
            } while (self->choice == 0x18 && tries < 2);
            if (!Building_GetOwnedBit(9)) {
                self->choice = 9;
                break;
            }
            start = m5;
            tries = 0;
            do {
                switch (start) {
                case 0:
                    if (!Building_GetOwnedBit(0xa)) {
                        self->choice = 0xa;
                        break;
                    }
                case 1:
                    if (!Building_GetOwnedBit(0xb)) {
                        self->choice = 0xb;
                        break;
                    }
                case 2:
                    if (!Building_GetOwnedBit(0xc)) {
                        self->choice = 0xc;
                        break;
                    }
                case 3:
                    if (!Building_GetOwnedBit(0xd)) {
                        self->choice = 0xd;
                        break;
                    }
                case 4:
                    if (!Building_GetOwnedBit(0xe)) {
                        self->choice = 0xe;
                    } else {
                        start = 0;
                        tries++;
                    }
                    break;
                }
            } while (self->choice == 0x18 && tries < 2);
            break;
        }
        case 2:
            if (!Building_GetOwnedBit(0xf)) {
                self->choice = 0xf;
            }
            break;
        }
    found:
        if (self->choice != 0x18) {
            self->text1 = 0xd;
            self->text2 = s_ShoppingProductTextIds[self->choice];
            return;
        }
    } while (--n >= 0);
}

// 0x0204c6ac
void ShoppingChannel_DailyUpdate(ShoppingChannel *self) {
    GameClockObj clock;
    if (clock->GetTime() / 36000 % 7 == 0) {
        int v = GameCounter_Get(1) + 1;
        if (v >= 60) {
            v = 0;
        }
        GameCounter_Set(1, v);
    }
    GameCounter_Decrement(2);
}

// 0x0204c730
void ShoppingChannel_ShowText(ShoppingChannel *self, int index) {
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->unk1F1C, index), 2, 1, 0);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void ShoppingChannel_Dtor(void);
void ShoppingChannel_DeletingDtor(void);
void ShoppingChannel_Update(void);
void ShoppingChannel_Draw(void);
void State_DefaultDrawMain(void);
void ShoppingChannel_Load(void);
void ShoppingChannel_PostVBlank(void);
void StationProgram_OnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void StationProgram_OnMessage(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void ConsMsg_Dtor(void);
void ConsMsg_DeletingDtor(void);
void ConsObj_Dtor(void);
void ConsObj_DeletingDtor(void);
#pragma explicit_zero_data on
/* Text index of each product of the shopping channel. */
extern const U8Table<16> s_ShoppingProductTextIds = { {
    14, 15, 16,  0,  0, 17,  0, 19, 18, 20, 21, 22, 23, 24, 25, 26,
} };
void *data_0218140c[] = {
    (void *)0xffff0000, (void *)0x2, NULL,
    (void *)0x4, NULL, NULL,
    (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL, NULL, NULL,
};
void *vtbl_ShoppingChannel[] = {
    (void *)ShoppingChannel_Dtor, (void *)ShoppingChannel_DeletingDtor, (void *)ShoppingChannel_Update,
    (void *)ShoppingChannel_Draw, (void *)State_DefaultDrawMain, (void *)ShoppingChannel_Load,
    (void *)ShoppingChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
