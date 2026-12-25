#ifndef GAME_CONSOLEGAME_H
#define GAME_CONSOLEGAME_H

#include "types.h"
#include "game/StateMachine.h"

/*
 * The four "console" mini games (graphics from /console/background.bin, 0x020832DC..0x0209864C).
 * Every game exists twice:
 *  - as the member (at +0xC) of a full-screen state, states 0x2E..0x31 (src/console_state_020832dc.cpp),
 *    with a 5-slot vtable {D1, D0, Init, Update, Draw} (src/console_game_02085714.cpp, ConsoleGameA..D);
 *  - as the ScreenGame object of screen 0x40 (game/ScreenGame.h, src/console_screen_game_0208f15c.cpp),
 *    with a 7-slot vtable.
 *
 *  game | state | 5-slot class (vtable, ctor, size)          | ScreenGame kind (vtable, ctor, size)
 *  A    | 0x2E  | vtbl_ConsoleGameA, ConsoleGameA_Construct, 0x93D8       | 0: vtbl_ConsoleScreenGameA, ConsoleScreenGameA_Construct, 0x93E0
 *  B    | 0x30  | vtbl_ConsoleGameB, ConsoleGameB_Construct, 0xD528       | 2: vtbl_ConsoleScreenGameB, ConsoleScreenGameB_Construct, 0xD5AC
 *  C    | 0x2F  | vtbl_ConsoleGameC, ConsoleGameC_Construct, 0x9514       | 1: vtbl_ConsoleScreenGameC, ConsoleScreenGameC_Construct, 0x951C
 *  D    | 0x31  | vtbl_ConsoleGameD, ConsoleGameD_Construct, 0x719C       | 3: vtbl_ConsoleScreenGameD, ConsoleScreenGameD_Construct, 0x71A0
 *
 * The vtables are original data: constructors/destructors are free functions with explicit
 * vptr stores, virtual calls go through ConsoleGameV (cast).
 */

#define CG_ASSERT_OFFSET(type, field, off) \
    typedef char __check_cg_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

/*
 * Object position/state block (0x18 bytes; same head as UiPos). Constructed inline:
 * unk08 = 0, unk0C = 0, unk0D = 0, unk0E = 1.
 */
struct ConsoleObj {
    s32 x;      /* 0x00 */
    s32 y;      /* 0x04 */
    int unk08;  /* 0x08 */
    u8 unk0C;   /* 0x0C */
    u8 unk0D;   /* 0x0D */
    u8 unk0E;   /* 0x0E: 1 after construction */
    u8 unk0F;   /* 0x0F */
    u16 unk10;  /* 0x10 */
    u16 unk12;  /* 0x12 */
    u16 unk14;  /* 0x14 */
    u16 unk16;  /* 0x16 */
};

/* Shows an OBJ icon at (x, 0x1000) with the attributes {0xF8, 0x41F8, tile} (game D lives). */
static inline void ConsoleIcon_Show(ConsoleObj *o, s32 x, u16 tile) {
    o->unk12 = 0xf8;
    o->unk14 = 0x41f8;
    o->unk16 = tile;
    o->x = x;
    o->y = 0x1000;
    o->unk0C = 1;
    o->unk0E = 1;
}

/*
 * Sprite (0x2C bytes). Constructed inline: unk08 = 0, unk0C = 0, unk0D = 0, unk0E = 1,
 * unk0F = 0, unk10 = 0. Arrays of 127 of them are built by a do/while pointer loop.
 */
struct ConsoleSprite {
    s32 x;           /* 0x00 */
    s32 y;           /* 0x04 */
    int unk08;       /* 0x08 */
    u8 unk0C;        /* 0x0C */
    u8 unk0D;        /* 0x0D */
    u8 unk0E;        /* 0x0E: 1 after construction */
    u8 unk0F;        /* 0x0F */
    int unk10;       /* 0x10 */
    u8 unk14[0x18];  /* 0x14 */
};

