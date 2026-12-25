// Screen fades: master brightness fades (modes 1/2/6/7), palette fades towards a target palette
// (modes 3..5) and modes 8..10 (Fade_UpdateToColor), per screen (1 = main engine, 0 = sub engine).

#include "game/GameData.h"

/*
 * The fade state is a run of separate static arrays in this file's .bss (g_FadeState..):
 * the init function addresses them from the section start (FadeState view below), the others
 * through their own symbols (distinct objects for mwcc's alias analysis).
 */
struct FadeState {
    s16 screen;      /* 0x00 (g_FadeState): screen being updated by Fade_Update */
    s16 wait[2];     /* 0x02 (g_FadeWait): frames between two steps */
    s16 step[2];     /* 0x06 (g_FadeStep): brightness / color step */
    s16 timer[2];    /* 0x0A (g_FadeTimer): frame counter */
    s16 mode[2];     /* 0x0E (g_Fade_Start_0) */
    s16 active[2];   /* 0x12 (g_FadeActive): 0 = idle; palette fades count their steps here */
};

namespace fadeview {
extern "C" FadeState g_FadeState;
}

#define REG_MASTER_BRIGHT ((vu16 *)0x0400006c)
#define REG_MASTER_BRIGHT_SUB ((vu16 *)0x0400106c)

#define REG_DISPSTAT ((vu16 *)0x04000004)

extern "C" {

extern const u16 s_fade_020bc9d8_0[];  /* fade colors by mode (8: red, 9: green, 10: blue) */
extern GameData *g_GameData;
/* .bss definitions: this order gives the original layout (mwcc reorders them). */
s16 g_FadeState;     /* screen being updated by Fade_Update */
s16 g_FadeTimer[2];  /* frame counter */
s16 g_FadeStep[2];  /* brightness / color step */
s16 g_Fade_Start_0[2];  /* mode */
s16 g_FadeActive[2];  /* 0 = idle; palette fades count their steps here */
s16 g_FadeWait[2];  /* frames between two steps */
s8 g_BrightnessFadeRunning[2];   /* set while a brightness fade runs */
s8 g_MasterBrightness[2];   /* master brightness per screen (-16..16) */
void Fade_Start(int mode, int speed, int screen);
void Fade_UpdateToColor(void);
void Fade_UpdateBrightness(int kind);
u8 *Pal_GetBg(u8 mainScreen);
u8 *Pal_GetObj(BOOL mainScreen);
u8 *Pal_GetBgExt(BOOL mainScreen);
u8 *Pal_GetObjExt(BOOL mainScreen);
void Pal_MarkBgDirty(u8 mainScreen);
void Pal_MarkObjDirty(BOOL mainScreen);
void Pal_MarkBgExtDirty(BOOL mainScreen);
void Pal_MarkObjExtDirty(BOOL mainScreen);
u8 *Pal_GetBgBase(u8 mainScreen);
u8 *Pal_GetObjBase(BOOL mainScreen);
u8 *Pal_GetBgExtBase(BOOL mainScreen);
u8 *Pal_GetObjExtBase(BOOL mainScreen);
void Pal_RestoreBgFromBase(int screen);
void GXx_SetMasterBrightness_(vu16 *dst, s32 brightness);
void OS_InitTick(void);

/*
 * Palette fades. The loops use the caller's function-scope locals (declared in the order
 * cur, dst, i, c, t, cr, tr, cg, tg, cb, tb: that order gives the ROM's register allocation)
 * and move every color component of the current palette one step (g_FadeStep[screen])
 * towards the target color.
 */
#define FADE_APPROACH(c, t)                                  \
    if (c > t) {                                             \
        c -= g_FadeStep[g_FadeState];                   \
        if (c < t) {                                         \
            c = t;                                           \
        }                                                    \
    } else if (c < t) {                                      \
        c += g_FadeStep[g_FadeState];                   \
        if (c > t) {                                         \
            c = t;                                           \
        }                                                    \
    }

#define FADE_COLOR()                                         \
    cr = (u16)(c & 0x1f);                                    \
    cg = (u16)((c & 0x3e0) >> 5);                            \
    cb = (u16)((c & 0x7c00) >> 10);                          \
    tr = (u16)(t & 0x1f);                                    \
    tg = (u16)((t & 0x3e0) >> 5);                            \
    tb = (u16)((t & 0x7c00) >> 10);                          \
    FADE_APPROACH(cr, tr)                                    \
    FADE_APPROACH(cg, tg)                                    \
    FADE_APPROACH(cb, tb)                                    \
    *cur++ = cr | (cg << 5) | (cb << 10)

/* Fades the n colors at curExpr towards the palette at dstExpr. */
#define FADE_PALETTE(curExpr, dstExpr, n, i)                 \
    do {                                                     \
        cur = (u16 *)(curExpr);                              \
        dst = (u16 *)(dstExpr);                              \
        for (i = 0; i < (n); i++) {                          \
            c = *cur;                                        \
            t = *dst;                                        \
            FADE_COLOR();                                    \
            dst++;                                           \
        }                                                    \
    } while (0)

/* Fades the n colors at curExpr towards the mode's color (s_fade_020bc9d8_0). */
#define FADE_PALETTE_TO_COLOR(curExpr, n, i)                 \
    do {                                                     \
        cur = (u16 *)(curExpr);                              \
        for (i = 0; i < (n); i++) {                          \
            c = *cur;                                        \
            t = s_fade_020bc9d8_0[g_Fade_Start_0[g_FadeState]]; \
            FADE_COLOR();                                    \
        }                                                    \
    } while (0)

/* Today's weather is fair (0..2: no storm). */
// 0x020bc9d8
BOOL Weather_IsTodayCalm(void) {
    return (u32)g_GameData->weatherToday <= 2;
}

// 0x020bc9f8
void Fade_Init(void) {
    OS_InitTick();
    fadeview::g_FadeState.active[0] = 0;
    fadeview::g_FadeState.active[1] = 0;
    fadeview::g_FadeState.timer[0] = 0;
    fadeview::g_FadeState.timer[1] = 0;
    fadeview::g_FadeState.mode[0] = 0;
    fadeview::g_FadeState.mode[1] = 0;
    fadeview::g_FadeState.screen = 0;
    g_MasterBrightness[0] = 0;
    g_MasterBrightness[1] = 0;
    g_BrightnessFadeRunning[0] = 0;
    g_BrightnessFadeRunning[1] = 0;
}

/*
 * Starts a fade on a screen unless one is running. speed < 0: one step every -speed frames,
 * speed > 0: steps of speed + 1 every frame.
 */
// 0x020bca4c
void Fade_Start(int mode, int speed, int screen) {
    if (g_FadeActive[screen] != 0) {
        return;
    }
    g_Fade_Start_0[screen] = mode;
    g_FadeActive[screen] = 1;
    g_FadeTimer[screen] = 0;
    switch (g_Fade_Start_0[screen]) {
    case 1:
        g_MasterBrightness[screen] = -16;
        g_BrightnessFadeRunning[screen] = 1;
        break;
    case 6:
        g_MasterBrightness[screen] = 0;
        g_BrightnessFadeRunning[screen] = 1;
        break;
    case 2:
        g_MasterBrightness[screen] = 16;
        g_BrightnessFadeRunning[screen] = 1;
        break;
    case 7:
        g_MasterBrightness[screen] = 0;
        g_BrightnessFadeRunning[screen] = 1;
        break;
    case 8:
    case 9:
    case 10:
        Pal_RestoreBgFromBase(screen);
        break;
    }
    if (screen != 0) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, g_MasterBrightness[screen]);
    } else {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT_SUB, g_MasterBrightness[screen]);
    }
    if (speed < 0) {
        g_FadeWait[screen] = -speed;
        g_FadeStep[screen] = 1;
    } else if (speed == 0) {
        g_FadeWait[screen] = 0;
        g_FadeStep[screen] = 1;
    } else if (speed > 0) {
        g_FadeWait[screen] = 0;
        g_FadeStep[screen] = speed + 1;
    }
}

