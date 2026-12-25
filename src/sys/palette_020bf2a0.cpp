// VRAM palette copies, fades and the time-of-day tint (.bss 0x021C0EEC.., tables at 0x02154690 and
// at 0x0218ABA8.., static initializer 0x021479B8).

#include "game/File.h"
#include "game/data_table.h"

/*
 * Palette manager state (.bss 0x021C0EEC): dirty flags of the RAM copies, the time-of-day tint
 * and the fade parameters. The RAM palettes (0x200 bytes each, extended OBJ 0x1000) come in
 * pairs: the source as loaded and the displayed (tinted) copy that is sent in VBlank.
 */
/* PalState::tint: blend amount (0..0xFF) between the tint tables `from` and `to`. */
struct PalTint {
    u16 amount : 8;
    u16 from : 4;
    u16 to : 4;
};

struct PalState {
    u8 objMainDirty;     /* 0x00 */
    u8 objExtMainDirty;  /* 0x01 */
    u8 objExtSubDirty;   /* 0x02 */
    u8 bgSubDirty;       /* 0x03 */
    u8 bgMainDirty;      /* 0x04 */
    u8 bgExtSubDirty;    /* 0x05 */
    u8 bgExtMainDirty;   /* 0x06 */
    u8 objSubDirty;      /* 0x07 */
    u16 tint[2];         /* 0x08: per screen (sub, main): amount | blend table a << 8 | b << 12 */
    u16 *tintTblMain;    /* 0x0C */
    u16 *tintTblSub;     /* 0x10 */
    u8 enabledMain;      /* 0x14: time-of-day tint on the main screen (Tint_InitMain: map < 10) */
    u8 enabledSub;       /* 0x15: ... on the sub screen (Tint_SetSubEnabled) */
    u8 hour;             /* 0x16: time of the last update (0xFF = none) */
    u8 minute;           /* 0x17 */
    u8 pending;          /* 0x18: new values computed, applied over the next minutes (Tint_Update) */
    u8 curFade;          /* 0x19: fade amount (Pal_SetObjBlend) */
    u16 curColor;        /* 0x1A: fade color (BGR555) */
    u16 curTint;         /* 0x1C: tint (Pal_SetTint) */
    u8 fixedTime;        /* 0x1E: weather/hour fixed by Tint_SetFixed */
    u8 fixedWeather;     /* 0x1F */
    u8 fixedHour;        /* 0x20 */
    u8 pad21[3];
    u16 *tintTable;      /* 0x24: per hour from 6:00, amount | tables << 8 (Tint_SelectTable) */
    u8 *fadeTable;       /* 0x28: per hour: red, green, blue, amount */
};

#include "game/GameClock.h"  /* after #include "game/File.h" (GameClockObj) */

/*
 * View of g_PalState declared 0x14 bytes (2 * offset of tint + 4, MATCHING.md "declared size of
 * a global"): with it Pal_Init loads g_Pal_Init_2 after the tint store like the ROM.
 */
struct PalStateView14 {
    u8 objMainDirty;     /* 0x00 */
    u8 objExtMainDirty;  /* 0x01 */
    u8 objExtSubDirty;   /* 0x02 */
    u8 bgSubDirty;       /* 0x03 */
    u8 bgMainDirty;      /* 0x04 */
    u8 bgExtSubDirty;    /* 0x05 */
    u8 bgExtMainDirty;   /* 0x06 */
    u8 objSubDirty;      /* 0x07 */
    u16 tint[2];         /* 0x08 */
    u8 pad[8];           /* 0x0C */
};
namespace palview14 {
extern "C" PalStateView14 g_PalState;
}

/*
 * View of g_PalState declared 0x1E bytes, ending with curTint (no 4-aligned members, or the size
 * rounds up to 0x20): with it Tint_SetSubEnabled materialises the 0 of its else branch before loading
 * g_Pal_Init_1 like the ROM (globals_data.md "declared size of a global").
 */
struct PalStateView1E {
    u8 dirty[8];         /* 0x00 */
    u16 tint[2];         /* 0x08 */
    u8 tintTbl[8];       /* 0x0C: tintTblMain, tintTblSub */
    u8 enabledMain;      /* 0x14 */
    u8 enabledSub;       /* 0x15 */
    u8 hour;             /* 0x16 */
    u8 minute;           /* 0x17 */
    u8 pending;          /* 0x18 */
    u8 curFade;          /* 0x19 */
    u16 curColor;        /* 0x1A */
    u16 curTint;         /* 0x1C */
};
namespace palview1e {
extern "C" PalStateView1E g_PalState;
}

