#include "game/StateMachine.h"

extern "C" {

extern void *vtbl_StateMachine[];
extern void *vtbl_HeapArrayU8[];
void StateMachine_CreateState(StateMachine *self, int id, StateArg *arg, int arg4);
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4);
void StateMachine_DestroyState(StateMachine *self);
void StateMachine_RestoreFieldDisplay(StateMachine *self);
void State_Dtor(State *self);
void MapAreaView_Construct(void *p, StateMachine *sm, StateArg *arg, int arg4);
void BackgroundState_Construct(void *p, StateMachine *sm, StateArg *arg);
void BirthdayState_Construct(void *p, StateMachine *sm);
void BlankScreen_Construct(void *p, StateMachine *sm, int);
void ReadingList_Construct(void *p, StateMachine *sm, int id);
void CalendarState_Construct(void *p, StateMachine *sm);
void BuildPlacement_Construct(void *p, StateMachine *sm);
void TalkState_Construct(void *p, StateMachine *sm, int id, int, StateArg *arg);
void DvdList_Construct(void *p, StateMachine *sm);
void Diary_Construct(void *p, StateMachine *sm);
int State_GetReturnState(int);
void NameEntry_Construct(void *p, StateMachine *sm, int id, int, int);
void _ZN11StoreMenu61C1EP12StateMachinei(void *p, StateMachine *sm, int id);
void HSprite_GiveScreenInit(void *p, StateMachine *sm, int, int id);
void _ZN7RkMenu2C1EP12StateMachine(void *p, StateMachine *sm);
void _ZN12CreditsStateC1EP12StateMachine(void *p, StateMachine *sm);
void PhoneMenu_Construct(void *p, StateMachine *sm);
void WholeMap_Construct(void *p, StateMachine *sm);
void BuildingListMenu_Construct(void *p, StateMachine *sm, int id);
void CardListMenu_Construct(void *p, StateMachine *sm, int id, int);
void FlagListMenu_Construct(void *p, StateMachine *sm, int id);
void ChildRecordMenu_Construct(void *p, StateMachine *sm, int id);
void SpriteListMenu_Construct(void *p, StateMachine *sm, int id);
void RecipeListMenu_ConstructAlt(void *p, StateMachine *sm, int id, int);
void _ZN12RecipeScreenC1EP12StateMachinei(void *p, StateMachine *sm, int id);
void AnimalListMenu_Construct(void *p, StateMachine *sm, int id, int);
void AnimalRecordMenu_Construct(void *p, StateMachine *sm, int id);
void FishListMenu_Construct(void *p, StateMachine *sm, int id);
void FarmAssetsMenu_Construct(void *p, StateMachine *sm);
void BalanceSheetMenu_Construct(void *p, StateMachine *sm, int id);
void BalanceGraphMenu_Construct(void *p, StateMachine *sm, int id);
void BalanceTotalsMenu_Construct(void *p, StateMachine *sm, int id);
void MineStatsMenu_Construct(void *p, StateMachine *sm, int id);
void MineItemsMenu_Construct(void *p, StateMachine *sm, int id);
void MineLevelsMenu_Construct(void *p, StateMachine *sm, int id);
void PetListMenu_Construct(void *p, StateMachine *sm, int id);
void PlayerRecordMenu_Construct(void *p, StateMachine *sm, int id);
void ShipmentListMenu_Construct(void *p, StateMachine *sm, int id);
void ItemRecordMenu_Construct(void *p, StateMachine *sm, int id);
void SpouseRecordMenu_Construct(void *p, StateMachine *sm, int id);
void DishListMenu_Construct(void *p, StateMachine *sm, int id, int);
void CookRecipe_Construct(void *p, StateMachine *sm, int id);
void _ZN14ItemPickScreenC1EP12StateMachine(void *p, StateMachine *sm);
void RecipeIngredientMenu_Construct(void *p, StateMachine *sm);
void UtensilMenu_Construct(void *p, StateMachine *sm, int id);
void CookConfirm_Construct(void *p, StateMachine *sm, int id);
void CookResult_Construct(void *p, StateMachine *sm, int id);
void WeatherChannel_Construct(void *p, StateMachine *sm);
void ShoppingChannel_Construct(void *p, StateMachine *sm);
void SpriteInfoChannel_Construct(void *p, StateMachine *sm);
void FarmKingChannel_Construct(void *p, StateMachine *sm);
void MusicChannel_Construct(void *p, StateMachine *sm);
void MusicPlayer_Construct(void *p, StateMachine *sm);
void ValleyNews_Construct(void *p, StateMachine *sm);
void _ZN10DramaStateC1EP12StateMachine(void *p, StateMachine *sm);
void TutorialChannel_Construct(void *p, StateMachine *sm);
void AnimalTutorialMenu_Construct(void *p, StateMachine *sm);
void FarmTutorialMenu_Construct(void *p, StateMachine *sm);
void QuizChannel_Construct(void *p, StateMachine *sm);
void ScriptedProgram_Construct(void *p, StateMachine *sm, int);
void SpriteStation_Construct(void *p, StateMachine *sm);
void StationOffAir_Construct(void *p, StateMachine *sm, int);
void CardTable_Construct(void *p, StateMachine *sm, int, int);
void ContestEntry_Construct(void *p, StateMachine *sm, int, int);
void HSprite_TeamScreenInit(void *p, StateMachine *sm, int);
void HSprite_RulesScreenInit(void *p, StateMachine *sm);
void HSprite_DaysScreenInit(void *p, StateMachine *sm, int, int);
void SpriteMapScreen_Init(void *p, StateMachine *sm, int, int);
void _ZN11ShopState48C1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN10SellMenu60C1EP12StateMachine(void *p, StateMachine *sm);
void Shop4D_Construct(void *p, StateMachine *sm, int);
void _ZN11ShopState45C1EP12StateMachine(void *p, StateMachine *sm);
void _ZN11ShopState46C1EP12StateMachine(void *p, StateMachine *sm);
void _ZN11ShopState47C1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN11ShopState44C1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN11ShopState4AC1EP12StateMachinei(void *p, StateMachine *sm, int);
void MedalShop_Construct(void *p, StateMachine *sm);
void _ZN11ShopState4BC1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN11ShopState42C1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN11ShopState4EC1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN11ShopState49C1EP12StateMachinei(void *p, StateMachine *sm, int);
void _ZN11ShopState43C1EP12StateMachinei(void *p, StateMachine *sm, int);
void ConsoleStateA_Construct(void *p, StateMachine *sm, StateArg *arg);
void ConsoleStateB_Construct(void *p, StateMachine *sm, StateArg *arg);
void ConsoleStateC_Construct(void *p, StateMachine *sm, StateArg *arg);
void ConsoleStateD_Construct(void *p, StateMachine *sm, StateArg *arg);
void Fade_Start(int, int, int);
void *_Znam(u32 size);
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void FieldScene_RestoreDisplay(int);

