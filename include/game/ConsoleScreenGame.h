#ifndef GAME_CONSOLESCREENGAME_H
#define GAME_CONSOLESCREENGAME_H

#include "game/ConsoleGame.h"

/*
 * The four console mini games as ScreenGame objects of screen 0x40 (game/ScreenGame.h,
 * src/console_screen_game_0208f15c.cpp): 7-slot vtables {D1, D0, Start, Update, Draw, vfunc14, IsBusy}.
 * Like the 5-slot versions (game/ConsoleGame.h) they are free functions with explicit vptr
 * stores; the vtables are original data.
 */

/* Inline construction of the shared object types (see game/ConsoleGame.h). */
#define CSG_INIT_OBJ(o)  \
    do {                 \
        (o)->unk08 = 0;  \
        (o)->unk0C = 0;  \
        (o)->unk0D = 0;  \
        (o)->unk0E = 1;  \
    } while (0)

#define CSG_INIT_SPRITE(s) \
    do {                   \
        (s)->unk08 = 0;    \
        (s)->unk0C = 0;    \
        (s)->unk0D = 0;    \
        (s)->unk0E = 1;    \
        (s)->unk0F = 0;    \
        (s)->unk10 = 0;    \
    } while (0)

/* Shared helpers (src/console_screen_game_0208f15c.cpp). */
extern "C" {
/* Starts `count` sprites from `defs` (animation + pixel position, random restart timers). */
void ConsoleSprites_Start(ConsoleSprites *self, const ConsoleSpriteDef *defs, s16 count);
/* Animates and draws the sprites started by ConsoleSprites_Start. */
void ConsoleSprites_Update(ConsoleSprites *self);
}

/* Game A, ScreenGame kind 0: vtable vtbl_ConsoleScreenGameA, ctor ConsoleScreenGameA_Construct, 0x93E0 bytes. */
struct ConsoleScreenGameA {
    void *vtable;                   /* 0x0000 */
    ConsoleSprite sprites[127];     /* 0x0004 */
    ConsoleObj obj15D8;             /* 0x15D8 */
    ConsoleObj obj15F0;             /* 0x15F0 */
    /* 0x1608..0x93C4: same layout as ConsoleGameA (game/ConsoleGame.h) */
    u8 unk1608[0x74];               /* 0x1608: read from the console file */
    u8 unk167C[0x1A08 - 0x167C];    /* 0x167C */
    u16 count1A08;                  /* 0x1A08: sprites in use */
    u16 unk1A0A[127];               /* 0x1A0A: per sprite (draw priority?) */
    u16 timer1B08[127];             /* 0x1B08 */
    u8 state1C06[127];              /* 0x1C06 */
    u8 pad1C85;
    u16 timer1C86[127];             /* 0x1C86 */
    u16 unk1D84;                    /* 0x1D84 */
    u8 unk1D86[2];                  /* 0x1D86 */
    u8 unk1D88;                     /* 0x1D88 */
    u8 pad1D89;
    s16 bgScroll;                    /* 0x1D8A: BG scroll */
    int unk1D8C;                    /* 0x1D8C */
    int unk1D90;                    /* 0x1D90 */
    int unk1D94;                    /* 0x1D94 */
    u16 unk1D98;                    /* 0x1D98 */
    u16 unk1D9A;                    /* 0x1D9A */
    u16 unk1D9C;                    /* 0x1D9C */
    u16 unk1D9E;                    /* 0x1D9E */
    u16 unk1DA0;                    /* 0x1DA0 */
    u16 unk1DA2;                    /* 0x1DA2 */
    u16 unk1DA4;                    /* 0x1DA4 */
    u16 unk1DA6;                    /* 0x1DA6 */
    u8 unk1DA8;                     /* 0x1DA8 */
    u8 pad1DA9;
    s16 unk1DAA;                    /* 0x1DAA */
    s16 unk1DAC;                    /* 0x1DAC */
    u8 unk1DAE;                     /* 0x1DAE */
    u8 unk1DAF;                     /* 0x1DAF */
    u32 countdown;                    /* 0x1DB0: countdown (frames) */
    u16 unk1DB4;                    /* 0x1DB4 */
    u16 unk1DB6;                    /* 0x1DB6 */
    s16 unk1DB8;                    /* 0x1DB8 */
    u16 unk1DBA;                    /* 0x1DBA (s16 in ConsoleGameA) */
    u16 unk1DBC;                    /* 0x1DBC */
    u16 screen1DBE[0x800];          /* 0x1DBE: BG0 screen */
    u16 screen2DBE[0x300];          /* 0x2DBE: BG2 screen */
    u8 unk33BE[2];                  /* 0x33BE */
    u32 chr33C0[0x6000 / 4];        /* 0x33C0: BG2 characters (4bpp, 8 pixels per word) */
    u8 unk93C0;                     /* 0x93C0 */
    u8 pad93C1[3];
    ConsoleSprites *spriteSet;        /* 0x93C4: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;        /* 0x93C8: TouchFx_SpritesInit */
    u8 unk93CC[0x93D8 - 0x93CC];    /* 0x93CC */
    u16 exitStep;                   /* 0x93D8: ending step, +1 per IsBusy call (Draw acts on 3..6) */
    u8 done;                        /* 0x93DA: returned by Update */
    s8 waypoint;                    /* 0x93DB: index into s_ConsoleScreenGameA_Waypoints (x, y pairs) */
    u8 unk93DC[0x93E0 - 0x93DC];    /* 0x93DC */
};