/*
 * The callers of the palette blend 0x020BFCB4 see its amount as a u16 (their `tint & 0xff` is then
 * computed before the argument moves); the definition takes a u32 that it reuses for the factor.
 */
namespace palblend {
extern "C" void Pal_Blend(u16 amount, u32 size, const u16 *from, const u16 *to, u16 *dst);
}

extern "C" {

extern u8 s_LightFade_SpringAutumn[];   /* fade per hour: spring / autumn */
extern u8 s_LightFade_Summer[];   /* summer */
extern u8 s_LightFade_Winter[];   /* winter */
extern u8 s_LightFade_BadWeather[];   /* bad weather */
extern char vtbl_ClockVar[];
extern u16 s_LightTint_SpringAutumn[];  /* tint per hour: spring / autumn */
extern u16 s_LightTint_Summer[];  /* summer */
extern u16 s_LightTint_Winter[];  /* winter */
extern u16 s_LightTint_BadWeather[];  /* bad weather */
extern PalState g_PalState;
extern u8 g_Pal_Init_0[2];  /* fade target green per screen */
extern u8 g_Pal_Init_1[2];  /* fade amount (percent) per screen */
extern u8 g_Pal_Init_2[2];  /* fade target red */
extern u8 g_Pal_Init_3[2];  /* fade target blue */
extern u16 g_Pal_Init_4[0x100];  /* BG ext palette source, sub */
extern u16 g_Pal_Init_5[0x100];  /* OBJ palette shown, main */
extern u16 g_Pal_Init_6[0x100];  /* BG ext palette shown, main */
extern u16 g_Pal_Init_7[0x100];  /* BG palette source, main */
extern u16 g_Pal_Init_8[0x100];  /* OBJ palette source, main */
extern u16 g_Pal_Init_9[0x100];  /* BG ext palette source, main */
extern u16 g_Pal_Init_10[0x100];  /* BG palette shown, sub */
extern u16 g_Pal_Init_11[0x100];  /* OBJ palette shown, sub */
extern u16 g_Pal_Init_12[0x100];  /* BG ext palette shown, sub */
extern u16 g_Pal_Init_13[0x100];  /* BG palette source, sub */
extern u16 g_Pal_Init_14[0x100];  /* OBJ palette source, sub */
extern u16 g_Pal_Init_15[0x100];  /* BG palette shown, main */
extern u16 g_Pal_Init_16[0x800];  /* OBJ ext palette source, sub */
extern u16 g_Pal_Init_17[0x800];  /* OBJ ext palette shown, main */
extern u16 g_Pal_Init_18[0x800];  /* OBJ ext palette source, main */
extern u16 g_Pal_Init_19[0x800];  /* OBJ ext palette shown, sub */
int Weather_GetToday(void);
void Pal_SetTint(u16 tint, BOOL mainScreen);
void Pal_SetObjBlend(u8 amount, u16 color, BOOL mainScreen);
void Pal_BlendToColor(const u16 *src, u16 *dst, u32 size, BOOL mainScreen);
void Pal_ApplyObjBlend(BOOL mainScreen);
void Pal_ApplyObjExtBlend(BOOL mainScreen);
void Pal_Blend(u32 amount, u32 size, const u16 *from, const u16 *to, u16 *dst);
void Pal_ApplyBgTint(BOOL mainScreen);
void Pal_ApplyBgExtTint(BOOL mainScreen);
void Tint_SelectTable(int weather);
void Tint_Calc(u32 hour, u32 minute);
u16 *Tint_GetBgColors(u16 index, BOOL mainScreen);
u16 *Tint_GetBgExtColors(u16 index, BOOL mainScreen);
void GX_SetBankForBGExtPltt(int bank);
void GX_SetBankForOBJExtPltt(int bank);
void GX_SetBankForSubBGExtPltt(int bank);
void GX_SetBankForSubOBJExtPltt(int bank);
int GX_ResetBankForBGExtPltt(void);
int GX_ResetBankForOBJExtPltt(void);
int GX_ResetBankForSubBGExtPltt(void);
int GX_ResetBankForSubOBJExtPltt(void);
void DC_FlushRange(const void *start, u32 size);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size);
void MIi_CpuCopy16(const void *src, void *dest, u32 size);
void MIi_CpuCopy32(const void *src, void *dest, u32 size);
void MIi_CpuClearFast(u32 data, void *dest, u32 size);
inline void MI_CpuClearFast(void *dest, u32 size) {
    MIi_CpuClearFast(0, dest, size);
}
void MIi_CpuCopyFast(const void *src, void *dest, u32 size);