#define STATE_BUFFER_SIZE 0xD544

/* StateMachine constructor */
// 0x02001fe4
StateMachine *StateMachine_Construct(StateMachine *self, int param) {
    StateArg arg;
    self->vtable = vtbl_StateMachine;
    self->nextState = 0;
    self->prevState = 0;
    self->arg.unk0 = 0;
    self->unk24 = param;
    *(void **)&self->buf = vtbl_HeapArrayU8;
    self->buf.count = STATE_BUFFER_SIZE;
    self->buf.data = NULL;
    self->buf.data = (u8 *)_Znam(STATE_BUFFER_SIZE);
    arg.unk0 = 0;
    StateMachine_CreateState(self, 0, &arg, param);
    self->unk28 = 0;
    self->unkC = 0;
    return self;
}

/* HeapArray<u8> D1 */
// 0x02002068
HeapArray<u8> *HeapArrayU8_Dtor(HeapArray<u8> *self) {
    *(void **)self = vtbl_HeapArrayU8;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    return self;
}

/* HeapArray<u8>: data == NULL */
// 0x020020a8
BOOL HeapArrayU8_Offset(const HeapArray<u8> *self) {
    return self->data == NULL;
}

/* empty base-class destructor */
// 0x020020bc
void Base_EmptyDtor(void *self) {
}