CG_ASSERT_OFFSET(ConsoleScreenGameA, obj15D8, 0x15D8);
CG_ASSERT_OFFSET(ConsoleScreenGameA, spriteSet, 0x93C4);
CG_ASSERT_OFFSET(ConsoleScreenGameA, done, 0x93DA);

/* Game B, ScreenGame kind 2: vtable vtbl_ConsoleScreenGameB, ctor ConsoleScreenGameB_Construct, 0xD5AC bytes. */
struct ConsoleScreenGameB {
    void *vtable;                   /* 0x0000 */
    ConsoleSprite spr04;            /* 0x0004 */
    ConsoleSprite spr30;            /* 0x0030 */
    ConsoleObj obj5C;               /* 0x005C */
    ConsoleObj obj74;               /* 0x0074 */
    ConsoleObj obj8C;               /* 0x008C */
    u8 cellData[0x8F4 - 0xA4];       /* 0x00A4 */
    /* 0x08F4..0x092E: ConsoleGameB 0x0878..0x08B2 */
    u32 timer8F4;                   /* 0x08F4: frames left */
    u32 timer8F4Secs;                     /* 0x08F8: timer8F4 / 60 */
    u32 timer8F4Rem;                     /* 0x08FC: timer8F4 % 60 */
    u16 introFrames;                     /* 0x0900: intro frames */
    u16 introDone;                     /* 0x0902: intro done */
    u16 unk904;                     /* 0x0904 */
    u16 unk906;                     /* 0x0906 */
    u16 unk908;                     /* 0x0908 */
    u16 unk90A;                     /* 0x090A */
    u16 lineX;                      /* 0x090C: pen position of the last frame */
    u16 lineY;                      /* 0x090E */
    u8 unk910;                      /* 0x0910 */
    u8 pad911;
    u16 score;                      /* 0x0912 */
    u8 bonusTimeRunning;                      /* 0x0914: bonus time running */
    u8 unk915;                      /* 0x0915 */
    u8 pad916[2];
    u32 timer918;                   /* 0x0918: bonus frames left */
    u16 unk91C;                     /* 0x091C */
    u16 unk91E;                     /* 0x091E */
    s16 unk920;                     /* 0x0920 */
    u16 unk922;                     /* 0x0922 */
    u32 timer918Secs;                     /* 0x0924: timer918 / 60 */
    u32 timer918Rem;                     /* 0x0928: timer918 % 60 */
    u8 unk092C[2];                  /* 0x092C */
    u16 screen92E[0x300];           /* 0x092E: BG0 screen */
    u16 screenF2E[0x300];           /* 0x0F2E: BG2 screen */
    u8 unk152E[2];                  /* 0x152E */
    u8 chr1530[0x6000];             /* 0x1530: BG1 characters */
    u8 chr7530[0x6000];             /* 0x7530: characters from the file (color mask) */
    ConsoleSprites *sprites;        /* 0xD530: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;        /* 0xD534: TouchFx_SpritesInit */
    void *touchFxParticles;                  /* 0xD538: dtor TouchFx_ParticlesDestroy */
    /* 0xD53C..0xD57C: ConsoleGameB 0xD4C0..0xD500 */
    u8 unkD53C;                     /* 0xD53C */
    u8 unkD53D;                     /* 0xD53D */
    s16 scale;                    /* 0xD53E */
    s16 state;                    /* 0xD540: state 0..4 */
    u8 unkD542;                     /* 0xD542 */
    u8 unkD543;                     /* 0xD543 */
    int unkD544;                    /* 0xD544 */
    int unkD548;                    /* 0xD548 */
    u32 counters[6];                 /* 0xD54C: counters, compared with 80% of targets */
    u32 targets[6];                 /* 0xD564 */
    u32 colorFlags[6];              /* 0xD57C: per base color, bits of the colors counted for it */
    int animal;                     /* 0xD594: animal kind (color bits 0..5) */
    u8 unkD598[0xD5A4 - 0xD598];    /* 0xD598 */
    u16 exitStep;                   /* 0xD5A4: ending step, +1 per IsBusy call (Draw acts on 3..6) */
    u8 done;                        /* 0xD5A6: returned by Update */
    s8 waypoint;                    /* 0xD5A7: index into s_ConsoleScreenGameB_Waypoints (x, y pairs) */
    u8 unkD5A8;                     /* 0xD5A8 */
    u8 unkD5A9[0xD5AC - 0xD5A9];    /* 0xD5A9 */
};