/* Sprite start entry (8 bytes) of the table given to ConsoleSprites_Start. */
struct ConsoleSpriteDef {
    int anim;  /* 0x00: SpriteAnim_Play value */
    s16 x;     /* 0x04: pixels */
    s16 y;     /* 0x06 */
};

/*
 * Helper object of 0x1AD8 bytes created with operator new (_Znwm) by every game:
 * ctor ConsoleSprites_Construct / TouchFx_SpritesInit (127 sprites + 0xBE bytes read from a file at +0x15D8),
 * dtor (empty, returns this) ConsoleSprites_Dtor / HighScoreFx_Dtor. ConsoleSprites_Start starts `count`
 * sprites from a ConsoleSpriteDef table, ConsoleSprites_Update animates and draws them
 * (prototypes in game/ConsoleScreenGame.h).
 */
struct ConsoleSprites {
    ConsoleSprite sprites[127];  /* 0x0000 */
    union {
        u8 pad15D4[4];                /* 0x15D4 (TouchFx_SpritesInit reads its 0xBE bytes here) */
        const ConsoleSpriteDef *defs; /* 0x15D4: ConsoleSprites_Start */
    };
    u8 data[0xBE];               /* 0x15D8 */
    u8 pad1696[0x19D8 - 0x1696];
    s16 timers[127];             /* 0x19D8: frames until the next animation restart */
    s16 count;                   /* 0x1AD6: sprites in use */
};

extern "C" {
ConsoleSprites *ConsoleSprites_Construct(ConsoleSprites *self);
ConsoleSprites *ConsoleSprites_Dtor(ConsoleSprites *self);
ConsoleSprites *TouchFx_SpritesInit(ConsoleSprites *self);
ConsoleSprites *HighScoreFx_Dtor(ConsoleSprites *self);
}

/* Virtual interface of the 5-slot game classes (never constructed by the compiler). */
class ConsoleGameV {
public:
    virtual ~ConsoleGameV();
    virtual void Init(int kind, int arg);  /* slot 2 (0x08): called by the state constructor */
    virtual void Update(void *scene);      /* slot 3 (0x0C): the state's vfunc0C */
    virtual void Draw();                   /* slot 4 (0x10): the state's vfunc14 */
};

