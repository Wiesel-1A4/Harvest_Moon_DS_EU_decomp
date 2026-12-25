// Screen 0x3C (QuizChannel): the quiz show, one question per day (35 questions = flags 0xB..0x2D):
// picks one of the unset flags and offers it with a menu; the right answer sets the flag and gives an item.

#include "game/Containers.h"
#include "game/UiScreen.h"
#include "game/UiScreenMsg.h"
#include "game/data_table.h"

/* Screen 0x02052594 (vtable vtbl_QuizChannel). */
struct QuizChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    int state;            /* 0x1E74 */
    ConsMsgObj text1E78; /* 0x1E78 */
    u16 unk1E80;          /* 0x1E80: number of set flags (QuizChannel_CountAnswered) */
    u16 unk1E82;          /* 0x1E82: 0x23 - unk1E80 */
    u16 unk1E84;          /* 0x1E84: random unset flag index (QuizChannel_PickQuestion) */
    u16 unk1E86;          /* 0x1E86: s_QuizAnswers[unk1E84]: the right menu row */
    u8 flags[0x23];       /* 0x1E88: flag 0xB + i */
};

UI_GD_ASSERT_OFFSET(QuizChannel, flags, 0x1E88);

/* An Item as two halfwords (the ROM copies the high halfword first). */
struct ItemHalves {
    u16 lo;
    u16 hi;
};

