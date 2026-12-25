#include "game/GameClock.h"
#include "game/GameData.h"
#include "game/UiScreen.h"
#include "game/data_table.h"

/* Screen 0x0204FDD4 (vtable vtbl_DramaChannel). */
struct DramaChannel : StationProgram {
    ConsObj res1E38;  /* 0x1E38 */
    ButtonSpriteView obj1E44;  /* 0x1E44 */
    ConsObj res1E74;  /* 0x1E74 */
    ButtonSpriteView obj1E80;  /* 0x1E80 */
    int state;            /* 0x1EB0 */
    ConsMsgObj text1EB4; /* 0x1EB4 */
    s16 unk1EBC;          /* 0x1EBC: x of obj1E44 (pixels) */
    s16 brightness;       /* 0x1EBE: 8.8, sub-screen blend brightness */
    s16 alpha;            /* 0x1EC0: 8.8, sub-screen blend alpha (eva) */
    u16 frame;            /* 0x1EC2 */
    u8 closing;           /* 0x1EC4 */
    u8 unk1EC5[3];        /* 0x1EC5 */
    int unk1EC8;          /* 0x1EC8 */
    int unk1ECC;          /* 0x1ECC */
    int unk1ED0;          /* 0x1ED0 */
};

UI_GD_ASSERT_OFFSET(DramaChannel, unk1ED0, 0x1ED0);

/* Four-value rectangle (clip/view area?) in the global at g_SpriteMgr. */
struct UiRect {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
};

struct Global022bcf4c {
    u8 unk0[0x660];
    UiRect cur;    /* 0x660 */
    UiRect saved;  /* 0x670 */
};

#define DC_REG_DB_BG0CNT (*(vu16 *)0x04001008)
namespace dcview { extern "C" void ConsObj_Load(ConsObj *self, int index, u16 tileSlot, int palSlot, BOOL mainScreen); }
extern "C" void TextSlot_Set(int a0, const char *text);
/* Class-pointer views (+1 pcode each: moves the 100-pcode block split, scheduling.md [SH2]). */
static inline void DcSetBG0Priority(int p) { DC_REG_DB_BG0CNT = (u16)((DC_REG_DB_BG0CNT & ~3) | p); }
namespace dcv2 {
extern "C" ConsObj *ConsObj_Construct(ConsObj *self);
extern "C" ConsMsgObj *ConsMsg_Init(ConsMsgObj *msg);
extern "C" ConsObj *ConsObj_LoadSub(ConsObj *self, int index, int palEntry, u16 tileSlot, int palSlot);
extern "C" UiDrawable *CellSprite_LoadCells(UiDrawable *self, ConsObj *res, int a2);
}
extern "C" {
extern char vtbl_DramaChannel[];
void G2x_SetBlendBrightnessExt_(void *reg, int a1, int a2, int a3, int a4, int a5);
extern GameData *g_GameData;
extern const char *const s_DramaTitleTexts[];  /* const: the text load does not alias the stack-argument store */
void G2x_ChangeBlendBrightness_(u16 *ptr, int brightness);
extern char s_Txt_DramaChannel_Update_FR[];
extern char s_Txt_DramaChannel_Update_DE[];
extern char s_Txt_DramaChannel_Update_IT[];
extern char s_Txt_DramaChannel_Update_ES[];
extern char s_Txt_DramaChannel_Update_EN[];

extern Global022bcf4c g_SpriteMgr;
extern const u8 s_DramaEpisodeCounts[];
BOOL _Z12GetEventFlagj(int flag);
int GameCounter_Get(int id);
void GameCounter_Set(int id, u8 value);
void SpriteMgr_Add(Global022bcf4c *g, int a1, int a2, UiPos *pos, int a4);
void SpriteAnim_TickLoop(void *self);

}  // extern "C"