/* Game A (state 0x2E), vtable vtbl_ConsoleGameA, ctor ConsoleGameA_Construct, 0x93D8 bytes. */
struct ConsoleGameA {
    void *vtable;                  /* 0x0000 */
    ConsoleSprite sprites[127];    /* 0x0004 */
    ConsoleObj obj15D8;            /* 0x15D8 */
    ConsoleObj obj15F0;            /* 0x15F0 */
    u8 unk1608[0x74];              /* 0x1608: read from the console file */
    u8 unk167C[0x1A08 - 0x167C];   /* 0x167C */
    u16 count1A08;                 /* 0x1A08: sprites in use */
    u16 unk1A0A[127];              /* 0x1A0A: per sprite (draw priority?) */
    u16 timer1B08[127];            /* 0x1B08 */
    u8 state1C06[127];             /* 0x1C06 */
    u8 pad1C85;
    u16 timer1C86[127];            /* 0x1C86 */
    u16 unk1D84;                   /* 0x1D84 */
    u16 finalScore;                   /* 0x1D86: final score */
    u8 unk1D88;                    /* 0x1D88 */
    u8 pad1D89;
    s16 bgScroll;                   /* 0x1D8A: BG scroll */
    int unk1D8C;                   /* 0x1D8C */
    int unk1D90;                   /* 0x1D90 */
    int unk1D94;                   /* 0x1D94 */
    u16 unk1D98;                   /* 0x1D98 */
    u16 unk1D9A;                   /* 0x1D9A */
    u16 unk1D9C;                   /* 0x1D9C */
    u16 unk1D9E;                   /* 0x1D9E */
    u16 unk1DA0;                   /* 0x1DA0 */
    u16 unk1DA2;                   /* 0x1DA2 */
    u16 unk1DA4;                   /* 0x1DA4 */
    u16 unk1DA6;                   /* 0x1DA6 */
    u8 unk1DA8;                    /* 0x1DA8 */
    u8 pad1DA9;
    s16 unk1DAA;                   /* 0x1DAA */
    s16 unk1DAC;                   /* 0x1DAC */
    u8 unk1DAE;                    /* 0x1DAE */
    u8 unk1DAF;                    /* 0x1DAF */
    u32 countdown;                   /* 0x1DB0: countdown (frames) */
    u16 unk1DB4;                   /* 0x1DB4 */
    u16 unk1DB6;                   /* 0x1DB6 */
    u16 unk1DB8;                   /* 0x1DB8 */
    u16 unk1DBA;                   /* 0x1DBA */
    s16 highScore;                   /* 0x1DBC: game variable 0xBB (high score) */
    u16 screen1DBE[0x800];         /* 0x1DBE: BG0 screen */
    u16 screen2DBE[0x300];         /* 0x2DBE: BG2 screen */
    u8 unk33BE[2];                 /* 0x33BE */
    u32 chr33C0[0x6000 / 4];       /* 0x33C0: BG2 characters (4bpp, 8 pixels per word) */
    u8 unk93C0;                    /* 0x93C0 */
    u8 pad93C1[3];
    ConsoleSprites *spriteSet;       /* 0x93C4: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;       /* 0x93C8: TouchFx_SpritesInit */
    u8 unk93CC;                    /* 0x93CC */
    u8 pad93CD[3];
    int initArg;                   /* 0x93D0: Init arg */
    s16 kind;                      /* 0x93D4: Init kind (0x11 = special) */
    u8 done;                       /* 0x93D6: the state leaves when 1 */
    u8 scriptsAllowed;                    /* 0x93D7: the state may start scripts 0x74..0x77 */

    ConsoleGameV *V() { return (ConsoleGameV *)this; }
};

CG_ASSERT_OFFSET(ConsoleGameA, obj15D8, 0x15D8);
CG_ASSERT_OFFSET(ConsoleGameA, count1A08, 0x1A08);
CG_ASSERT_OFFSET(ConsoleGameA, timer1C86, 0x1C86);
CG_ASSERT_OFFSET(ConsoleGameA, highScore, 0x1DBC);
CG_ASSERT_OFFSET(ConsoleGameA, chr33C0, 0x33C0);
CG_ASSERT_OFFSET(ConsoleGameA, unk93C0, 0x93C0);
CG_ASSERT_OFFSET(ConsoleGameA, spriteSet, 0x93C4);
CG_ASSERT_OFFSET(ConsoleGameA, done, 0x93D6);