extern "C" {

extern const Item s_QuizChannel_Update_0[];
extern const WindowMode3Data s_QuizChannel_ShowChoices_0;
extern const u8 s_QuizAnswers[];
extern char vtbl_QuizChannel[];
extern char s_Txt_QuizChannel_Construct_0[];
void QuizChannel_CountAnswered(QuizChannel *self);
int QuizChannel_PickQuestion(QuizChannel *self);
void QuizChannel_ShowText(QuizChannel *self, int index);
void QuizChannel_ShowChoices(QuizChannel *self, int index);
void QuizChannel_SetNumberSlot(QuizChannel *self, int slot, int n);
BOOL Item_IsNone(Item *item);
Item *Player_GetHeldItem(void);
void Player_SetHeldItem(Item *item);
BOOL GameFlag_Test(int id);
void GameFlag_Set(int id);
void GameFlag_Clear(int id);

// 0x02052594
QuizChannel *QuizChannel_Construct(QuizChannel *self, StateMachine *owner) {
    StationProgram_Construct(self, owner, 0x3c, 9, 0);
    self->vtable = vtbl_QuizChannel;
    ConsObj_Construct(&self->res1E38);
    UiButtonSprite_Construct2(&self->obj1E44);
    ConsMsg_Init(&self->text1E78);
    StateMachine_PostText(owner, s_Txt_QuizChannel_Construct_0, 0, 0, 0);
    ConsMsg_LoadBlock(&self->text1E78, 3, 6);
    ConsObj_LoadSub(&self->res1E38, 0x17, 7, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->obj1E44.pos.x = 0x5000;
    self->obj1E44.pos.y = 0x5000;
    QuizChannel_CountAnswered(self);
    self->unk1E84 = QuizChannel_PickQuestion(self);
    self->unk1E86 = s_QuizAnswers[self->unk1E84];
    self->state = 0;
    return self;
}

// 0x020526fc
QuizChannel *QuizChannel_Dtor(QuizChannel *self) {
    self->text1E78.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x0205274c
QuizChannel *QuizChannel_DeletingDtor(QuizChannel *self) {
    self->text1E78.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

// 0x020527a4
int QuizChannel_Update(QuizChannel *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return 0;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    switch (self->state) {
    case 0:
        QuizChannel_ShowText(self, 0);
        self->state++;
        return 0;
    case 1:
        if (GameFlag_Test(10)) {
            QuizChannel_ShowText(self, 1);
            self->state = 8;
        } else {
            SpriteAnim_Play(self->obj1E44.unk14, 2, 0);
            QuizChannel_ShowText(self, 2);
            self->state++;
        }
        return 0;
    case 2:
        GameFlag_Set(10);
        QuizChannel_ShowText(self, self->unk1E84 * 4 + 3);
        self->state++;
        return 0;
    case 3:
        QuizChannel_ShowChoices(self, self->unk1E84 * 4 + 3);
        self->state++;
        return 0;
    case 4:
        if (self->unk1E86 != StateMachine_Post(self->owner, 2)) {
            SpriteAnim_Play(self->obj1E44.unk14, 0, 0);
            QuizChannel_SetNumberSlot(self, 0, self->unk1E82);
            QuizChannel_ShowText(self, 0x8f);
            self->state = 8;
        } else {
            SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
            QuizChannel_ShowText(self, 0x90);
            self->state++;
        }
        return 0;
    case 5:
        if (self->unk1E82 > 1) {
            GameFlag_Set(self->unk1E84 + 0xb);
            SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
            QuizChannel_SetNumberSlot(self, 0, self->unk1E82 - 1);
            QuizChannel_ShowText(self, 0x94);
            self->state = 8;
        } else {
            for (int i = 0; i < 0x23; i++) {
                GameFlag_Clear(i + 0xb);
            }
            SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
            QuizChannel_ShowText(self, 0x91);
            self->state++;
        }
        return 0;
    case 6:
        if (!Item_IsNone(Player_GetHeldItem())) {
            SpriteAnim_Play(self->obj1E44.unk14, 2, 0);
            QuizChannel_ShowText(self, 0x92);
        } else {
            ItemHalves item;
            const ItemHalves &src = ((const ItemHalves *)s_QuizChannel_Update_0)[0x3d];
            item.hi = src.hi;
            item.lo = src.lo;
            Player_SetHeldItem((Item *)&item);
        }
        self->state++;
        return 0;
    case 7:
        SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
        QuizChannel_ShowText(self, 0x93);
        self->state = 8;
        return 0;
    case 8:
        break;
    }
    return 0;
}

// 0x02052b20
void QuizChannel_Draw(QuizChannel *self) {
    StationProgram_Draw(self);
    self->obj1E44.VCall2();
}

// 0x02052b44
void QuizChannel_Load(QuizChannel *self) {
    StationProgram_Load(self);
}

// 0x02052b50
void QuizChannel_PostVBlank(QuizChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

// 0x02052b5c
void QuizChannel_CountAnswered(QuizChannel *self) {
    self->unk1E80 = 0;
    for (int i = 0; i < 0x23; i++) {
        self->flags[i] = GameFlag_Test(i + 0xb);
        if (self->flags[i]) {
            self->unk1E80++;
        }
    }
    self->unk1E82 = 0x23 - self->unk1E80;
}

// 0x02052bb8
int QuizChannel_PickQuestion(QuizChannel *self) {
    int n = Rand_UpTo(self->unk1E82 - 1) + 1;
    int i;
    for (i = 0; i < 0x23; i++) {
        if (!self->flags[i]) {
            if (--n == 0) {
                return i;
            }
        }
    }
    return i;
}

// 0x02052c04
void QuizChannel_ShowText(QuizChannel *self, int index) {
    StateMachine_Post(self->owner, 8, (u32)ConsMsg_Get(&self->text1E78, index), 1, 1, 0);
}

// 0x02052c84
void QuizChannel_ShowChoices(QuizChannel *self, int index) {
    const char *text1 = ConsMsg_Get(&self->text1E78, index + 1);
    const char *text2 = ConsMsg_Get(&self->text1E78, index + 2);
    const char *text3 = ConsMsg_Get(&self->text1E78, index + 3);
    StateMachine_PostMenu(self->owner, s_QuizChannel_ShowChoices_0, text1, text2, text3);
}

/* Text variable `slot` = n as one or two full-width digits. */
// 0x02052d50
void QuizChannel_SetNumberSlot(QuizChannel *self, int slot, int n) {
    char buf[8];
    int tens = n / 10;
    n = n % 10;
    char *p = buf;
    if (tens > 0) {
        tens += 0x824f;
        *p++ = tens >> 8;
        *p++ = tens;
    }
    n += 0x824f;
    *p++ = n >> 8;
    *p++ = n;
    *p = 0;
    TextSlot_Set(slot, buf);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void QuizChannel_Dtor(void);
void QuizChannel_DeletingDtor(void);
void QuizChannel_Update(void);
void QuizChannel_Draw(void);
void State_DefaultDrawMain(void);
void QuizChannel_Load(void);
void QuizChannel_PostVBlank(void);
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
/* The menu templates of the screen (61 words, continuing through s_QuizChannel_ShowChoices_0), then Items
   (row 61 is read by QuizChannel_Update). */
extern const Item s_QuizChannel_Update_0[] = {
    { 0, 0, 0 },
    { 4, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 3, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 2, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 5, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 4, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
extern const u32 s_QuizChannel_ShowChoices_0[] = {
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000006, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x01000181,
};
/* Per quiz question (32): the right menu row (0..2). */
extern const U8Table<32> s_QuizAnswers = { {
    0, 2, 1, 0, 2, 2, 0, 2, 2, 0, 2, 2, 2, 2, 2, 0,
    0, 2, 0, 1, 2, 2, 0, 0, 1, 2, 2, 1, 1, 0, 0, 1,
} };
u32 data_02182518[] = {
    0xffff0000, 0x00000002, 0x00000000, 0x00000004, 0x00000000, 0x00000000,
};
void *vtbl_QuizChannel[] = {
    (void *)QuizChannel_Dtor, (void *)QuizChannel_DeletingDtor, (void *)QuizChannel_Update,
    (void *)QuizChannel_Draw, (void *)State_DefaultDrawMain, (void *)QuizChannel_Load,
    (void *)QuizChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
U8Table<20> s_Txt_QuizChannel_Construct_0 = { {
     0,  0,  0,  0,  4,  0,  0,  0,  2,  0,  0,  0, 55,  0,  0,  0,
    82,  0,  0,  0,
} };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
