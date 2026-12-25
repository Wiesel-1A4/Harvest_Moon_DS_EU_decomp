// The four console mini games as members of the states 0x2E..0x31 (5-slot classes ConsoleGameA..D,
// game/ConsoleGame.h): Init / Update / Draw, pen input and line drawing into the BG characters,
// intro countdown, scoring, result screens, high scores and the rewards for the animal.

#include "game/ConsoleGame.h"
#include "game/GameData.h"
#include "game/file_stream.h"
#include "game/data_table.h"

/* OAM entry (GXOamAttr): attributes 0..2 and one parameter of an affine group. */
struct OamAttr {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    s16 affineParam;
};

/* 2x2 fx32 matrix (MtxFx22). */
struct MtxFx22 {
    fx32 _00, _01, _10, _11;
};

/*
 * Farm animal accessor built on the stack by AnimalRef_Init(self, id) and destroyed by
 * AnimalRef_Destroy (see AnimalRefView in game/ListMenu.h); only the slots used here.
 */
class ConsoleAnimalData {
public:
    virtual ~ConsoleAnimalData();
    virtual int vfunc08();
    virtual int vfunc0C();
    virtual int vfunc10();
    virtual int vfunc14();
    virtual int vfunc18();
    virtual int vfunc1C();
    virtual int vfunc20();
    virtual int GetValue();          /* slot 9 (0x24): 0..1000 */
    virtual void SetValue(int v);    /* slot 10 (0x28) */

    int id;  /* 0x4 */
};

struct ConsoleAnimal {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4: ConsoleAnimalData */
    int id;            /* 0x8 */

    ConsoleAnimalData *Data() { return (ConsoleAnimalData *)&dataVtable; }
};

/*
 * Per-kind score thresholds (4 s16 per kind, s_ConsoleGameA_UpdateResult_0); the code addresses the
 * first three columns through the symbols s_ConsoleGameA_UpdateResult_0/2a/2c.
 */
struct ConsoleScoreTbl {
    s16 score;
    s16 unk2[3];
};

/* Scene entity returned by FieldScene_GetEntity (only the slot used here). */
class ConsoleEntity {
public:
    virtual ~ConsoleEntity();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14(int a, int b);  /* slot 5 (0x14) */
};

/* G2_SetOBJAffine: the 4 parameters of an affine group are spread over 4 OAM entries. */
static inline void SetObjAffine(OamAttr *oam, const MtxFx22 *m) {
    oam[0].affineParam = (s16)(m->_00 >> 4);
    oam[1].affineParam = (s16)(m->_01 >> 4);
    oam[2].affineParam = (s16)(m->_10 >> 4);
    oam[3].affineParam = (s16)(m->_11 >> 4);
}

extern "C" {

extern const u8 s_ConsoleGameB_Init_0[];
extern const u16 s_BackgroundState_Draw_0[];
extern const s16 s_ConsoleGameD_Init_0[];
extern const ConsoleScoreTbl s_ConsoleGameA_UpdateResult_0[];
extern const ConsoleScoreTbl s_ConsoleGameA_UpdateResult_1[];
extern const ConsoleScoreTbl s_ConsoleGameA_UpdateResult_2[];
extern const ConsoleRankLimits s_ConsoleRankLimits[];
extern char data_021512da[];
extern char data_021512dc[];
extern const u32 s_BackgroundState_Construct_1[];
extern const u32 s_ConsoleGameA_UpdateResult_3[][2];
extern char s_ConsoleGameD_Init_1[];
extern const u8 s_ConsoleGameA_Init_0[];
extern const char *s_ConsoleGamePathByLang[];
extern char vtbl_ClosingFile[];
extern char vtbl_StateMsg[];
extern s16 data_021888b4[];
extern char vtbl_ConsoleGameD[];
extern char vtbl_ConsoleGameC[];
extern char vtbl_ConsoleGameB[];
extern char vtbl_ConsoleGameA[];
extern char s_Fmt_ConsoleGameA_Update_0[];
extern char s_Fmt_ConsoleGameA_Update_1[];
extern char s_Fmt_ConsoleGameA_Update_2[];
extern char s_Fmt_ConsoleGameB_Update_0[];
extern char s_Txt_ConsoleGameD_Update_0[];
extern char s_Txt_ConsoleGameD_Update_1[];
extern u8 g_TextLanguage[];
extern GameData *g_GameData;
extern u8 g_TouchFlags;
extern u16 g_KeysPressed;
extern u16 g_TouchY;
extern u16 g_TouchX;
extern char g_SubOamBuffer[];
extern char g_SpriteMgr[];
void ConsoleGameA_Intro(ConsoleGameA *self);
void ConsoleGameA_UpdateResult(ConsoleGameA *self, void *scene);
void ConsoleGameA_PenAt(ConsoleGameA *self, int x, int y);
void ConsoleGameA_PenLine(ConsoleGameA *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleGameA_UpdateSprites(ConsoleGameA *self);
void ConsoleGameB_Intro(ConsoleGameB *self);
void ConsoleGameB_UpdateResult(ConsoleGameB *self, void *scene);
void ConsoleGameB_PenAt(ConsoleGameB *self, u16 x, u16 y);
void ConsoleGameB_PenLine(ConsoleGameB *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleGameB_CountColours(ConsoleGameB *self);
void ConsoleGameB_UpdateProgress(ConsoleGameB *self, int arg);
void ConsoleGameC_Intro(ConsoleGameC *self);
void ConsoleGameC_UpdateResult(ConsoleGameC *self, void *scene);
void ConsoleGameC_PenAt(ConsoleGameC *self, int x, int y);
void ConsoleGameC_PenLine(ConsoleGameC *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleGameC_UpdateScore(ConsoleGameC *self);
void ConsoleGameD_Intro(ConsoleGameD *self);
void ConsoleGameD_UpdateResult(ConsoleGameD *self, void *scene);
void ConsoleGameD_PenAt(ConsoleGameD *self, int x, int y);
void ConsoleGameD_PenLine(ConsoleGameD *self, u16 x0, u16 y0, u16 x1, u16 y1);
void ConsoleGameD_UpdateRankAnim(ConsoleGameD *self);
void ConsoleGameD_UpdateLifeIcons(ConsoleGameD *self);
void Console_FillBgScreen(int bg, int palette, BOOL mainScreen);
void Console_FillScreenBuf(u16 *screen, int palette);
void Console_PrintDigits(u16 *screen, u16 pos, u8 len, u8 pal, const char *fmt, ...);
void Console_DrawFrame(u16 *screen, u16 pos, u8 w, u8 h, u8 pal);
void Console_PutTiles(u16 *screen, u16 pos, u16 tile, u8 w, u8 h, u8 pal);
void Console_PlayKindJingle(int kind);
void Console_ApplyColourMask(int index, void *chr);
void Console_MergeBg1Chars(u32 *dst);
void ConsoleSprites_Start(ConsoleSprites *self, const void *data, int n);
void ConsoleSprites_Update(ConsoleSprites *self);
void TouchFx_SpritesReset(ConsoleSprites *self);
void TouchFx_SpritesUpdate(ConsoleSprites *self);
void *TouchFx_ParticlesInit(void *self);
void *TouchFx_ParticlesDestroy(void *self);
void TouchFx_ParticlesClear(void *self);
void TouchFx_ParticlesUpdate(void *self);
void TouchFx_ParticlesSpawn(void *self, int x, int y, int type);
void *TouchFx_RisingInit(void *self);
void *TouchFx_RisingDestroy(void *self);
void TouchFx_RisingClear(void *self);
void TouchFx_RisingUpdate(void *self);
void TouchFx_RisingSpawn(void *self, int x, int y, int a3);
ConsoleAnimal *AnimalRef_Init(ConsoleAnimal *self, int id);
ConsoleAnimal *AnimalRef_Destroy(ConsoleAnimal *self);
int GameVar_Get(int id);
int GameVar_Add(int id, int delta);
void GameVar_Set(int id, int value);
BOOL Player_SetHeldItem(const Item *item);
int Tool7Level_Get();
int Tool6Level_Get(void);
void Fade_Start(int a0, int a1, int a2);
void *_Znwm(u32 size);
void _ZdlPv(void *p);
int Rand_UpTo(int n);
int Sound_PlaySeq(int se, int a1);
int FxSM_Make32(int whole, int frac);
int FxSM_ToInt(int v);
int Fx_Distance(int x0, int y0, int x1, int y1);
void FarmAnimal_ListMilk(void *obj, int id);
void FarmAnimal_ListBrush(void *a, void *scene, int id);
void FarmAnimal_ListSetCare1(void *obj, int id);
ConsoleEntity *FieldScene_GetEntity(void *scene, int which);
void SpriteMgr_SetMargins(void *mgr, int a1, int a2, int a3, int a4);
void SpriteMgr_Add(void *mgr, int layer, int prio, void *pos, int flag);
void SpriteAnim_Init(void *anim, void *data);
void SpriteAnim_Play(void *anim, int value, int a2);
void SpriteAnim_TickOnce(void *anim);
void SpriteAnim_TickLoop(void *anim);
void MTX_Transpose22_(const MtxFx22 *src, MtxFx22 *dst);
void MTX_Scale22_(MtxFx22 *dst, fx32 x, fx32 y);
void *G2S_GetBG1CharPtr(void);
void *G2S_GetBG2CharPtr(void);
void G2x_SetBlendAlpha_(u32 *ptr, int plane1, int plane2, int ev1, int ev2);
void GXS_LoadBG0Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG2Scr(const void *src, u32 offset, u32 size);
void GXS_LoadBG1Char(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuClear16(u16 data, void *dest, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);

/* Inline construction of the shared object types (see game/ConsoleGame.h). */
static inline void ConsoleObj_Construct(ConsoleObj *o) {
    o->unk08 = 0;
    o->unk0C = 0;
    o->unk0D = 0;
    o->unk0E = 1;
}

static inline void ConsoleSprite_Construct(ConsoleSprite *s) {
    s->unk08 = 0;
    s->unk0C = 0;
    s->unk0D = 0;
    s->unk0E = 1;
    s->unk0F = 0;
    s->unk10 = 0;
}
}  // extern "C"

/*
 * The TU's marker words, defined before the first function so that the shared .data section starts
 * with them; ConsoleGameA_PenAt's `static s16 s_last` follows at +0x18, then the vtables (dp_def) [EX].
 */
namespace dp_head {
extern "C" {
#pragma explicit_zero_data on
u32 data_021888b4[] = {
    0xffff0000, 0x00000002, 0x00000004, 0x00000037, 0x00000000, 0x00000052,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_head

extern "C" {
static inline void ConsoleGameA_Destroy(ConsoleGameA *self) {
    self->vtable = vtbl_ConsoleGameA;
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->spriteSet;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
}

// 0x02085714
ConsoleGameA *ConsoleGameA_Dtor(ConsoleGameA *self) {
    ConsoleGameA_Destroy(self);
    return self;
}

// 0x02085770
ConsoleGameA *ConsoleGameA_DeletingDtor(ConsoleGameA *self) {
    ConsoleGameA_Destroy(self);
    _ZdlPv(self);
    return self;
}

// 0x020857d4
void ConsoleGameA_Init(ConsoleGameA *self, int kind, int arg) {
    self->initArg = arg;
    self->kind = kind;
    self->scriptsAllowed = 0;
    SpriteMgr_SetMargins(g_SpriteMgr, 0x20, 0x20, 0x20, 0x20);
    self->obj15F0.x = 0xf000;
    self->obj15F0.y = 0xaf00;
    self->obj15F0.unk12 = 0xf8;
    self->obj15F0.unk14 = 0x41f8;
    self->obj15F0.unk16 = 0x71de;
    self->obj15F0.unk0E = 1;
    self->obj15D8.x = -0x2000;
    self->obj15D8.y = 0;
    self->obj15D8.unk12 = 0x40f8;
    self->obj15D8.unk14 = 0x81f8;
    self->obj15D8.unk16 = 0x9098;
    self->obj15D8.unk0E = 1;
    const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b9b0, 0);
    file.Read(0x74, self->unk1608);
    self->count1A08 = 0;
    self->unk1D84 = 0;
    self->unk1D88 = 0;
    self->bgScroll = 0;
    self->unk1D8C = 0;
    self->unk1D90 = 0;
    self->unk1D94 = 0;
    self->unk1D98 = 0;
    self->unk1D9A = 0;
    self->unk1D9C = 0;
    self->unk1D9E = 0;
    self->unk1DA0 = 0xf0;
    self->unk1DA2 = 0xaf;
    self->unk1DA4 = 0xf0;
    self->unk1DA6 = 0xaf;
    self->unk1DA8 = 0;
    self->unk1DAA = 0xf0;
    self->unk1DAC = 0xaf;
    u8 idx = Rand_UpTo(3) * 2 + kind * 8;
    self->unk1DB4 = s_ConsoleGameA_Init_0[idx];
    self->unk1DB6 = s_ConsoleGameA_Init_0[idx + 1];
    self->unk1DB8 = self->unk1DB4;
    self->unk1DBA = self->unk1DB6;
    self->unk1DAE = 0;
    self->unk1DAF = 0;
    self->countdown = 0;
    self->unk93C0 = 0;
    self->unk93CC = 0;
    self->done = 0;
    self->highScore = GameVar_Get(0xbb);
    MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
    Console_FillScreenBuf(self->screen2DBE, 0xc);
    MIi_CpuCopy32(G2S_GetBG2CharPtr(), self->chr33C0, 0x6000);
    if (self->kind == 0x11) {
        Console_MergeBg1Chars(self->chr33C0);
    }
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->spriteSet = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
}

/*
 * Quit request (touching the quit button or pressing a key): the first request starts the
 * confirmation (or ends an empty game at once, returning from the caller), the second one
 * ends the game.
 */
#define CONSOLE_GAME_A_QUIT(self)           \
    if ((self)->unk1D9E == 0) {             \
        if ((self)->count1A08 >= 1) {       \
            (self)->unk1D9E = 1;            \
            Sound_PlaySeq(0xd6, 2);         \
        } else {                            \
            (self)->done = 1;               \
            Fade_Start(6, 1, 0);         \
            (self)->unk93CC = 1;            \
            return;                         \
        }                                   \
    } else if ((self)->unk1D9C > 1) {       \
        (self)->done = 1;                   \
        (self)->unk93CC = 1;                \
        Fade_Start(6, 1, 0);             \
    }

// 0x02085a68
void ConsoleGameA_Update(ConsoleGameA *self, void *scene) {
    if (self->unk93CC == 1) {
        return;
    }
    if ((g_TouchFlags & 8) && !(g_TouchFlags & 3) && g_TouchX >= 0xd8 && g_TouchX <= 0xf8 &&
        g_TouchY >= 8 && g_TouchY <= 0x18) {
        CONSOLE_GAME_A_QUIT(self)
    }
    if (g_KeysPressed != 0 && (g_KeysPressed & 0x2fff) != 8) {
        CONSOLE_GAME_A_QUIT(self)
    }
    if (g_KeysPressed & 2) {
        self->unk1D9E = 1;
    }
    ConsoleGameA_Intro(self);
    if (self->unk1D9A == 0) {
        return;
    }
    ConsoleGameA_UpdateResult(self, scene);
    if (self->unk1D9E == 1) {
        return;
    }
    if ((g_TouchFlags & 0x10) && !(g_TouchFlags & 3)) {
        self->unk1DA0 = g_TouchX;
        self->unk1DA2 = g_TouchY;
        if (self->unk1DA0 < 8) {
            self->unk1DA0 = 8;
        } else if (self->unk1DA0 > 0xf8) {
            self->unk1DA0 = 0xf8;
        }
        if (self->unk1DA2 < 8) {
            self->unk1DA2 = 8;
        } else if (self->unk1DA2 > 0xb8) {
            self->unk1DA2 = 0xb8;
        }
        if (!(self->unk1DA8 & 0x10)) {
            ConsoleGameA_PenAt(self, self->unk1DA0, self->unk1DA2);
        } else {
            ConsoleGameA_PenLine(self, self->unk1DA4, self->unk1DA6, self->unk1DA0, self->unk1DA2);
        }
    }
    self->unk1DA4 = self->unk1DA0;
    self->unk1DA6 = self->unk1DA2;
    self->unk1DA8 = g_TouchFlags;
    self->obj15F0.x = (s16)self->unk1DA0 << 8;
    self->obj15F0.y = (s16)self->unk1DA2 << 8;
    Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->unk1D84);
    if (self->unk1DAE == 1) {
        Console_PutTiles(self->screen1DBE, 0x268, 0xa, 1, 2, 9);
        Console_PrintDigits(self->screen1DBE, 0x266, 2, 9, s_Fmt_ConsoleGameA_Update_1, self->unk1D90);
        Console_PrintDigits(self->screen1DBE, 0x269, 2, 9, s_Fmt_ConsoleGameA_Update_2, self->unk1D94);
        Console_PutTiles(self->screen2DBE, s_BackgroundState_Draw_0[self->kind], 0x300, 8, 8, 0xc);
        self->countdown--;
        self->unk1D90 = self->countdown / 60;
        self->unk1D94 = self->countdown % 60;
        if (self->countdown - self->countdown / 4 * 4 == 0) {
            self->unk1DBA--;
        }
        self->obj15D8.x = (s16)self->unk1DB8 << 8;
        self->obj15D8.y = (s16)self->unk1DBA << 8;
        if (self->countdown == 0xb3) {
            Console_PutTiles(self->screen1DBE, 0x261, 0x16, 4, 2, 8);
        }
        if (self->countdown == 0x78) {
            Console_PlayKindJingle(self->kind);
        } else if (self->countdown == 0x3c) {
            self->unk1DB8 = 0x200;
        } else if (self->countdown == 0) {
            self->unk1DAE = 0;
            self->unk1D90 = 0;
            self->unk1D94 = 0;
            self->obj15D8.x = -0x2000;
            self->obj15D8.y = 0;
            DC_FlushRange(self->screen1DBE, 0x1000);
            MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
            Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
            Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
            Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->unk1D84);
            u16 t = s_BackgroundState_Draw_0[self->kind];
            Console_PutTiles(self->screen2DBE, t, t, 8, 8, 0xc);
        }
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15F0, 1);
    if (self->unk1DAE == 1) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15D8, 1);
    }
    ConsoleGameA_UpdateSprites(self);
}

// 0x020860b8
void ConsoleGameA_Draw(ConsoleGameA *self) {
    if (self->unk1D88 == 1) {
        *(vu16 *)0x4001052 = 0x808;
    }
    *(vu32 *)0x4001010 = (self->bgScroll << 16) & 0x1ff0000;
    DC_FlushRange(self->screen1DBE, 0x1000);
    GXS_LoadBG0Scr(self->screen1DBE, 0, 0x1000);
    DC_FlushRange(self->screen2DBE, 0x600);
    GXS_LoadBG2Scr(self->screen2DBE, 0, 0x600);
    if (self->bgScroll != 0x40) {
        return;
    }
    const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, s_BackgroundState_Construct_1[self->kind * 2], 0);
    file.Read(s_BackgroundState_Construct_1[self->kind * 2 + 1], G2S_GetBG2CharPtr());
    Console_FillScreenBuf(self->screen2DBE, 5);
    if (self->kind == 0x11) {
        const char *path2 = s_ConsoleGamePathByLang[g_TextLanguage[0]];
        FileObj file2;
        file2.Open(path2);
        FileObj_Seek(&file2, 0x138000, 0);
        file2.Read(0x6000, G2S_GetBG1CharPtr());
        if (self->initArg != -1) {
            AnimalRec *a = &g_GameData->animals[self->initArg - 0x37];
            Console_ApplyColourMask(a->a.k2.mask, G2S_GetBG1CharPtr());
        }
        Console_FillBgScreen(1, 5, 0);
    }
}

// 0x020862d8
void ConsoleGameA_Intro(ConsoleGameA *self) {
    if (self->unk1D9A == 1) {
        return;
    }
    DC_FlushRange(self->screen1DBE, 0x1000);
    MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
    Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
    Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, 0);
    self->unk1D98++;
    if (self->unk1D98 >= 0x5a) {
        self->unk1D9A = 1;
    } else if (self->unk1D98 >= 0x3c) {
        Console_PutTiles(self->screen1DBE, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->unk1D98 >= 0x28) {
        Console_PutTiles(self->screen1DBE, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->unk1D98 >= 0x14) {
        Console_PutTiles(self->screen1DBE, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen1DBE, 0x10d, 0xe8, 4, 6, 8);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15F0, 1);
}

// 0x020864ac
void ConsoleGameA_UpdateResult(ConsoleGameA *self, void *scene) {
    if (self->unk1D9E == 0) {
        return;
    }
    if (self->unk1D9C == 0) {
        if (self->initArg != -1) {
            GameVar_Add(0xb7, 1);
            self->scriptsAllowed = 1;
            if (self->initArg == 0x34) {
                g_GameData->sub5E64.recs[0].unkE[7] = 1;
                Unk5E64Rec *rec = &g_GameData->sub5E64.recs[0];
                s16 score = self->highScore;
                int v = rec->unk6;
                if (score >= s_ConsoleGameA_UpdateResult_0[self->kind].score) {
                    v += 3;
                } else if (score >= s_ConsoleGameA_UpdateResult_1[self->kind].score) {
                    v += 2;
                } else {
                    v += 1;
                }
                if (v > 1000) {
                    v = 1000;
                }
                rec->unk6 = v;
                StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            } else {
                s16 score = self->highScore;
                if (score >= s_ConsoleGameA_UpdateResult_0[self->kind].score) {
                    ConsoleAnimal a;
                    AnimalRef_Init(&a, self->initArg);
                    a.Data()->SetValue(a.Data()->GetValue() + 2);
                    a.Data()->GetValue();
                    AnimalRef_Destroy(&a);
                } else if (score >= s_ConsoleGameA_UpdateResult_1[self->kind].score) {
                    ConsoleAnimal a;
                    AnimalRef_Init(&a, self->initArg);
                    a.Data()->SetValue(a.Data()->GetValue() + 1);
                    a.Data()->GetValue();
                    AnimalRef_Destroy(&a);
                } else if (score >= s_ConsoleGameA_UpdateResult_2[self->kind].score) {
                    ConsoleAnimal a;
                    AnimalRef_Init(&a, self->initArg);
                    a.Data()->SetValue(a.Data()->GetValue());
                    a.Data()->GetValue();
                    AnimalRef_Destroy(&a);
                } else {
                    ConsoleAnimal a;
                    AnimalRef_Init(&a, self->initArg);
                    a.Data()->SetValue(a.Data()->GetValue());
                    a.Data()->GetValue();
                    AnimalRef_Destroy(&a);
                }
                FarmAnimal_ListBrush((u8 *)scene + 0x35c8, scene, self->initArg);
            }
        }
        Sound_PlaySeq(0xd4, 2);
        self->finalScore = self->unk1D84;
        self->obj15F0.x = 0xf000;
        self->obj15F0.y = 0xaf00;
        if (self->highScore < self->finalScore) {
            GameVar_Set(0xbb, self->finalScore);
        }
    }
    if (self->unk1D9C != 400) {
        self->unk1D9C++;
    }
    if (self->unk1D9C < 0x5a) {
        MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
        Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen1DBE, 0x108, 0x51, 0xf, 5, 8);
        Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->finalScore);
        u16 t = s_BackgroundState_Draw_0[self->kind];
        Console_PutTiles(self->screen2DBE, t, t, 8, 8, 0xc);
    }
    if (self->unk1D9C == 0x5a) {
        if (self->count1A08 == 0) {
            self->done = 1;
            self->unk93CC = 1;
            Fade_Start(6, 1, 0);
        }
        G2x_SetBlendAlpha_((u32 *)0x4001050, 1, 0xe, 0, 0);
        MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
        const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
        FileObj file;
        file.Open(path);
        FileObj_Seek(&file, 0x18c0b8, 0);
        file.Read(0x800, self->screen1DBE);
        self->unk1D88 = 1;
        self->bgScroll = 0x100;
        Sound_PlaySeq(0xc0, 2);
    }
    if (self->unk1D88 == 1) {
        self->obj15F0.unk0E = 0;
        self->bgScroll -= 8;
        if (self->bgScroll <= 0x40) {
            for (u16 i = 0; i < self->count1A08; i++) {
                self->sprites[i].y += 0x800;
            }
        }
        if (self->bgScroll <= -0xf8) {
            *(vu16 *)0x4001050 = 0;
            *(vu16 *)0x4000050 = 0;
            DC_FlushRange(self->screen1DBE, 0x1000);
            MIi_CpuClear16(0x801f, self->screen1DBE, 0x1000);
            Console_PutTiles(self->screen1DBE, 0x2a1, 0xe, 4, 2, 8);
            Console_PutTiles(self->screen1DBE, 0x3b, 0x12, 4, 2, 8);
            Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->finalScore);
            self->unk1D88 = 0;
            self->bgScroll = 0;
            self->count1A08 = 0;
            self->obj15F0.unk0E = 1;
            G2x_SetBlendAlpha_((u32 *)0x4000050, 0, 0x23, 0, 0);
            G2x_SetBlendAlpha_((u32 *)0x4001050, 0, 0x23, 0, 0);
        }
    }
    if (self->unk1D9C == 0xa0) {
        if (self->initArg != -1) {
            FieldScene_GetEntity(scene, self->initArg)->vfunc14(1, 0x78);
        }
        Console_PutTiles(self->screen2DBE, s_BackgroundState_Draw_0[self->kind], 0x308, 8, 8, 5);
        self->unk93C0 = 1;
        if (self->finalScore >= s_ConsoleGameA_UpdateResult_0[self->kind].score) {
            ConsoleSprites_Start(self->spriteSet, s_ConsoleGameA_UpdateResult_3[self->kind * 8], 8);
        } else if (self->finalScore >= s_ConsoleGameA_UpdateResult_1[self->kind].score) {
            ConsoleSprites_Start(self->spriteSet, s_ConsoleGameA_UpdateResult_3[self->kind * 8 + 4], 4);
        } else if (self->finalScore >= s_ConsoleGameA_UpdateResult_2[self->kind].score) {
            ConsoleSprites_Start(self->spriteSet, s_ConsoleGameA_UpdateResult_3[self->kind * 8], 4);
        } else {
            ConsoleSprites_Start(self->spriteSet, s_ConsoleGameA_UpdateResult_3[self->kind * 8], 0);
        }
        Console_PlayKindJingle(self->kind);
    }
    if (self->unk1D9C == 0x118 && self->highScore < self->finalScore) {
        Console_PutTiles(self->screen2DBE, s_BackgroundState_Draw_0[self->kind], 0x310, 8, 8, 5);
        Console_PutTiles(self->screen1DBE, 0x47, 0xec, 0x11, 3, 8);
        Console_PrintDigits(self->screen1DBE, 0x2a6, 5, 9, s_Fmt_ConsoleGameA_Update_0, self->finalScore);
        Sound_PlaySeq(0xc5, 2);
    }
    if (self->unk1D9C == 0x154 && self->highScore < self->finalScore) {
        TouchFx_SpritesReset(self->touchFxSprites);
        self->unk93C0 = 2;
        Sound_PlaySeq(0xd7, 2);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj15F0, 1);
    if (self->unk93C0 == 0) {
        for (u16 i = 0; i < self->count1A08; i++) {
            SpriteAnim_TickLoop(&self->sprites[i].unk10);
            SpriteMgr_Add(g_SpriteMgr, 0, self->unk1A0A[i], &self->sprites[i], 0);
        }
    }
    if (self->unk93C0 >= 1) {
        ConsoleSprites_Update(self->spriteSet);
    }
    if (self->unk93C0 >= 2) {
        TouchFx_SpritesUpdate(self->touchFxSprites);
    }
}