/* Fades back in after a fade out of mode 6 / 7. */
// 0x020bcbe4
void Fade_StartReverse(int speed, int screen) {
    switch (g_Fade_Start_0[screen]) {
    case 6:
        Fade_Start(1, speed, screen);
        break;
    case 7:
        Fade_Start(2, speed, screen);
        break;
    }
}

// 0x020bcc30
void Fade_Update(void) {
    u16 *cur;
    u16 *dst;
    u16 i;
    u16 c;
    u16 t;
    s16 cr;
    s16 tr;
    s16 cg;
    s16 tg;
    s16 cb;
    s16 tb;

    g_FadeState = 1;
    do {
        int s = g_FadeState;
        if (g_FadeActive[s] != 0) {
            s16 mode = g_Fade_Start_0[s];
            if (mode == 1) {
                Fade_UpdateBrightness(0);
            } else if (mode == 6) {
                Fade_UpdateBrightness(1);
            } else if (mode == 2) {
                Fade_UpdateBrightness(2);
            } else if (mode == 7) {
                Fade_UpdateBrightness(3);
            } else if (mode >= 6) {
                Fade_UpdateToColor();
            } else if (++g_FadeTimer[s] > g_FadeWait[s]) {
                g_FadeTimer[s] = 0;
                g_FadeActive[s]++;
                FADE_PALETTE(Pal_GetBg(s != 0), Pal_GetBgBase(g_FadeState != 0), 0x100, i);
                FADE_PALETTE(Pal_GetObj(g_FadeState != 0), Pal_GetObjBase(g_FadeState != 0), 0x100, i);
                FADE_PALETTE(Pal_GetBgExt(g_FadeState != 0), Pal_GetBgExtBase(g_FadeState != 0), 0x100, i);
                FADE_PALETTE(Pal_GetObjExt(g_FadeState != 0), Pal_GetObjExtBase(g_FadeState != 0), 0x800, i);
                if (g_FadeActive[g_FadeState] >= 32 / g_FadeStep[g_FadeState]) {
                    g_FadeActive[g_FadeState] = 0;
                } else {
                    Pal_MarkBgDirty(g_FadeState != 0);
                    Pal_MarkObjDirty(g_FadeState != 0);
                    Pal_MarkBgExtDirty(g_FadeState != 0);
                    Pal_MarkObjExtDirty(g_FadeState != 0);
                }
            }
        }
    } while (--g_FadeState >= 0);
}