// 0x020bf2a0
void Pal_Init(void) {
    MI_CpuClearFast(g_Pal_Init_15, 0x200);
    MI_CpuClearFast(g_Pal_Init_5, 0x200);
    MI_CpuClearFast(g_Pal_Init_7, 0x200);
    MI_CpuClearFast(g_Pal_Init_8, 0x200);
    MI_CpuClearFast(g_Pal_Init_10, 0x200);
    MI_CpuClearFast(g_Pal_Init_11, 0x200);
    MI_CpuClearFast(g_Pal_Init_13, 0x200);
    MI_CpuClearFast(g_Pal_Init_14, 0x200);
    MI_CpuClearFast(g_Pal_Init_6, 0x200);
    MI_CpuClearFast(g_Pal_Init_17, 0x200);
    MI_CpuClearFast(g_Pal_Init_9, 0x200);
    MI_CpuClearFast(g_Pal_Init_18, 0x200);
    MI_CpuClearFast(g_Pal_Init_12, 0x200);
    MI_CpuClearFast(g_Pal_Init_19, 0x200);
    MI_CpuClearFast(g_Pal_Init_4, 0x200);
    MI_CpuClearFast(g_Pal_Init_16, 0x200);
    palview14::g_PalState.bgMainDirty = 0;
    palview14::g_PalState.bgExtMainDirty = 0;
    palview14::g_PalState.objMainDirty = 0;
    palview14::g_PalState.objExtMainDirty = 0;
    palview14::g_PalState.bgSubDirty = 0;
    palview14::g_PalState.bgExtSubDirty = 0;
    palview14::g_PalState.objSubDirty = 0;
    palview14::g_PalState.objExtSubDirty = 0;
    palview14::g_PalState.tint[0] = 0;
    palview14::g_PalState.tint[1] = 0;
    g_Pal_Init_2[0] = 0;
    g_Pal_Init_2[1] = 0;
    g_Pal_Init_0[0] = 0;
    g_Pal_Init_0[1] = 0;
    g_Pal_Init_3[0] = 0;
    g_Pal_Init_3[1] = 0;
    g_Pal_Init_1[0] = 0;
    g_Pal_Init_1[1] = 0;
}

// 0x020bf45c
void Pal_LoadBg(const void *src, u32 offset, u32 size, BOOL mainScreen) {
    if (mainScreen) {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_7 + offset, size);
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_15 + offset, size);
        g_PalState.bgMainDirty = 1;
    } else {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_13 + offset, size);
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_10 + offset, size);
        g_PalState.bgSubDirty = 1;
    }
}

// 0x020bf4e8
void Pal_LoadObj(const void *src, u32 offset, u32 size, BOOL mainScreen) {
    if (mainScreen) {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_8 + offset, size);
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_5 + offset, size);
        g_PalState.objMainDirty = 1;
    } else {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_14 + offset, size);
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_11 + offset, size);
        g_PalState.objSubDirty = 1;
    }
}

// 0x020bf574
void Pal_LoadObjBlended(const void *src, u32 offset, u32 size, BOOL mainScreen) {
    if (offset < 0x80) {
        Pal_LoadObj(src, offset, size, mainScreen);
        return;
    }
    if (mainScreen) {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_8 + offset, size);
        Pal_BlendToColor((const u16 *)src, (u16 *)((u8 *)g_Pal_Init_5 + offset), size, 1);
        g_PalState.objMainDirty = 1;
    } else {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_14 + offset, size);
        Pal_BlendToColor((const u16 *)src, (u16 *)((u8 *)g_Pal_Init_11 + offset), size, 0);
        g_PalState.objSubDirty = 1;
    }
}