// 0x02086e24
void Entity_NopShowIcon(void) {
}

// 0x02086e28
void AnimalNone_SetAffection(void) {
}

/*
 * The last touched sprite is a function-local `static s16 s_last = -1;` (the ROM loads state[i] before
 * the s_last store: a static aliases nothing, scheduling.md [DR]); it is emitted at +0x18 of the TU's
 * .data, after the marker words of dp_head and before the vtables of dp_def [MID]/[EX]. The sprite
 * base `ConsoleSprite *spr` is declared before n/py/px (ROM r4/r5/r6/r7), `x >= a - 2` operand order in
 * the bonus test [MID]. Pixel test: as in ConsoleScreenGameD_PenAt [EX].
 */
// 0x02086e2c
void ConsoleGameA_PenAt(ConsoleGameA *self, int x, int y) {
    static s16 s_last = -1;
    if (!self->unk1DAF && x >= self->unk1DB4 - 2 && x <= self->unk1DB4 + 2 && y >= self->unk1DB6 - 2 &&
        y <= self->unk1DB6 + 2) {
        self->unk1DAE = 1;
        self->unk1DAF = 1;
        self->countdown = 0xb4;
        Sound_PlaySeq(0xcc, 2);
    }
    if (self->unk1DAA - 2 < x && self->unk1DAA + 2 > x && self->unk1DAC - 2 < y && self->unk1DAC + 2 > y) {
        return;
    }
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if (!((self->chr33C0[col + row + line] >> bit) & 0xf)) {
        return;
    }
    ConsoleSprite *spr = self->sprites;
    u16 n;
    s16 py;
    s16 px;
    s16 sx[128];
    s16 sy[128];
    u16 i;
    px = x;
    py = y;
    self->unk1DAA = px;
    self->unk1DAC = py;
    n = self->count1A08;
    if (n >= 1) {
        for (i = 0; i < n; i++) {
            sx[i] = spr[i].x >> 8;
            sy[i] = spr[i].y >> 8;
        }
        for (i = 0; i < n; i++) {
            if (FxSM_ToInt(Fx_Distance(px, py, sx[i], sy[i])) < 8) {
                u8 st = self->state1C06[i];
                if (st == 6) {
                    self->timer1C86[i] = 0x78;
                } else if (st >= 4) {
                    self->timer1C86[i] = 0xb4;
                } else if (st >= 2) {
                    self->timer1C86[i] = 300;
                }
                if (self->state1C06[i] != 6) {
                    if (i != s_last) {
                        u8 *state = self->state1C06;
                        s_last = i;
                        state[i]++;
                        if (self->unk1DAE == 1) {
                            state[i]++;
                        }
                        Sound_PlaySeq(0x9f, 2);
                        if (state[i] == 6) {
                            SpriteAnim_Play(&spr[i].unk10, 3, 0);
                            self->timer1C86[i] = 0x78;
                        } else if (state[i] >= 4) {
                            SpriteAnim_Play(&spr[i].unk10, 2, 0);
                            self->timer1C86[i] = 0xb4;
                        } else if (state[i] >= 2) {
                            SpriteAnim_Play(&spr[i].unk10, 1, 0);
                            self->timer1C86[i] = 300;
                        }
                    }
                    break;
                }
            }
        }
        if (i == n) {
            s_last = -1;
        }
        for (i = 0; i < n; i++) {
            if (FxSM_ToInt(Fx_Distance(px, py, sx[i], sy[i])) < 0x10) {
                return;
            }
        }
    }
    s_last = -1;
    if (n == 0x7d) {
        return;
    }
    SpriteAnim_Init(&self->sprites[n].unk10, self->unk1608);
    self->sprites[n].unk14[9] = 0;
    SpriteAnim_Play(&self->sprites[n].unk10, 0, 0);
    self->sprites[n].unk14[8] = 0;
    self->sprites[n].x = x << 8;
    self->sprites[n].y = y << 8;
    self->sprites[n].unk0C = 1;
    self->sprites[n].unk0E = 1;
    self->unk1A0A[n] = 0;
    self->timer1B08[n] = 0x78;
    self->state1C06[n] = 0;
    self->timer1C86[n] = 0;
    if (self->unk1DAE == 1) {
        self->state1C06[n] = 2;
        self->timer1C86[n] = 300;
    }
    self->count1A08++;
    Sound_PlaySeq(0x9f, 2);
}