// 0x020bd4a4
void Fade_UpdateToColor(void) {
    u16 j;  /* the third loop's counter (a separate variable gives the ROM's registers) */
    u16 *cur;
    u16 i;
    u16 c;
    u16 t;
    s16 cr;
    s16 tr;
    s16 cg;
    s16 tg;
    s16 cb;
    s16 tb;

    int s = g_FadeState;
    s16 active = g_FadeActive[s];
    if (active == 0) {
        return;
    }
    if (++g_FadeTimer[s] <= g_FadeWait[s]) {
        return;
    }
    g_FadeTimer[s] = 0;
    g_FadeActive[s] = active + 1;
    FADE_PALETTE_TO_COLOR(Pal_GetBg(s != 0), 0x100, i);
    FADE_PALETTE_TO_COLOR(Pal_GetObj(g_FadeState != 0), 0x100, i);
    FADE_PALETTE_TO_COLOR(Pal_GetBgExt(g_FadeState != 0), 0x100, j);
    FADE_PALETTE_TO_COLOR(Pal_GetObjExt(g_FadeState != 0), 0x800, i);
    if (g_FadeActive[g_FadeState] >= 32 / g_FadeStep[g_FadeState]) {
        g_FadeActive[g_FadeState] = 0;
    } else {
        Pal_MarkBgDirty(g_FadeState != 0);
        Pal_MarkObjDirty(g_FadeState != 0);
        Pal_MarkBgExtDirty(g_FadeState != 0);
        Pal_MarkObjExtDirty(g_FadeState != 0);
    }
}

// 0x020bdbec
void Fade_UpdateBrightness(int kind) {
    int s = g_FadeState;
    if (++g_FadeTimer[s] > g_FadeWait[s]) {
        g_FadeTimer[s] = 0;
        switch (kind) {
        case 0:
            g_MasterBrightness[s] += g_FadeStep[s];
            if (g_MasterBrightness[s] >= 0) {
                g_MasterBrightness[s] = 0;
                g_FadeActive[s] = 0;
                g_BrightnessFadeRunning[s] = 0;
            }
            break;
        case 1:
            g_MasterBrightness[s] -= g_FadeStep[s];
            if (g_MasterBrightness[s] <= -16) {
                g_MasterBrightness[s] = -16;
                g_FadeActive[s] = 0;
                g_BrightnessFadeRunning[s] = 0;
            }
            break;
        case 2:
            g_MasterBrightness[s] -= g_FadeStep[s];
            if (g_MasterBrightness[s] <= 0) {
                g_MasterBrightness[s] = 0;
                g_FadeActive[s] = 0;
                g_BrightnessFadeRunning[s] = 0;
            }
            break;
        case 3:
            g_MasterBrightness[s] += g_FadeStep[s];
            if (g_MasterBrightness[s] >= 16) {
                g_MasterBrightness[s] = 16;
                g_FadeActive[s] = 0;
                g_BrightnessFadeRunning[s] = 0;
            }
            break;
        }
    }
    if (s != 0) {
        while (!(*REG_DISPSTAT & 1)) {
        }
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, g_MasterBrightness[s]);
    } else {
        while (!(*REG_DISPSTAT & 1)) {
        }
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT_SUB, g_MasterBrightness[s]);
    }
}

/* A fade is running on the screen. */
// 0x020bddb0
BOOL Fade_IsActive(int screen) {
    return g_FadeActive[screen] != 0;
}

}  // extern "C"

/* Fade colors by mode (8: red, 9: green, 10: blue); defined after its users. */
extern "C" const u16 s_fade_020bc9d8_0[] = {0, 0, 0, 0, 0, 0, 0, 0x7fff, 0x1f, 0x3e0, 0x7c00};