// 0x020bf618
void Pal_LoadBgExt(const void *src, u32 offset, u32 size, BOOL mainScreen) {
    if (mainScreen) {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_9 + offset, size);
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_6 + offset, size);
        g_PalState.bgExtMainDirty = 1;
    } else {
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_4 + offset, size);
        MIi_CpuCopy16(src, (u8 *)g_Pal_Init_12 + offset, size);
        g_PalState.bgExtSubDirty = 1;
    }
}

// 0x020bf6a4
void Pal_FlushBg(void) {
    if (g_PalState.bgMainDirty) {
        DC_FlushRange(g_Pal_Init_15, 0x200);
        MI_DmaCopy32(3, g_Pal_Init_15, (void *)0x05000000, 0x200);
        g_PalState.bgMainDirty = 0;
    }
    if (g_PalState.bgSubDirty) {
        DC_FlushRange(g_Pal_Init_10, 0x200);
        MI_DmaCopy32(3, g_Pal_Init_10, (void *)0x05000400, 0x200);
        g_PalState.bgSubDirty = 0;
    }
}

// 0x020bf734
void Pal_FlushObj(void) {
    if (g_PalState.objMainDirty) {
        DC_FlushRange(g_Pal_Init_5, 0x200);
        MI_DmaCopy32(3, g_Pal_Init_5, (void *)0x05000200, 0x200);
        g_PalState.objMainDirty = 0;
    }
    if (g_PalState.objSubDirty) {
        DC_FlushRange(g_Pal_Init_11, 0x200);
        MI_DmaCopy32(3, g_Pal_Init_11, (void *)0x05000600, 0x200);
        g_PalState.objSubDirty = 0;
    }
}

// 0x020bf7c8
void Pal_FlushBgExt(void) {
    u8 i;
    if (g_PalState.bgExtMainDirty) {
        int bank = GX_ResetBankForBGExtPltt();
        DC_FlushRange(g_Pal_Init_6, 0x200);
        for (i = 0; i < 16; i++) {
            MI_DmaCopy32(3, g_Pal_Init_6 + i * 16, (void *)(0x06894000 + (i << 9)), 0x20);
        }
        g_PalState.bgExtMainDirty = 0;
        GX_SetBankForBGExtPltt(bank);
    }
    if (g_PalState.bgExtSubDirty) {
        int bank = GX_ResetBankForSubBGExtPltt();
        DC_FlushRange(g_Pal_Init_12, 0x200);
        for (i = 0; i < 16; i++) {
            MI_DmaCopy32(3, g_Pal_Init_12 + i * 16, (void *)(0x0689c000 + (i << 9)), 0x20);
        }
        g_PalState.bgExtSubDirty = 0;
        GX_SetBankForSubBGExtPltt(bank);
    }
}

// 0x020bf8c4
void Pal_FlushObjExt(void) {
    if (g_PalState.objExtMainDirty) {
        int bank = GX_ResetBankForOBJExtPltt();
        DC_FlushRange(g_Pal_Init_17, 0x1000);
        MI_DmaCopy32(3, g_Pal_Init_17, (void *)0x06890000, 0x1000);
        g_PalState.objExtMainDirty = 0;
        GX_SetBankForOBJExtPltt(bank);
    }
    if (g_PalState.objExtSubDirty) {
        int bank = GX_ResetBankForSubOBJExtPltt();
        DC_FlushRange(g_Pal_Init_19, 0x1000);
        MI_DmaCopy32(3, g_Pal_Init_19, (void *)0x068a0000, 0x1000);
        g_PalState.objExtSubDirty = 0;
        GX_SetBankForSubOBJExtPltt(bank);
    }
}

// 0x020bf978
u16 *Pal_GetBg(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_15 : g_Pal_Init_10;
}

// 0x020bf990
u16 *Pal_GetObj(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_5 : g_Pal_Init_11;
}

// 0x020bf9a8
u16 *Pal_GetBgExt(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_6 : g_Pal_Init_12;
}

// 0x020bf9c0
u16 *Pal_GetObjExt(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_17 : g_Pal_Init_19;
}

// 0x020bf9d8
void Pal_MarkBgDirty(BOOL mainScreen) {
    if (mainScreen) {
        g_PalState.bgMainDirty = 1;
    } else {
        g_PalState.bgSubDirty = 1;
    }
}

// 0x020bf9f8
void Pal_MarkObjDirty(BOOL mainScreen) {
    if (mainScreen) {
        g_PalState.objMainDirty = 1;
    } else {
        g_PalState.objSubDirty = 1;
    }
}