/* StateMachine D1 */
// 0x020020c0
StateMachine *StateMachine_Dtor(StateMachine *self) {
    self->vtable = vtbl_StateMachine;
    StateMachine_DestroyState(self);
    *(void **)&self->buf = vtbl_HeapArrayU8;
    if (!self->buf.Offset()) {
        _ZdaPv(self->buf.data);
        self->buf.count = 0;
    }
    return self;
}

/* StateMachine D0 */
// 0x02002114
StateMachine *StateMachine_DeletingDtor(StateMachine *self) {
    self->vtable = vtbl_StateMachine;
    StateMachine_DestroyState(self);
    *(void **)&self->buf = vtbl_HeapArrayU8;
    if (!self->buf.Offset()) {
        _ZdaPv(self->buf.data);
        self->buf.count = 0;
    }
    _ZdlPv(self);
    return self;
}

// 0x02002170
int StateMachine_Update(StateMachine *self, int a) {
    return ((State *)&self->buf.At(0))->vfunc08(a);
}

/* State::vfunc08 */
// 0x0200219c
int State_DefaultUpdate(State *self, int a) {
    return 0;
}

// 0x020021a4
void StateMachine_DrawSub(StateMachine *self, int a) {
    ((State *)&self->buf.At(0))->vfunc0C(a);
    if (self->changing) {
        self->changing = FALSE;
    }
}

/* State::vfunc0C */
// 0x020021e8
void State_DefaultDrawSub(State *self, int a) {
}

// 0x020021ec
void StateMachine_DrawMain(StateMachine *self, int a) {
    ((State *)&self->buf.At(0))->vfunc10(a);
    if (self->changing) {
        self->changing = FALSE;
    }
}

/* State::vfunc10 */
// 0x02002230
void State_DefaultDrawMain(State *self, int a) {
}

// 0x02002234
void StateMachine_VBlank(StateMachine *self) {
    ((State *)&self->buf.At(0))->vfunc14();
}

/* State::vfunc14 */
// 0x02002258
void State_DefaultVBlank(State *self) {
}

/* Applies a requested state change, otherwise forwards to the state. */
// 0x0200225c
void StateMachine_PostVBlank(StateMachine *self, int a) {
    if (self->nextState != 0) {
        StateMachine_ChangeState(self, self->nextState, &self->arg, 0);
        self->nextState = 0;
        return;
    }
    ((State *)&self->buf.At(0))->vfunc18(a);
}

/* State::vfunc18 */
// 0x020022b4
void State_DefaultPostVBlank(State *self, int a) {
}

// 0x020022b8
void StateMachine_OnNewDay(StateMachine *self, int a) {
    ((State *)&self->buf.At(0))->vfunc1C(a);
}

/* State::vfunc1C */
// 0x020022e4
void State_DefaultOnNewDay(State *self, int a) {
}

/* Message 0xC requests a state change; 0xE..0x16 are dropped while changing. */
// 0x020022e8
int StateMachine_Message(StateMachine *self, StateMsg *msg) {
    switch (msg->type) {
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
        if (self->changing) {
            return 0;
        }
        break;
    case 0xc:
        self->nextState = msg->arg.value;
        return 0;
    }
    return ((State *)&self->buf.At(0))->OnMessage(msg);
}

/* State::OnMessage */
// 0x02002378
int State_DefaultOnMessage(State *self, StateMsg *msg) {
    return -1;
}

/* Replaces the current state by a new state `id`; returns the old state's id. */
// 0x02002380
int StateMachine_ChangeState(StateMachine *self, int id, StateArg *arg, int arg4) {
    self->changing = TRUE;
    self->prevState = ((State *)&self->buf.At(0))->id;
    StateMachine_DestroyState(self);
    if (self->unk28) {
        StateMachine_RestoreFieldDisplay(self);
        Fade_Start(1, 1, 1);
    }
    StateMachine_CreateState(self, id, arg, arg4);
    return self->prevState;
}