struct DcBase {
    void *vtable;
    u8 rest[0x1E34];
    DcBase(StateMachine *owner) {
        StationProgram_Construct((StationProgram *)this, owner, 0x3a, 7, 0);
        vtable = vtbl_DramaChannel;
    }
};
struct DcRes {
    u8 raw[0xC];
    DcRes() { dcv2::ConsObj_Construct((ConsObj *)this); }
    ~DcRes() {}
};
struct DcSprite {
    u8 raw[0x30];
    DcSprite() { UiButtonSprite_Construct2((ButtonSpriteView *)this); }
};
struct DcMsg {
    u8 raw[8];
    DcMsg() { dcv2::ConsMsg_Init((ConsMsgObj *)this); }
    ~DcMsg() {}
};
class DramaState : public DcBase {
public:
    DcRes res1E38;
    DcSprite obj1E44;
    DcRes res1E74;
    DcSprite obj1E80;
    int state;
    DcMsg text1EB4;
    u8 rest1EBC[0x18];
    DramaState(StateMachine *owner);
};
typedef char __check_DramaState_size[(sizeof(DramaState) == sizeof(DramaChannel)) ? 1 : -1];

#define self ((DramaChannel *)this)
// 0x0204fdd4
DramaState::DramaState(StateMachine *owner) : DcBase(owner) {
    DC_REG_DB_BG0CNT = (DC_REG_DB_BG0CNT & ~3) | 2;
    dcv2::ConsObj_LoadSub(&self->res1E38, 0x17, 1, self->res1DF8.tileSlot + self->res1DF8.tileBlocks, 4);
    dcv2::CellSprite_LoadCells(&self->obj1E44, &self->res1E38, 0);
    self->unk1EBC = 0x50;
    self->obj1E44.pos.x = self->unk1EBC << 8;
    self->obj1E44.pos.y = 0x5000;
    self->obj1E44.pos.unkC = 3;
    self->obj1E44.pos.flagsE |= 4;
    GameClockObj()->GetTime();
    int week = (GameClockObj()->GetTime() / 36000 - 1) / 7;
    self->unk1EC8 = 8;
    self->unk1ECC = week % 23;
    self->unk1ED0 = s_DramaEpisodeCounts[4];
    const char *text = s_DramaTitleTexts[g_GameData->language - 1];
    dcview::ConsObj_Load(&self->res1E74, 0x26, self->res1E38.tileSlot + self->res1E38.tileBlocks, 6, 0);
    TextSlot_Set(0, text);
    CellSprite_LoadCells(&self->obj1E80, &self->res1E74, 0);
    self->obj1E80.pos.x = 0x7800;
    self->obj1E80.pos.y = 0x6000;
    self->obj1E80.pos.unkC = 3;
    self->obj1E80.pos.flagsE |= 4;
    self->closing = 0;
    self->alpha = 0x1000;
    G2x_SetBlendBrightnessExt_((void *)0x04001050, 4, 4, 0x10, 0, 0);
    *(vu16 *)0x05000400 = 0;
    self->state = 0;
}
#undef self
extern "C" {

// 0x0205006c
DramaChannel *DramaChannel_Dtor(DramaChannel *self) {
    self->text1EB4.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    return self;
}

// 0x020500d4
DramaChannel *DramaChannel_DeletingDtor(DramaChannel *self) {
    self->text1EB4.Destroy();
    self->res1E74.Destroy();
    self->res1E38.Destroy();
    StationProgram_DtorBody(self);
    _ZdlPv(self);
    return self;
}

#define REG_DB_BLDCNT_ADDR 0x04001050
#define REG_DB_BLDALPHA (*(volatile u16 *)0x04001052)

/* Update: slides obj1E44 out with a fade, shows the texts, slides it back. */
// 0x02050144
int DramaChannel_Update(DramaChannel *self, int arg) {
    if (StationProgram_Update(self, arg)) {
        return 0;
    }
    if (Fade_IsActive(0)) {
        return 0;
    }
    switch (self->state) {
    case 0:
        if (g_GameData->language == 2) {
            u32 text = (u32)s_Txt_DramaChannel_Update_FR;
            StateMachine_Post(self->owner, 8, text, 2, 1, 1);
        } else if (g_GameData->language == 3) {
            u32 text = (u32)s_Txt_DramaChannel_Update_DE;
            StateMachine_Post(self->owner, 8, text, 2, 1, 1);
        } else if (g_GameData->language == 4) {
            u32 text = (u32)s_Txt_DramaChannel_Update_IT;
            StateMachine_Post(self->owner, 8, text, 2, 1, 1);
        } else if (g_GameData->language == 5) {
            u32 text = (u32)s_Txt_DramaChannel_Update_ES;
            StateMachine_Post(self->owner, 8, text, 2, 1, 1);
        } else if (g_GameData->language == 1) {
            u32 text = (u32)s_Txt_DramaChannel_Update_EN;
            StateMachine_Post(self->owner, 8, text, 2, 1, 1);
        }
        self->state++;
        return 0;
    case 1:
        self->alpha -= 0x40;
        if (self->alpha < 0) {
            self->alpha = 0;
        }
        REG_DB_BLDALPHA = (self->alpha >> 8) | ((16 - (self->alpha >> 8)) << 8);
        self->unk1EBC -= 4;
        self->obj1E44.pos.x = self->unk1EBC << 8;
        self->brightness -= 0x20;
        G2x_ChangeBlendBrightness_((u16 *)REG_DB_BLDCNT_ADDR, self->brightness >> 8);
        if (self->brightness < -0x800) {
            self->closing = 1;
            self->state++;
        }
        return 0;
    case 2:
        self->alpha += 0x40;
        if (self->alpha >= 0x1000) {
            self->alpha = 0x1000;
            self->state++;
        }
        REG_DB_BLDALPHA = (self->alpha >> 8) | ((16 - (self->alpha >> 8)) << 8);
        return 0;
    case 3:
        ConsMsg_LoadBlock(&self->text1EB4, self->unk1EC8, self->unk1ECC);
        StateMachine_Post(self->owner, 8, (u32)self->text1EB4.data, 2, 1, 1);
        self->state++;
        return 0;
    case 4:
        self->closing = 0;
        self->state++;
        return 0;
    case 5:
        self->brightness += 0x40;
        if (self->brightness > 0) {
            self->brightness = 0;
        }
        G2x_ChangeBlendBrightness_((u16 *)REG_DB_BLDCNT_ADDR, self->brightness >> 8);
        self->unk1EBC += 4;
        if (self->unk1EBC >= 0x50) {
            self->unk1EBC = 0x50;
            self->state++;
        }
        self->obj1E44.pos.x = self->unk1EBC << 8;
        return 0;
    case 6:
        SpriteAnim_Play(self->obj1E44.unk14, 1, 0);
        ConsMsg_LoadBlock(&self->text1EB4, self->unk1EC8, self->unk1ED0);
        StateMachine_Post(self->owner, 8, (u32)self->text1EB4.data, 2, 1, 0);
        self->state++;
        return 0;
    }
    return 0;
}

// 0x02050704
void DramaChannel_Draw(DramaChannel *self) {
    StationProgram_Draw(self);
    g_SpriteMgr.saved.x = g_SpriteMgr.cur.x;
    g_SpriteMgr.saved.y = g_SpriteMgr.cur.y;
    g_SpriteMgr.saved.w = g_SpriteMgr.cur.w;
    g_SpriteMgr.saved.h = g_SpriteMgr.cur.h;
    g_SpriteMgr.cur.x = -0xc800;
    g_SpriteMgr.cur.y = -0x3200;
    g_SpriteMgr.cur.w = 0x1c800;
    g_SpriteMgr.cur.h = 0xf200;
    self->obj1E44.VCall2();
    g_SpriteMgr.cur.x = g_SpriteMgr.saved.x;
    g_SpriteMgr.cur.y = g_SpriteMgr.saved.y;
    g_SpriteMgr.cur.w = g_SpriteMgr.saved.w;
    g_SpriteMgr.cur.h = g_SpriteMgr.saved.h;
    if (!self->closing) {
        return;
    }
    if (*(u32 *)self->obj1E80.unk14 != 0) {
        SpriteAnim_TickLoop(self->obj1E80.unk14);
    }
    self->frame++;
    if (self->frame & 1) {
        SpriteMgr_Add(&g_SpriteMgr, 0, 0, &self->obj1E80.pos, 0);
    }
}

// 0x02050808
void DramaChannel_Load(DramaChannel *self) {
    StationProgram_Load(self);
}

// 0x02050814
void DramaChannel_PostVBlank(DramaChannel *self, int arg) {
    StationProgram_PostVBlank(self, arg);
}

// 0x02050820
void DramaChannel_DailyUpdate(void) {
    if (!_Z12GetEventFlagj(0xb3)) {
        return;
    }
    GameClockObj clock;
    int weekday = clock->GetTime() / 36000 % 7;
    int index = (weekday + 6) % 7;
    int v = GameCounter_Get(index + 6) + 1;
    if (v >= s_DramaEpisodeCounts[index]) {
        v = 0;
    }
    GameCounter_Set(index + 6, v);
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
void DramaChannel_Dtor(void);
void DramaChannel_DeletingDtor(void);
void DramaChannel_Update(void);
void DramaChannel_Draw(void);
void State_DefaultDrawMain(void);
void DramaChannel_Load(void);
void DramaChannel_PostVBlank(void);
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
extern char s_Txt_DramaState_DramaState_1_DE[];
extern char s_Txt_DramaState_DramaState_1_FR[];
extern char s_Txt_DramaState_DramaState_1_EN[];
extern char s_Txt_DramaState_DramaState_1_ES[];
extern char s_Txt_DramaState_DramaState_1_IT[];
#pragma explicit_zero_data on
/* Number of episodes of the drama of each weekday; entry 4 is the one this screen shows. */
extern const U8Table<8> s_DramaEpisodeCounts = { {
    23, 26, 20, 26, 23, 31, 52,  0,
} };
extern const MenuTemplates s_MenuTemplates_0214d304 = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 4 }, { 6 }, { 5 }, { 3 }, { 2 } } };
u32 data_02181b34[] = {
    0xffff0000, 0x00000000, 0x00000002, 0x00000004,
};
const char *s_DramaTitleTexts[] = {
             s_Txt_DramaState_DramaState_1_EN,          s_Txt_DramaState_DramaState_1_FR,
             s_Txt_DramaState_DramaState_1_DE,          s_Txt_DramaState_DramaState_1_IT,
             s_Txt_DramaState_DramaState_1_ES,                                      NULL,
                                         NULL, (const char *)_ZN2vt15PureVirtualBaseD1Ev,
    (const char *)_ZN2vt15PureVirtualBaseD0Ev,                                      NULL,
                                         NULL,                                      NULL,
                                         NULL,
};
void *vtbl_DramaChannel[] = {
    (void *)DramaChannel_Dtor, (void *)DramaChannel_DeletingDtor, (void *)DramaChannel_Update,
    (void *)DramaChannel_Draw, (void *)State_DefaultDrawMain, (void *)DramaChannel_Load,
    (void *)DramaChannel_PostVBlank, (void *)StationProgram_OnNewDay, (void *)State_DefaultVfunc20,
    (void *)State_DefaultVfunc24, (void *)StationProgram_OnMessage, NULL,
    NULL, (void *)StateMsg_Dtor, (void *)StateMsg_DeletingDtor,
    NULL, NULL, (void *)ConsMsg_Dtor,
    (void *)ConsMsg_DeletingDtor, NULL, NULL,
    (void *)ConsObj_Dtor, (void *)ConsObj_DeletingDtor,
};
char s_Txt_DramaState_DramaState_1_DE[] = "Jungdetektivin Mariko";
char s_Txt_DramaState_DramaState_1_FR[] = "Kanako jeune d\xc2tective";
char s_Txt_DramaState_DramaState_1_EN[] = "Rookie Detective Kanako";
char s_Txt_DramaState_DramaState_1_ES[] = "Detective novata Kanako";
char s_Txt_DramaState_DramaState_1_IT[] = "Kanako, allieva detective";
char s_Txt_DramaChannel_Update_FR[] = "Aujourd'hui nous sommes le\x81" "c\x05\x0c\"\xff \" !\nOn y va ?\nAmuse-toi !\x05";
char s_Txt_DramaChannel_Update_DE[] = "Heute l\xbfuft\x81" "c\x05\x0c\"\xff \"!\nBist du bereit?\nViel Spa\xbb!\x05";
char s_Txt_DramaChannel_Update_IT[] = "Oggi...\x05\x0c\"\xff \"!\nSei pronto?\nBuon divertimento!\x05";
char s_Txt_DramaChannel_Update_ES[] = "Hoy es\x81" "c\x05\x0c\xd4\"\xff \"!\n\xd3" "Est\xbds listo?\n\xd4" "Disfruta!\x05";
char s_Txt_DramaChannel_Update_EN[] = "Today is\x81" "c\x05\x0c\"\xff \"!\nAre you ready?\nEnjoy!\x05";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