// 0x020bfa18
void Pal_MarkBgExtDirty(BOOL mainScreen) {
    if (mainScreen) {
        g_PalState.bgExtMainDirty = 1;
    } else {
        g_PalState.bgExtSubDirty = 1;
    }
}

// 0x020bfa38
void Pal_MarkObjExtDirty(BOOL mainScreen) {
    if (mainScreen) {
        g_PalState.objExtMainDirty = 1;
    } else {
        g_PalState.objExtSubDirty = 1;
    }
}

// 0x020bfa58
u16 *Pal_GetBgBase(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_7 : g_Pal_Init_13;
}

// 0x020bfa70
u16 *Pal_GetObjBase(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_8 : g_Pal_Init_14;
}

// 0x020bfa88
u16 *Pal_GetBgExtBase(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_9 : g_Pal_Init_4;
}

// 0x020bfaa0
u16 *Pal_GetObjExtBase(BOOL mainScreen) {
    return mainScreen ? g_Pal_Init_18 : g_Pal_Init_16;
}

// 0x020bfab8
void Pal_SetTint(u16 tint, BOOL mainScreen) {
    g_PalState.tint[mainScreen] = tint;
    Pal_ApplyBgTint(mainScreen);
    Pal_ApplyBgExtTint(mainScreen);
    Pal_MarkBgDirty(mainScreen);
    Pal_MarkBgExtDirty(mainScreen);
}

// 0x020bfaf4
void Pal_SetObjBlend(u8 amount, u16 color, BOOL mainScreen) {
    g_Pal_Init_1[mainScreen] = amount;
    g_Pal_Init_2[mainScreen] = color & 0x1f;
    g_Pal_Init_0[mainScreen] = (color & 0x3e0) >> 5;
    g_Pal_Init_3[mainScreen] = (color & 0x7c00) >> 10;
    Pal_ApplyObjBlend(mainScreen);
    Pal_ApplyObjExtBlend(mainScreen);
    Pal_MarkObjDirty(mainScreen);
    Pal_MarkObjExtDirty(mainScreen);
}

// 0x020bfb64
void Pal_BlendToColor(const u16 *src, u16 *dst, u32 size, BOOL mainScreen) {
    u16 f = (g_Pal_Init_1[mainScreen] << 8) / 100;
    u8 tr = g_Pal_Init_2[mainScreen];
    u8 tg = g_Pal_Init_0[mainScreen];
    u8 tb = g_Pal_Init_3[mainScreen];
    while (size != 0) {
        u16 c = *src++;
        size -= 2;
        s16 r = (u16)(c & 0x1f);
        s16 g = (u16)((c & 0x3e0) >> 5);
        s16 b = (u16)((c & 0x7c00) >> 10);
        r += (f * (tr - r)) >> 8;
        g += (f * (tg - g)) >> 8;
        b += (f * (tb - b)) >> 8;
        *dst++ = (g << 5) | r | (b << 10);
    }
}

// 0x020bfc44
void Pal_ApplyObjBlend(BOOL mainScreen) {
    u16 *disp = Pal_GetObj(mainScreen);
    u16 *src = Pal_GetObjBase(mainScreen);
    MIi_CpuCopy32(src, disp, 0x80);
    Pal_BlendToColor(src + 0x40, disp + 0x40, 0x180, mainScreen);
}

// 0x020bfc84
void Pal_ApplyObjExtBlend(BOOL mainScreen) {
    u16 *src = Pal_GetObjExtBase(mainScreen);
    Pal_BlendToColor(src, Pal_GetObjExt(mainScreen), 0x1000, mainScreen);
}

// 0x020bfcb4
void Pal_Blend(u32 amount, u32 size, const u16 *from, const u16 *to, u16 *dst) {
    u32 i;
    amount = (amount << 8) / 100;
    for (i = 0; i < size / 2; i++) {
        s16 r = from[i] & 0x1f;
        s16 g = (from[i] >> 5) & 0x1f;
        s16 b = (from[i] >> 10) & 0x1f;
        u8 tr = to[i] & 0x1f;
        u8 tg = (to[i] >> 5) & 0x1f;
        u8 tb = (to[i] >> 10) & 0x1f;
        r += (amount * (tr - r)) >> 8;
        g += (amount * (tg - g)) >> 8;
        b += (amount * (tb - b)) >> 8;
        dst[i] = (g << 5) + r + (b << 10);
    }
}