// 0x020872cc
void ConsoleGameA_PenLine(ConsoleGameA *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx;
    int sy;
    sx = 1;
    dx = x1 - x0;
    sy = 1;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        err = dx >> 1;
        for (int i = 0; i < dx; i++) {
            ConsoleGameA_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        err = dy >> 1;
        for (int i = 0; i < dy; i++) {
            ConsoleGameA_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

// 0x020873dc
void ConsoleGameA_UpdateSprites(ConsoleGameA *self) {
    ConsoleSprite *spr;
    u8 *state;
    u16 *timer;
    u16 *prio;
    u16 *timer2;
    u16 sum;
    u16 i;
    u16 count;
    count = self->count1A08;
    sum = 0;
    i = 0;
    spr = self->sprites;
    state = self->state1C06;
    timer = self->timer1C86;
    prio = self->unk1A0A;
    timer2 = self->timer1B08;
    for (; i < count; i++) {
        if (*timer != 0) {
            (*timer)--;
        }
        if (*timer == 1) {
            u8 s = *state;
            if (s == 6) {
                SpriteAnim_Play(&spr->unk10, 2, 0);
                *state = 4;
                *timer = 0x78;
            } else if (s >= 4) {
                SpriteAnim_Play(&spr->unk10, 1, 0);
                *state = 2;
                *timer = 0xb4;
            } else if (s >= 2) {
                SpriteAnim_Play(&spr->unk10, 0, 0);
                *state = 0;
            }
        }
        SpriteAnim_TickLoop(&spr->unk10);
        u8 s = *state;
        if (s == 6) {
            sum += 0x96;
        } else if (s >= 4) {
            sum += 0x1e;
        } else if (s >= 2) {
            sum += 0x14;
        } else {
            sum += 10;
        }
        if ((*timer2)-- == 0) {
            *prio = Rand_UpTo(100);
            *timer2 = 0x78;
        }
        SpriteMgr_Add(g_SpriteMgr, 0, *prio, spr, 0);
        prio++;
        spr++;
        timer++;
        state++;
        timer2++;
    }
    self->unk1D84 = sum;
}

// 0x0208759c
ConsoleGameB *ConsoleGameB_Construct(ConsoleGameB *self) {
    self->vtable = vtbl_ConsoleGameB;
    ConsoleSprite_Construct(&self->spr04);
    ConsoleObj_Construct(&self->obj30);
    ConsoleObj_Construct(&self->obj48);
    ConsoleObj_Construct(&self->obj60);
    return self;
}

static inline void ConsoleGameB_Destroy(ConsoleGameB *self) {
    self->vtable = vtbl_ConsoleGameB;
    void *q = self->touchFxParticles;
    if (q != NULL) {
        TouchFx_ParticlesDestroy(q);
        _ZdlPv(q);
    }
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
}

// 0x020875fc
ConsoleGameB *ConsoleGameB_Dtor(ConsoleGameB *self) {
    ConsoleGameB_Destroy(self);
    return self;
}

// 0x02087678
ConsoleGameB *ConsoleGameB_DeletingDtor(ConsoleGameB *self) {
    ConsoleGameB_Destroy(self);
    _ZdlPv(self);
    return self;
}

static inline void ConsoleGameC_Destroy(ConsoleGameC *self) {
    self->vtable = vtbl_ConsoleGameC;
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
}

// 0x020876fc
void ConsoleGameB_Init(ConsoleGameB *self, int kind, int arg) {
    self->initArg = arg;
    self->kind = kind;
    self->scriptsAllowed = 0;
    SpriteMgr_SetMargins(g_SpriteMgr, 8, 8, 8, 8);
    const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b8e8, 0);
    file.Read(0xc6, self->spr04Cells);
    SpriteAnim_Init(&self->spr04.unk10, self->spr04Cells);
    self->spr04.unk14[9] = 0;
    SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    self->spr04.unk14[8] = 0;
    self->spr04.x = 0xf000;
    self->spr04.y = 0xaf00;
    const char *path2 = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj file2;
    file2.Open(path2);
    FileObj_Seek(&file2, 0x18b9b0, 0);
    file2.Read(0x74, self->unk0478);
    ConsoleObj *o = &self->obj30;
    o->x = 0x800;
    o->y = 0x6400;
    self->obj30.unk12 = 0x3f8;
    self->obj30.unk14 = 0x1f8;
    self->obj30.unk16 = 0x60a0;
    self->obj48.x = -0x2000;
    self->obj48.y = 0;
    self->obj48.unk12 = 0x40f8;
    self->obj48.unk14 = 0x81f8;
    self->obj48.unk16 = 0x9094;
    self->obj60.x = 0x2000;
    self->obj60.y = 0x8300;
    self->obj60.unk12 = 0xf8;
    self->obj60.unk14 = 0x1f8;
    self->obj60.unk16 = 0xa0a0;
    self->timeLeft = 600;
    self->timeLeftSecs = 0;
    self->timeLeftRem = 0;
    self->unk884 = 0;
    self->unk886 = 0;
    self->unk888 = 0;
    self->unk88A = 0;
    self->touchX = 0xf0;
    self->touchY = 0xaf;
    self->prevTouchX = 0xf0;
    self->prevTouchY = 0xaf;
    self->touchFlags = 0;
    self->score = 0;
    u8 idx = Rand_UpTo(3) * 2;
    self->unk8A0 = s_ConsoleGameB_Init_0[idx];
    self->unk8A2 = s_ConsoleGameB_Init_0[idx + 1];
    self->unk8A4 = self->unk8A0;
    self->unk8A6 = self->unk8A2;
    self->unk898 = 0;
    self->unk899 = 0;
    self->countdown = 0;
    self->unkD51C = 0;
    self->done = 0;
    self->unkD4C8 = 0x18;
    self->unkD4CC = 1;
    self->unkD4C0 = 0;
    self->counters[0] = 0;
    self->counters[1] = 0;
    self->counters[2] = 0;
    self->counters[3] = 0;
    self->counters[4] = 0;
    self->counters[5] = 0;
    self->unkD4C1 = 0;
    self->scale = 0x800;
    self->state = 0;
    self->unkD4C6 = 0;
    self->unkD4C7 = 0;
    self->highScore = GameVar_Get(0xbd);
    MIi_CpuClear16(0x801f, self->screen8B2, 0x600);
    Console_FillScreenBuf(self->screenEB2, 5);
    const char *path3 = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj file3;
    file3.Open(path3);
    FileObj_Seek(&file3, 0x40000, 0);
    file3.Read(0x6000, self->chr74B4);
    MIi_CpuCopy32(G2S_GetBG1CharPtr(), self->chr14B4, 0x6000);
    self->initArg = arg;
    if (arg == -1) {
        self->animalValue = 0;
    } else {
        self->animalValue = g_GameData->animals[arg - 0x37].a.k2.mask;
    }
    ConsoleGameB_CountColours(self);
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->sprites = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    void *q = _Znwm(0x1bd0);
    if (q != NULL) {
        q = TouchFx_ParticlesInit(q);
    }
    self->touchFxParticles = q;
    TouchFx_ParticlesClear(self->touchFxParticles);
}

/* Quit request, see CONSOLE_GAME_A_QUIT. */
#define CONSOLE_GAME_B_QUIT(self)           \
    if ((self)->unk88A == 0) {              \
        if ((self)->unkD4C1 >= 1) {         \
            (self)->unk88A = 1;             \
            Sound_PlaySeq(0xd6, 2);         \
        } else {                            \
            (self)->done = 1;               \
            Fade_Start(6, 1, 0);         \
            (self)->unkD51C = 1;            \
            return;                         \
        }                                   \
    } else if ((self)->unk888 > 1) {        \
        (self)->done = 1;                   \
        (self)->unkD51C = 1;                \
        Fade_Start(6, 1, 0);             \
    }

// 0x02087b10
void ConsoleGameB_Update(ConsoleGameB *self, void *scene) {
    if (self->unkD51C == 1) {
        return;
    }
    if ((g_TouchFlags & 8) && !(g_TouchFlags & 3) && g_TouchX >= 0xd8 && g_TouchX <= 0xf8 &&
        g_TouchY >= 8 && g_TouchY <= 0x18) {
        CONSOLE_GAME_B_QUIT(self)
    }
    if (g_KeysPressed != 0 && (g_KeysPressed & 0x2fff) != 8) {
        CONSOLE_GAME_B_QUIT(self)
    }
    ConsoleGameB_Intro(self);
    if (self->unk886 == 0) {
        return;
    }
    if (self->timeLeft == 0) {
        self->unk88A = 1;
    }
    ConsoleGameB_UpdateResult(self, scene);
    if (self->unk88A == 1) {
        return;
    }
    if ((g_TouchFlags & 0x10) && !(g_TouchFlags & 3)) {
        self->touchX = g_TouchX;
        self->touchY = g_TouchY;
        if (self->touchX < 8) {
            self->touchX = 8;
        } else if (self->touchX > 0xf8) {
            self->touchX = 0xf8;
        }
        if (self->touchY < 8) {
            self->touchY = 8;
        } else if (self->touchY > 0xb8) {
            self->touchY = 0xb8;
        }
        if (!(self->touchFlags & 0x10)) {
            ConsoleGameB_PenAt(self, self->touchX, self->touchY);
        } else {
            ConsoleGameB_PenLine(self, self->prevTouchX, self->prevTouchY, self->touchX, self->touchY);
        }
    }
    self->prevTouchX = self->touchX;
    self->prevTouchY = self->touchY;
    self->touchFlags = g_TouchFlags;
    self->spr04.x = self->touchX << 8;
    self->spr04.y = self->touchY << 8;
    if (self->spr04.unk14[0x13] == 0) {
        SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    }
    if (self->unk898 == 1) {
        self->countdown--;
        self->countdownSecs = self->countdown / 60;
        self->countdownRem = self->countdown % 60;
        if (self->countdownRem == 0) {
            ConsoleGameB_UpdateProgress(self, 1);
        }
        Console_PutTiles(self->screen8B2, 0x26c, 0xc, 2, 2, 9);
        Console_PutTiles(self->screen8B2, 0x26f, 0xa, 1, 2, 9);
        Console_PrintDigits(self->screen8B2, 0x26e, 2, 9, s_Fmt_ConsoleGameB_Update_0, self->countdownSecs);
        Console_PrintDigits(self->screen8B2, 0x270, 2, 9, s_Fmt_ConsoleGameA_Update_2, self->countdownRem);
        Console_DrawFrame(self->screen8B2, 0x1a1, 6, 6, 7);
        Console_PutTiles(self->screenEB2, s_BackgroundState_Draw_0[self->kind], 0x308, 8, 8, 5);
        if (self->countdown - self->countdown / 4 * 4 == 0) {
            self->unk8A6--;
        }
        self->obj48.x = (s16)self->unk8A4 << 8;
        self->obj48.y = (s16)self->unk8A6 << 8;
        if (self->countdown == 0) {
            MIi_CpuClear16(0x801f, self->screen8B2, 0x600);
            Console_PutTiles(self->screen8B2, 0x261, 0x16, 4, 2, 8);
            Console_PutTiles(self->screen8B2, 0x2a1, 0xe, 4, 2, 8);
            Console_PutTiles(self->screen8B2, 0x3b, 0x12, 4, 2, 8);
            Console_DrawFrame(self->screen8B2, 0x1a1, 6, 6, 7);
            self->unk898 = 0;
            u16 t = s_BackgroundState_Draw_0[self->kind];
            Console_PutTiles(self->screenEB2, t, t, 8, 8, 5);
        } else if (self->countdown == 0x3c) {
            self->unk8A4 = 0x200;
        } else if (self->countdown == 0x78) {
            Console_PlayKindJingle(self->kind);
        }
    } else {
        if (self->timeLeft != 0) {
            self->timeLeft--;
        }
        self->timeLeftSecs = self->timeLeft / 60;
        self->timeLeftRem = self->timeLeft % 60;
        if (self->timeLeftRem == 0) {
            ConsoleGameB_UpdateProgress(self, 1);
        }
    }
    Console_PutTiles(self->screen8B2, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen8B2, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timeLeftSecs);
    Console_PrintDigits(self->screen8B2, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timeLeftRem);
    Console_PrintDigits(self->screen8B2, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
    ConsoleGameB_UpdateProgress(self, 0);
    MtxFx22 m;
    fx32 sy = FxSM_Make32(1, (u16)self->scale);
    fx32 sx = FxSM_Make32(1, (u16)self->scale);
    MTX_Scale22_(&m, sx, sy);
    MTX_Transpose22_(&m, &m);
    SetObjAffine((OamAttr *)g_SubOamBuffer, &m);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj48, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj30, 1);
    TouchFx_ParticlesUpdate(self->touchFxParticles);
}

// 0x020882c8
void ConsoleGameB_Draw(ConsoleGameB *self) {
    DC_FlushRange(self->screen8B2, 0x600);
    GXS_LoadBG0Scr(self->screen8B2, 0, 0x600);
    DC_FlushRange(self->screenEB2, 0x600);
    GXS_LoadBG2Scr(self->screenEB2, 0, 0x600);
    DC_FlushRange(self->chr14B4, 0x6000);
    GXS_LoadBG1Char(self->chr14B4, 0, 0x6000);
}

// 0x02088340
void ConsoleGameB_Intro(ConsoleGameB *self) {
    if (self->unk886 == 1) {
        return;
    }
    DC_FlushRange(self->screen8B2, 0x600);
    MIi_CpuClear16(0x801f, self->screen8B2, 0x600);
    Console_PutTiles(self->screen8B2, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen8B2, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen8B2, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen8B2, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen8B2, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, 10);
    Console_PrintDigits(self->screen8B2, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, 0);
    Console_PrintDigits(self->screen8B2, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, 0);
    Console_DrawFrame(self->screen8B2, 0x1a1, 6, 6, 7);
    self->unk884++;
    if (self->unk884 >= 0x5a) {
        self->unk886 = 1;
    } else if (self->unk884 >= 0x3c) {
        Console_PutTiles(self->screen8B2, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->unk884 >= 0x28) {
        Console_PutTiles(self->screen8B2, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->unk884 >= 0x14) {
        Console_PutTiles(self->screen8B2, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen8B2, 0x10d, 0xe8, 4, 6, 8);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
}

/* View of a farm animal record (GameData::animals) for the bits used by game B. */
struct ConsoleAnimalBits {
    u8 unk0[4];
    u16 unk4_0 : 9;
    u16 unk4_9 : 7;  /* 0x4 bits 9-15: product quality */
};

/* Counter k above 80%: score bit, and clears the animal's flag field k (3 bits). */
#define CONSOLE_GAME_B_CHECK(self, k, bit, idx, mask)                                       \
    if ((self)->counters[k] > (self)->targets[k] * 80 / 100) {                               \
        (self)->animalValue += bit;                                                             \
        (self)->unkD4C1++;                                                                  \
        if ((self)->initArg != -1 && (self)->targets[k] != 0) {                             \
            AnimalRec *a = &g_GameData->animals[(self)->initArg - 0x37];                 \
            ((u8 *)a->a.counters)[idx] &= ~(mask);                                          \
        }                                                                                   \
    }

// 0x020885dc
void ConsoleGameB_UpdateResult(ConsoleGameB *self, void *scene) {
    if (self->unk88A == 0) {
        return;
    }
    if (self->unk888 != 300) {
        self->unk888++;
    }
    if (self->unk888 == 1) {
        GameVar_Add(0xb9, 1);
        self->scriptsAllowed = 1;
        Sound_PlaySeq(0xd4, 2);
        MIi_CpuClear16(0x801f, self->screen8B2, 0x600);
        Console_PutTiles(self->screen8B2, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen8B2, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen8B2, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen8B2, 0x108, 0x51, 0xf, 5, 8);
        Console_PutTiles(self->screen8B2, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen8B2, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timeLeftSecs);
        Console_PrintDigits(self->screen8B2, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timeLeftRem);
        Console_PrintDigits(self->screen8B2, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
        Console_DrawFrame(self->screen8B2, 0x1a1, 6, 6, 7);
        self->spr04.x = 0xf000;
        self->spr04.y = 0xaf00;
        u16 t = s_BackgroundState_Draw_0[self->kind];
        Console_PutTiles(self->screenEB2, t, t, 8, 8, 5);
        if (self->highScore < self->score) {
            GameVar_Set(0xbd, self->score);
        }
        self->unkD4C1 = 0;
        CONSOLE_GAME_B_CHECK(self, 0, 1, 0, 7)
        CONSOLE_GAME_B_CHECK(self, 1, 2, 0, 0x38)
        CONSOLE_GAME_B_CHECK(self, 2, 4, 1, 7)
        CONSOLE_GAME_B_CHECK(self, 3, 8, 1, 0x38)
        CONSOLE_GAME_B_CHECK(self, 4, 0x10, 2, 7)
        CONSOLE_GAME_B_CHECK(self, 5, 0x20, 2, 0x38)
        if (self->initArg != -1) {
            AnimalRec *a = &g_GameData->animals[self->initArg - 0x37];
            a->a.k2.mask = (u8)self->animalValue;
            if (self->unkD4C1 != 0) {
                Item item;
                item.id = 0x2e;
                if (self->unkD4C1 >= 5) {
                    item.id = 0x30;
                } else if (self->unkD4C1 >= 3) {
                    item.id = 0x2f;
                } else if (self->unkD4C1 >= 1) {
                    item.id = 0x2e;
                }
                item.variant = ((ConsoleAnimalBits *)&g_GameData->animals[self->initArg - 0x37])->unk4_9;
                item.unk3 = Tool6Level_Get() + 1;
                if (item.unk3 > 99) {
                    item.unk3 = 99;
                }
                Player_SetHeldItem(&item);
            }
        }
    } else if (self->unk888 == 0x5a) {
        if (self->unkD4C1 != 0 && self->initArg != -1) {
            FieldScene_GetEntity(scene, self->initArg)->vfunc14(5, 0x78);
        }
        MIi_CpuClear16(0x801f, self->screen8B2, 0x600);
        Console_PutTiles(self->screen8B2, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen8B2, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen8B2, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen8B2, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen8B2, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timeLeftSecs);
        Console_PrintDigits(self->screen8B2, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timeLeftRem);
        Console_PrintDigits(self->screen8B2, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
        Console_DrawFrame(self->screen8B2, 0x1a1, 6, 6, 7);
        Console_PutTiles(self->screenEB2, s_BackgroundState_Draw_0[self->kind], 0x308, 8, 8, 5);
        if (self->score >= 0x42f7) {
            ConsoleSprites_Start(self->sprites, s_ConsoleGameA_UpdateResult_3[self->kind * 8], 8);
        } else if (self->score >= 10000) {
            ConsoleSprites_Start(self->sprites, s_ConsoleGameA_UpdateResult_3[self->kind * 8 + 4], 4);
        } else if (self->score >= 4000) {
            ConsoleSprites_Start(self->sprites, s_ConsoleGameA_UpdateResult_3[self->kind * 8], 4);
        } else {
            ConsoleSprites_Start(self->sprites, s_ConsoleGameA_UpdateResult_3[self->kind * 8], 0);
        }
        self->unkD4C0 = 1;
        Console_PlayKindJingle(self->kind);
    } else if (self->unk888 == 0xd2) {
        if (self->highScore < self->score) {
            Console_PutTiles(self->screenEB2, s_BackgroundState_Draw_0[self->kind], 0x310, 8, 8, 5);
            Console_PutTiles(self->screen8B2, 0x47, 0xec, 0x11, 3, 8);
            Console_PutTiles(self->screen8B2, 0x268, 0xa, 1, 2, 8);
            Console_PrintDigits(self->screen8B2, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timeLeftSecs);
            Console_PrintDigits(self->screen8B2, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timeLeftRem);
            Console_PrintDigits(self->screen8B2, 0x2a6, 5, 9, s_Fmt_ConsoleGameA_Update_0, self->score);
            Console_DrawFrame(self->screen8B2, 0x1a1, 6, 6, 7);
            Sound_PlaySeq(0xc5, 2);
        }
    } else if (self->unk888 == 0x10e) {
        if (self->highScore < self->score) {
            self->unkD4C0 = 2;
            TouchFx_SpritesReset(self->touchFxSprites);
            Sound_PlaySeq(0xd7, 2);
        }
    }
    MtxFx22 m;
    fx32 sy = FxSM_Make32(1, (u16)self->scale);
    fx32 sx = FxSM_Make32(1, (u16)self->scale);
    MTX_Scale22_(&m, sx, sy);
    MTX_Transpose22_(&m, &m);
    SetObjAffine((OamAttr *)g_SubOamBuffer, &m);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj30, 1);
    if (self->unkD4C0 >= 1) {
        ConsoleSprites_Update(self->sprites);
    }
    if (self->unkD4C0 >= 2) {
        TouchFx_SpritesUpdate(self->touchFxSprites);
    }
}

/* u32 view of the two character buffers of ConsoleGameB (declared u8[0x6000] in the header) [EX]. */
struct CGBChr {
    u8 pad[0x14B4];
    u32 chr14B4[0x1800];
    u32 chr74B4[0x1800];
};
// 0x02089148
void ConsoleGameB_PenAt(ConsoleGameB *self, u16 x, u16 y) {
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if ((((CGBChr *)self)->chr74B4[col + row + line] >> bit) & 0xf) {
        SpriteAnim_TickOnce(&self->spr04.unk10);
    } else {
        SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    }
    u8 got = self->unk899;
    u16 bx = self->unk8A0;
    u16 by = self->unk8A2;
    u8 i;
    for (i = 0; i < 21; i++) {
        if (!got && x >= bx - 2 && x <= bx + 2 && y >= by - 2 && y <= by + 2) {
            self->unk898 = 1;
            self->unk899 = 1;
            self->countdown = 0xb4;
        }
        s16 c = x & ~7;
        s16 b = x - (x & ~7);
        b = b << 2;
        s16 r = (y >> 3) << 8;
        s16 l = y - (y & ~7);
        u32 v = (((CGBChr *)self)->chr14B4[c + r + l] >> b) & 0xf;
        if (v) {
            self->score++;
            ((CGBChr *)self)->chr14B4[c + r + l] -= v << b;
            u32 color = (((CGBChr *)self)->chr74B4[c + r + l] >> b) & 0xf;
            if (color == 3) {
                color = 4;
            } else if (color == 4) {
                color = 8;
            } else if (color == 5) {
                color = 0x10;
            } else if (color == 6) {
                color = 0x20;
            } else if (color == 7) {
                color = 0x40;
            } else if (color == 8) {
                color = 0x80;
            } else if (color == 9) {
                color = 0x100;
            } else if (color == 10) {
                color = 0x200;
            } else if (color == 11) {
                color = 0x400;
            } else if (color == 12) {
                color = 0x800;
            } else if (color == 13) {
                color = 0x1000;
            } else if (color == 14) {
                color = 0x2000;
            } else if (color == 15) {
                color = 0x4000;
            }
            if (color == (color & self->colourMasks[0])) {
                self->counters[0]++;
            }
            if (color == (color & self->colourMasks[1])) {
                self->counters[1]++;
            }
            if (color == (color & self->colourMasks[2])) {
                self->counters[2]++;
            }
            if (color == (color & self->colourMasks[3])) {
                self->counters[3]++;
            }
            if (color == (color & self->colourMasks[4])) {
                self->counters[4]++;
            }
            if (color == (color & self->colourMasks[5])) {
                self->counters[5]++;
            }
        }
        if (i == 0) {
            y--;
        } else if (i == 1) {
            x++;
        } else if (i == 2) {
            y++;
        } else if (i == 3) {
            y++;
        } else if (i == 4) {
            x--;
        } else if (i == 5) {
            x--;
        } else if (i == 6) {
            y--;
        } else if (i == 7) {
            y--;
        } else if (i == 8) {
            x--;
        } else if (i == 9) {
            y++;
        } else if (i == 10) {
            y++;
        } else if (i == 11) {
            x++;
            y++;
        } else if (i == 12) {
            x++;
        } else if (i == 13) {
            x++;
        } else if (i == 14) {
            x++;
            y--;
        } else if (i == 15) {
            y--;
        } else if (i == 16) {
            y--;
        } else if (i == 17) {
            x--;
            y--;
        } else if (i == 18) {
            x--;
        } else if (i == 19) {
            x--;
        }
    }
    for (;;) {
        if (self->score < (u32)self->unkD4C8) {
            return;
        }
        TouchFx_ParticlesSpawn(self->touchFxParticles, x, y, (s16)self->unkD4CC);
        self->unkD4CC = Rand_UpTo(2) + 1;
        self->unkD4C8 += self->unkD4CC << 8;
        Sound_PlaySeq(0x9e, 2);
    }
}

// 0x020896f0
void ConsoleGameB_PenLine(ConsoleGameB *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx;
    int sy;
    sx = 1;
    dx = x1 - x0;
    sy = 1;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        err = dx >> 1;
        for (int i = 0; i < dx; i++) {
            ConsoleGameB_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        err = dy >> 1;
        for (int i = 0; i < dy; i++) {
            ConsoleGameB_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

/*
 * Colour counters [BG, CD] (generated code):
 * animalValue = 6 "present" colour bits; colours 7..15 are pairs/quads of them. colourMasks[i] = mask of the
 * colours that still count for colour i, then every 4bpp pixel of chr74B4 whose colour is present is
 * erased from chr14B4 and each pixel is counted into targets[i] for every mask holding its colour.
 * Matching forms (bit tests as `(f & bit)`, colour values as ternaries, `v1 = (f & 1) ? 1 : v1`):
 * see the generator's docstring and idioms/regalloc.md [CD].
 */
// 0x02089800
void ConsoleGameB_CountColours(ConsoleGameB *self) {
    int v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15;
    s16 x, k, y;
    u32 *dst = (u32 *)self->chr14B4;
    u32 *src = (u32 *)self->chr74B4;
    int f = self->animalValue;
    v1 = 0;
    self->targets[0] = v1;
    self->targets[1] = v1;
    self->targets[2] = v1;
    self->targets[3] = v1;
    self->targets[4] = v1;
    self->targets[5] = v1;
    v1 = (f & 1) ? 1 : v1;
    v2 = (f & 2) ? 2 : 0;
    v3 = (f & 4) ? 3 : 0;
    v4 = (f & 8) ? 4 : 0;
    v5 = (f & 0x10) ? 5 : 0;
    v6 = (f & 0x20) ? 6 : 0;
    v7 = (f & 1) && (f & 8) ? 7 : 0;
    v8 = (f & 1) && (f & 2) ? 8 : 0;
    v9 = (f & 8) && (f & 0x10) ? 9 : 0;
    v10 = (f & 2) && (f & 0x10) ? 10 : 0;
    v11 = (f & 2) && (f & 4) ? 11 : 0;
    v12 = (f & 0x10) && (f & 0x20) ? 12 : 0;
    v13 = (f & 4) && (f & 0x20) ? 13 : 0;
    v14 = (f & 1) && (f & 2) && (f & 8) && (f & 0x10) ? 14 : 0;
    v15 = (f & 2) && (f & 4) && (f & 0x10) && (f & 0x20) ? 15 : 0;
    self->colourMasks[0] = !(f & 1);
    self->colourMasks[1] = (f & 2) ? 0 : 0x2;
    self->colourMasks[2] = (f & 4) ? 0 : 0x4;
    self->colourMasks[3] = (f & 8) ? 0 : 0x8;
    self->colourMasks[4] = (f & 0x10) ? 0 : 0x10;
    self->colourMasks[5] = (f & 0x20) ? 0 : 0x20;
    if (!((f & 1) && (f & 8))) {
        if (f & 1) {
            self->colourMasks[3] |= 0x40;
        } else if (f & 8) {
            self->colourMasks[0] |= 0x40;
        } else {
            self->colourMasks[3] |= 0x40;
        }
    }
    if (!((f & 1) && (f & 2))) {
        if (f & 1) {
            self->colourMasks[1] |= 0x80;
        } else {
            self->colourMasks[0] |= 0x80;
        }
    }
    if (!((f & 8) && (f & 0x10))) {
        if (f & 8) {
            self->colourMasks[4] |= 0x100;
        } else if (f & 0x10) {
            self->colourMasks[3] |= 0x100;
        } else {
            self->colourMasks[4] |= 0x100;
        }
    }
    if (!((f & 2) && (f & 4))) {
        if (f & 2) {
            self->colourMasks[2] |= 0x400;
        } else {
            self->colourMasks[1] |= 0x400;
        }
    }
    if (!((f & 0x10) && (f & 0x20))) {
        if (f & 0x10) {
            self->colourMasks[5] |= 0x800;
        } else if (f & 0x20) {
            self->colourMasks[4] |= 0x800;
        } else {
            self->colourMasks[5] |= 0x800;
        }
    }
    if (!((f & 4) && (f & 0x20))) {
        if (f & 4) {
            self->colourMasks[5] |= 0x1000;
        } else {
            self->colourMasks[2] |= 0x1000;
        }
    }
    if (!((f & 2) && (f & 0x10))) {
        if (f & 2) {
            self->colourMasks[4] |= 0x200;
        } else if (f & 0x10) {
            self->colourMasks[1] |= 0x200;
        } else if ((f & 1) && (f & 0x20)) {
            self->colourMasks[1] |= 0x200;
        } else if (f & 1) {
            self->colourMasks[4] |= 0x200;
        } else {
            self->colourMasks[1] |= 0x200;
        }
    }
    if (!((f & 1) && (f & 2) && (f & 8) && (f & 0x10))) {
        if ((f & 2) && (f & 8) && (f & 0x10)) {
            self->colourMasks[0] |= 0x2000;
        } else if ((f & 1) && (f & 8) && (f & 0x10)) {
            self->colourMasks[1] |= 0x2000;
        } else if ((f & 1) && (f & 2) && (f & 0x10)) {
            self->colourMasks[3] |= 0x2000;
        } else if ((f & 1) && (f & 2) && (f & 8)) {
            self->colourMasks[4] |= 0x2000;
        } else if ((f & 1) && (f & 2)) {
            self->colourMasks[3] |= 0x2000;
        } else if ((f & 2) && (f & 0x10)) {
            self->colourMasks[0] |= 0x2000;
        } else if ((f & 8) && (f & 0x10)) {
            self->colourMasks[0] |= 0x2000;
        } else if ((f & 1) && (f & 4)) {
            self->colourMasks[4] |= 0x2000;
        } else if ((f & 1) && (f & 0x10)) {
            self->colourMasks[3] |= 0x2000;
        } else if ((f & 2) && (f & 8)) {
            self->colourMasks[0] |= 0x2000;
        } else if (f & 1) {
            self->colourMasks[4] |= 0x2000;
        } else if (f & 2) {
            self->colourMasks[3] |= 0x2000;
        } else if (f & 8) {
            self->colourMasks[4] |= 0x2000;
        } else if (f & 0x10) {
            self->colourMasks[0] |= 0x2000;
        } else {
            self->colourMasks[3] |= 0x2000;
        }
    }
    if (!((f & 2) && (f & 4) && (f & 0x10) && (f & 0x20))) {
        if ((f & 4) && (f & 0x10) && (f & 0x20)) {
            self->colourMasks[1] |= 0x4000;
        } else if ((f & 2) && (f & 0x10) && (f & 0x20)) {
            self->colourMasks[2] |= 0x4000;
        } else if ((f & 2) && (f & 4) && (f & 0x20)) {
            self->colourMasks[4] |= 0x4000;
        } else if ((f & 2) && (f & 4) && (f & 0x10)) {
            self->colourMasks[5] |= 0x4000;
        } else if ((f & 2) && (f & 4)) {
            self->colourMasks[5] |= 0x4000;
        } else if ((f & 4) && (f & 0x20)) {
            self->colourMasks[1] |= 0x4000;
        } else if ((f & 0x10) && (f & 0x20)) {
            self->colourMasks[2] |= 0x4000;
        } else if ((f & 2) && (f & 0x10)) {
            self->colourMasks[5] |= 0x4000;
        } else if ((f & 2) && (f & 0x20)) {
            self->colourMasks[2] |= 0x4000;
        } else if ((f & 4) && (f & 0x10)) {
            self->colourMasks[5] |= 0x4000;
        } else if (f & 2) {
            self->colourMasks[5] |= 0x4000;
        } else if (f & 4) {
            self->colourMasks[1] |= 0x4000;
        } else {
            self->colourMasks[2] |= 0x4000;
        }
    }
    for (k = 0; k < 0x300; k++) {
        for (y = 0; y < 8; y++) {
            for (x = 0; x < 8; x++) {
                int v = (src[k * 8 + y] >> (x * 4)) & 0xf;
                if (v == v1) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v2) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v3) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v4) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v5) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v6) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v7) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v8) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v9) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v10) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v11) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v12) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v13) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v14) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                } else if (v == v15) {
                    dst[k * 8 + y] -= ((dst[k * 8 + y] >> (x * 4)) & 0xf) << (x * 4);
                }
                if (v == 1) {
                    if ((self->colourMasks[0] & 0x1) == 0x1) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x1) == 0x1) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x1) == 0x1) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x1) == 0x1) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x1) == 0x1) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x1) == 0x1) {
                        self->targets[5]++;
                    }
                } else if (v == 2) {
                    if ((self->colourMasks[0] & 0x2) == 0x2) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x2) == 0x2) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x2) == 0x2) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x2) == 0x2) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x2) == 0x2) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x2) == 0x2) {
                        self->targets[5]++;
                    }
                } else if (v == 3) {
                    if ((self->colourMasks[0] & 0x4) == 0x4) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x4) == 0x4) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x4) == 0x4) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x4) == 0x4) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x4) == 0x4) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x4) == 0x4) {
                        self->targets[5]++;
                    }
                } else if (v == 4) {
                    if ((self->colourMasks[0] & 0x8) == 0x8) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x8) == 0x8) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x8) == 0x8) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x8) == 0x8) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x8) == 0x8) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x8) == 0x8) {
                        self->targets[5]++;
                    }
                } else if (v == 5) {
                    if ((self->colourMasks[0] & 0x10) == 0x10) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x10) == 0x10) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x10) == 0x10) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x10) == 0x10) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x10) == 0x10) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x10) == 0x10) {
                        self->targets[5]++;
                    }
                } else if (v == 6) {
                    if ((self->colourMasks[0] & 0x20) == 0x20) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x20) == 0x20) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x20) == 0x20) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x20) == 0x20) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x20) == 0x20) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x20) == 0x20) {
                        self->targets[5]++;
                    }
                } else if (v == 7) {
                    if ((self->colourMasks[0] & 0x40) == 0x40) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x40) == 0x40) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x40) == 0x40) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x40) == 0x40) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x40) == 0x40) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x40) == 0x40) {
                        self->targets[5]++;
                    }
                } else if (v == 8) {
                    if ((self->colourMasks[0] & 0x80) == 0x80) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x80) == 0x80) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x80) == 0x80) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x80) == 0x80) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x80) == 0x80) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x80) == 0x80) {
                        self->targets[5]++;
                    }
                } else if (v == 9) {
                    if ((self->colourMasks[0] & 0x100) == 0x100) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x100) == 0x100) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x100) == 0x100) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x100) == 0x100) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x100) == 0x100) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x100) == 0x100) {
                        self->targets[5]++;
                    }
                } else if (v == 10) {
                    if ((self->colourMasks[0] & 0x200) == 0x200) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x200) == 0x200) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x200) == 0x200) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x200) == 0x200) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x200) == 0x200) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x200) == 0x200) {
                        self->targets[5]++;
                    }
                } else if (v == 11) {
                    if ((self->colourMasks[0] & 0x400) == 0x400) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x400) == 0x400) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x400) == 0x400) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x400) == 0x400) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x400) == 0x400) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x400) == 0x400) {
                        self->targets[5]++;
                    }
                } else if (v == 12) {
                    if ((self->colourMasks[0] & 0x800) == 0x800) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x800) == 0x800) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x800) == 0x800) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x800) == 0x800) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x800) == 0x800) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x800) == 0x800) {
                        self->targets[5]++;
                    }
                } else if (v == 13) {
                    if ((self->colourMasks[0] & 0x1000) == 0x1000) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x1000) == 0x1000) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x1000) == 0x1000) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x1000) == 0x1000) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x1000) == 0x1000) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x1000) == 0x1000) {
                        self->targets[5]++;
                    }
                } else if (v == 14) {
                    if ((self->colourMasks[0] & 0x2000) == 0x2000) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x2000) == 0x2000) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x2000) == 0x2000) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x2000) == 0x2000) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x2000) == 0x2000) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x2000) == 0x2000) {
                        self->targets[5]++;
                    }
                } else if (v == 15) {
                    if ((self->colourMasks[0] & 0x4000) == 0x4000) {
                        self->targets[0]++;
                    }
                    if ((self->colourMasks[1] & 0x4000) == 0x4000) {
                        self->targets[1]++;
                    }
                    if ((self->colourMasks[2] & 0x4000) == 0x4000) {
                        self->targets[2]++;
                    }
                    if ((self->colourMasks[3] & 0x4000) == 0x4000) {
                        self->targets[3]++;
                    }
                    if ((self->colourMasks[4] & 0x4000) == 0x4000) {
                        self->targets[4]++;
                    }
                    if ((self->colourMasks[5] & 0x4000) == 0x4000) {
                        self->targets[5]++;
                    }
                }
            }
        }
    }
}