/* Game B (state 0x30), vtable vtbl_ConsoleGameB, ctor ConsoleGameB_Construct, 0xD528 bytes. */
struct ConsoleGameB {
    void *vtable;                  /* 0x0000 */
    ConsoleSprite spr04;           /* 0x0004 */
    ConsoleObj obj30;              /* 0x0030 */
    ConsoleObj obj48;              /* 0x0048 */
    ConsoleObj obj60;              /* 0x0060 */
    u8 spr04Cells[0x400];             /* 0x0078: spr04 cell data (0xC6 bytes from the file) */
    u8 unk0478[0x74];              /* 0x0478: read from the console file */
    u8 unk04EC[0x878 - 0x4EC];     /* 0x04EC */
    u32 timeLeft;                    /* 0x0878: time left (frames) */
    int timeLeftSecs;                    /* 0x087C */
    int timeLeftRem;                    /* 0x0880 */
    u16 unk884;                    /* 0x0884 */
    u16 unk886;                    /* 0x0886 */
    u16 unk888;                    /* 0x0888 */
    u16 unk88A;                    /* 0x088A */
    u16 touchX;                    /* 0x088C */
    u16 touchY;                    /* 0x088E */
    u16 prevTouchX;                    /* 0x0890 */
    u16 prevTouchY;                    /* 0x0892 */
    u8 touchFlags;                     /* 0x0894 */
    u8 pad895;
    u16 score;                    /* 0x0896 */
    u8 unk898;                     /* 0x0898 */
    u8 unk899;                     /* 0x0899 */
    u8 pad89A[2];
    u32 countdown;                    /* 0x089C: countdown (frames) */
    u16 unk8A0;                    /* 0x08A0 */
    u16 unk8A2;                    /* 0x08A2 */
    u16 unk8A4;                    /* 0x08A4 */
    u16 unk8A6;                    /* 0x08A6 */
    int countdownSecs;                    /* 0x08A8: countdown / 60 */
    int countdownRem;                    /* 0x08AC: countdown % 60 */
    s16 highScore;                    /* 0x08B0: game variable 0xBD (high score) */
    u16 screen8B2[0x300];          /* 0x08B2: BG0 screen */
    u16 screenEB2[0x300];          /* 0x0EB2: BG2 screen */
    u8 unk14B2[2];                 /* 0x14B2 */
    u8 chr14B4[0x6000];            /* 0x14B4: BG1 characters */
    u8 chr74B4[0x6000];            /* 0x74B4: characters from the file */
    ConsoleSprites *sprites;      /* 0xD4B4: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;       /* 0xD4B8: TouchFx_SpritesInit */
    void *touchFxParticles;                 /* 0xD4BC: dtor TouchFx_ParticlesDestroy */
    u8 unkD4C0;                    /* 0xD4C0 */
    u8 unkD4C1;                    /* 0xD4C1 */
    s16 scale;                   /* 0xD4C2 */
    s16 state;                   /* 0xD4C4: state 0..4 */
    u8 unkD4C6;                    /* 0xD4C6 */
    u8 unkD4C7;                    /* 0xD4C7 */
    int unkD4C8;                   /* 0xD4C8 */
    int unkD4CC;                   /* 0xD4CC */
    u32 counters[6];                /* 0xD4D0: counters, compared with 80% of targets */
    u32 targets[6];                /* 0xD4E8 */
    u32 colourMasks[6];                /* 0xD500: colour masks per bit of animalValue (ConsoleGameB_CountColours) */
    int animalValue;                   /* 0xD518: animal value (GameData animals[arg - 0x37] byte 0x11) */
    u8 unkD51C;                    /* 0xD51C */
    u8 padD51D[3];
    int initArg;                   /* 0xD520: Init arg */
    s16 kind;                      /* 0xD524: Init kind */
    u8 done;                      /* 0xD526: the state leaves when 1 */
    u8 scriptsAllowed;                    /* 0xD527: the state may start scripts 0x7B..0x7D */

    ConsoleGameV *V() { return (ConsoleGameV *)this; }
};