/* Constructs state `id` in the state buffer. */
// 0x02002400
void StateMachine_CreateState(StateMachine *self, int id, StateArg *arg, int arg4) {
    void *p;
    switch (id) {
    case 0x1:
        p = &self->buf.At(0);
        if (p != NULL) {
            Diary_Construct(p, self);
        }
        break;
    case 0x2:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN7RkMenu2C1EP12StateMachine(p, self);
        }
        break;
    case 0x3:
        p = &self->buf.At(0);
        if (p != NULL) {
            WholeMap_Construct(p, self);
        }
        break;
    case 0x4:
        p = &self->buf.At(0);
        if (p != NULL) {
            MapAreaView_Construct(p, self, arg, arg4);
        }
        break;
    case 0x5:
        p = &self->buf.At(0);
        if (p != NULL) {
            FarmAssetsMenu_Construct(p, self);
        }
        break;
    case 0x6:
        p = &self->buf.At(0);
        if (p != NULL) {
            BalanceGraphMenu_Construct(p, self, id);
        }
        break;
    case 0x7:
        p = &self->buf.At(0);
        if (p != NULL) {
            BalanceTotalsMenu_Construct(p, self, id);
        }
        break;
    case 0x8:
        p = &self->buf.At(0);
        if (p != NULL) {
            BalanceSheetMenu_Construct(p, self, id);
        }
        break;
    case 0x9:
        p = &self->buf.At(0);
        if (p != NULL) {
            PlayerRecordMenu_Construct(p, self, id);
        }
        break;
    case 0xa:
        p = &self->buf.At(0);
        if (p != NULL) {
            SpouseRecordMenu_Construct(p, self, id);
        }
        break;
    case 0xb:
        p = &self->buf.At(0);
        if (p != NULL) {
            ChildRecordMenu_Construct(p, self, id);
        }
        break;
    case 0xc:
        p = &self->buf.At(0);
        if (p != NULL) {
            PetListMenu_Construct(p, self, id);
        }
        break;
    case 0xd:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalListMenu_Construct(p, self, id, 3);
        }
        break;
    case 0xe:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalListMenu_Construct(p, self, id, 4);
        }
        break;
    case 0xf:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalListMenu_Construct(p, self, id, 1);
        }
        break;
    case 0x10:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalListMenu_Construct(p, self, id, 2);
        }
        break;
    case 0x11:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalRecordMenu_Construct(p, self, id);
        }
        break;
    case 0x12:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalRecordMenu_Construct(p, self, id);
        }
        break;
    case 0x13:
        p = &self->buf.At(0);
        if (p != NULL) {
            SpriteListMenu_Construct(p, self, id);
        }
        break;
    case 0x14:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeListMenu_ConstructAlt(p, self, id, 0);
        }
        break;
    case 0x15:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeListMenu_ConstructAlt(p, self, id, 1);
        }
        break;
    case 0x16:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeListMenu_ConstructAlt(p, self, id, 2);
        }
        break;
    case 0x17:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeListMenu_ConstructAlt(p, self, id, 3);
        }
        break;
    case 0x18:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeListMenu_ConstructAlt(p, self, id, 4);
        }
        break;
    case 0x19:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeListMenu_ConstructAlt(p, self, id, 5);
        }
        break;
    case 0x1a:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN12RecipeScreenC1EP12StateMachinei(p, self, id);
        }
        break;
    case 0x1b:
        p = &self->buf.At(0);
        if (p != NULL) {
            BuildingListMenu_Construct(p, self, id);
        }
        break;
    case 0x1c:
        p = &self->buf.At(0);
        if (p != NULL) {
            ShipmentListMenu_Construct(p, self, id);
        }
        break;
    case 0x1d:
        p = &self->buf.At(0);
        if (p != NULL) {
            ItemRecordMenu_Construct(p, self, id);
        }
        break;
    case 0x1f:
        p = &self->buf.At(0);
        if (p != NULL) {
            FishListMenu_Construct(p, self, id);
        }
        break;
    case 0x20:
        p = &self->buf.At(0);
        if (p != NULL) {
            MineItemsMenu_Construct(p, self, id);
        }
        break;
    case 0x21:
        p = &self->buf.At(0);
        if (p != NULL) {
            MineStatsMenu_Construct(p, self, id);
        }
        break;
    case 0x22:
        p = &self->buf.At(0);
        if (p != NULL) {
            MineLevelsMenu_Construct(p, self, id);
        }
        break;
    case 0x23:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardListMenu_Construct(p, self, id, 0);
        }
        break;
    case 0x24:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardListMenu_Construct(p, self, id, 1);
        }
        break;
    case 0x25:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardListMenu_Construct(p, self, id, 2);
        }
        break;
    case 0x26:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardListMenu_Construct(p, self, id, 3);
        }
        break;
    case 0x27:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardListMenu_Construct(p, self, id, 4);
        }
        break;
    case 0x28:
        p = &self->buf.At(0);
        if (p != NULL) {
            FlagListMenu_Construct(p, self, id);
        }
        break;
    case 0x74:
        p = &self->buf.At(0);
        if (p != NULL) {
            DishListMenu_Construct(p, self, id, 0);
        }
        break;
    case 0x75:
        p = &self->buf.At(0);
        if (p != NULL) {
            DishListMenu_Construct(p, self, id, 1);
        }
        break;
    case 0x76:
        p = &self->buf.At(0);
        if (p != NULL) {
            DishListMenu_Construct(p, self, id, 2);
        }
        break;
    case 0x77:
        p = &self->buf.At(0);
        if (p != NULL) {
            DishListMenu_Construct(p, self, id, 3);
        }
        break;
    case 0x78:
        p = &self->buf.At(0);
        if (p != NULL) {
            DishListMenu_Construct(p, self, id, 4);
        }
        break;
    case 0x79:
        p = &self->buf.At(0);
        if (p != NULL) {
            DishListMenu_Construct(p, self, id, 5);
        }
        break;
    case 0x7a:
        p = &self->buf.At(0);
        if (p != NULL) {
            CookRecipe_Construct(p, self, id);
        }
        break;
    case 0x7b:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN14ItemPickScreenC1EP12StateMachine(p, self);
        }
        break;
    case 0x7c:
        p = &self->buf.At(0);
        if (p != NULL) {
            RecipeIngredientMenu_Construct(p, self);
        }
        break;
    case 0x7d:
        p = &self->buf.At(0);
        if (p != NULL) {
            UtensilMenu_Construct(p, self, id);
        }
        break;
    case 0x7e:
        p = &self->buf.At(0);
        if (p != NULL) {
            CookConfirm_Construct(p, self, id);
        }
        break;
    case 0x7f:
        p = &self->buf.At(0);
        if (p != NULL) {
            CookResult_Construct(p, self, id);
        }
        break;
    case 0x2b:
        p = &self->buf.At(0);
        if (p != NULL) {
            TalkState_Construct(p, self, id, 0, arg);
        }
        break;
    case 0x2c:
        p = &self->buf.At(0);
        if (p != NULL) {
            BlankScreen_Construct(p, self, 1);
        }
        break;
    case 0x2d:
        p = &self->buf.At(0);
        if (p != NULL) {
            BlankScreen_Construct(p, self, 0);
        }
        break;
    case 0x2e:
        p = &self->buf.At(0);
        if (p != NULL) {
            ConsoleStateA_Construct(p, self, arg);
        }
        break;
    case 0x2f:
        p = &self->buf.At(0);
        if (p != NULL) {
            ConsoleStateC_Construct(p, self, arg);
        }
        break;
    case 0x30:
        p = &self->buf.At(0);
        if (p != NULL) {
            ConsoleStateB_Construct(p, self, arg);
        }
        break;
    case 0x31:
        p = &self->buf.At(0);
        if (p != NULL) {
            ConsoleStateD_Construct(p, self, arg);
        }
        break;
    case 0x32:
        p = &self->buf.At(0);
        if (p != NULL) {
            SpriteStation_Construct(p, self);
        }
        break;
    case 0x33:
        p = &self->buf.At(0);
        if (p != NULL) {
            StateArgSub sub = arg->sub;
            StationOffAir_Construct(p, self, sub.unk0);
        }
        break;
    case 0x34:
        p = &self->buf.At(0);
        if (p != NULL) {
            WeatherChannel_Construct(p, self);
        }
        break;
    case 0x35:
        p = &self->buf.At(0);
        if (p != NULL) {
            ShoppingChannel_Construct(p, self);
        }
        break;
    case 0x36:
        p = &self->buf.At(0);
        if (p != NULL) {
            SpriteInfoChannel_Construct(p, self);
        }
        break;
    case 0x37:
        p = &self->buf.At(0);
        if (p != NULL) {
            FarmKingChannel_Construct(p, self);
        }
        break;
    case 0x38:
        p = &self->buf.At(0);
        if (p != NULL) {
            MusicChannel_Construct(p, self);
        }
        break;
    case 0x39:
        p = &self->buf.At(0);
        if (p != NULL) {
            ValleyNews_Construct(p, self);
        }
        break;
    case 0x3a:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN10DramaStateC1EP12StateMachine(p, self);
        }
        break;
    case 0x3b:
        p = &self->buf.At(0);
        if (p != NULL) {
            TutorialChannel_Construct(p, self);
        }
        break;
    case 0x3c:
        p = &self->buf.At(0);
        if (p != NULL) {
            QuizChannel_Construct(p, self);
        }
        break;
    case 0x3d:
        p = &self->buf.At(0);
        if (p != NULL) {
            MusicPlayer_Construct(p, self);
        }
        break;
    case 0x3e:
        p = &self->buf.At(0);
        if (p != NULL) {
            FarmTutorialMenu_Construct(p, self);
        }
        break;
    case 0x3f:
        p = &self->buf.At(0);
        if (p != NULL) {
            AnimalTutorialMenu_Construct(p, self);
        }
        break;
    case 0x40:
        p = &self->buf.At(0);
        if (p != NULL) {
            StateArgSub sub = arg->sub;
            ScriptedProgram_Construct(p, self, sub.unk0);
        }
        break;
    case 0x41:
        p = &self->buf.At(0);
        if (p != NULL) {
            PhoneMenu_Construct(p, self);
        }
        break;
    case 0x42:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState42C1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x43:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState43C1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x44:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState44C1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x45:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState45C1EP12StateMachine(p, self);
        }
        break;
    case 0x46:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState46C1EP12StateMachine(p, self);
        }
        break;
    case 0x47:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState47C1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x48:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState48C1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x49:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState49C1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x4a:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState4AC1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x4b:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState4BC1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x4c:
        p = &self->buf.At(0);
        if (p != NULL) {
            MedalShop_Construct(p, self);
        }
        break;
    case 0x4d:
        p = &self->buf.At(0);
        if (p != NULL) {
            Shop4D_Construct(p, self, self->prevState);
        }
        break;
    case 0x4e:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11ShopState4EC1EP12StateMachinei(p, self, self->prevState);
        }
        break;
    case 0x4f:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_TeamScreenInit(p, self, self->unk24);
        }
        break;
    case 0x50:
        p = &self->buf.At(0);
        if (p != NULL) {
            SpriteMapScreen_Init(p, self, self->unk24, arg->sub.unk0);
        }
        break;
    case 0x51:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_DaysScreenInit(p, self, self->unk24, arg->sub.unk0);
        }
        break;
    case 0x52:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_RulesScreenInit(p, self);
        }
        break;
    case 0x54:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x54);
        }
        break;
    case 0x55:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x55);
        }
        break;
    case 0x56:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x56);
        }
        break;
    case 0x57:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x57);
        }
        break;
    case 0x58:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x58);
        }
        break;
    case 0x59:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x59);
        }
        break;
    case 0x5a:
        p = &self->buf.At(0);
        if (p != NULL) {
            HSprite_GiveScreenInit(p, self, self->unk24, 0x5a);
        }
        break;
    case 0x67:
        p = &self->buf.At(0);
        if (p != NULL) {
            BuildPlacement_Construct(p, self);
        }
        break;
    case 0x68:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardTable_Construct(p, self, State_GetReturnState(self->prevState), 0);
        }
        break;
    case 0x69:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardTable_Construct(p, self, State_GetReturnState(self->prevState), 1);
        }
        break;
    case 0x6a:
        p = &self->buf.At(0);
        if (p != NULL) {
            CardTable_Construct(p, self, State_GetReturnState(self->prevState), 2);
        }
        break;
    case 0x6b:
        p = &self->buf.At(0);
        if (p != NULL) {
            BackgroundState_Construct(p, self, arg);
        }
        break;
    case 0x5b:
        p = &self->buf.At(0);
        if (p != NULL) {
            ContestEntry_Construct(p, self, self->prevState, 1);
        }
        break;
    case 0x5c:
        p = &self->buf.At(0);
        if (p != NULL) {
            ContestEntry_Construct(p, self, self->prevState, 2);
        }
        break;
    case 0x5d:
        p = &self->buf.At(0);
        if (p != NULL) {
            ContestEntry_Construct(p, self, self->prevState, 3);
        }
        break;
    case 0x5e:
        p = &self->buf.At(0);
        if (p != NULL) {
            ContestEntry_Construct(p, self, self->prevState, 4);
        }
        break;
    case 0x5f:
        p = &self->buf.At(0);
        if (p != NULL) {
            NameEntry_Construct(p, self, 0x5f, self->prevState, arg->sub.unk0);
        }
        break;
    case 0x60:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11StoreMenu61C1EP12StateMachinei(p, self, 0x60);
        }
        break;
    case 0x61:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11StoreMenu61C1EP12StateMachinei(p, self, 0x61);
        }
        break;
    case 0x62:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11StoreMenu61C1EP12StateMachinei(p, self, 0x62);
        }
        break;
    case 0x63:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11StoreMenu61C1EP12StateMachinei(p, self, 0x63);
        }
        break;
    case 0x64:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN11StoreMenu61C1EP12StateMachinei(p, self, 0x64);
        }
        break;
    case 0x65:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN10SellMenu60C1EP12StateMachine(p, self);
        }
        break;
    case 0x66:
        p = &self->buf.At(0);
        if (p != NULL) {
            _ZN12CreditsStateC1EP12StateMachine(p, self);
        }
        break;
    case 0x6c:
        p = &self->buf.At(0);
        if (p != NULL) {
            CalendarState_Construct(p, self);
        }
        break;
    case 0x6d:
        p = &self->buf.At(0);
        if (p != NULL) {
            BirthdayState_Construct(p, self);
        }
        break;
    case 0x6e:
    case 0x6f:
    case 0x70:
    case 0x72:
    case 0x73:
        p = &self->buf.At(0);
        if (p != NULL) {
            ReadingList_Construct(p, self, id);
        }
        break;
    case 0x71:
        p = &self->buf.At(0);
        if (p != NULL) {
            DvdList_Construct(p, self);
        }
        break;
    default:
        new (&self->buf.At(0)) DefaultState(self);
        break;
    }
}