// 0x0208acf0
void ConsoleGameB_UpdateProgress(ConsoleGameB *self, int arg) {
    self->unkD4C1 = 0;
    if (self->counters[0] > self->targets[0] * 80 / 100) {
        self->unkD4C1++;
    }
    if (self->counters[1] > self->targets[1] * 80 / 100) {
        self->unkD4C1++;
    }
    if (self->counters[2] > self->targets[2] * 80 / 100) {
        self->unkD4C1++;
    }
    if (self->counters[3] > self->targets[3] * 80 / 100) {
        self->unkD4C1++;
    }
    if (self->counters[4] > self->targets[4] * 80 / 100) {
        self->unkD4C1++;
    }
    if (self->counters[5] > self->targets[5] * 80 / 100) {
        self->unkD4C1++;
    }
    if (self->unkD4C1 >= 5) {
        if (self->state == 1) {
            self->obj30.unk12 = 0x3f8;
            self->obj30.unk14 = 0x81f8;
            self->obj30.unk16 = 0x6306;
            self->obj60.unk12 = 0xf8;
            self->obj60.unk14 = 0x41f8;
            self->obj60.unk16 = 0xa340;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0x800;
                self->state = 2;
            }
        } else if (self->state == 2) {
            self->obj30.y = 0x6500;
            self->obj30.unk12 = 0x3f8;
            self->obj30.unk14 = 0x81f8;
            self->obj30.unk16 = 0x630a;
            self->obj60.unk12 = 0xf8;
            self->obj60.unk14 = 0x41f8;
            self->obj60.unk16 = 0xa342;
            self->scale -= 300;
            if (self->scale < 0 && self->scale == 0) {
                self->scale = 0x800;
                self->state = 3;
            }
        } else if (self->state == 3) {
            self->obj30.y = 0x6800;
            if (!self->unkD4C7) {
                self->unkD4C7 = 1;
                self->scale = 0x800;
            }
            self->obj30.unk12 = 0x3f8;
            self->obj30.unk14 = 0x81f8;
            self->obj30.unk16 = 0x630e;
            self->obj60.unk12 = 0xf8;
            self->obj60.unk14 = 0x41f8;
            self->obj60.unk16 = 0xa344;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0;
                self->state = 4;
            }
        }
    } else if (self->unkD4C1 >= 3) {
        if (self->state == 1) {
            self->obj30.unk12 = 0x3f8;
            self->obj30.unk14 = 0x81f8;
            self->obj30.unk16 = 0x6306;
            self->obj60.unk12 = 0xf8;
            self->obj60.unk14 = 0x41f8;
            self->obj60.unk16 = 0xa340;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0x800;
                self->state = 2;
            }
        } else if (self->state == 2) {
            self->obj30.y = 0x6500;
            if (!self->unkD4C6) {
                self->unkD4C6 = 1;
                self->scale = 0x800;
            }
            self->obj30.unk12 = 0x3f8;
            self->obj30.unk14 = 0x81f8;
            self->obj30.unk16 = 0x630a;
            self->obj60.unk12 = 0xf8;
            self->obj60.unk14 = 0x41f8;
            self->obj60.unk16 = 0xa342;
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0;
                self->state = 3;
            }
        }
    } else if (self->unkD4C1 >= 1) {
        self->state = 1;
        self->obj30.unk12 = 0x3f8;
        self->obj30.unk14 = 0x81f8;
        self->obj30.unk16 = 0x6306;
        self->obj60.unk12 = 0xf8;
        self->obj60.unk14 = 0x41f8;
        self->obj60.unk16 = 0xa340;
        if (self->state == 1) {
            self->scale -= 300;
            if (self->scale < 0) {
                self->scale = 0;
                self->state = 2;
            }
        }
    }
}

// 0x0208b114
ConsoleGameC *ConsoleGameC_Construct(ConsoleGameC *self) {
    self->vtable = vtbl_ConsoleGameC;
    ConsoleSprite_Construct(&self->spr04);
    ConsoleSprite_Construct(&self->spr30);
    ConsoleSprite_Construct(&self->spr5C);
    ConsoleSprite_Construct(&self->spr88);
    ConsoleObj_Construct(&self->objB4);
    return self;
}

// 0x0208b19c
ConsoleGameC *ConsoleGameC_Dtor(ConsoleGameC *self) {
    ConsoleGameC_Destroy(self);
    return self;
}

// 0x0208b1f8
ConsoleGameC *ConsoleGameC_DeletingDtor(ConsoleGameC *self) {
    ConsoleGameC_Destroy(self);
    _ZdlPv(self);
    return self;
}

static inline void ConsoleGameD_Destroy(ConsoleGameD *self) {
    self->vtable = vtbl_ConsoleGameD;
    void *q = self->touchFxRising;
    if (q != NULL) {
        TouchFx_RisingDestroy(q);
        _ZdlPv(q);
    }
    ConsoleSprites *p = self->touchFxSprites;
    if (p != NULL) {
        HighScoreFx_Dtor(p);
        _ZdlPv(p);
    }
    p = self->sprites;
    if (p != NULL) {
        ConsoleSprites_Dtor(p);
        _ZdlPv(p);
    }
}