/* Game C (state 0x2F), vtable vtbl_ConsoleGameC, ctor ConsoleGameC_Construct, 0x9514 bytes. */
struct ConsoleGameC {
    void *vtable;                  /* 0x0000 */
    ConsoleSprite spr04;           /* 0x0004 */
    ConsoleSprite spr30;           /* 0x0030 */
    ConsoleSprite spr5C;           /* 0x005C */
    ConsoleSprite spr88;           /* 0x0088 */
    ConsoleObj objB4;              /* 0x00B4 */
    u8 anim0CC[0x400];             /* 0x00CC: animation data of spr04 (file, 0x30 bytes) */
    u8 anim4CC[0x400];             /* 0x04CC: of spr30 / spr5C (0x17E bytes) */
    u8 anim8CC[0x2000];            /* 0x08CC: of spr88 (0x644 bytes) */
    s16 unk28CC;                   /* 0x28CC */
    s16 unk28CE;                   /* 0x28CE */
    int timer;                     /* 0x28D0: 600 at the start */
    int timerSecs;                   /* 0x28D4 */
    int timerRem;                   /* 0x28D8 */
    u16 introTimer;                /* 0x28DC: frames of the intro (ConsoleGameC_Intro) */
    u16 introDone;                 /* 0x28DE */
    u16 unk28E0;                   /* 0x28E0 */
    u16 unk28E2;                   /* 0x28E2 */
    u16 touchX;                   /* 0x28E4: 0xF0 */
    u16 touchY;                   /* 0x28E6: 0xAF */
    u16 prevTouchX;                   /* 0x28E8: 0xF0 */
    u16 prevTouchY;                   /* 0x28EA: 0xAF */
    u8 unk28EC;                    /* 0x28EC */
    u8 pad28ED;
    s16 penX;                      /* 0x28EE: last pixel set by ConsoleGameC_PenAt */
    s16 penY;                      /* 0x28F0 */
    u16 penCount;                  /* 0x28F2: pixels hit */
    u16 nextHits;                  /* 0x28F4: penCount for the next 500 points */
    u16 score;                     /* 0x28F6 */
    s16 unk28F8;                   /* 0x28F8: high score, GameVar_Get(0xBC) */
    u16 screen28FA[0x300];         /* 0x28FA: BG0 screen */
    u16 screen2EFA[0x300];         /* 0x2EFA: BG2 screen */
    u8 unk34FA[2];                 /* 0x34FA */
    u32 chr34FC[0x1800];           /* 0x34FC: 4bpp tiles, 32 per row (pixel test ConsoleGameC_PenAt) */
    ConsoleSprites *sprites;       /* 0x94FC: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;       /* 0x9500: TouchFx_SpritesInit */
    u8 unk9504;                    /* 0x9504 */
    u8 pad9505;
    s16 level;                     /* 0x9506: score / 500, at most 31 */
    u8 unk9508;                    /* 0x9508 */
    u8 pad9509[3];
    int arg;                       /* 0x950C: Init arg */
    s16 kind;                      /* 0x9510: Init kind */
    u8 done;                       /* 0x9512: the state leaves when 1 */
    u8 scriptsAllowed;                    /* 0x9513: the state may start scripts 0x7E..0x80 */

    ConsoleGameV *V() { return (ConsoleGameV *)this; }
};

/* Score limits of game D's three ranks per kind (s_ConsoleRankLimits, 8 bytes per kind). */
struct ConsoleRankLimits {
    s16 rank3;  /* 0x0 */
    s16 rank2;  /* 0x2 */
    s16 rank1;  /* 0x4 */
    s16 pad;    /* 0x6 */
};

