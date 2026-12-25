#ifndef GAME_SCONMAP_H
#define GAME_SCONMAP_H

#include "types.h"

/*
 * "sconmap" picture strips (src/sconmap_020e40c4.cpp): up to three 32x4-tile strips from
 * /sconmap/sconmap[_E].bin shown over the field on main BG2 (screen 0x06003000, chars
 * 0x06004000, BG ext palettes), each one opened/closed with a WIN0 wipe or a height animation
 * and scrolled sideways. A VCount IRQ (SconMap_VCountIrq) switches BG2/BG3/WIN0 at the top and the
 * bottom of every strip. Driven by the script commands of TitleScene_UpdateScreenEvents.
 */

/* One strip (SconMap::strips, 0x20 bytes). */
struct SconMapStrip {
    u16 flags;        /* 0x00: SCONMAP_* */
    u16 dir;          /* 0x02: 0 = from the right, else from the left */
    s16 y;            /* 0x04: top line of the strip (s_Txt_SconMap_Init_0) */
    s16 winLeft;      /* 0x06: WIN0 x1 */
    s16 winRight;     /* 0x08: WIN0 x2 */
    s16 top;          /* 0x0A: first shown line */
    s16 bottom;       /* 0x0C: line after the strip */
    u16 speed;        /* 0x0E: wipe speed */
    s16 bg2V;         /* 0x10: BG2 offsets of the picture */
    s16 bg2H;         /* 0x12 */
    s16 slideLeft;    /* 0x14: remaining slide distance */
    u16 slideSpeed;   /* 0x16 */
    s16 scrollSpeed;  /* 0x18: BG3 scroll per frame (24.8) */
    s16 bg3V;         /* 0x1A */
    s32 bg3H;         /* 0x1C: 24.8 */
};

enum {
    SCONMAP_WIPE = 0x01,     /* WIN0 wipe running */
    SCONMAP_OPEN = 0x02,     /* wipe opens (else closes) */
    SCONMAP_RESIZE = 0x04,   /* height animation running */
    SCONMAP_GROW = 0x08,     /* height animation opens (else closes) */
    SCONMAP_SHOWN = 0x10,    /* fully open: the picture is drawn */
    SCONMAP_SLIDE = 0x20,    /* BG2 slides by slideSpeed until slideLeft runs out */
};

/* Global state (g_SconMap, 0xE0 bytes). */
struct SconMap {
    u8 dirty;          /* 0x00: strips changed (copied at V-Blank) */
    u8 unk1;           /* 0x01 */
    u16 irqStep;       /* 0x02: VCount IRQ step 0..5 (strip = step / 2, odd = bottom) */
    u16 savedBg2Cnt;   /* 0x04 */
    u16 savedBldCnt;   /* 0x06 */
    u8 flags;          /* 0x08: 2 = brightness fade, 4 = strips animating, 0x80 = closing */
    u8 animMask;       /* 0x09: strips with a running wipe */
    u8 unkA[2];        /* 0x0A */
    s32 brightness;    /* 0x0C: 24.8 */
    s32 brightStep;    /* 0x10 */
    void (*oldIrq)(void);  /* 0x14: VCount IRQ handler before SconMap_Init */
    u32 bg2Ofs;        /* 0x18: the field's BG2 offset register value */
    s32 brightTarget;  /* 0x1C */
    SconMapStrip strips[3];     /* 0x20 (dsd: g_SconMapStrips) */
    SconMapStrip irqStrips[3];  /* 0x80 (dsd: g_SconMap_0): copy made at V-Blank */
};

typedef char __check_SconMapStrip_size[(sizeof(SconMapStrip) == 0x20) ? 1 : -1];
typedef char __check_SconMap_size[(sizeof(SconMap) == 0xE0) ? 1 : -1];
typedef char __check_SconMap_bg2Ofs[((unsigned long)&((SconMap *)0)->bg2Ofs == 0x18) ? 1 : -1];
typedef char __check_SconMap_strips[((unsigned long)&((SconMap *)0)->strips == 0x20) ? 1 : -1];
typedef char __check_SconMapStrip_bg3H[((unsigned long)&((SconMapStrip *)0)->bg3H == 0x1C) ? 1 : -1];

#endif