// 0x0208b25c
/* Init (slot 2): sprites and animations, counters, BG screens and the drawing BG. */
void ConsoleGameC_Init(ConsoleGameC *self, int kind, int arg) {
    self->arg = arg;
    self->kind = kind;
    self->scriptsAllowed = 0;
    SpriteMgr_SetMargins(g_SpriteMgr, 8, 8, 8, 8);

    const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj f1;
    f1.Open(path);
    FileObj_Seek(&f1, 0x18b620, 0);
    f1.Read(0x30, self->anim0CC);
    SpriteAnim_Init(&self->spr04.unk10, self->anim0CC);
    self->spr04.unk14[9] = 0;
    SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    self->spr04.unk14[8] = 0;
    self->spr04.x = 0xf000;
    self->spr04.y = 0xaf00;
    self->spr04.unk0E = 1;

    path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj f2;
    f2.Open(path);
    FileObj_Seek(&f2, 0x18b768, 0);
    f2.Read(0x17e, self->anim4CC);
    SpriteAnim_Init(&self->spr30.unk10, self->anim4CC);
    self->spr30.unk14[9] = 0;
    SpriteAnim_Play(&self->spr30.unk10, 0, 0);
    self->spr30.unk14[8] = 0;
    self->spr30.x = 0x7a00;
    self->spr30.y = 0xba00;
    self->spr30.unk0E = 1;
    SpriteAnim_Init(&self->spr5C.unk10, self->anim4CC);
    self->spr5C.unk14[9] = 0;
    SpriteAnim_Play(&self->spr5C.unk10, 2, 0);
    self->spr5C.unk14[8] = 0;
    self->spr5C.x = 0x7a00;
    self->spr5C.y = 0xba00;
    self->spr5C.unk0E = 0;

    path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj f3;
    f3.Open(path);
    FileObj_Seek(&f3, 0x18ba24, 0);
    f3.Read(0x644, self->anim8CC);
    SpriteAnim_Init(&self->spr88.unk10, self->anim8CC);
    self->spr88.unk14[9] = 0;
    SpriteAnim_Play(&self->spr88.unk10, 0, 0);
    self->spr88.unk14[8] = 0;
    self->spr88.unk14[0x11] = 0;
    self->spr88.x = 0xc00;
    self->spr88.y = 0x6800;
    self->spr88.unk0C = 0;

    self->objB4.x = 0x2400;
    self->objB4.y = 0x8500;
    self->objB4.unk12 = 0xf8;
    self->objB4.unk14 = 0x1f8;
    self->objB4.unk16 = 0xa0a0;
    self->timer = 600;
    self->timerSecs = 0;
    self->timerRem = 0;
    self->introTimer = 0;
    self->introDone = 0;
    self->unk28E0 = 0;
    self->unk28E2 = 0;
    self->touchX = 0xf0;
    self->touchY = 0xaf;
    self->prevTouchX = 0xf0;
    self->prevTouchY = 0xaf;
    self->unk28EC = 0;
    self->penX = 0xf0;
    self->penY = 0xaf;
    self->penCount = 0;
    self->nextHits = 0x96;
    self->score = 0;
    self->unk9508 = 0;
    self->done = 0;
    self->unk28F8 = GameVar_Get(0xbc);
    MIi_CpuClear16(0x801f, self->screen28FA, 0x600);
    Console_FillScreenBuf(self->screen2EFA, 5);

    path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj f4;
    f4.Open(path);
    FileObj_Seek(&f4, 0x38000, 0);
    f4.Read(0x6000, self->chr34FC);
    self->unk28CC = 0;
    self->unk28CE = 0;
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->sprites = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    self->unk9504 = 0;
    self->level = 0;
}

/* Quit request of game C (as CONSOLE_GAME_A_QUIT; quits at once below 500 points). */
#define CONSOLE_GAME_C_QUIT(self)           \
    if ((self)->unk28E2 == 0) {             \
        if ((self)->score >= 500) {         \
            (self)->unk28E2 = 1;            \
            Sound_PlaySeq(0xd6, 2);         \
        } else {                            \
            (self)->done = 1;               \
            Fade_Start(6, 1, 0);         \
            (self)->unk9508 = 1;            \
            return;                         \
        }                                   \
    } else if ((self)->unk28E0 > 1) {       \
        (self)->done = 1;                   \
        (self)->unk9508 = 1;                \
        Fade_Start(6, 1, 0);             \
    }

// 0x0208b678
/* Update (slot 3): quit requests, intro, game step, pen input, timer and score display. */
void ConsoleGameC_Update(ConsoleGameC *self, void *scene) {
    if (self->unk9508 == 1) {
        return;
    }
    if ((g_TouchFlags & 8) && !(g_TouchFlags & 3) && g_TouchX >= 0xd8 && g_TouchX <= 0xf8 &&
        g_TouchY >= 8 && g_TouchY <= 0x18) {
        CONSOLE_GAME_C_QUIT(self)
    }
    if (g_KeysPressed != 0 && (g_KeysPressed & 0x2fff) != 8) {
        CONSOLE_GAME_C_QUIT(self)
    }
    ConsoleGameC_Intro(self);
    if (self->introDone == 0) {
        return;
    }
    if (self->timer == 0) {
        self->unk28E2 = 1;
    }
    ConsoleGameC_UpdateResult(self, scene);
    if (self->unk28E2 == 1 || self->done == 1) {
        return;
    }
    if ((g_TouchFlags & 0x10) && !(g_TouchFlags & 3)) {
        self->touchX = g_TouchX;
        self->touchY = g_TouchY;
        if (self->touchX < 8) {
            self->touchX = 8;
        } else if (self->touchX > 0xf8) {
            self->touchX = 0xf8;
        }
        if (self->touchY < 8) {
            self->touchY = 8;
        } else if (self->touchY > 0xb8) {
            self->touchY = 0xb8;
        }
        if (!(self->unk28EC & 0x10)) {
            ConsoleGameC_PenAt(self, self->touchX, self->touchY);
        } else {
            ConsoleGameC_PenLine(self, self->prevTouchX, self->prevTouchY, self->touchX, self->touchY);
        }
    }
    if (!self->spr04.unk14[0x13]) {
        SpriteAnim_Play(&self->spr04.unk10, 0, 0);
    }
    ConsoleGameC_UpdateScore(self);
    self->prevTouchX = self->touchX;
    self->prevTouchY = self->touchY;
    self->unk28EC = g_TouchFlags;
    self->spr04.x = self->touchX << 8;
    self->spr04.y = self->touchY << 8;
    if (self->timer != 0) {
        self->timer--;
    }
    self->timerSecs = (u32)self->timer / 60;
    self->timerRem = (u32)self->timer % 60;
    Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timerSecs);
    Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timerRem);
    Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7e, &self->spr30, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr5C, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objB4, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
}

// 0x0208bb28
void ConsoleGameC_Draw(ConsoleGameC *self) {
    DC_FlushRange(self->screen28FA, 0x600);
    GXS_LoadBG0Scr(self->screen28FA, 0, 0x600);
    DC_FlushRange(self->screen2EFA, 0x600);
    GXS_LoadBG2Scr(self->screen2EFA, 0, 0x600);
}

// 0x0208bb7c
/* Intro screen: title texts, then the 3-2-1 countdown, until introDone. */
void ConsoleGameC_Intro(ConsoleGameC *self) {
    if (self->introDone == 1) {
        return;
    }
    DC_FlushRange(self->screen28FA, 0x600);
    MIi_CpuClear16(0x801f, self->screen28FA, 0x600);
    Console_PutTiles(self->screen28FA, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, 10);
    Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, 0);
    Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, 0);
    Console_DrawFrame(self->screen28FA, 0x181, 7, 7, 7);
    self->introTimer++;
    if (self->introTimer >= 0x5a) {
        self->introDone = 1;
    } else if (self->introTimer >= 0x3c) {
        Console_PutTiles(self->screen28FA, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->introTimer >= 0x28) {
        Console_PutTiles(self->screen28FA, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->introTimer >= 0x14) {
        Console_PutTiles(self->screen28FA, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen28FA, 0x10d, 0xe8, 4, 6, 8);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr30, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
}

// 0x0208be44
/* Game step after time-out / quit: result screens, high score, prize item, sprite rewards. */
void ConsoleGameC_UpdateResult(ConsoleGameC *self, void *scene) {
    if (self->unk28E2 == 0) {
        return;
    }
    ConsoleGameC_UpdateScore(self);
    if (self->unk28CC != 0 || self->unk28CE != 0) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7e, &self->spr30, 0);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr5C, 0);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objB4, 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
        return;
    }
    if (self->unk28E0 != 300) {
        self->unk28E0++;
    }
    if (self->unk28E0 == 1) {
        if (self->score >= 500 && self->arg != -1) {
            GameVar_Add(0xb8, 1);
            self->scriptsAllowed = 1;
            FarmAnimal_ListMilk((u8 *)scene + 0x35c8, self->arg);
        }
        Sound_PlaySeq(0xd4, 2);
        MIi_CpuClear16(0x801f, self->screen28FA, 0x600);
        Console_PutTiles(self->screen28FA, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen28FA, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen28FA, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen28FA, 0x108, 0x51, 0xf, 5, 8);
        Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timerSecs);
        Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timerRem);
        Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
        Console_DrawFrame(self->screen28FA, 0x181, 7, 7, 7);
        self->spr04.x = 0xf000;
        self->spr04.y = 0xaf00;
        if (self->unk28F8 < self->score) {
            GameVar_Set(0xbc, self->score);
        }
        if (self->arg != -1 && self->score > 2999) {
            Item item;
            item.id = 0x16f;
            if (self->score >= 22500) {
                item.id = 0x171;
            } else if (self->score >= 10000) {
                item.id = 0x170;
            } else if (self->score >= 3000) {
                item.id = 0x16f;
            }
            item.variant = g_GameData->animals[self->arg - 0x37].productVariant;
            item.unk3 = Tool7Level_Get() + 1;
            if (item.unk3 > 99) {
                item.unk3 = 99;
            }
            Player_SetHeldItem(&item);
        }
    } else if (self->unk28E0 == 0x5a) {
        if (self->score >= 500 && self->arg != -1) {
            FieldScene_GetEntity(scene, self->arg)->vfunc14(1, 0x78);
        }
        MIi_CpuClear16(0x801f, self->screen28FA, 0x600);
        Console_PutTiles(self->screen28FA, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen28FA, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen28FA, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timerSecs);
        Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timerRem);
        Console_PrintDigits(self->screen28FA, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
        Console_DrawFrame(self->screen28FA, 0x181, 7, 7, 7);
        Console_PutTiles(self->screen2EFA, s_BackgroundState_Draw_0[self->kind], 0x308, 8, 8, 5);
        if (self->score >= 22500) {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8], 8);
        } else if (self->score >= 10000) {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8 + 4], 4);
        } else if (self->score >= 3000) {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8], 4);
        } else {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8], 0);
        }
        self->unk9504 = 1;
        Console_PlayKindJingle(self->kind);
    } else if (self->unk28E0 == 0xd2) {
        if (self->unk28F8 < self->score) {
            Console_PutTiles(self->screen28FA, 0x47, 0xec, 0x11, 3, 8);
            Console_PutTiles(self->screen28FA, 0x268, 0xa, 1, 2, 8);
            Console_PrintDigits(self->screen28FA, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->timerSecs);
            Console_PrintDigits(self->screen28FA, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->timerRem);
            Console_PrintDigits(self->screen28FA, 0x2a6, 5, 9, s_Fmt_ConsoleGameA_Update_0, self->score);
            Console_DrawFrame(self->screen28FA, 0x181, 7, 7, 7);
            Console_PutTiles(self->screen2EFA, s_BackgroundState_Draw_0[self->kind], 0x310, 8, 8, 5);
            self->spr30.unk0C = 1;
            Sound_PlaySeq(0xc5, 2);
        }
    } else if (self->unk28E0 == 0x10e) {
        if (self->unk28F8 < self->score) {
            self->unk9504 = 2;
            TouchFx_SpritesReset(self->touchFxSprites);
            Sound_PlaySeq(0xd7, 2);
        }
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr04, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objB4, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr88, 0);
    if (self->unk9504 >= 1) {
        ConsoleSprites_Update(self->sprites);
    }
    if (self->unk9504 >= 2) {
        TouchFx_SpritesUpdate(self->touchFxSprites);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0, &self->spr30, 0);
}

// 0x0208c6d8
void ConsoleGameC_PenAt(ConsoleGameC *self, int x, int y) {
    SpriteAnim_TickOnce(&self->spr04.unk10);
    if (self->penX - 2 < x && self->penX + 2 > x && self->penY - 2 < y && self->penY + 2 > y) {
        return;
    }
    /* Pixel test as in ConsoleScreenGameD_PenAt [EX]. */
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if ((self->chr34FC[col + row + line] >> bit) & 0xf) {
        self->penCount++;
        self->penX = x;
        self->penY = y;
    }
}