/* Game D (state 0x31), vtable vtbl_ConsoleGameD, ctor ConsoleGameD_Construct, 0x719C bytes. */
struct ConsoleGameD {
    void *vtable;                  /* 0x0000 */
    ConsoleObj obj04;              /* 0x0004 */
    ConsoleObj obj1C;              /* 0x001C */
    ConsoleSprite spr34;           /* 0x0034 */
    ConsoleObj obj60;              /* 0x0060 */
    ConsoleObj objs78[3];          /* 0x0078 */
    u8 anim0C0[0x400];             /* 0x00C0: animation data of spr34 (file, 0x58 bytes) */
    int timer;                     /* 0x04C0: 600 at the start */
    int unk04C4;                   /* 0x04C4 */
    int unk04C8;                   /* 0x04C8 */
    u16 introTimer;                /* 0x04CC: frames of the intro (ConsoleGameD_Intro) */
    u16 introDone;                 /* 0x04CE */
    u16 unk04D0;                   /* 0x04D0 */
    u16 unk04D2;                   /* 0x04D2 */
    u16 touchX;                   /* 0x04D4: 0xF0 */
    u16 touchY;                   /* 0x04D6: 0xAF */
    u16 prevTouchX;                   /* 0x04D8: 0xF0 */
    u16 prevTouchY;                   /* 0x04DA: 0xAF */
    u8 unk04DC;                    /* 0x04DC */
    u8 pad04DD;
    u16 lastTouchX;                   /* 0x04DE: 0xF0 */
    u16 lastTouchY;                   /* 0x04E0: 0xAF */
    s16 score;                   /* 0x04E2: shown with s_Fmt_ConsoleGameA_Update_0 */
    u8 unk04E4;                    /* 0x04E4 */
    u8 unk04E5;                    /* 0x04E5 */
    u8 pad04E6[2];
    int unk04E8;                   /* 0x04E8: 0xB4 */
    u16 highScore;                   /* 0x04EC: GameVar_Get(0xBA) */
    u8 pad04EE[2];
    u32 nextJingleScore;                   /* 0x04F0: next score with a jingle (+0x40) */
    u16 screen4F4[0x300];          /* 0x04F4: BG0 screen */
    u16 screenAF4[0x300];          /* 0x0AF4: BG2 screen */
    u32 chr10F4[0x1800];           /* 0x10F4: copy of the sub BG2 characters */
    s8 spr34Anim;                    /* 0x70F4: animation index + 1 of spr34 */
    u8 pad70F5[3];
    ConsoleSprites *sprites;       /* 0x70F8: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;       /* 0x70FC: TouchFx_SpritesInit */
    void *touchFxRising;                 /* 0x7100: 0x13E0 bytes, ctor TouchFx_RisingInit, dtor TouchFx_RisingDestroy */
    u8 unk7104;                    /* 0x7104 */
    u8 unk7105;                    /* 0x7105 */
    u8 pad7106[2];
    int arg;                       /* 0x7108: Init arg */
    s16 kind;                      /* 0x710C: Init kind (0x11 = special) */
    u16 lifeIcons;                 /* 0x710E: 0..6, icons objs78 (ConsoleGameD_UpdateLifeIcons) */
    s8 obj60HideTimer;                    /* 0x7110: frames until obj60 is hidden */
    u8 pad7111[3];
    u8 unk7114[0x80];              /* 0x7114: s_ConsoleGameD_Targets[kind] */
    s16 unk7194;                   /* 0x7194: shown with s_Fmt_ConsoleGameB_Update_0 */
    s16 unk7194Timer;                   /* 0x7196: frames to show unk7194 */
    s8 unk7198;                    /* 0x7198: 1 when the score passed 999 */
    u8 done;                       /* 0x7199: the state leaves when 1 */
    u8 unk719A;                    /* 0x719A: the state may start scripts 0x70..0x73 */
    u8 pad719B;

    ConsoleGameV *V() { return (ConsoleGameV *)this; }
};

CG_ASSERT_OFFSET(ConsoleGameB, obj60, 0x60);
CG_ASSERT_OFFSET(ConsoleGameB, chr14B4, 0x14B4);
CG_ASSERT_OFFSET(ConsoleGameB, timeLeft, 0x878);
CG_ASSERT_OFFSET(ConsoleGameB, highScore, 0x8B0);
CG_ASSERT_OFFSET(ConsoleGameB, targets, 0xD4E8);
CG_ASSERT_OFFSET(ConsoleGameB, kind, 0xD524);
CG_ASSERT_OFFSET(ConsoleGameB, sprites, 0xD4B4);
CG_ASSERT_OFFSET(ConsoleGameB, done, 0xD526);
CG_ASSERT_OFFSET(ConsoleGameC, objB4, 0xB4);
CG_ASSERT_OFFSET(ConsoleGameC, screen28FA, 0x28FA);
CG_ASSERT_OFFSET(ConsoleGameC, sprites, 0x94FC);
CG_ASSERT_OFFSET(ConsoleGameC, done, 0x9512);
CG_ASSERT_OFFSET(ConsoleGameD, objs78, 0x78);
CG_ASSERT_OFFSET(ConsoleGameD, screen4F4, 0x4F4);
CG_ASSERT_OFFSET(ConsoleGameD, sprites, 0x70F8);
CG_ASSERT_OFFSET(ConsoleGameD, done, 0x7199);

#endif
