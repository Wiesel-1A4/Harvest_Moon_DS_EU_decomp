#ifndef GAME_TOUCHANIMALFX_H
#define GAME_TOUCHANIMALFX_H

#include "types.h"
#include "game/map.h"

/*
 * Sprite effects (src/touch_fx_0209864c.cpp, src/cartridge_020986f8.cpp), heap objects of the
 * screens in src/console_game_02085714.cpp / src/console_screen_game_0208f15c.cpp (e.g. ConsoleScreenGameB_Start keeps
 * a TouchFx02098588 at +0xD534 and a TouchFx0209881c at +0xD538). Each one has 127 sprite
 * slots followed by 0x400 bytes of data: the constructor reads 0xBE bytes from offset 0x18B6A8
 * of /console/touchanimal*.bin (path table s_TouchAnimalPathByLang indexed by the language byte
 * g_FileLanguage). Positions are 24.8 fixed point; the code only uses the first 18 / 124 slots.
 */

/* Sprite slot of TouchFx0209881c / TouchFx02098bcc (0x18 bytes) with its own OAM attributes;
   drawn with SpriteMgr_Add(g_SpriteMgr, 0, 0, sprite, 1). */
struct FxOamSprite {
    s32 x;          /* 0x00 */
    s32 y;          /* 0x04 */
    int unk8;       /* 0x08 */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E: 1 at construction */
    u8 unkF;        /* 0x0F */
    u16 unk10;      /* 0x10 */
    u16 attr0;      /* 0x12: OAM attributes */
    u16 attr1;      /* 0x14 */
    u16 attr2;      /* 0x16 */
};

/*
 * Animated sprites (ctor TouchFx_SpritesInit; Init TouchFx_SpritesReset, Update/Draw TouchFx_SpritesUpdate):
 * 18 cell-animated sprites at the positions of the u16 {x, y} table s_TouchFx_SpritesReset_0 that
 * appear one by one (every second frame) and replay animation 3 after a random delay.
 */
struct TouchFx02098588 {
    MapSprite sprites[127];   /* 0x0000: anim set up from `data` (SpriteAnim_Init) */
    u8 data[0x400];           /* 0x15D4 */
    s16 timers[127];          /* 0x19D4: delay before the animation restarts */
    s16 tick;                 /* 0x1AD2: frame counter (0..1) */
    s16 count;                /* 0x1AD4: sprites shown (0..18) */
};

/* Motion of a TouchFx0209881c particle (0x14 bytes, sign-magnitude 20.12 values made by
   FxSM_Make32 / FxSM_Make16, read back with FxSM_ToInt / FxSM_Widen). */
struct FxMotion {
    u32 x;          /* 0x00 */
    u32 y;          /* 0x04 */
    u32 vy;         /* 0x08: added to y every frame (15/4096 at spawn) */
    s16 cos;        /* 0x0C: FX_CosIdx of a random angle (unused by the update) */
    s16 sin;        /* 0x0E: FX_SinIdx of another random angle; (value & 0xFFF) added to y */
    s16 accel;      /* 0x10: added to vy every frame (30/4096 at spawn) */
    u8 pad12[2];    /* 0x12 */
};

/*
 * Particles (ctor TouchFx_ParticlesInit, dtor TouchFx_ParticlesDestroy, Clear TouchFx_ParticlesClear, Update/Draw
 * TouchFx_ParticlesUpdate, Spawn TouchFx_ParticlesSpawn(self, x, y, type 1..3 = OAM tile/size)): start after
 * 10 frames, accelerate downwards; a particle is removed when its y passes 200.
 */
struct TouchFx0209881c {
    FxOamSprite sprites[127]; /* 0x0000 */
    u8 data[0x400];           /* 0x0BE8 */
    FxMotion motion[127];     /* 0x0FE8 */
    s16 timers[127];          /* 0x19D4: start delay */
    s16 states[127];          /* 0x1AD2: 1 = active */
};

/*
 * Rising sprites (ctor TouchFx_RisingInit, dtor TouchFx_RisingDestroy, Clear TouchFx_RisingClear, Update/Draw
 * TouchFx_RisingUpdate, Spawn TouchFx_RisingSpawn(self, x, y, type)): move up 0.5 pixel per frame,
 * swaying by the s16 wave table s_WaveTable; removed above y -16.
 */
struct TouchFx02098bcc {
    FxOamSprite sprites[127]; /* 0x0000 */
    u8 data[0x400];           /* 0x0BE8 */
    s16 phase[127];           /* 0x0FE8: index into the wave table (step 2) */
    s16 states[127];          /* 0x10E6: 1 = active */
    s32 dx[127];              /* 0x11E4: current sway offset (24.8) */
};

#define TAFX_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]
TAFX_ASSERT_OFFSET(TouchFx02098588, data, 0x15D4);
TAFX_ASSERT_OFFSET(TouchFx02098588, timers, 0x19D4);
TAFX_ASSERT_OFFSET(TouchFx02098588, count, 0x1AD4);
TAFX_ASSERT_OFFSET(TouchFx0209881c, data, 0xBE8);
TAFX_ASSERT_OFFSET(TouchFx0209881c, motion, 0xFE8);
TAFX_ASSERT_OFFSET(TouchFx0209881c, timers, 0x19D4);
TAFX_ASSERT_OFFSET(TouchFx0209881c, states, 0x1AD2);
TAFX_ASSERT_OFFSET(TouchFx02098bcc, phase, 0xFE8);
TAFX_ASSERT_OFFSET(TouchFx02098bcc, states, 0x10E6);
TAFX_ASSERT_OFFSET(TouchFx02098bcc, dx, 0x11E4);
typedef char __check_TouchFx0209881c_size[(sizeof(TouchFx0209881c) == 0x1BD0) ? 1 : -1];
typedef char __check_TouchFx02098bcc_size[(sizeof(TouchFx02098bcc) == 0x13E0) ? 1 : -1];

extern "C" {
TouchFx02098588 *TouchFx_SpritesInit(TouchFx02098588 *self);
void TouchFx_SpritesReset(TouchFx02098588 *self);
void TouchFx_SpritesUpdate(TouchFx02098588 *self);
TouchFx0209881c *TouchFx_ParticlesInit(TouchFx0209881c *self);
TouchFx0209881c *TouchFx_ParticlesDestroy(TouchFx0209881c *self);
void TouchFx_ParticlesClear(TouchFx0209881c *self);
void TouchFx_ParticlesUpdate(TouchFx0209881c *self);
void TouchFx_ParticlesSpawn(TouchFx0209881c *self, int x, int y, int type);
TouchFx02098bcc *TouchFx_RisingInit(TouchFx02098bcc *self);
TouchFx02098bcc *TouchFx_RisingDestroy(TouchFx02098bcc *self);
void TouchFx_RisingClear(TouchFx02098bcc *self);
void TouchFx_RisingUpdate(TouchFx02098bcc *self);
void TouchFx_RisingSpawn(TouchFx02098bcc *self, s32 x, s32 y, int type);
}

#endif