// 0x0208c79c
/* Draws a line of pen points from (x0, y0) to (x1, y1) (Bresenham). */
void ConsoleGameC_PenLine(ConsoleGameC *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx = 1;
    int sy = 1;
    dx = x1 - x0;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        err = dx >> 1;
        for (int i = 0; i < dx; i++) {
            ConsoleGameC_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        err = dy >> 1;
        for (int i = 0; i < dy; i++) {
            ConsoleGameC_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

// 0x0208c8ac
/* Score: every 100 pen hits give 500 points; level-up animations and the score medal. */
void ConsoleGameC_UpdateScore(ConsoleGameC *self) {
    if (self->penCount >= self->nextHits) {
        self->nextHits += 100;
        self->score += 500;
        self->level = self->score / 500;
        if (self->level > 31) {
            self->level = 31;
        }
        self->spr88.unk14[0x11] = self->level;
        if (!self->spr30.unk14[0x13] && self->unk28CE == 0) {
            SpriteAnim_Play(&self->spr30.unk10, 1, 0);
            self->unk28CE = 1;
        }
    }
    if (self->unk28CE == 1 && !self->spr30.unk14[0x13] && self->unk28CC == 0) {
        self->unk28CC = 1;
    }
    SpriteAnim_TickOnce(&self->spr30.unk10);
    if (self->unk28CC == 1) {
        self->spr5C.unk0E = 1;
        if (!self->spr5C.unk14[0x13]) {
            if (self->score >= 6000) {
                SpriteAnim_Play(&self->spr5C.unk10, 3, 0);
            } else {
                SpriteAnim_Play(&self->spr5C.unk10, 2, 0);
            }
            self->unk28CC = 0;
            self->unk28CE = 0;
            self->spr5C.unk0E = 0;
            Sound_PlaySeq(0x9d, 2);
        }
        SpriteAnim_TickOnce(&self->spr5C.unk10);
    }
    if (self->score >= 22500) {
        self->objB4.unk12 = 0xf8;
        self->objB4.unk14 = 0x41f8;
        self->objB4.unk16 = 0xa344;
    } else if (self->score >= 10000) {
        self->objB4.unk12 = 0xf8;
        self->objB4.unk14 = 0x41f8;
        self->objB4.unk16 = 0xa342;
    } else if (self->score >= 3000) {
        self->objB4.unk12 = 0xf8;
        self->objB4.unk14 = 0x41f8;
        self->objB4.unk16 = 0xa340;
    }
}

// 0x0208ca8c
ConsoleGameD *ConsoleGameD_Construct(ConsoleGameD *self) {
    self->vtable = vtbl_ConsoleGameD;
    ConsoleObj_Construct(&self->obj04);
    ConsoleObj_Construct(&self->obj1C);
    ConsoleSprite_Construct(&self->spr34);
    ConsoleObj_Construct(&self->obj60);
    ConsoleObj *p = self->objs78;
    do {
        ConsoleObj_Construct(p);
        p++;
    } while (p < self->objs78 + 3);
    return self;
}

// 0x0208cb18
ConsoleGameD *ConsoleGameD_Dtor(ConsoleGameD *self) {
    ConsoleGameD_Destroy(self);
    return self;
}

// 0x0208cb94
ConsoleGameD *ConsoleGameD_DeletingDtor(ConsoleGameD *self) {
    ConsoleGameD_Destroy(self);
    _ZdlPv(self);
    return self;
}

/*
 * The ROM schedule (the table and destination setup of MI_CpuCopy8 before the unk7105 store)
 * only comes out with the dead-assignment pass off; no plain source form found (statement orders,
 * temporaries, argument spellings). Scoped to this function, as in event_flags_020a0b54.cpp.
 */
#pragma push
#pragma opt_dead_assignments off
// 0x0208cc18
/* Init (slot 2): objects and icons, counters, BG screens and the helper objects. */
void ConsoleGameD_Init(ConsoleGameD *self, int kind, int arg) {
    self->arg = arg;
    self->kind = kind;
    self->unk719A = 0;
    SpriteMgr_SetMargins(g_SpriteMgr, 8, 8, 8, 8);
    self->obj04.x = 0xf000;
    self->obj04.y = 0xaf00;
    self->obj04.unk12 = 0xf8;
    self->obj04.unk14 = 0x41f8;
    self->obj04.unk16 = 0x7240;
    self->obj04.unk0E = 1;
    self->obj04.unk0C = 0;
    self->obj1C.x = -0x2000;
    self->obj1C.y = 0;
    self->obj1C.unk12 = 0x40f8;
    self->obj1C.unk14 = 0x81f8;
    self->obj1C.unk16 = 0x909c;
    self->obj1C.unk0E = 1;
    self->obj1C.unk0C = 0;
    self->obj60.unk12 = 0xf8;
    self->obj60.unk14 = 0x41f8;
    self->obj60.unk16 = 0xb258;
    self->obj60.x = s_ConsoleGameD_Init_0[kind * 2] << 8;
    self->obj60.y = s_ConsoleGameD_Init_0[kind * 2 + 1] << 8;
    self->obj60.unk0C = 1;
    self->obj60.unk0E = 0;

    const char *path = s_ConsoleGamePathByLang[g_TextLanguage[0]];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b650, 0);
    file.Read(0x58, self->anim0C0);
    SpriteAnim_Init(&self->spr34.unk10, self->anim0C0);
    self->spr34.unk14[9] = 0;
    SpriteAnim_Play(&self->spr34.unk10, 0, 0);
    self->spr34.unk14[8] = 0;
    self->spr34.x = 0x1a00;
    self->spr34.y = 0x7900;
    self->spr34.unk0C = 0;
    self->spr34.unk0E = 0;
    self->spr34.unk0F = 0xc0;
    ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
    ConsoleIcon_Show(&self->objs78[1], 0xb800, 0xb21e);
    ConsoleIcon_Show(&self->objs78[2], 0xa800, 0x725a);
    self->timer = 600;
    self->unk04C4 = 0;
    self->unk04C8 = 0;
    self->introTimer = 0;
    self->introDone = 0;
    self->unk04D0 = 0;
    self->unk04D2 = 0;
    self->touchX = 0xf0;
    self->touchY = 0xaf;
    self->prevTouchX = 0xf0;
    self->prevTouchY = 0xaf;
    self->unk04DC = 0;
    self->lastTouchX = 0xf0;
    self->lastTouchY = 0xaf;
    self->score = 0;
    self->unk04E4 = 0;
    self->unk04E5 = 0;
    self->unk04E8 = 0xb4;
    self->done = 0;
    self->unk7105 = 0;
    self->lifeIcons = 3;
    self->obj60HideTimer = 0;
    self->unk7194 = 0;
    self->unk7194Timer = 0;
    MI_CpuCopy8(s_ConsoleGameD_Init_1 + kind * 0x80, self->unk7114, 0x80);
    self->spr34Anim = 0;
    self->nextJingleScore = 0x40;
    self->unk7104 = 0;
    self->unk7198 = 0;
    self->highScore = GameVar_Get(0xba);
    MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
    Console_FillScreenBuf(self->screenAF4, 5);
    MIi_CpuCopy32(G2S_GetBG2CharPtr(), self->chr10F4, 0x6000);
    if (self->kind == 0x11) {
        Console_MergeBg1Chars(self->chr10F4);
    }
    ConsoleSprites *p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = ConsoleSprites_Construct(p);
    }
    self->sprites = p;
    p = (ConsoleSprites *)_Znwm(sizeof(ConsoleSprites));
    if (p != NULL) {
        p = TouchFx_SpritesInit(p);
    }
    self->touchFxSprites = p;
    TouchFx_SpritesReset(self->touchFxSprites);
    void *q = _Znwm(0x13e0);
    if (q != NULL) {
        q = TouchFx_RisingInit(q);
    }
    self->touchFxRising = q;
    TouchFx_RisingClear(self->touchFxRising);
}
#pragma pop

/* Quit request of game D (as CONSOLE_GAME_A_QUIT; quits at once without points). */
#define CONSOLE_GAME_D_QUIT(self)           \
    if ((self)->unk04D2 == 0) {             \
        if ((self)->score >= 1) {         \
            (self)->unk04D2 = 1;            \
            Sound_PlaySeq(0xd6, 2);         \
        } else {                            \
            (self)->done = 1;               \
            Fade_Start(6, 1, 0);         \
            (self)->unk7105 = 1;            \
            return;                         \
        }                                   \
    } else if ((self)->unk04D0 > 1) {       \
        (self)->done = 1;                   \
        (self)->unk7105 = 1;                \
        Fade_Start(6, 1, 0);             \
    }

// 0x0208cfc8
/* Update (slot 3): quit requests, intro, game step, pen input, ranks, timer and score display. */
void ConsoleGameD_Update(ConsoleGameD *self, void *scene) {
    if (self->unk7105 == 1) {
        return;
    }
    if ((g_TouchFlags & 8) && !(g_TouchFlags & 3) && g_TouchX >= 0xd8 && g_TouchX <= 0xf8 &&
        g_TouchY >= 8 && g_TouchY <= 0x18) {
        CONSOLE_GAME_D_QUIT(self)
    }
    if (g_KeysPressed != 0 && (g_KeysPressed & 0x2fff) != 8) {
        CONSOLE_GAME_D_QUIT(self)
    }
    ConsoleGameD_Intro(self);
    if (self->introDone == 0) {
        return;
    }
    if (self->timer == 0) {
        self->unk04D2 = 1;
    }
    ConsoleGameD_UpdateResult(self, scene);
    if (self->unk04D2 == 1) {
        return;
    }
    if ((g_TouchFlags & 0x10) && !(g_TouchFlags & 3)) {
        self->touchX = g_TouchX;
        self->touchY = g_TouchY;
        if (self->touchX < 8) {
            self->touchX = 8;
        } else if (self->touchX > 0xf8) {
            self->touchX = 0xf8;
        }
        if (self->touchY < 8) {
            self->touchY = 8;
        } else if (self->touchY > 0xb8) {
            self->touchY = 0xb8;
        }
        if (!(self->unk04DC & 0x10)) {
            ConsoleGameD_PenAt(self, self->touchX, self->touchY);
        } else {
            ConsoleGameD_PenLine(self, self->prevTouchX, self->prevTouchY, self->touchX, self->touchY);
        }
    }
    self->prevTouchX = self->touchX;
    self->prevTouchY = self->touchY;
    self->unk04DC = g_TouchFlags;
    self->obj04.x = self->touchX << 8;
    self->obj04.y = self->touchY << 8;
    SpriteAnim_TickOnce(&self->spr34.unk10);
    if (!self->spr34.unk14[0x13]) {
        if (self->score >= s_ConsoleRankLimits[self->kind].rank3) {
            SpriteAnim_Play(&self->spr34.unk10, 2, 0);
            self->spr34Anim = 3;
        } else if (self->score >= s_ConsoleRankLimits[self->kind].rank2) {
            SpriteAnim_Play(&self->spr34.unk10, 1, 0);
            self->spr34Anim = 2;
        } else if (self->score >= s_ConsoleRankLimits[self->kind].rank1) {
            SpriteAnim_Play(&self->spr34.unk10, 0, 0);
            self->spr34Anim = 1;
            self->spr34.unk0E = 1;
        }
    }
    if (self->score > self->nextJingleScore) {
        Sound_PlaySeq(0xbe, 2);
        self->nextJingleScore += 0x40;
    }
    if (self->obj60HideTimer != 0) {
        self->obj60HideTimer--;
        if (self->obj60HideTimer == 0) {
            Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], s_BackgroundState_Draw_0[self->kind], 8, 8, 5);
            self->obj60.unk0E = 0;
        }
    }
    ConsoleGameD_UpdateLifeIcons(self);
    if (self->score > 999) {
        self->unk7198 = 1;
    }
    if (self->timer != 0) {
        self->timer--;
    }
    self->unk04C4 = (u32)self->timer / 60;
    self->unk04C8 = (u32)self->timer % 60;
    Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->unk04C4);
    Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->unk04C8);
    Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
    if (self->unk7194Timer != 0) {
        self->unk7194Timer--;
        Console_PutTiles(self->screen4F4, 0x2ac, 0xb, 1, 2, 9);
        Console_PrintDigits(self->screen4F4, 0x2ad, 5, 8, s_Fmt_ConsoleGameB_Update_0, self->unk7194);
    } else {
        self->unk7194 = 0;
        Console_PrintDigits(self->screen4F4, 0x2ac, 1, 8, s_Txt_ConsoleGameD_Update_0);
        Console_PrintDigits(self->screen4F4, 0x2ad, 5, 8, s_Txt_ConsoleGameD_Update_1);
    }
    MtxFx22 m;
    fx32 sy = FxSM_Make32(0, 0x800);
    fx32 sx = FxSM_Make32(0, 0x800);
    MTX_Scale22_(&m, sx, sy);
    SetObjAffine((OamAttr *)g_SubOamBuffer, &m);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj1C, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr34, 0);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[0], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[1], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[2], 1);
    TouchFx_RisingUpdate(self->touchFxRising);
}

// 0x0208d728
void ConsoleGameD_Draw(ConsoleGameD *self) {
    DC_FlushRange(self->screen4F4, 0x600);
    GXS_LoadBG0Scr(self->screen4F4, 0, 0x600);
    DC_FlushRange(self->screenAF4, 0x600);
    GXS_LoadBG2Scr(self->screenAF4, 0, 0x600);
}

// 0x0208d77c
/* Intro screen: title texts, then the 3-2-1 countdown, until introDone. */
void ConsoleGameD_Intro(ConsoleGameD *self) {
    if (self->introDone == 1) {
        return;
    }
    DC_FlushRange(self->screen4F4, 0x600);
    MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
    Console_PutTiles(self->screen4F4, 0x261, 0x16, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x2a1, 0xe, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x3b, 0x12, 4, 2, 8);
    Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
    Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, 10);
    Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, 0);
    Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, 0);
    Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
    self->introTimer++;
    if (self->introTimer >= 0x5a) {
        self->introDone = 1;
    } else if (self->introTimer >= 0x3c) {
        Console_PutTiles(self->screen4F4, 0x107, 0x40, 0x11, 5, 8);
        Sound_PlaySeq(0xd4, 2);
    } else if (self->introTimer >= 0x28) {
        Console_PutTiles(self->screen4F4, 0x10d, 0xe0, 4, 6, 8);
    } else if (self->introTimer >= 0x14) {
        Console_PutTiles(self->screen4F4, 0x10d, 0xe4, 4, 6, 8);
    } else {
        Console_PutTiles(self->screen4F4, 0x10d, 0xe8, 4, 6, 8);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
}

static inline AnimalRec &AnimalAt(AnimalRec *a, int i) { return a[i]; }

// 0x0208da1c
/*
 * The record index of the reward is recomputed for the write: `pets->Six((u32)id - 0x34)` /
 * `AnimalAt(animals, (u32)id2 - 0x37)` (addressing.md, 0x020FA504); `id` before `pets`; unk04EC is
 * read as s16 (ldrsh).
 */
/* Game step after time-out / quit: rank, rewards for the animal, result screens, high score. */
void ConsoleGameD_UpdateResult(ConsoleGameD *self, void *scene) {
    if (self->unk04D2 == 0) {
        return;
    }
    self->obj04.x = 0xf000;
    self->obj04.y = 0xaf00;
    ConsoleGameD_UpdateRankAnim(self);
    if (self->unk04E4 == 1) {
        MtxFx22 m;
        fx32 sy = FxSM_Make32(0, 0x800);
        fx32 sx = FxSM_Make32(0, 0x800);
        MTX_Scale22_(&m, sx, sy);
        SetObjAffine((OamAttr *)g_SubOamBuffer, &m);
        Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], 0x300, 8, 8, 5);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr34, 0);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[0], 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[1], 1);
        SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[2], 1);
        return;
    }
    if (!self->unk04E5) {
        SpriteAnim_TickOnce(&self->spr34.unk10);
        if (!self->spr34.unk14[0x13]) {
            if (self->score >= s_ConsoleRankLimits[self->kind].rank3) {
                SpriteAnim_Play(&self->spr34.unk10, 2, 0);
                self->spr34Anim = 3;
            } else if (self->score >= s_ConsoleRankLimits[self->kind].rank2) {
                SpriteAnim_Play(&self->spr34.unk10, 1, 0);
                self->spr34Anim = 2;
            } else if (self->score >= s_ConsoleRankLimits[self->kind].rank1) {
                SpriteAnim_Play(&self->spr34.unk10, 0, 0);
                self->spr34Anim = 1;
                self->spr34.unk0E = 1;
            }
        }
    }
    if (self->unk04D0 != 300) {
        self->unk04D0++;
    }
    if (self->unk04D0 == 1) {
        if (self->unk7198 == 1 && self->arg != -1) {
            GameVar_Add(0xb5, 1);
            self->unk719A = 1;
            int rank = 0;
            if (self->score >= s_ConsoleRankLimits[self->kind].rank3) {
                rank = 3;
            } else if (self->score >= s_ConsoleRankLimits[self->kind].rank2) {
                rank = 2;
            } else if (self->score >= s_ConsoleRankLimits[self->kind].rank1) {
                rank = 1;
            }
            if ((u32)(self->arg - 0x34) <= 2) {
                g_GameData->sub5E64.recs[self->arg - 0x34].unk8[1] = 1;
                int id = self->arg;
                Unk5E64 *pets = &g_GameData->sub5E64;
                int v = rank + pets->Six(id - 0x34);
                if (v > 1000) {
                    v = 1000;
                }
                pets->Six((u32)id - 0x34) = v;
            } else {
                FarmAnimal_ListSetCare1((u8 *)scene + 0x35c8, self->arg);
                AnimalRec *animals = g_GameData->animals;
                int id2 = self->arg;
                int v = rank + AnimalAt(animals, id2 - 0x37).unk0_21;
                if (v > 1000) {
                    v = 1000;
                }
                AnimalAt(animals, (u32)id2 - 0x37).unk0_21 = v;
            }
            if (rank != 0) {
                StateMachine_Post((StateMachine *)((u8 *)scene + 0x3680), 0x11);
            }
        }
        Sound_PlaySeq(0xd4, 2);
        MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
        Console_PutTiles(self->screen4F4, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x108, 0x51, 0xf, 5, 8);
        Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->unk04C4);
        Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->unk04C8);
        Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
        Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
        self->obj60.unk0E = 0;
        Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], s_BackgroundState_Draw_0[self->kind], 8, 8, 5);
        if (*(s16 *)&self->highScore < self->score) {
            GameVar_Set(0xba, self->score);
        }
    } else if (self->unk04D0 == 0x5a) {
        MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
        Console_PutTiles(self->screen4F4, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x3b, 0x12, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->unk04C4);
        Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->unk04C8);
        Console_PrintDigits(self->screen4F4, 0x2a6, 5, 8, s_Fmt_ConsoleGameA_Update_0, self->score);
        Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
        if (self->unk04E8 == 0) {
            self->done = 1;
            Fade_Start(6, 1, 0);
            self->unk7105 = 1;
            return;
        }
        if (self->unk7198 == 1 && self->arg != -1) {
            FieldScene_GetEntity(scene, self->arg)->vfunc14(1, 0x78);
        }
        Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], 0x308, 8, 8, 5);
        self->unk7104 = 1;
        if (self->score >= s_ConsoleRankLimits[self->kind].rank3) {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8], 8);
        } else if (self->score >= s_ConsoleRankLimits[self->kind].rank2) {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8 + 4], 4);
        } else if (self->score >= s_ConsoleRankLimits[self->kind].rank1) {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8], 4);
        } else {
            ConsoleSprites_Start(self->sprites, &s_ConsoleGameA_UpdateResult_3[self->kind * 8], 0);
        }
        Console_PlayKindJingle(self->kind);
    } else if (self->unk04D0 == 0xd2) {
        if (*(s16 *)&self->highScore < self->score) {
            TouchFx_SpritesReset(self->touchFxSprites);
            Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], 0x310, 8, 8, 5);
            Console_PutTiles(self->screen4F4, 0x47, 0xec, 0x11, 3, 8);
            Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
            Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->unk04C4);
            Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->unk04C8);
            Console_PrintDigits(self->screen4F4, 0x2a6, 5, 9, s_Fmt_ConsoleGameA_Update_0, self->score);
            Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
            Sound_PlaySeq(0xc5, 2);
        }
    } else if (self->unk04D0 == 0x10e) {
        if (*(s16 *)&self->highScore < self->score) {
            self->unk7104 = 2;
            Sound_PlaySeq(0xd7, 2);
        }
    }
    MtxFx22 m;
    fx32 sy = FxSM_Make32(0, 0x800);
    fx32 sx = FxSM_Make32(0, 0x800);
    MTX_Scale22_(&m, sx, sy);
    SetObjAffine((OamAttr *)g_SubOamBuffer, &m);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj04, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->spr34, 0);
    if (self->unk7104 >= 1) {
        ConsoleSprites_Update(self->sprites);
    }
    if (self->unk7104 >= 2) {
        TouchFx_SpritesUpdate(self->touchFxSprites);
    }
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->obj60, 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[0], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[1], 1);
    SpriteMgr_Add(g_SpriteMgr, 0, 0x7f, &self->objs78[2], 1);
}


/* The 16 touch targets of ConsoleGameD (u8 unk7114[0x80] in the header: s_ConsoleGameD_Init_1[kind]) [EX]. */
struct CGDTarget {
    u32 state; /* 0: bonus, 1: penalty, 2: used */
    s16 x;
    s16 y;
};
struct CGDView {
    u8 pad[0x7114];
    CGDTarget targets[16];
};
/* Spelled out at every use (a pointer local is hoisted out of the loop; the ROM recomputes the record) [EX]. */
#define CGD_TARGET(self, i) (((CGDView *)(self))->targets[i])
// 0x0208e5b8
void ConsoleGameD_PenAt(ConsoleGameD *self, int x, int y) {
    if ((s16)self->lastTouchX - 2 < x && (s16)self->lastTouchX + 2 > x && (s16)self->lastTouchY - 2 < y &&
        (s16)self->lastTouchY + 2 > y) {
        return;
    }
    s8 i;
    for (i = 0; i < 16; i++) {
        if (CGD_TARGET(self, i).state <= 1 && x >= CGD_TARGET(self, i).x - 2 && x <= CGD_TARGET(self, i).x + 2 &&
            y >= CGD_TARGET(self, i).y - 2 && y <= CGD_TARGET(self, i).y + 2) {
            if (CGD_TARGET(self, i).state == 0) {
                TouchFx_RisingSpawn(self->touchFxRising, x << 8, y << 8, 1);
                self->lifeIcons++;
                if (self->lifeIcons > 6) {
                    self->lifeIcons = 6;
                }
                self->score += 500;
                self->unk7194 += 500;
                self->unk7194Timer = 0x78;
                if (self->obj60HideTimer == 0) {
                    Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], 0x308, 8, 8, 5);
                    self->obj60HideTimer = 0x78;
                    Console_PlayKindJingle(self->kind);
                    self->obj60.unk0E = 0;
                }
            } else {
                TouchFx_RisingSpawn(self->touchFxRising, x << 8, y << 8, 0);
                self->lifeIcons--;
                self->unk7194 -= 300;
                if (self->unk7194 < 0) {
                    self->unk7194 = 0;
                    self->unk7194Timer = 0;
                }
                Console_PrintDigits(self->screen4F4, 0x2ac, 1, 8, s_Txt_ConsoleGameD_Update_0);
                Console_PrintDigits(self->screen4F4, 0x2ad, 5, 8, s_Txt_ConsoleGameD_Update_1);
                if (self->lifeIcons == 0) {
                    self->unk04D2 = 1;
                    self->unk04E4 = 1;
                    self->unk04E5 = 1;
                    self->unk04E8 = 0xb4;
                    self->obj60.unk0E = 1;
                    return;
                }
                self->score -= 300;
                if (self->score < 0) {
                    self->score = 0;
                }
                if (self->obj60HideTimer == 0) {
                    self->obj60.unk0E = 1;
                    Console_PutTiles(self->screenAF4, s_BackgroundState_Draw_0[self->kind], 0x300, 8, 8, 5);
                    self->obj60HideTimer = 0x78;
                    switch (self->kind) {
                    case 0:
                        Sound_PlaySeq(0xb0, 2);
                        break;
                    case 1:
                        Sound_PlaySeq(0xb2, 2);
                        break;
                    case 2:
                        Sound_PlaySeq(0xb0, 2);
                        break;
                    case 3:
                        Sound_PlaySeq(0xb4, 2);
                        break;
                    case 19:
                        Sound_PlaySeq(0xb8, 2);
                        break;
                    case 20:
                        Sound_PlaySeq(0xba, 2);
                        break;
                    case 21:
                        Sound_PlaySeq(0xb6, 2);
                        break;
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                        Sound_PlaySeq(0xad, 2);
                        break;
                    case 16:
                    case 17:
                    case 18:
                        Sound_PlaySeq(0xaf, 2);
                        break;
                    }
                }
            }
            CGD_TARGET(self, i).state = 2;
        }
    }
    s16 bit = x - (x & ~7);
    bit = bit << 2;
    s16 row = (y >> 3) << 8;
    s16 col = x & ~7;
    s16 line = y - (y & ~7);
    if ((self->chr10F4[col + row + line] >> bit) & 0xf) {
        self->score++;
        self->lastTouchX = x;
        self->lastTouchY = y;
    }
}