/* Destroys the current state in place. */
// 0x02003f1c
void StateMachine_DestroyState(StateMachine *self) {
    ((State *)&self->buf.At(0))->~State();
}

// 0x02003f40
void StateMachine_RestoreFieldDisplay(StateMachine *self) {
    if (self->unk28) {
        FieldScene_RestoreDisplay(self->unk24);
        self->unk28 = 0;
    }
}

/* State D0 */
// 0x02003f68
State *State_DeletingDtor(State *self) {
    _ZdlPv(self);
    return self;
}

/* State destructor body */
// 0x02003f7c
void State_Dtor(State *self) {
}

// 0x02003f80
u8 *HeapArrayU8_Begin(HeapArray<u8> *self) {
    return self->data;
}

// 0x02003f88
const u8 *HeapArrayU8_BeginConst(const HeapArray<u8> *self) {
    return self->data;
}

// 0x02003f90
u8 *HeapArrayU8_End(HeapArray<u8> *self) {
    return self->data + self->count;
}

// 0x02003fa0
const u8 *HeapArrayU8_EndConst(const HeapArray<u8> *self) {
    return self->data + self->count;
}

// 0x02003fb0
u8 *HeapArrayU8_At(HeapArray<u8> *self, int i) {
    return &self->data[i];
}