// 0x020bfd78
void Pal_ApplyBgTint(BOOL mainScreen) {
    u16 *pal;
    u32 tint = g_PalState.tint[mainScreen];
    pal = Pal_GetBg(mainScreen) + 0x20;
    u16 *a = Tint_GetBgColors(tint >> 12, mainScreen);
    u16 *b = Tint_GetBgColors((tint >> 8) & 0xf, mainScreen);
    palblend::Pal_Blend(tint & 0xff, 0x1c0, a, b, pal);
}

// 0x020bfde0
void Pal_ApplyBgExtTint(BOOL mainScreen) {
    u16 *pal;
    u32 tint = g_PalState.tint[mainScreen];
    pal = Pal_GetBgExt(mainScreen);
    u16 *a = Tint_GetBgExtColors(tint >> 12, mainScreen);
    u16 *b = Tint_GetBgExtColors((tint >> 8) & 0xf, mainScreen);
    palblend::Pal_Blend(tint & 0xff, 0x200, a, b, pal);
}

// 0x020bfe48
void Pal_RestoreBgFromBase(BOOL mainScreen) {
    if (mainScreen) {
        MIi_CpuCopyFast(g_Pal_Init_15 + 0x20, g_Pal_Init_7 + 0x20, 0x1c0);
        MIi_CpuCopyFast(g_Pal_Init_6, g_Pal_Init_9, 0x200);
    } else {
        MIi_CpuCopyFast(g_Pal_Init_10 + 0x20, g_Pal_Init_13 + 0x20, 0x1c0);
        MIi_CpuCopyFast(g_Pal_Init_12, g_Pal_Init_4, 0x200);
    }
}

/* Hour / minute of the game clock as inline calls (needed for the register allocation). */
static inline u32 Tint_Hour(GameClockObj &clock) {
    return clock->GetTime() / 1500 % 24;
}

static inline u32 Tint_Minute(GameClockObj &clock) {
    return clock->GetTime() / 25 % 60;
}

/* Set up the time-of-day tint of the main screen for a map (maps >= 10 are not tinted). */
// 0x020bfeb8
void Tint_InitMain(int map) {
    g_PalState.enabledMain = map < 10 ? TRUE : FALSE;
    g_PalState.hour = 0xff;
    g_PalState.minute = 0xff;
    g_PalState.pending = 0;
    g_PalState.fixedTime = 0;
    GameClockObj clock;
    Tint_SelectTable(Weather_GetToday());
    if (g_PalState.enabledMain) {
        Tint_Calc(Tint_Hour(clock), Tint_Minute(clock));
    } else {
        g_PalState.curFade = 0;
        g_PalState.curColor = 0;
        g_PalState.curTint = 0;
    }
    Pal_SetTint(g_PalState.curTint, TRUE);
    Pal_SetObjBlend(g_PalState.curFade, g_PalState.curColor, TRUE);
}

// 0x020bffd4
void Tint_SetSubEnabled(BOOL enable) {
    palview1e::g_PalState.enabledSub = enable;
    if (enable) {
        GameClockObj clock;
        Tint_Calc(Tint_Hour(clock), Tint_Minute(clock));
        Pal_SetTint(palview1e::g_PalState.curTint, FALSE);
        Pal_SetObjBlend(palview1e::g_PalState.curFade, palview1e::g_PalState.curColor, FALSE);
    } else {
        palview1e::g_PalState.tint[0] = 0;
        g_Pal_Init_1[0] = 0;
    }
}

// 0x020c00c4
void Tint_SetFixed(int weather, int hour) {
    g_PalState.fixedTime = 1;
    g_PalState.fixedWeather = weather;
    g_PalState.fixedHour = hour;
    Tint_SelectTable(weather);
    if (!g_PalState.enabledMain) {
        return;
    }
    Tint_Calc(hour, 0);
    Pal_SetTint(g_PalState.curTint, 1);
    Pal_SetObjBlend(g_PalState.curFade, g_PalState.curColor, 1);
}