// 0x0208ea38
/* Draws a line of pen points from (x0, y0) to (x1, y1) (Bresenham). */
void ConsoleGameD_PenLine(ConsoleGameD *self, u16 x0, u16 y0, u16 x1, u16 y1) {
    int err;
    int dx;
    int dy;
    int sx = 1;
    int sy = 1;
    dx = x1 - x0;
    dy = y1 - y0;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    }
    if (dx > dy) {
        err = dx >> 1;
        for (int i = 0; i < dx; i++) {
            ConsoleGameD_PenAt(self, x0, y0);
            x0 += sx;
            err -= dy;
            if (err < 0) {
                y0 += sy;
                err += dx;
            }
        }
    } else {
        err = dy >> 1;
        for (int i = 0; i < dy; i++) {
            ConsoleGameD_PenAt(self, x0, y0);
            y0 += sy;
            err -= dx;
            if (err < 0) {
                x0 += sx;
                err += dy;
            }
        }
    }
}

// 0x0208eb48
/* Result screen countdown: draws the results, plays the kind's jingle, blinks the icons. */
void ConsoleGameD_UpdateRankAnim(ConsoleGameD *self) {
    if (self->unk04E4 != 1) {
        return;
    }
    if (--self->unk04E8 == 0) {
        self->unk04E4 = 0;
    }
    if (self->unk04E8 == 0xb3) {
        MIi_CpuClear16(0x801f, self->screen4F4, 0x600);
        Console_PutTiles(self->screen4F4, 0x261, 0x16, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x2a1, 0xe, 4, 2, 8);
        Console_PutTiles(self->screen4F4, 0x3b, 0x12, 4, 2, 8);
        Console_DrawFrame(self->screen4F4, 0x1a1, 6, 6, 7);
        Console_PrintDigits(self->screen4F4, 0x266, 2, 8, s_Fmt_ConsoleGameA_Update_1, self->unk04C4);
        Console_PutTiles(self->screen4F4, 0x268, 0xa, 1, 2, 8);
        Console_PrintDigits(self->screen4F4, 0x269, 2, 8, s_Fmt_ConsoleGameA_Update_2, self->unk04C8);
        Console_PrintDigits(self->screen4F4, 0x2a6, 5, 9, s_Fmt_ConsoleGameA_Update_0, self->score);
        SpriteAnim_Play(&self->spr34.unk10, self->spr34Anim - 1, 0);
        self->obj60.unk0E = 1;
    } else if (self->unk04E8 == 0x78) {
        switch (self->kind) {
        case 0:
            Sound_PlaySeq(0xb0, 2);
            break;
        case 1:
            Sound_PlaySeq(0xb2, 2);
            break;
        case 2:
            Sound_PlaySeq(0xb0, 2);
            break;
        case 3:
            Sound_PlaySeq(0xb4, 2);
            break;
        case 19:
            Sound_PlaySeq(0xb8, 2);
            break;
        case 20:
            Sound_PlaySeq(0xba, 2);
            break;
        case 21:
            Sound_PlaySeq(0xb6, 2);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            Sound_PlaySeq(0xad, 2);
            break;
        case 16:
        case 17:
        case 18:
            Sound_PlaySeq(0xaf, 2);
            break;
        }
    }
    if (self->unk04E8 == 0xa0 || self->unk04E8 == 0x78 || self->unk04E8 == 0x50) {
        self->objs78[0].unk0E = 0;
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
    } else if (self->unk04E8 == 0x8c || self->unk04E8 == 0x64 || self->unk04E8 == 0x3c) {
        self->objs78[0].unk0E = 1;
        self->objs78[1].unk0E = 1;
        self->objs78[2].unk0E = 1;
    }
    SpriteAnim_TickOnce(&self->spr34.unk10);
    if (self->spr34.unk14[0x13]) {
        return;
    }
    self->spr34Anim--;
    if (self->spr34Anim == 0) {
        self->spr34.unk0E = 0;
    }
    SpriteAnim_Play(&self->spr34.unk10, self->spr34Anim - 1, 0);
}

// 0x0208eebc
/* Shows 0..3 icons of the first (0x725A) or second (0xB21E) kind according to lifeIcons. */
void ConsoleGameD_UpdateLifeIcons(ConsoleGameD *self) {
    switch (self->lifeIcons) {
    case 0:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0x725a);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0x725a);
        ConsoleIcon_Show(&self->objs78[2], 0xa800, 0x725a);
        break;
    case 1:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0x725a);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0x725a);
        self->objs78[2].unk0E = 0;
        break;
    case 2:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0x725a);
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
        break;
    case 3:
        self->objs78[0].unk0E = 0;
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
        break;
    case 4:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
        self->objs78[1].unk0E = 0;
        self->objs78[2].unk0E = 0;
        break;
    case 5:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0xb21e);
        self->objs78[2].unk0E = 0;
        break;
    case 6:
        ConsoleIcon_Show(&self->objs78[0], 0xc800, 0xb21e);
        ConsoleIcon_Show(&self->objs78[1], 0xb800, 0xb21e);
        ConsoleIcon_Show(&self->objs78[2], 0xa800, 0xb21e);
        break;
    }
}

// 0x0208f144
void *Vt02188948_Dtor(void *self) {
    return self;
}