CG_ASSERT_OFFSET(ConsoleScreenGameB, obj8C, 0x8C);
CG_ASSERT_OFFSET(ConsoleScreenGameB, chr1530, 0x1530);
CG_ASSERT_OFFSET(ConsoleScreenGameB, sprites, 0xD530);
CG_ASSERT_OFFSET(ConsoleScreenGameB, done, 0xD5A6);

/* Game C, ScreenGame kind 1: vtable vtbl_ConsoleScreenGameC, ctor ConsoleScreenGameC_Construct, 0x951C bytes. */
struct ConsoleScreenGameC {
    void *vtable;                   /* 0x0000 */
    ConsoleSprite spr04;            /* 0x0004 */
    ConsoleSprite spr30;            /* 0x0030 */
    ConsoleSprite spr5C;            /* 0x005C */
    ConsoleSprite spr88;            /* 0x0088 */
    ConsoleObj objB4;               /* 0x00B4 */
    /* 0x00CC..0x9508: same layout as ConsoleGameC (game/ConsoleGame.h) */
    u8 cellData[0x28CC - 0xCC];      /* 0x00CC */
    s16 unk28CC;                    /* 0x28CC */
    s16 unk28CE;                    /* 0x28CE */
    u32 timer28D0;                  /* 0x28D0: frames left */
    u32 minutes28D4;                /* 0x28D4: timer28D0 / 60 */
    u32 seconds28D8;                /* 0x28D8: timer28D0 % 60 */
    u16 introTimer;                 /* 0x28DC */
    u16 introDone;                  /* 0x28DE */
    u8 unk28E0[0x28E8 - 0x28E0];    /* 0x28E0 */
    u16 lineX;                      /* 0x28E8: pen position of the last frame */
    u16 lineY;                      /* 0x28EA */
    u8 unk28EC[2];                  /* 0x28EC */
    s16 penX;                       /* 0x28EE: last pixel counted by ConsoleScreenGameC_PenAt */
    s16 penY;                       /* 0x28F0 */
    u16 penCount;                   /* 0x28F2: pixels hit */
    u16 nextHits;                   /* 0x28F4: penCount for the next 500 points */
    u16 score;                      /* 0x28F6 */
    u8 unk28F8[0x28FA - 0x28F8];    /* 0x28F8 */
    u16 screen28FA[0x300];          /* 0x28FA: BG0 screen */
    u16 screen2EFA[0x300];          /* 0x2EFA: BG2 screen */
    u8 unk34FA[2];                  /* 0x34FA */
    u32 chr34FC[0x1800];            /* 0x34FC: 4bpp tiles, 32 per row */
    ConsoleSprites *sprites;        /* 0x94FC: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;        /* 0x9500: TouchFx_SpritesInit */
    u8 unk9504[2];                  /* 0x9504 */
    s16 level;                      /* 0x9506: score / 500, at most 31 */
    u8 unk9508[0x9514 - 0x9508];    /* 0x9508 */
    u16 exitStep;                   /* 0x9514: ending step, +1 per IsBusy call (Draw acts on 3..6) */
    u8 done;                        /* 0x9516: returned by Update */
    s8 waypoint;                    /* 0x9517: index into s_ConsoleScreenGameC_Waypoints (x, y pairs) */
    u8 unk9518[0x951C - 0x9518];    /* 0x9518 */
};