// 0x020c012c
void Tint_SelectTable(int weather) {
    GameClockObj clock;
    int season = clock->GetSeason();

    if (weather == 0) {
        switch (season) {
        case 0:
        case 2:
            g_PalState.tintTable = s_LightTint_SpringAutumn;
            g_PalState.fadeTable = s_LightFade_SpringAutumn;
            break;
        case 1:
            g_PalState.tintTable = s_LightTint_Summer;
            g_PalState.fadeTable = s_LightFade_Summer;
            break;
        case 3:
            g_PalState.tintTable = s_LightTint_Winter;
            g_PalState.fadeTable = s_LightFade_Winter;
            break;
        }
    } else {
        g_PalState.tintTable = s_LightTint_BadWeather;
        g_PalState.fadeTable = s_LightFade_BadWeather;
    }
}

/*
 * Per-frame tint update: when the game minute changes, recompute the tint every 4 minutes and
 * apply it over the next frames (main tint, main fade, sub tint, sub fade, one per minute step).
 */
// 0x020c0220
void Tint_Update(void) {
    GameClockObj clock;
    u32 hour = Tint_Hour(clock);
    u32 minute = Tint_Minute(clock);
    if (g_PalState.fixedTime) {
        return;
    }
    if (g_PalState.minute == minute && g_PalState.hour == hour) {
        return;
    }
    u32 step = minute % 4;
    g_PalState.hour = hour;
    g_PalState.minute = minute;
    if (step == 0) {
        Tint_Calc(hour, minute);
        g_PalState.pending = 1;
    }
    if (!g_PalState.pending) {
        return;
    }
    switch (step) {
    case 0:
        if (g_PalState.enabledMain) {
            Pal_SetTint(g_PalState.curTint, TRUE);
        }
        break;
    case 1:
        if (g_PalState.enabledMain) {
            Pal_SetObjBlend(g_PalState.curFade, g_PalState.curColor, TRUE);
        }
        break;
    case 2:
        if (g_PalState.enabledSub) {
            Pal_SetTint(g_PalState.curTint, FALSE);
        }
        break;
    case 3:
        g_PalState.pending = 0;
        if (g_PalState.enabledSub) {
            Pal_SetObjBlend(g_PalState.curFade, g_PalState.curColor, FALSE);
        }
        break;
    }
}

// 0x020c03a0
void Pal_ApplyTimeTint(BOOL mainScreen) {
    GameClockObj clock;
    int hour = clock->GetTime() / 1500 % 24;
    int minute = clock->GetTime() / 25 % 60;
    int weather = Weather_GetToday();

    if (g_PalState.fixedTime) {
        weather = g_PalState.fixedWeather;
        hour = g_PalState.fixedHour;
        minute = 0;
    }
    g_PalState.hour = hour;
    g_PalState.minute = minute;
    Tint_SelectTable(weather);
    if (mainScreen) {
        if (g_PalState.enabledMain) {
            Tint_Calc(hour, minute);
        } else {
            g_PalState.curFade = 0;
            g_PalState.curColor = 0;
            g_PalState.curTint = 0;
        }
        Pal_SetTint(g_PalState.curTint, 1);
        Pal_SetObjBlend(g_PalState.curFade, g_PalState.curColor, 1);
    } else {
        if (!g_PalState.enabledSub) {
            return;
        }
        Tint_Calc(hour, minute);
        Pal_SetTint(g_PalState.curTint, 1);
        Pal_SetObjBlend(g_PalState.curFade, g_PalState.curColor, 1);
    }
}

/* Dead doubles: a code-free 100-pcode block split ([GY]). */
static inline void Tint_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0, d9 = 0.0,
           d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0, d17 = 0.0, d18 = 0.0,
           d19 = 0.0, d20 = 0.0, d21 = 0.0;
}

/* [JX] (helper JXB) + [KX]: `to` assigned twice stays a statement and the split before the `if` keeps
   it ahead of the compare; the 2-use `tbl` local before the twice-assigned `i1` gives idx r0 / idx+1 r5.
   The u16 conversion of lo0 is a twice-assigned local `l16` *after* the split (in the compare's block, so
   pass 1 puts its `lsl` after the `cmp` and if-conversion gives `cmp; lsl; movne`), and lo0 itself is
   twice-assigned so that its `and` stays in the block before the split. */