// 0x0208f148
void *Vt02188948_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void ConsoleGameD_Dtor(void);
void ConsoleGameD_DeletingDtor(void);
void ConsoleGameD_Init(void);
void ConsoleGameD_Update(void);
void ConsoleGameD_Draw(void);
void ConsoleGameC_Dtor(void);
void ConsoleGameC_DeletingDtor(void);
void ConsoleGameC_Init(void);
void ConsoleGameC_Update(void);
void ConsoleGameC_Draw(void);
void ConsoleGameB_Dtor(void);
void ConsoleGameB_DeletingDtor(void);
void ConsoleGameB_Init(void);
void ConsoleGameB_Update(void);
void ConsoleGameB_Draw(void);
void ConsoleGameA_Dtor(void);
void ConsoleGameA_DeletingDtor(void);
void ConsoleGameA_Init(void);
void ConsoleGameA_Update(void);
void ConsoleGameA_Draw(void);
void Vt02188948_Dtor(void);
void Vt02188948_DeletingDtor(void);
void StateMsg_Dtor(void);
void StateMsg_DeletingDtor(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
extern const U8Table<8> s_ConsoleGameB_Init_0 = { {
     75,  67,  75, 121, 117, 121, 191,  67,
} };
extern const u16 s_BackgroundState_Draw_0[] = {
    204, 233, 138, 105, 197, 100, 100, 100, 197, 100, 100, 100, 197, 100, 100, 100,
    295, 261, 261, 231, 167, 130,
};
extern const s16 s_ConsoleGameD_Init_0[] = {
    123,  44, 114,  20, 111,  29, 113,  15,  76,  20,  71,  15,  32,  24,  32,  24,
     76,  20,  71,  15,  32,  24,  32,  24,  76,  20,  71,  15,  32,  24,  32,  24,
     79,  43,  57,  16,  61,  20,  97,  31,  75,  45,  35,  18,
};
extern const u16 s_ConsoleGameA_UpdateResult_0[] = {
    0x2710,
};
extern const u16 s_ConsoleGameA_UpdateResult_1[] = {
    0x2710,
};
extern const u32 s_ConsoleGameA_UpdateResult_2[] = {
    0x00002710, 0x27102710, 0x00002710, 0x27102710, 0x00002710, 0x27102710, 0x00002710, 0x0bb81f40,
    0x000003e8, 0x0fa0251c, 0x000003e8, 0x0fa030d4, 0x000003e8, 0x0fa034bc, 0x000003e8, 0x0bb81f40,
    0x000003e8, 0x0fa0251c, 0x000003e8, 0x0fa030d4, 0x000003e8, 0x0fa034bc, 0x000003e8, 0x0bb81f40,
    0x000003e8, 0x0fa0251c, 0x000003e8, 0x0fa030d4, 0x000003e8, 0x0fa034bc, 0x000003e8, 0x0dac1964,
    0x000003e8, 0x11941f40, 0x000003e8, 0x0fa02af8, 0x000003e8, 0x27102710, 0x00002710, 0x27102710,
    0x00002710, 0x0fa02134, 0x000003e8,
};
extern const u16 s_ConsoleRankLimits[] = {
    0x157c,
};
extern const u16 data_021512da[] = {
    0x0bb8,
};
extern const u32 data_021512dc[] = {
    0x000003e8, 0x13882328, 0x000003e8, 0x0bb81770, 0x000003e8, 0x0bb81770, 0x000003e8, 0x0fa02af8,
    0x000003e8, 0x0fa02ee0, 0x000003e8, 0x119436b0, 0x000003e8, 0x13883a98, 0x000003e8, 0x0fa02af8,
    0x000003e8, 0x0fa02ee0, 0x000003e8, 0x119436b0, 0x000003e8, 0x13883a98, 0x000003e8, 0x0fa02af8,
    0x000003e8, 0x0fa02ee0, 0x000003e8, 0x119436b0, 0x000003e8, 0x13883a98, 0x000003e8, 0x13882710,
    0x000003e8, 0x138836b0, 0x000003e8, 0x13883c8c, 0x000003e8, 0x0fa01f40, 0x000003e8, 0x0fa01f40,
    0x000003e8, 0x0fa02904, 0x000003e8,
};
extern const u32 s_ConsoleScreenGameA_Start_0[] = {
     294912,   32768,  327680,   32768,  360448,   32768,  393216,   32768,  557056,   32768,  589824,
      32768,  622592,   32768,  655360,   32768,  819200,   32768,  851968,   32768,  884736,   32768,
     917504,   32768, 1081344,   32768, 1114112,   32768, 1146880,   32768, 1179648,   32768, 1343488,
      32768, 1376256,   32768, 1441792,   32768, 1474560,   32768, 1507328,   32768, 1572864,   32768,
};
extern const u32 s_BackgroundState_Construct_0[] = {
    1613824,     512, 1614336,     512, 1614848,     512, 1615360,     512, 1615872,     512, 1615872,
        512, 1615872,     512, 1615872,     512, 1616384,     512, 1616384,     512, 1616384,     512,
    1616384,     512, 1616896,     512, 1616896,     512, 1616896,     512, 1616896,     512, 1617408,
        512, 1617408,     512, 1617408,     512, 1617920,     512, 1618432,     512, 1618944,     512,
};
extern const u32 s_BackgroundState_Construct_1[] = {
     294912,   32768,  327680,   32768,  360448,   32768,  393216,   32768,  425984,   32768,  458752,
      32768,  491520,   32768,  524288,   32768,  688128,   32768,  720896,   32768,  753664,   32768,
     786432,   32768,  950272,   32768,  983040,   32768, 1015808,   32768, 1048576,   32768, 1212416,
      32768, 1245184,   32768, 1310720,   32768, 1474560,   32768, 1507328,   32768, 1540096,   32768,
};
extern const u32 s_ConsoleGameA_UpdateResult_3[][2] = {
    { 0x000002, 0x5B006D },
    { 0x000002, 0x560095 },
    { 0x000002, 0x69007A },
    { 0x000002, 0x670099 },
    { 0x000003, 0x5E007D },
    { 0x000003, 0x640078 },
    { 0x000003, 0x570093 },
    { 0x000003, 0x500078 },
    { 0x000002, 0x560071 },
    { 0x000002, 0x730074 },
    { 0x000002, 0x5D008C },
    { 0x000002, 0x7B008C },
    { 0x000003, 0x64007C },
    { 0x000003, 0x680088 },
    { 0x000003, 0x2E0060 },
    { 0x000003, 0x6800B0 },
    { 0x000002, 0x57006B },
    { 0x000002, 0x590086 },
    { 0x000002, 0x73007B },
    { 0x000002, 0x6D0098 },
    { 0x000003, 0x630077 },
    { 0x000003, 0x690097 },
    { 0x000003, 0x510076 },
    { 0x000003, 0x370069 },
    { 0x000002, 0x64008A },
    { 0x000002, 0x7F0090 },
    { 0x000002, 0x740071 },
    { 0x000002, 0x490075 },
    { 0x000003, 0x9A007D },
    { 0x000003, 0x7000A1 },
    { 0x000003, 0x6C007A },
    { 0x000003, 0x3B0071 },
    { 0x000002, 0x51006C },
    { 0x000002, 0x4E00A9 },
    { 0x000002, 0x760099 },
    { 0x000002, 0x6600C5 },
    { 0x000003, 0x350071 },
    { 0x000003, 0x520096 },
    { 0x000003, 0x3E00BF },
    { 0x000003, 0x720074 },
    { 0x000002, 0x3A0098 },
    { 0x000002, 0x64005C },
    { 0x000002, 0x7A008C },
    { 0x000002, 0x4100CE },
    { 0x000003, 0x4E007E },
    { 0x000003, 0x2E009D },
    { 0x000003, 0x580099 },
    { 0x000003, 0x6800BF },
    { 0x000002, 0x3C0579 },
    { 0x000002, 0x6D0072 },
    { 0x000002, 0x3900CF },
    { 0x000002, 0x6300D2 },
    { 0x000003, 0x48006E },
    { 0x000003, 0x2700A9 },
    { 0x000003, 0x48009F },
    { 0x000003, 0x7600A2 },
    { 0x000002, 0x510064 },
    { 0x000002, 0x780094 },
    { 0x000002, 0x7800C2 },
    { 0x000002, 0x2B00B9 },
    { 0x000003, 0x2F0082 },
    { 0x000003, 0x500094 },
    { 0x000003, 0x5900CB },
    { 0x000003, 0x77006C },
    { 0x000002, 0x51006C },
    { 0x000002, 0x4E00A9 },
    { 0x000002, 0x760099 },
    { 0x000002, 0x6600C5 },
    { 0x000003, 0x350071 },
    { 0x000003, 0x520096 },
    { 0x000003, 0x3E00BF },
    { 0x000003, 0x720074 },
    { 0x000002, 0x3A0098 },
    { 0x000002, 0x64005C },
    { 0x000002, 0x7A008C },
    { 0x000002, 0x4100CE },
    { 0x000003, 0x4E007E },
    { 0x000003, 0x2E009D },
    { 0x000003, 0x580099 },
    { 0x000003, 0x6800BF },
    { 0x000002, 0x2D0079 },
    { 0x000002, 0x6D0072 },
    { 0x000002, 0x3900CF },
    { 0x000002, 0x6300D2 },
    { 0x000003, 0x48006E },
    { 0x000003, 0x2700A9 },
    { 0x000003, 0x48009F },
    { 0x000003, 0x7600A2 },
    { 0x000002, 0x510064 },
    { 0x000002, 0x780094 },
    { 0x000002, 0x7800C2 },
    { 0x000002, 0x2B00B9 },
    { 0x000003, 0x2F0082 },
    { 0x000003, 0x500094 },
    { 0x000003, 0x5900CB },
    { 0x000003, 0x77006C },
    { 0x000002, 0x51006C },
    { 0x000002, 0x4E00A9 },
    { 0x000002, 0x760099 },
    { 0x000002, 0x6600C5 },
    { 0x000003, 0x350071 },
    { 0x000003, 0x520096 },
    { 0x000003, 0x3E00BF },
    { 0x000003, 0x720074 },
    { 0x000002, 0x3A0098 },
    { 0x000002, 0x64005C },
    { 0x000002, 0x7A008C },
    { 0x000002, 0x4100CE },
    { 0x000003, 0x4E007E },
    { 0x000003, 0x2E009D },
    { 0x000003, 0x580099 },
    { 0x000003, 0x6800BF },
    { 0x000002, 0x2D0079 },
    { 0x000002, 0x6D0072 },
    { 0x000002, 0x3900CF },
    { 0x000002, 0x6300D2 },
    { 0x000003, 0x48006E },
    { 0x000003, 0x2700A9 },
    { 0x000003, 0x48009F },
    { 0x000003, 0x7600A2 },
    { 0x000002, 0x510064 },
    { 0x000002, 0x780094 },
    { 0x000002, 0x7800C2 },
    { 0x000002, 0x2B00B9 },
    { 0x000003, 0x2F0082 },
    { 0x000003, 0x500094 },
    { 0x000003, 0x5900CB },
    { 0x000003, 0x77006C },
    { 0x000002, 0x630062 },
    { 0x000002, 0x55008C },
    { 0x000002, 0x4500AC },
    { 0x000002, 0x6E009F },
    { 0x000003, 0x490078 },
    { 0x000003, 0x350099 },
    { 0x000003, 0x75007E },
    { 0x000003, 0x6800BC },
    { 0x000002, 0x36007A },
    { 0x000002, 0x6600C4 },
    { 0x000002, 0x810079 },
    { 0x000002, 0x4100CD },
    { 0x000003, 0x600069 },
    { 0x000003, 0x8C00BD },
    { 0x000003, 0x3800A9 },
    { 0x000003, 0x5500A0 },
    { 0x000002, 0x580061 },
    { 0x000002, 0x22006F },
    { 0x000002, 0x410095 },
    { 0x000002, 0x7300BD },
    { 0x000003, 0x360066 },
    { 0x000003, 0x690096 },
    { 0x000003, 0x5000C0 },
    { 0x000003, 0x3300BD },
    { 0x000002, 0x8B0076 },
    { 0x000002, 0x690091 },
    { 0x000002, 0x7000AE },
    { 0x000002, 0x540092 },
    { 0x000003, 0x4C0080 },
    { 0x000003, 0x76007D },
    { 0x000003, 0x5B00A7 },
    { 0x000003, 0x7E00AE },
    { 0x000002, 0x5B006D },
    { 0x000002, 0x57007F },
    { 0x000002, 0x78006A },
    { 0x000002, 0x6A00A3 },
    { 0x000003, 0x660081 },
    { 0x000003, 0x5200A2 },
    { 0x000003, 0x4E0066 },
    { 0x000003, 0x6500B8 },
    { 0x000002, 0x4A00BB },
    { 0x000002, 0x9B006F },
    { 0x000002, 0x510097 },
    { 0x000002, 0x460020 },
    { 0x000003, 0x200045 },
    { 0x000003, 0x560067 },
    { 0x000003, 0x6B00E1 },
    { 0x000003, 0x9B00B0 },
};
extern const U8Table<2816> s_ConsoleGameD_Init_1 = { {
      0,   0,   0,   0, 106,   0,  97,   0,   0,   0,   0,   0, 131,   0,  66,   0,
      0,   0,   0,   0, 131,   0,  84,   0,   0,   0,   0,   0, 131,   0,  97,   0,
      0,   0,   0,   0, 146,   0, 112,   0,   0,   0,   0,   0, 163,   0,  97,   0,
      1,   0,   0,   0, 106,   0,  84,   0,   1,   0,   0,   0, 131,   0, 128,   0,
      1,   0,   0,   0, 146,   0, 128,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  87,   0, 105,   0,   0,   0,   0,   0, 118,   0,  37,   0,
      0,   0,   0,   0, 118,   0,  66,   0,   0,   0,   0,   0, 118,   0, 105,   0,
      0,   0,   0,   0, 133,   0,  66,   0,   0,   0,   0,   0, 131,   0,  92,   0,
      0,   0,   0,   0, 154,   0,  92,   0,   0,   0,   0,   0, 154,   0, 105,   0,
      0,   0,   0,   0, 175,   0,  92,   0,   1,   0,   0,   0,  87,   0,  92,   0,
      1,   0,   0,   0, 118,   0, 150,   0,   1,   0,   0,   0, 133,   0, 150,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0, 120,   0,  45,   0,   0,   0,   0,   0, 120,   0,  77,   0,
      0,   0,   0,   0, 120,   0,  97,   0,   0,   0,   0,   0, 104,   0,  97,   0,
      0,   0,   0,   0, 143,   0, 111,   0,   0,   0,   0,   0, 162,   0,  97,   0,
      1,   0,   0,   0, 104,   0,  77,   0,   1,   0,   0,   0, 120,   0, 143,   0,
      1,   0,   0,   0, 143,   0, 143,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  85,   0,  61,   0,   0,   0,   0,   0, 106,   0,  38,   0,
      0,   0,   0,   0, 106,   0,  74,   0,   0,   0,   0,   0, 106,   0, 102,   0,
      0,   0,   0,   0, 135,   0, 129,   0,   0,   0,   0,   0, 152,   0, 135,   0,
      0,   0,   0,   0, 168,   0, 102,   0,   1,   0,   0,   0, 135,   0, 156,   0,
      1,   0,   0,   0, 152,   0, 156,   0,   1,   0,   0,   0, 168,   0, 129,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  40,   0,  70,   0,   0,   0,   0,   0,  40,   0,  90,   0,
      0,   0,   0,   0,  86,   0,  42,   0,   0,   0,   0,   0,  86,   0,  70,   0,
      0,   0,   0,   0, 111,   0,  70,   0,   0,   0,   0,   0, 111,   0,  90,   0,
      0,   0,   0,   0, 111,   0, 123,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  90,   0,   0,   0,   0,   0, 200,   0, 123,   0,
      1,   0,   0,   0, 111,   0, 152,   0,   1,   0,   0,   0, 151,   0, 123,   0,
      1,   0,   0,   0, 200,   0,  70,   0,   1,   0,   0,   0, 200,   0, 152,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  30,   0,  70,   0,   0,   0,   0,   0,  30,   0,  90,   0,
      0,   0,   0,   0,  77,   0,  42,   0,   0,   0,   0,   0,  77,   0,  70,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  90,   0,
      0,   0,   0,   0, 105,   0, 125,   0,   0,   0,   0,   0, 157,   0,  70,   0,
      0,   0,   0,   0, 157,   0,  90,   0,   0,   0,   0,   0, 200,   0, 125,   0,
      0,   0,   0,   0, 240,   0, 152,   0,   1,   0,   0,   0, 111,   0, 152,   0,
      1,   0,   0,   0, 151,   0, 125,   0,   1,   0,   0,   0, 200,   0,  70,   0,
      1,   0,   0,   0, 200,   0, 152,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  22,   0,  61,   0,   0,   0,   0,   0,  22,   0,  82,   0,
      0,   0,   0,   0,  77,   0,  61,   0,   0,   0,   0,   0,  77,   0,  82,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  82,   0,
      0,   0,   0,   0, 105,   0, 125,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  82,   0,   0,   0,   0,   0, 214,   0, 123,   0,
      0,   0,   0,   0, 240,   0, 125,   0,   1,   0,   0,   0, 105,   0, 152,   0,
      1,   0,   0,   0, 151,   0, 125,   0,   1,   0,   0,   0, 214,   0,  70,   0,
      1,   0,   0,   0, 214,   0, 152,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  22,   0,  61,   0,   0,   0,   0,   0,  22,   0,  82,   0,
      0,   0,   0,   0,  77,   0,  61,   0,   0,   0,   0,   0,  77,   0,  82,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  82,   0,
      0,   0,   0,   0, 105,   0, 160,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  82,   0,   0,   0,   0,   0, 214,   0, 160,   0,
      0,   0,   0,   0, 240,   0, 134,   0,   1,   0,   0,   0, 105,   0, 174,   0,
      1,   0,   0,   0, 151,   0, 160,   0,   1,   0,   0,   0, 214,   0,  70,   0,
      1,   0,   0,   0, 214,   0, 174,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  40,   0,  70,   0,   0,   0,   0,   0,  40,   0,  90,   0,
      0,   0,   0,   0,  86,   0,  42,   0,   0,   0,   0,   0,  86,   0,  70,   0,
      0,   0,   0,   0, 111,   0,  70,   0,   0,   0,   0,   0, 111,   0,  90,   0,
      0,   0,   0,   0, 111,   0, 123,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  90,   0,   0,   0,   0,   0, 200,   0, 123,   0,
      1,   0,   0,   0, 111,   0, 152,   0,   1,   0,   0,   0, 151,   0, 123,   0,
      1,   0,   0,   0, 200,   0,  70,   0,   1,   0,   0,   0, 200,   0, 152,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  30,   0,  70,   0,   0,   0,   0,   0,  30,   0,  90,   0,
      0,   0,   0,   0,  77,   0,  42,   0,   0,   0,   0,   0,  77,   0,  70,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  90,   0,
      0,   0,   0,   0, 105,   0, 125,   0,   0,   0,   0,   0, 157,   0,  70,   0,
      0,   0,   0,   0, 157,   0,  90,   0,   0,   0,   0,   0, 200,   0, 125,   0,
      0,   0,   0,   0, 240,   0, 152,   0,   1,   0,   0,   0, 111,   0, 152,   0,
      1,   0,   0,   0, 151,   0, 125,   0,   1,   0,   0,   0, 200,   0,  70,   0,
      1,   0,   0,   0, 200,   0, 152,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  22,   0,  61,   0,   0,   0,   0,   0,  22,   0,  82,   0,
      0,   0,   0,   0,  77,   0,  61,   0,   0,   0,   0,   0,  77,   0,  82,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  82,   0,
      0,   0,   0,   0, 105,   0, 125,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  82,   0,   0,   0,   0,   0, 214,   0, 123,   0,
      0,   0,   0,   0, 240,   0, 125,   0,   1,   0,   0,   0, 105,   0, 152,   0,
      1,   0,   0,   0, 151,   0, 125,   0,   1,   0,   0,   0, 214,   0,  70,   0,
      1,   0,   0,   0, 214,   0, 152,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  22,   0,  61,   0,   0,   0,   0,   0,  22,   0,  82,   0,
      0,   0,   0,   0,  77,   0,  61,   0,   0,   0,   0,   0,  77,   0,  82,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  82,   0,
      0,   0,   0,   0, 105,   0, 160,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  82,   0,   0,   0,   0,   0, 214,   0, 160,   0,
      0,   0,   0,   0, 240,   0, 134,   0,   1,   0,   0,   0, 105,   0, 174,   0,
      1,   0,   0,   0, 151,   0, 160,   0,   1,   0,   0,   0, 214,   0,  70,   0,
      1,   0,   0,   0, 214,   0, 174,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  40,   0,  70,   0,   0,   0,   0,   0,  40,   0,  90,   0,
      0,   0,   0,   0,  86,   0,  42,   0,   0,   0,   0,   0,  86,   0,  70,   0,
      0,   0,   0,   0, 111,   0,  70,   0,   0,   0,   0,   0, 111,   0,  90,   0,
      0,   0,   0,   0, 111,   0, 123,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  90,   0,   0,   0,   0,   0, 200,   0, 123,   0,
      1,   0,   0,   0, 111,   0, 152,   0,   1,   0,   0,   0, 151,   0, 123,   0,
      1,   0,   0,   0, 200,   0,  70,   0,   1,   0,   0,   0, 200,   0, 152,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  30,   0,  70,   0,   0,   0,   0,   0,  30,   0,  90,   0,
      0,   0,   0,   0,  77,   0,  42,   0,   0,   0,   0,   0,  77,   0,  70,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  90,   0,
      0,   0,   0,   0, 105,   0, 125,   0,   0,   0,   0,   0, 157,   0,  70,   0,
      0,   0,   0,   0, 157,   0,  90,   0,   0,   0,   0,   0, 200,   0, 125,   0,
      0,   0,   0,   0, 240,   0, 152,   0,   1,   0,   0,   0, 111,   0, 152,   0,
      1,   0,   0,   0, 151,   0, 125,   0,   1,   0,   0,   0, 200,   0,  70,   0,
      1,   0,   0,   0, 200,   0, 152,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  22,   0,  61,   0,   0,   0,   0,   0,  22,   0,  82,   0,
      0,   0,   0,   0,  77,   0,  61,   0,   0,   0,   0,   0,  77,   0,  82,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  82,   0,
      0,   0,   0,   0, 105,   0, 125,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  82,   0,   0,   0,   0,   0, 214,   0, 123,   0,
      0,   0,   0,   0, 240,   0, 125,   0,   1,   0,   0,   0, 105,   0, 152,   0,
      1,   0,   0,   0, 151,   0, 125,   0,   1,   0,   0,   0, 214,   0,  70,   0,
      1,   0,   0,   0, 214,   0, 152,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  22,   0,  61,   0,   0,   0,   0,   0,  22,   0,  82,   0,
      0,   0,   0,   0,  77,   0,  61,   0,   0,   0,   0,   0,  77,   0,  82,   0,
      0,   0,   0,   0, 105,   0,  70,   0,   0,   0,   0,   0, 105,   0,  82,   0,
      0,   0,   0,   0, 105,   0, 160,   0,   0,   0,   0,   0, 151,   0,  70,   0,
      0,   0,   0,   0, 151,   0,  82,   0,   0,   0,   0,   0, 214,   0, 160,   0,
      0,   0,   0,   0, 240,   0, 134,   0,   1,   0,   0,   0, 105,   0, 174,   0,
      1,   0,   0,   0, 151,   0, 160,   0,   1,   0,   0,   0, 214,   0,  70,   0,
      1,   0,   0,   0, 214,   0, 174,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  64,   0,  40,   0,   0,   0,   0,   0,  64,   0,  63,   0,
      0,   0,   0,   0,  82,   0,  71,   0,   0,   0,   0,   0,  82,   0,  85,   0,
      0,   0,   0,   0,  82,   0, 128,   0,   0,   0,   0,   0, 114,   0,  71,   0,
      0,   0,   0,   0, 114,   0, 128,   0,   0,   0,   0,   0, 165,   0,  71,   0,
      0,   0,   0,   0, 165,   0,  85,   0,   0,   0,   0,   0, 165,   0, 111,   0,
      0,   0,   0,   0, 120,   0,  85,   0,   1,   0,   0,   0, 114,   0,  85,   0,
      1,   0,   0,   0, 114,   0, 149,   0,   1,   0,   0,   0, 165,   0, 128,   0,
      1,   0,   0,   0, 184,   0,  85,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  52,   0,  40,   0,   0,   0,   0,   0,  52,   0,  63,   0,
      0,   0,   0,   0,  75,   0,  67,   0,   0,   0,   0,   0,  75,   0,  75,   0,
      0,   0,   0,   0,  75,   0, 121,   0,   0,   0,   0,   0, 117,   0,  67,   0,
      0,   0,   0,   0, 117,   0, 121,   0,   0,   0,   0,   0, 156,   0,  67,   0,
      0,   0,   0,   0, 156,   0,  75,   0,   0,   0,   0,   0, 191,   0,  67,   0,
      0,   0,   0,   0, 191,   0,  87,   0,   1,   0,   0,   0, 117,   0, 163,   0,
      1,   0,   0,   0, 156,   0, 121,   0,   1,   0,   0,   0, 189,   0, 114,   0,
      1,   0,   0,   0, 206,   0,  67,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  50,   0,  52,   0,   0,   0,   0,   0,  50,   0, 102,   0,
      0,   0,   0,   0,  63,   0,  52,   0,   0,   0,   0,   0,  63,   0,  75,   0,
      0,   0,   0,   0,  63,   0, 102,   0,   0,   0,   0,   0,  63,   0, 120,   0,
      0,   0,   0,   0, 115,   0,  75,   0,   0,   0,   0,   0, 115,   0, 102,   0,
      0,   0,   0,   0, 115,   0, 120,   0,   0,   0,   0,   0, 177,   0,  52,   0,
      0,   0,   0,   0, 177,   0, 102,   0,   1,   0,   0,   0, 115,   0,  52,   0,
      1,   0,   0,   0, 115,   0, 158,   0,   1,   0,   0,   0, 177,   0, 158,   0,
      1,   0,   0,   0, 216,   0,  75,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  70,   0,  67,   0,   0,   0,   0,   0,  70,   0,  88,   0,
      0,   0,   0,   0, 110,   0,  51,   0,   0,   0,   0,   0, 110,   0,  67,   0,
      0,   0,   0,   0, 110,   0,  88,   0,   0,   0,   0,   0, 110,   0, 137,   0,
      0,   0,   0,   0, 137,   0,  88,   0,   0,   0,   0,   0, 137,   0, 110,   0,
      1,   0,   0,   0, 155,   0, 110,   0,   1,   0,   0,   0, 155,   0, 137,   0,
      1,   0,   0,   0, 178,   0,  88,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  94,   0,  45,   0,   0,   0,   0,   0,  94,   0,  67,   0,
      0,   0,   0,   0, 111,   0,  95,   0,   0,   0,   0,   0, 111,   0, 105,   0,
      0,   0,   0,   0, 148,   0,  95,   0,   0,   0,   0,   0, 123,   0, 105,   0,
      1,   0,   0,   0, 111,   0, 143,   0,   1,   0,   0,   0, 130,   0, 105,   0,
      1,   0,   0,   0, 148,   0, 143,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,  21,   0,  76,   0,   0,   0,   0,   0,  35,   0,  23,   0,
      0,   0,   0,   0,  35,   0,  59,   0,   0,   0,   0,   0,  86,   0,  59,   0,
      0,   0,   0,   0,  86,   0,  76,   0,   0,   0,   0,   0, 111,   0, 111,   0,
      0,   0,   0,   0, 111,   0, 105,   0,   0,   0,   0,   0, 154,   0,  59,   0,
      0,   0,   0,   0, 154,   0,  76,   0,   1,   0,   0,   0, 154,   0, 105,   0,
      1,   0,   0,   0, 185,   0,  59,   0,   1,   0,   0,   0, 185,   0, 105,   0,
      1,   0,   0,   0, 185,   0, 168,   0,   2,   0,   0,   0,   0,   0,   0,   0,
      2,   0,   0,   0,   0,   0,   0,   0,   2,   0,   0,   0,   0,   0,   0,   0,
} };
extern const U8Table<192> s_ConsoleGameA_Init_0 = { {
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
     69,  43,  43,  85, 112, 103, 184,  57,  51,  39,  25,  66, 182,  49, 101, 102,
     70,  22,  19,  64,  97,  96, 183,  48,  70,  22,  19,  64,  97,  96, 183,  48,
     69,  43,  43,  85, 112, 103, 184,  57,  51,  39,  25,  66, 182,  49, 101, 102,
     70,  22,  19,  64,  97,  96, 183,  48,  70,  22,  19,  64,  97,  96, 183,  48,
     69,  43,  43,  85, 112, 103, 184,  57,  51,  39,  25,  66, 182,  49, 101, 102,
     70,  22,  19,  64,  97,  96, 183,  48,  70,  22,  19,  64,  97,  96, 183,  48,
     64,  71,  82, 128, 114, 128, 165,  71,  75,  67,  75, 121, 117, 121, 191,  67,
     63,  52,  63,  75,  63, 102, 115, 120,   0,   0,   0,   0,   0,   0,   0,   0,
      0,   0,   0,   0,   0,   0,   0,   0,  36,  64, 118,  58, 114, 170, 169, 161,
      0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
} };
/* .data after ConsoleGameA_PenAt's static (+0x1C): the {0, 0} header of the D vtable [EX]. */
static u32 s_vtHeadD[2] = {0, 0};
void *vtbl_ConsoleGameD[] = {
    (void *)ConsoleGameD_Dtor, (void *)ConsoleGameD_DeletingDtor, (void *)ConsoleGameD_Init,
    (void *)ConsoleGameD_Update, (void *)ConsoleGameD_Draw, NULL,
    NULL,
};
void *vtbl_ConsoleGameC[] = {
    (void *)ConsoleGameC_Dtor, (void *)ConsoleGameC_DeletingDtor, (void *)ConsoleGameC_Init,
    (void *)ConsoleGameC_Update, (void *)ConsoleGameC_Draw, NULL,
    NULL,
};
void *vtbl_ConsoleGameB[] = {
    (void *)ConsoleGameB_Dtor, (void *)ConsoleGameB_DeletingDtor, (void *)ConsoleGameB_Init,
    (void *)ConsoleGameB_Update, (void *)ConsoleGameB_Draw, NULL,
    NULL,
};
void *vtbl_ConsoleGameA[] = {
    (void *)ConsoleGameA_Dtor, (void *)ConsoleGameA_DeletingDtor, (void *)ConsoleGameA_Init,
    (void *)ConsoleGameA_Update, (void *)ConsoleGameA_Draw, NULL,
    NULL, (void *)Vt02188948_Dtor, (void *)Vt02188948_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, (void *)StateMsg_Dtor,
    (void *)StateMsg_DeletingDtor, NULL, NULL,
    (void *)_ZN11ClosingFileD1Ev, (void *)_ZN11ClosingFileD0Ev,
};
char s_Fmt_ConsoleGameA_Update_0[] = "%5d";
char s_Fmt_ConsoleGameA_Update_1[] = "%2d";
char s_Fmt_ConsoleGameA_Update_2[] = "%02d";
char s_Fmt_ConsoleGameB_Update_0[] = "%d";
char s_Txt_ConsoleGameD_Update_0[] = " ";
char s_Txt_ConsoleGameD_Update_1[] = "     ";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