/* D0 of the class with vtable 0x02174868 */
// 0x02003fbc
void *Vt02174868_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

/* D1 of the class with vtable 0x02174868 */
// 0x02003fd0
void *Vt02174868_Dtor(void *self) {
    return self;
}

/* HeapArray<u8> D0 */
// 0x02003fd4
HeapArray<u8> *HeapArrayU8_DeletingDtor(HeapArray<u8> *self) {
    *(void **)self = vtbl_HeapArrayU8;
    if (!self->Offset()) {
        _ZdaPv(self->data);
        self->count = 0;
    }
    _ZdlPv(self);
    return self;
}

// 0x0200401c
const u8 *HeapArrayU8_AtConst(const HeapArray<u8> *self, int i) {
    return &self->data[i];
}

// 0x02004028
int HeapArrayU8_Size(const HeapArray<u8> *self) {
    return self->count;
}

/* DefaultState D1 */
// 0x02004030
State *DefaultState_Dtor(State *self) {
    State_Dtor(self);
    return self;
}

/* DefaultState D0 */
// 0x02004044
State *DefaultState_DeletingDtor(State *self) {
    State_Dtor(self);
    _ZdlPv(self);
    return self;
}

/* State::vfunc24 */
// 0x02004060
int State_DefaultVfunc24(State *self) {
    return 0;
}