// 0x020c0510
void Tint_Calc(u32 hour, u32 minute) {
    u8 *fade = &g_PalState.fadeTable[hour * 4];
    u32 f = (minute << 8) / 60;
    u32 amount = fade[3] + (f * (fade[7] - fade[3]) >> 8);
    u32 r = fade[0] + (f * (fade[4] - fade[0]) >> 8);
    u32 g = fade[1] + (f * (fade[5] - fade[1]) >> 8);
    u32 b = fade[2] + (f * (fade[6] - fade[2]) >> 8);
    u32 idx = hour + (hour < 6 ? 18 : -6);
    u16 *tbl = g_PalState.tintTable;
    u32 i1 = idx + 1;
    i1 = (u32)(int)i1;
    u16 t0 = tbl[idx];
    t0 = (u16)(u32)t0;
    u32 t1 = tbl[i1];
    u32 lo0 = t0 & 0xff;
    lo0 = (u32)(int)lo0;
    u32 to = t1 & 0xff;
    to = (u32)(int)to;
    Tint_SplitBlock();
    u32 l16 = (u16)lo0;
    l16 = (u32)(int)l16;
    if ((t0 & 0xff00) != (t1 & 0xff00)) {
        to = 100;
    }
    g_PalState.curFade = amount;
    g_PalState.curColor = r + ((b << 10) + (g << 5));
    g_PalState.curTint = t0 + (f * (to - l16) >> 8);
}

// 0x020c05fc
void Tint_SetTable(u16 *table, BOOL mainScreen) {
    if (mainScreen) {
        g_PalState.tintTblMain = table;
    } else {
        g_PalState.tintTblSub = table;
    }
}

// 0x020c0618
u16 *Tint_GetBgColors(u16 index, BOOL mainScreen) {
    u16 *table = mainScreen ? g_PalState.tintTblMain : g_PalState.tintTblSub;
    return table + index * 0x1e0;
}

// 0x020c0640
u16 *Tint_GetBgExtColors(u16 index, BOOL mainScreen) {
    u16 *table = mainScreen ? g_PalState.tintTblMain : g_PalState.tintTblSub;
    return table + index * 0x1e0 + 0xe0;
}


/* Drafts of functions still in asm. */

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
#pragma explicit_zero_data on
extern const U8Table2<25, 4> s_LightFade_SpringAutumn = { {
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0, 15, 31, 20 },
    {  0, 15, 31, 20 },
    {  0, 15, 31, 10 },
    {  0, 15, 31,  5 },
    {  0, 15, 31,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    { 31,  0,  0, 20 },
    { 31,  0,  0, 20 },
    { 15,  0, 15, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
} };
extern const U8Table2<25, 4> s_LightFade_Summer = { {
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0, 15, 31, 20 },
    {  0, 15, 31, 10 },
    {  0, 15, 31,  5 },
    {  0, 15, 31,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    { 31,  0,  0, 20 },
    { 31,  0,  0, 20 },
    { 15,  0, 15, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
} };
extern const U8Table2<25, 4> s_LightFade_Winter = { {
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0, 15, 31, 20 },
    {  0, 15, 31, 20 },
    {  0, 15, 31, 10 },
    {  0, 15, 31,  5 },
    {  0, 15, 31,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    {  0,  0,  0,  0 },
    { 31,  0,  0,  0 },
    { 31,  0,  0, 20 },
    { 15,  0, 15, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
    {  0,  0, 31, 20 },
} };
extern const U8Table2<25, 4> s_LightFade_BadWeather = { {
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 15 },
    { 0, 0, 31, 10 },
    { 0, 0, 31, 10 },
    { 0, 0, 31, 10 },
    { 0, 0,  0, 10 },
    { 0, 0,  0, 10 },
    { 0, 0,  0, 10 },
    { 0, 0,  0, 10 },
    { 0, 0,  0, 10 },
    { 0, 0,  0, 10 },
    { 0, 0,  0, 10 },
    { 0, 0, 31, 15 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
    { 0, 0, 31, 20 },
} };
extern const MenuTemplates s_MenuTemplates_02154820 = { { { 0, 2 }, { 0, 4 }, { 0, 3 } }, { { 6 }, { 3 }, { 5 }, { 4 }, { 2 } } };
u16 s_LightTint_SpringAutumn[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};
u16 s_LightTint_Summer[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};
u16 s_LightTint_Winter[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};
u16 s_LightTint_BadWeather[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
void *vtbl_PureVirtualBase_0218ac70[] = {  /* unused copy */
    NULL, NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev, NULL, NULL,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
