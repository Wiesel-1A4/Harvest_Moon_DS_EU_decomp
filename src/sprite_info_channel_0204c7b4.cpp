#include "game/GameData.h"
#include "game/UiScreen.h"

extern "C" {
int GameCounter_Get(int id);
void SpriteInfoChannel_SelectSprite(SpriteInfoChannel *self, int index);
extern char s_Txt_SpriteInfoChannel_Update_1[];
extern char s_Txt_SpriteInfoChannel_Update_0[];

extern char vtbl_SpriteInfoChannel[];
extern GameData *g_GameData;
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_FR[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_1_FR[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_DE[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_1_DE[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_IT[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_1_IT[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_ES[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_1_ES[];
extern const char s_Txt_SpriteInfoChannel_SetRankSlot_EN[];
void SpriteInfoChannel_ShowText(SpriteInfoChannel *self, int index);
void SpriteInfoChannel_CollectFlags(SpriteInfoChannel *self);
void SpriteInfoChannel_ShowTextAnim(SpriteInfoChannel *self, int value, int index);
void SpriteInfoChannel_SetTextSlot(SpriteInfoChannel *self, int a0, int index);
void SpriteInfoChannel_SetRankSlot(SpriteInfoChannel *self, int a0, int which);
void SpriteInfoChannel_SetNameSlot(SpriteInfoChannel *self, int a0, int id);
BOOL SpriteInfoChannel_IsSpriteBack(SpriteInfoChannel *self, int index);
int SpriteInfoChannel_PickReturned(SpriteInfoChannel *self);
int SpriteInfoChannel_PickMissing(SpriteInfoChannel *self);
BOOL _Z12GetEventFlagj(int flag);
void GameCounter_Set(int id, u8 value);
const char *_Z14Entity_GetNamei(int id);

// 0x0204c7b4
SpriteInfoChannel *SpriteInfoChannel_Construct(SpriteInfoChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x36, 3, 0);
    self->vtable = vtbl_SpriteInfoChannel;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    ConsObj_Construct(&self->res1E74);
    UI_BUTTON_CONSTRUCT(b1, self->button1E80, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    UI_BUTTON_CONSTRUCT(b2, self->button1EC0, (_ZTV13UiTouchButton + 0x8), (_ZTV13UiTouchButton + 0x24));
    ConsMsg_Init(&self->text1F5C);
    ConsMsg_LoadBlock(&self->text1F5C, 3, 2);
    SpriteInfoChannel_ShowText(self, 0);
    SpriteInfoChannel_CollectFlags(self);
    ConsObj_LoadSub(&self->res1E38, 0x17, 3, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x5000;
    self->obj1E44.pos.y = 0x5000;
    ConsObj_Load(&self->res1E74, 1, self->res1E38.NextTileSlot(), 6, 0);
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
    self->state = 10;
    return self;
}

// 0x0204ca28
SpriteInfoChannel *SpriteInfoChannel_Dtor(SpriteInfoChannel *self) {
    self->text1F5C.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0204ca90
SpriteInfoChannel *SpriteInfoChannel_DeletingDtor(SpriteInfoChannel *self) {
    self->text1F5C.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x0204cb00
BOOL SpriteInfoChannel_Update(SpriteInfoChannel *self, int arg) {
    if (Fade_IsActive(0)) {
        return FALSE;
    }
    self->button1E80.VCall3();
    if (self->button1E80.touch.state == 2) {
        SpriteInfoChannel_ShowTextAnim(self, 0, 1);
        self->state = 0;
    }
    self->button1EC0.VCall3();
    if (self->button1EC0.touch.state == 2) {
        SpriteInfoChannel_ShowTextAnim(self, 0, 2);
        self->state = 6;
    }
    if (StationProgram_Update(self, arg)) {
        return FALSE;
    }
    switch (self->state) {
    case 0: {
        if (self->count == 0) {
            SpriteInfoChannel_ShowTextAnim(self, 2, 3);
            self->state = 10;
            return FALSE;
        }
        int v = GameCounter_Get(3);
        if (v == 0xff) {
            v = SpriteInfoChannel_PickReturned(self);
            GameCounter_Set(3, v);
        }
        SpriteInfoChannel_SelectSprite(self, v);
        self->state++;
        return FALSE;
    }
    case 1:
        SpriteInfoChannel_SetNameSlot(self, 3, self->nameId);
        SpriteInfoChannel_SetTextSlot(self, 0, self->unk1F68 + 0x298);
        SpriteInfoChannel_SetRankSlot(self, 1, self->rank);
        SpriteInfoChannel_ShowTextAnim(self, 0, 4);
        self->state++;
        return FALSE;
    case 2:
        SpriteInfoChannel_SetTextSlot(self, 2, self->unk1F6C);
        SpriteInfoChannel_ShowTextAnim(self, 1, 5);
        self->state++;
        return FALSE;
    case 3:
        SpriteInfoChannel_SetTextSlot(self, 0, self->unk1F6C + 1);
        SpriteInfoChannel_SetTextSlot(self, 1, self->unk1F6C + 2);
        SpriteInfoChannel_SetTextSlot(self, 2, self->unk1F6C + 3);
        SpriteInfoChannel_ShowText(self, 6);
        self->state++;
        return FALSE;
    case 4:
        SpriteInfoChannel_SetTextSlot(self, 0, self->unk1F6C + 4);
        SpriteInfoChannel_SetTextSlot(self, 1, self->unk1F6C + 5);
        SpriteInfoChannel_SetTextSlot(self, 2, self->unk1F6C + 6);
        SpriteInfoChannel_ShowText(self, 7);
        self->state++;
        return FALSE;
    case 5:
        SpriteInfoChannel_ShowTextAnim(self, 0, 8);
        self->state = 10;
        return FALSE;
    case 6: {
        if (self->count == NUM_EVENT_ITEMS) {
            SpriteInfoChannel_ShowTextAnim(self, 1, 9);
            self->state = 10;
            return FALSE;
        }
        int v = GameCounter_Get(4);
        if (v == 0xff) {
            v = SpriteInfoChannel_PickMissing(self);
            GameCounter_Set(4, v);
        }
        SpriteInfoChannel_SelectSprite(self, v);
        self->state++;
        return FALSE;
    }
    case 7:
        SpriteInfoChannel_SetTextSlot(self, 0, self->unk1F68 + 0x298);
        SpriteInfoChannel_SetRankSlot(self, 1, self->rank);
        SpriteInfoChannel_ShowTextAnim(self, 0, 10);
        self->state++;
        return FALSE;
    case 8: {
        SpriteInfoChannel_SetTextSlot(self, 2, self->unk1F6E);
        SpriteInfoChannel_SetTextSlot(self, 3, self->unk1F6E + 1);
        const char *text;
        if (SpriteInfoChannel_IsSpriteBack(self, self->unk1F64)) {
            self->state++;
            text = s_Txt_SpriteInfoChannel_Update_0;
        } else {
            self->state = 10;
            text = s_Txt_SpriteInfoChannel_Update_1;
        }
        SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
        StateMachine_PostText(self->owner, text, 2, 1, 0);
        return FALSE;
    }
    case 9:
        SpriteInfoChannel_SetNameSlot(self, 0, self->nameId);
        SpriteInfoChannel_ShowTextAnim(self, 1, 0xb);
        self->state = 10;
        return FALSE;
    case 10:
        break;
    }
    return FALSE;
}

// 0x0204d048
void SpriteInfoChannel_Draw(SpriteInfoChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
    self->button1E80.VCall2();
    self->button1EC0.VCall2();
}

// 0x0204d08c
void SpriteInfoChannel_Load(SpriteInfoChannel *self) {
    StationProgram_Load(self);
}

// 0x0204d098
void SpriteInfoChannel_PostVBlank(SpriteInfoChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

// 0x0204d0a4
void SpriteInfoChannel_DailyUpdate(SpriteInfoChannel *self) {
    GameCounter_Set(3, 0xff);
    GameCounter_Set(4, 0xff);
}

// 0x0204d0c4
void SpriteInfoChannel_ShowText(SpriteInfoChannel *self, int index) {
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text1F5C, index), 2, 1, 0);
}

// 0x0204d148
void SpriteInfoChannel_ShowTextAnim(SpriteInfoChannel *self, int value, int index) {
    SpriteAnim_Play(self->obj1E44.unk14, value, 0);
    SpriteInfoChannel_ShowText(self, index);
}

// 0x0204d174
void SpriteInfoChannel_SetTextSlot(SpriteInfoChannel *self, int a0, int index) {
    TextSlot_Set(a0, ConsMsg_Get(&self->text1F5C, index));
}

// 0x0204d19c
void SpriteInfoChannel_SetRankSlot(SpriteInfoChannel *self, int a0, int which) {
    int lang = g_GameData->language;
    if (lang == 2) {
        TextSlot_Set(a0, which == 0 ? s_Txt_SpriteInfoChannel_SetRankSlot_FR : s_Txt_SpriteInfoChannel_SetRankSlot_1_FR);
    } else if (lang == 3) {
        TextSlot_Set(a0, which == 0 ? s_Txt_SpriteInfoChannel_SetRankSlot_DE : s_Txt_SpriteInfoChannel_SetRankSlot_1_DE);
    } else if (lang == 4) {
        TextSlot_Set(a0, which == 0 ? s_Txt_SpriteInfoChannel_SetRankSlot_IT : s_Txt_SpriteInfoChannel_SetRankSlot_1_IT);
    } else if (lang == 5) {
        TextSlot_Set(a0, which == 0 ? s_Txt_SpriteInfoChannel_SetRankSlot_ES : s_Txt_SpriteInfoChannel_SetRankSlot_1_ES);
    } else if (lang == 1) {
        TextSlot_Set(a0, which == 0 ? s_Txt_SpriteInfoChannel_SetRankSlot_IT : s_Txt_SpriteInfoChannel_SetRankSlot_EN);
    }
}

// 0x0204d28c
void SpriteInfoChannel_SetNameSlot(SpriteInfoChannel *self, int a0, int id) {
    TextSlot_Set(a0, _Z14Entity_GetNamei(id));
}

// 0x0204d2ac
BOOL SpriteInfoChannel_IsSpriteBack(SpriteInfoChannel *self, int index) {
    int flag = index + 0x3b;
    if (flag == 0x48) {
        flag = 0x9d;
    } else if (flag > 0x48) {
        flag--;
    }
    return _Z12GetEventFlagj(flag);
}

// 0x0204d2cc
void SpriteInfoChannel_CollectFlags(SpriteInfoChannel *self) {
    self->count = 0;
    for (int i = 0; i < NUM_EVENT_ITEMS; i++) {
        self->flags[i] = SpriteInfoChannel_IsSpriteBack(self, i);
        if (self->flags[i]) {
            self->count++;
        }
    }
}

// 0x0204d320
int SpriteInfoChannel_PickReturned(SpriteInfoChannel *self) {
    int n = Rand_UpTo(self->count - 1) + 1;
    int i;
    for (i = 0; i < NUM_EVENT_ITEMS; i++) {
        if (self->flags[i]) {
            if (--n == 0) {
                return i;
            }
        }
    }
    return i;
}

// 0x0204d36c
int SpriteInfoChannel_PickMissing(SpriteInfoChannel *self) {
    int free = NUM_EVENT_ITEMS - self->count;
    int n = Rand_UpTo(free - 1) + 1;
    int i;
    for (i = 0; i < NUM_EVENT_ITEMS; i++) {
        if (!self->flags[i]) {
            if (--n == 0) {
                return i;
            }
        }
    }
    return i;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void SpriteInfoChannel_Dtor(void);
void SpriteInfoChannel_DeletingDtor(void);
void SpriteInfoChannel_Update(void);
void SpriteInfoChannel_Draw(void);
void State_DefaultDrawMain(void);
void SpriteInfoChannel_Load(void);
void SpriteInfoChannel_PostVBlank(void);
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
u32 data_02181498[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_SpriteInfoChannel[] = {
    (void *)SpriteInfoChannel_Dtor, (void *)SpriteInfoChannel_DeletingDtor, (void *)SpriteInfoChannel_Update,
    (void *)SpriteInfoChannel_Draw, (void *)State_DefaultDrawMain, (void *)SpriteInfoChannel_Load,
    (void *)SpriteInfoChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor, NULL,
    NULL, (void *)_ZN12UiButtonBaseD1Ev, (void *)_ZN12UiButtonBaseD0Ev,
    (void *)_ZN12UiButtonBase4DrawEv, (void *)_ZN12UiButtonBase6UpdateEv, (void *)_ZN12UiButtonBase7VFunc10Ev,
    NULL, NULL, (void *)_ZThn48_N12UiButtonBaseD1Ev,
    (void *)_ZThn48_N12UiButtonBaseD0Ev, NULL, NULL,
    (void *)_ZN11UiTouchBaseD1Ev, (void *)_ZN11UiTouchBaseD0Ev,
};
char s_Txt_SpriteInfoChannel_Update_0[] = "\xff\"\n\xff#\n\x05";
char s_Txt_SpriteInfoChannel_Update_1[] = "\xff\"\n\xff#\n";
char s_Txt_SpriteInfoChannel_SetRankSlot_FR[] = "Chef";
char s_Txt_SpriteInfoChannel_SetRankSlot_1_FR[] = "Membre";
char s_Txt_SpriteInfoChannel_SetRankSlot_DE[] = "Anf\xd0hrer";
char s_Txt_SpriteInfoChannel_SetRankSlot_1_DE[] = "Mitglied";
char s_Txt_SpriteInfoChannel_SetRankSlot_IT[] = "Leader";
char s_Txt_SpriteInfoChannel_SetRankSlot_1_IT[] = "Membro";
char s_Txt_SpriteInfoChannel_SetRankSlot_ES[] = "L\xc5" "der";
char s_Txt_SpriteInfoChannel_SetRankSlot_1_ES[] = "Miembro";
char s_Txt_SpriteInfoChannel_SetRankSlot_EN[] = "Member";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