CG_ASSERT_OFFSET(ConsoleScreenGameC, objB4, 0xB4);
CG_ASSERT_OFFSET(ConsoleScreenGameC, screen28FA, 0x28FA);
CG_ASSERT_OFFSET(ConsoleScreenGameC, sprites, 0x94FC);
CG_ASSERT_OFFSET(ConsoleScreenGameC, done, 0x9516);

/* Game D, ScreenGame kind 3: vtable vtbl_ConsoleScreenGameD, ctor ConsoleScreenGameD_Construct, 0x71A0 bytes. */
struct ConsoleScreenGameD {
    void *vtable;                   /* 0x0000 */
    ConsoleObj obj04;               /* 0x0004 */
    ConsoleObj obj1C;               /* 0x001C */
    ConsoleSprite spr34;            /* 0x0034 */
    ConsoleObj obj60;               /* 0x0060 */
    ConsoleObj objs78[3];           /* 0x0078 */
    /* 0x00C0..0x70F8: same layout as ConsoleGameD (game/ConsoleGame.h) */
    u8 anim0C0[0x400];              /* 0x00C0: animation data of spr34 */
    int timer;                      /* 0x04C0: frames left */
    int timerSecs;                    /* 0x04C4: timer / 60 */
    int timerRem;                    /* 0x04C8: timer % 60 */
    u16 introTimer;                 /* 0x04CC */
    u16 introDone;                  /* 0x04CE */
    u16 unk04D0;                    /* 0x04D0 */
    u16 unk04D2;                    /* 0x04D2 */
    u16 unk04D4;                    /* 0x04D4 */
    u16 unk04D6;                    /* 0x04D6 */
    u16 lineX;                      /* 0x04D8: pen position of the last frame */
    u16 lineY;                      /* 0x04DA */
    u8 unk04DC;                     /* 0x04DC */
    u8 pad04DD;
    s16 penX;                       /* 0x04DE: last pixel counted by ConsoleScreenGameD_PenAt */
    s16 penY;                       /* 0x04E0 */
    s16 penCount;                   /* 0x04E2: pixels hit (the score) */
    u8 unk04E4[0x4F0 - 0x4E4];      /* 0x04E4 */
    u32 nextJingleScore;                    /* 0x04F0: next score with a jingle (+0x40) */
    u16 screen4F4[0x300];           /* 0x04F4: BG0 screen */
    u16 screenAF4[0x300];           /* 0x0AF4: BG2 screen */
    u32 chr10F4[0x1800];            /* 0x10F4: 4bpp characters */
    s8 spr34Anim;                     /* 0x70F4: animation index + 1 of spr34 */
    u8 pad70F5[3];
    ConsoleSprites *sprites;        /* 0x70F8: ConsoleSprites_Construct */
    ConsoleSprites *touchFxSprites;        /* 0x70FC: TouchFx_SpritesInit */
    void *touchFxRising;                  /* 0x7100: dtor TouchFx_RisingDestroy */
    u8 unk7104[0x7110 - 0x7104];    /* 0x7104 */
    u16 exitStep;                   /* 0x7110: ending step, +1 per IsBusy call (Draw acts on 3..6) */
    u8 done;                        /* 0x7112: returned by Update */
    s8 waypoint;                    /* 0x7113: index into s_ConsoleScreenGameD_Waypoints (x, y pairs) */
    u16 lifeIcons;                  /* 0x7114: 0..6, icons objs78 (ConsoleScreenGameD_UpdateLifeIcons) */
    s8 obj60HideTimer;                     /* 0x7116: frames until obj60 is hidden */
    u8 pad7117;
    u8 unk7118[0x80];               /* 0x7118 */
    s16 unk7198;                    /* 0x7198: bonus shown with s_Fmt_ConsoleScreenGameB_Draw_0 */
    s16 unk719A;                    /* 0x719A: frames to show unk7198 */
    u8 unk719C[0x71A0 - 0x719C];    /* 0x719C */
};

CG_ASSERT_OFFSET(ConsoleScreenGameD, objs78, 0x78);
CG_ASSERT_OFFSET(ConsoleScreenGameD, sprites, 0x70F8);
CG_ASSERT_OFFSET(ConsoleScreenGameD, done, 0x7112);

#endif