/* State::vfunc20 */
// 0x02004068
int State_DefaultVfunc20(State *self) {
    return 0;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void DefaultState_Dtor(void);
void DefaultState_DeletingDtor(void);
void State_DefaultUpdate(void);
void State_DefaultDrawSub(void);
void State_DefaultDrawMain(void);
void State_DefaultVBlank(void);
void State_DefaultPostVBlank(void);
void State_DefaultOnNewDay(void);
void State_DefaultVfunc20(void);
void State_DefaultVfunc24(void);
void State_DefaultOnMessage(void);
void StateMachine_Dtor(void);
void StateMachine_DeletingDtor(void);
void State_DeletingDtor(void);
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
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
extern char s_Path_State_DefaultVfunc20_0[];
extern char s_Path_State_DefaultVfunc20_1[];
extern char s_Path_State_DefaultVfunc20_2[];
extern char s_Path_State_DefaultVfunc20_3[];
#pragma explicit_zero_data on
u32 data_02174748[] = {
    0xffff0000, 0x00000000, 0x00000006, 0x00000029, 0x00000017, 0x00000039, 0x00000037, 0x00000002,
    0x00000018, 0x00000002, 0x00000004, 0x000000da, 0x00000003, 0x00000014, 0x00000038, 0x00000003,
    0x00000000, 0x00000052, 0x00000003, 0x00000014,
};
void *s_TouchAnimalPathByLang[] = {
    (void *)s_Path_State_DefaultVfunc20_0, (void *)s_Path_State_DefaultVfunc20_1, (void *)s_Path_State_DefaultVfunc20_2,
    (void *)s_Path_State_DefaultVfunc20_3,
};
void *s_ConsoleGamePathByLang[] = {
    (void *)s_Path_State_DefaultVfunc20_0, (void *)s_Path_State_DefaultVfunc20_1, (void *)s_Path_State_DefaultVfunc20_2,
    (void *)s_Path_State_DefaultVfunc20_3,
};
u32 _ZTV12DefaultState[] = {
    0x00000000, 0x00000000,
};
void *data_021747c0[] = {
    (void *)DefaultState_Dtor, (void *)DefaultState_DeletingDtor, (void *)State_DefaultUpdate,
    (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain, (void *)State_DefaultVBlank,
    (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage, NULL,
    NULL,
};
void *vtbl_StateMachine[] = {
    (void *)StateMachine_Dtor, (void *)StateMachine_DeletingDtor,
};
u32 _ZTV5State[] = {
    0x00000000, 0x00000000,
};
void *vtbl_State[] = {
    NULL, (void *)State_DeletingDtor, (void *)State_DefaultUpdate,
    (void *)State_DefaultDrawSub, (void *)State_DefaultDrawMain, (void *)State_DefaultVBlank,
    (void *)State_DefaultPostVBlank, (void *)State_DefaultOnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)State_DefaultOnMessage,
};
u32 _ZTVN2vt11HeapArrayU8E[] = {
    0x00000000, 0x00000000,
};
void *vtbl_HeapArrayU8[] = {
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
    (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL,
};
char s_Path_State_DefaultVfunc20_0[] = "/console/touchanimal.bin";
char s_Path_State_DefaultVfunc20_1[] = "/console/touchanimals.bin";
char s_Path_State_DefaultVfunc20_2[] = "/console/touchanimalg.bin";
char s_Path_State_DefaultVfunc20_3[] = "/console/touchanimali.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
