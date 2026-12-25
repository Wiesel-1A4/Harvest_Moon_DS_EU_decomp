#include "game/GameData.h"
#include "game/file_stream.h"
#include "game/map.h"
#include "game/SconMap.h"

/*
 * "sconmap" picture strips (game/SconMap.h): init SconMap_Init (installs the VCount IRQ
 * SconMap_VCountIrq and the frame / V-Blank hooks SconMap_Update / SconMap_VBlank), shutdown
 * SconMap_Shutdown, status query SconMap_IsBusy and the strip commands of the script VM
 * (load SconMap_LoadStrip, wipe in SconMap_WipeIn / out SconMap_WipeOut, grow SconMap_Grow /
 * shrink SconMap_Shrink, slide SconMap_Slide).
 */

/* NitroSDK register access (GX.h / GX_g2.h). */
#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_DISPSTAT (*(volatile u16 *)0x04000004)
#define REG_VCOUNT (*(volatile u16 *)0x04000006)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_BG3OFS (*(volatile u32 *)0x0400001c)
#define REG_WIN0H (*(volatile u16 *)0x04000040)
#define REG_WIN0V (*(volatile u16 *)0x04000044)
#define REG_WININ (*(volatile u16 *)0x04000048)
#define REG_WINOUT (*(volatile u16 *)0x0400004a)
#define REG_BLDCNT (*(volatile u16 *)0x04000050)

/*
 * Field object returned by FieldScene_GetMap(scene, 1) (the current Map; only the BG offsets).
 */

/* Farm animal accessor built on the stack by AnimalRef_Init (only the slots used here). */
class SconAnimalData {
public:
    virtual ~SconAnimalData();
    virtual int vfunc08();
    virtual int vfunc0C();       /* slot 3 */
    virtual int vfunc10();
    virtual BOOL vfunc14();      /* slot 5 */
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual int vfunc24();
    virtual void vfunc28();
    virtual int vfunc2C();
    virtual int vfunc30();
    virtual BOOL vfunc34();      /* slot 13 */
    virtual BOOL vfunc38();      /* slot 14 */
    virtual BOOL vfunc3C();
    virtual int vfunc40();
    virtual int vfunc44();
    virtual int vfunc48();       /* slot 18 */

    int id;  /* 0x4 */
};

struct SconAnimal {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4: SconAnimalData */
    int id;            /* 0x8 */

    SconAnimalData *Data() { return (SconAnimalData *)&dataVtable; }
};

typedef void (*SconHook)(void *arg);

extern "C" {

extern const u8 s_Txt_SconMap_Init_0[];
extern const char *const s_SconMap_LoadStrip_0[];
extern const char s_Path_SconMap_Init_EN[];
extern const char s_Path_SconMap_Init_1_EN[];
extern GameData *g_GameData;
extern SconMap g_SconMap;
extern SconMapStrip g_SconMapStrips[3];  /* = g_SconMap.strips (SconMap_IsBusy and asm) */
extern SconHook g_SconMap_Init_0;
extern SconHook g_SconMap_Init_1;
extern SconHook g_SconMap_Init_2;
SconAnimal *AnimalRef_Init(SconAnimal *self, int id);
SconAnimal *AnimalRef_Destroy(SconAnimal *self);
int AnimalRef_GetKind(SconAnimal *self);
BOOL Child_Exists(void);
int Child_GetVariant(void);
int Child_GetStage(void);
void *_Znam(u32 size);
void _ZdaPv(void *p);
u8 *Pal_GetBg(u8 mainScreen);
void Pal_MarkBgDirty(u8 mainScreen);
u8 *Pal_GetBgBase(u8 mainScreen);
void SconMap_Update(void *scene);
void SconMap_VBlank(void *arg);
void SconMap_VCountIrq(void);
void SconMap_Shutdown(void);
void SconMap_FlipStrip(u16 *scr);
void SconMap_RelocateStrip(u16 *scr, int index);
int SconMap_GetPictureId(int id);
void Map_ReadLZ(FileObj *file, u32 offset, u32 size, void *dst);
void Map_ReadAt(FileObj *file, u32 offset, u32 size, void *dst);
void FieldScene_NopHook(void *arg);
Map *FieldScene_GetMap(void *scene, int which);
void GX_SetVCountEqVal(int val);
void G2x_SetBlendBrightness_(volatile u16 *reg, int plane, int brightness);
void G2x_ChangeBlendBrightness_(volatile u16 *reg, int brightness);
void GX_BeginLoadBGExtPltt(void);
void GX_LoadBGExtPltt(const void *src, u32 offset, u32 size);
void GX_EndLoadBGExtPltt(void);
void OS_SetIrqFunction(u32 mask, void (*func)(void));
void (*OS_GetIrqFunction(u32 mask))(void);
u32 OS_EnableIrqMask(u32 mask);
u32 OS_DisableIrqMask(u32 mask);
void DC_FlushRange(const void *p, u32 size);
void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size);
void MI_DmaCopy32(u32 dmaNo, const void *src, void *dst, u32 size);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);

}  // extern "C"

static inline void G2_SetBG2Offset(int h, int v) {
    REG_BG2OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline void G2_SetBG3Offset(int h, int v) {
    REG_BG3OFS = (u32)(((h << 0) & 0x1ff) | ((v << 16) & 0x1ff0000));
}
static inline BOOL GX_IsHBlank(void) {
    return REG_DISPSTAT & 2;
}

extern "C" {

// 0x020e40c4
/* Frame hook: BG2 offset of the field, brightness fade and the strip animations. */
void SconMap_Update(void *scene) {
    if (scene == NULL) {
        g_SconMap.bg2Ofs = 0;
    } else {
        Map *map = FieldScene_GetMap(scene, 1);
        g_SconMap.bg2Ofs = (map->vofs << 16) + map->hofs;
    }
    if (g_SconMap.flags & 2) {
        g_SconMap.brightness += g_SconMap.brightStep;
        G2x_ChangeBlendBrightness_(&REG_BLDCNT, g_SconMap.brightness >> 8);
        if (g_SconMap.brightTarget == g_SconMap.brightness) {
            g_SconMap.flags &= ~2;
        }
    }
    if (g_SconMap.flags & 4) {
        int i;
        /* through g_SconMap (not the dsd split symbol g_SconMapStrips): the flag stores may then
           alias animMask and are not reordered with its load [XR] */
        SconMapStrip *s = g_SconMap.strips;
        for (i = 0; i < 3; i++, s++) {
            s->bg3H += s->scrollSpeed;
            if (s->flags & SCONMAP_WIPE) {
                if (s->flags & SCONMAP_OPEN) {
                    if (s->dir == 0) {
                        s->winLeft -= s->speed;
                        if (s->winLeft <= 0) {
                            s->flags &= ~SCONMAP_WIPE;
                            s->flags |= SCONMAP_SHOWN;
                        }
                    } else {
                        s->winRight += s->speed;
                        if (s->winRight >= 0xff) {
                            s->flags &= ~SCONMAP_WIPE;
                            s->flags |= SCONMAP_SHOWN;
                        }
                    }
                } else {
                    if (s->dir == 0) {
                        s->winRight -= s->speed;
                    } else {
                        s->winLeft += s->speed;
                    }
                    if (s->winLeft >= s->winRight) {
                        s->winLeft = 0;
                        s->winRight = 0;
                        s->flags &= ~SCONMAP_WIPE;
                        g_SconMap.animMask &= ~(1 << i);
                    }
                }
            }
            if (g_SconMap.animMask == 0) {
                g_SconMap.flags &= ~4;
            }
            if (s->flags & SCONMAP_RESIZE) {
                if (s->flags & SCONMAP_GROW) {
                    s->top -= 4;
                    s->bottom += 4;
                    if (s->top <= s->y) {
                        s->top = s->y;
                        s->bottom = s->y + 0x20;
                        s->flags &= ~SCONMAP_RESIZE;
                    }
                } else {
                    s->top += 4;
                    s->bottom -= 4;
                    if (s->bottom - s->top <= 2) {
                        s->top = s->y + 0xf;
                        s->bottom = s->top + 2;
                        s->flags &= ~SCONMAP_RESIZE;
                    }
                }
            }
            if (s->flags & SCONMAP_SLIDE) {
                if (s->dir == 0) {
                    s->bg2H -= s->slideSpeed;
                } else {
                    s->bg2H += s->slideSpeed;
                }
                s->slideLeft -= s->slideSpeed;
                if (s->slideLeft <= 0) {
                    s->flags &= ~SCONMAP_SLIDE;
                }
            }
        }
        g_SconMap.dirty = 1;
    }
    if (g_SconMap.flags == 0x80) {
        SconMap_Shutdown();
    }
}


// 0x020e43a8
/* V-Blank hook: copies the changed strips. */
void SconMap_VBlank(void *arg) {
    if (g_SconMap.dirty) {
        g_SconMap.dirty = 0;
        MIi_CpuCopy32(g_SconMap.strips, g_SconMap.irqStrips, sizeof(g_SconMap.irqStrips));
    }
}

// 0x020e43e4
/* VCount IRQ: at the top of a shown strip switch BG2 to the picture, at its bottom back. */
void SconMap_VCountIrq(void) {
    int step = g_SconMap.irqStep++;
    int idx = step >> 1;
    SconMapStrip *cur;
    SconMapStrip *next;

    if (g_SconMap.irqStep == 6) {
        g_SconMap.irqStep = 0;
    }
    cur = &g_SconMap.strips[idx];
    next = &g_SconMap.strips[g_SconMap.irqStep >> 1];
    if (!(step & 1)) {
        GX_SetVCountEqVal(cur->bottom - 1);
        while (!GX_IsHBlank()) {
        }
        if (cur->flags & SCONMAP_SHOWN) {
            REG_BG2CNT = 0x4684;
            G2_SetBG2Offset(-cur->bg2H, cur->bg2V);
            G2_SetBG3Offset(-(cur->bg3H >> 8), cur->bg3V);
            REG_DISPCNT &= ~0x2000;
            REG_BLDCNT &= ~4;
        } else {
            G2_SetBG3Offset(-(cur->bg3H >> 8), cur->bg3V);
            REG_WIN0H = (cur->winLeft << 8) + (cur->winRight & 0xff);
        }
    } else {
        GX_SetVCountEqVal(next->top - 1);
        while (!GX_IsHBlank()) {
        }
        if (cur->flags & SCONMAP_SHOWN) {
            REG_BG2CNT = g_SconMap.savedBg2Cnt;
            REG_BG2OFS = g_SconMap.bg2Ofs;
            REG_DISPCNT |= 0x2000;
            REG_BLDCNT |= 4;
        } else {
            REG_WIN0H = 0;
        }
    }
}

/* 22 dead doubles (4 pcodes each at instruction selection, deleted before scheduling): mwcc's
 * 100-pcode block split then falls right after OS_EnableIrqMask, so the end block (the function's
 * last, never pass-2 scheduled) starts there with the ROM's pass-1 order (scheduling.md [GY], [FX]). */
static inline void SconMap_SplitBlock(void) {
    double d0 = 0.0, d1 = 0.0, d2 = 0.0, d3 = 0.0, d4 = 0.0, d5 = 0.0, d6 = 0.0, d7 = 0.0, d8 = 0.0,
           d9 = 0.0, d10 = 0.0, d11 = 0.0, d12 = 0.0, d13 = 0.0, d14 = 0.0, d15 = 0.0, d16 = 0.0,
           d17 = 0.0, d18 = 0.0, d19 = 0.0, d20 = 0.0, d21 = 0.0;
}

// 0x020e4598
void SconMap_Init(void) {
    u32 hdr[4];
    int i;
    MI_DmaFill32(3, (void *)0x06003000, 0, 0x1000);
    for (i = 0; i < 3; i++) {
        g_SconMapStrips[i].flags = 0;
        g_SconMapStrips[i].winLeft = 0;
        g_SconMapStrips[i].winRight = 0x100;
        g_SconMapStrips[i].y = s_Txt_SconMap_Init_0[i];
        g_SconMapStrips[i].top = g_SconMapStrips[i].y + 0xf;
        g_SconMapStrips[i].bottom = g_SconMapStrips[i].top + 2;
    }
    g_SconMap.flags = 0;
    g_SconMap.animMask = 0;
    g_SconMap.irqStep = 0;
    g_SconMap.savedBg2Cnt = REG_BG2CNT;
    REG_WIN0H = 0;
    REG_WIN0V = 0xbf;
    REG_WININ = (u16)((REG_WININ & ~0x3f) | 8);
    REG_WINOUT = (u16)((REG_WINOUT & ~0x3f) | 0x37);
    REG_DISPCNT = (REG_DISPCNT & ~0xe000) | 0x2000;
    {
        FileStreamObj file;
        if (g_GameData->language == 1) {
            file.Open(s_Path_SconMap_Init_EN);
        } else {
            file.Open(s_Path_SconMap_Init_1_EN);
        }
        Map_SeekRecord(&file, 1);
        file.Read(sizeof(hdr), hdr);
        hdr[0] += 2;
        u32 palSize = hdr[1] - hdr[0];
        u8 *pal = Pal_GetBg(1);
        u8 *palCopy = Pal_GetBgBase(1);
        Map_ReadAt(&file, hdr[0], palSize, pal + 2);
        MIi_CpuCopy16(pal + 2, palCopy + 2, palSize);
        Pal_MarkBgDirty(1);
        Map_ReadLZ(&file, hdr[1], hdr[2] - hdr[1], (void *)0x06004000);
        Map_ReadLZ(&file, hdr[2], hdr[3] - hdr[2], (void *)0x06003100);
        REG_BG3CNT = (u16)((REG_BG3CNT & 0x43) | 0x604);
        REG_BG3CNT &= ~3;
        MI_DmaCopy32(3, (void *)0x06003100, (void *)0x06003300, 0x100);
        MI_DmaCopy32(3, (void *)0x06003100, (void *)0x06003500, 0x100);
        g_SconMap.savedBldCnt = REG_BLDCNT;
        G2x_SetBlendBrightness_(&REG_BLDCNT, 0x17, 0);
        g_SconMap.brightness = 0;
        g_SconMap.brightStep = -0x100;
        g_SconMap.brightTarget = -0x800;
        g_SconMap.oldIrq = OS_GetIrqFunction(4);
        OS_SetIrqFunction(4, SconMap_VCountIrq);
        u8 line = s_Txt_SconMap_Init_0[0] - 1;
        GX_SetVCountEqVal(line);
        while (REG_VCOUNT <= line) {
        }
        SconMap_SplitBlock();
        OS_EnableIrqMask(4);
        REG_DISPSTAT |= 0x20;
        g_SconMap.flags = 2;
        g_SconMap.dirty = 1;
        g_SconMap_Init_0 = SconMap_Update;
        g_SconMap_Init_1 = SconMap_VBlank;
        g_SconMap_Init_2 = FieldScene_NopHook;
    }
}


// 0x020e48d4
/* Fades back and shuts the strips down (SconMap_Shutdown from the next frame hook). */
void SconMap_Close(void) {
    g_SconMap.flags = (u8)(g_SconMap.flags | 0x80) | 2;
    g_SconMap.brightStep = 0x100;
    g_SconMap.brightTarget = 0;
}

// 0x020e4904
/*
 * TRUE while something is still running: query = kind << 4 | strip (strip >= 3: any strip);
 * kind 0 fade, 1/5 wipe, 2/4 height animation, 3 slide, 6 anything.
 */
BOOL SconMap_IsBusy(int query) {
    int kind = query >> 4;
    u32 index = query & 0xf;
    int res = 0;
    int i;

    switch (kind) {
    case 0:
        res = g_SconMap.flags & 2;
        break;
    case 1:
    case 5:
        if (index < 3) {
            res = g_SconMapStrips[index].flags & SCONMAP_WIPE;
        } else {
            for (i = res; i < 3; i++) {
                res |= g_SconMapStrips[i].flags & SCONMAP_WIPE;
            }
        }
        break;
    case 2:
    case 4:
        if (index < 3) {
            res = g_SconMapStrips[index].flags & SCONMAP_RESIZE;
        } else {
            for (i = res; i < 3; i++) {
                res |= g_SconMapStrips[i].flags & SCONMAP_RESIZE;
            }
        }
        break;
    case 3:
        if (index < 3) {
            res = g_SconMapStrips[index].flags & SCONMAP_SLIDE;
        } else {
            for (i = res; i < 3; i++) {
                res |= g_SconMapStrips[i].flags & SCONMAP_SLIDE;
            }
        }
        break;
    case 6:
        res = g_SconMap.flags;
        break;
    }
    return res != 0;
}

/*
 * View of g_SconMap declared 0x1C bytes (ends with bg2Ofs, the last field SconMap_Shutdown
 * touches): only with this declared size the zero for `flags` and the DISPSTAT address are
 * scheduled after the hook stores, as in the ROM (idioms/globals_data.md "declared size") [XR].
 */
struct SconMapShutdownView {
    u8 pad0[4];
    u16 savedBg2Cnt;   /* 0x04 */
    u16 savedBldCnt;   /* 0x06 */
    u8 flags;          /* 0x08 */
    u8 pad9[0xb];
    void (*oldIrq)(void);  /* 0x14 */
    u32 bg2Ofs;        /* 0x18 */
};
typedef char __check_SconMapShutdownView_size[(sizeof(SconMapShutdownView) == 0x1C) ? 1 : -1];
namespace sv {
extern "C" SconMapShutdownView g_SconMap;
}
// 0x020e4a34
/* Restores the field's display state and the old VCount IRQ. */
void SconMap_Shutdown(void) {
    if (sv::g_SconMap.oldIrq == NULL) {
        return;
    }
    g_SconMap_Init_0 = FieldScene_NopHook;
    g_SconMap_Init_1 = FieldScene_NopHook;
    g_SconMap_Init_2 = FieldScene_NopHook;
    sv::g_SconMap.flags = 0;
    REG_DISPSTAT &= ~0x20;
    OS_DisableIrqMask(4);
    OS_SetIrqFunction(4, sv::g_SconMap.oldIrq);
    MI_DmaFill32(3, (void *)0x06003000, 0, 0x1000);
    REG_BLDCNT = sv::g_SconMap.savedBldCnt;
    REG_BG2CNT = sv::g_SconMap.savedBg2Cnt;
    REG_BG2OFS = sv::g_SconMap.bg2Ofs;
    REG_DISPCNT &= ~0xe000;
    sv::g_SconMap.oldIrq = NULL;
}

// 0x020e4b04
void SconMap_Stop(void) {
    SconMap_Shutdown();
}

// 0x020e4b10
/* Loads picture `id` (SconMap_GetPictureId) into strip `index` (flip == 1: mirrored). */
void SconMap_LoadStrip(int index, int id, int flip, int scrollSpeed) {
    u32 hdr[4];
    int sub = SconMap_GetPictureId(id);
    FileStreamObj file;

    file.Open(s_SconMap_LoadStrip_0[g_GameData->language - 1]);
    Map_SeekRecord(&file, sub + 2);
    file.Read(sizeof(hdr), hdr);
    u32 size = hdr[1] - hdr[0];
    u8 *buf = (u8 *)_Znam(size);
    Map_ReadAt(&file, hdr[0], size, buf);
    DC_FlushRange(buf, size);
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt(buf, (index << 10) + 0x4100, 0x20);
    GX_LoadBGExtPltt(buf + 0x20, ((index * 2 + 1) << 9) + 0x4100, 0x20);
    GX_EndLoadBGExtPltt();
    _ZdaPv(buf);
    Map_ReadLZ(&file, hdr[1], hdr[2] - hdr[1], (u8 *)0x06000000 + (index * 0xe00 + 0x5600));
    u32 scr = (index << 9) + 0x3000;
    Map_ReadLZ(&file, hdr[2], hdr[3] - hdr[2], (u8 *)0x06000000 + scr);
    SconMap_RelocateStrip((u16 *)((u8 *)0x06000000 + scr), index);
    if (flip == 1) {
        SconMap_FlipStrip((u16 *)((u8 *)0x06000000 + scr));
    }
    SconMapStrip *s = &g_SconMap.strips[index];
    s->scrollSpeed = scrollSpeed;
}

// 0x020e4c98
/* Starts the wipe-in of strip `index` from the right (dir 0) or the left. */
void SconMap_WipeIn(int index, int dir, int speed) {
    SconMapStrip *s = &g_SconMap.strips[index];

    s->flags |= SCONMAP_WIPE | SCONMAP_OPEN;
    s->dir = dir;
    s->speed = speed;
    s->bg2V = index * 64 - s->y;
    s->bg3V = index * 64 - s->y + 0x20;
    s->bg3H = 0;
    if (dir == 0) {
        s->winLeft = 0x100;
        s->bg2H = 0xb8;
    } else {
        s->winRight = 0;
        s->bg2H = -0xb8;
        s->scrollSpeed = -s->scrollSpeed;
    }
    g_SconMap.flags |= 4;
    g_SconMap.animMask |= 1 << index;
}

// 0x020e4d40
void SconMap_Grow(int index) {
    g_SconMap.strips[index].flags |= SCONMAP_RESIZE | SCONMAP_GROW;
}

// 0x020e4d5c
void SconMap_Slide(int index, int distance, int speed) {
    SconMapStrip *s = &g_SconMap.strips[index];

    s->flags |= SCONMAP_SLIDE;
    s->slideSpeed = speed;
    s->slideLeft = distance;
}

// 0x020e4d88
void SconMap_Shrink(int index) {
    SconMapStrip *s = &g_SconMap.strips[index];

    s->flags = (s->flags | SCONMAP_RESIZE) & ~SCONMAP_GROW;
}

// 0x020e4da8
void SconMap_WipeOut(int index) {
    SconMapStrip *s = &g_SconMap.strips[index];

    s->flags = (s->flags | SCONMAP_WIPE) & ~(SCONMAP_OPEN | SCONMAP_SHOWN | SCONMAP_SLIDE);
    s->winLeft = 0;
    s->winRight = 0x100;
}

// 0x020e4ddc
void SconMap_FlipStrip(u16 *scr) {
    int y;
    u16 *r;
    int x;
    for (y = 0; y < 4; y++) {
        r = scr + 31;
        for (x = 0; x < 16; x++) {
            u16 a = *r ^ 0x400;
            u16 b = *scr ^ 0x400;
            *scr++ = a;
            *r = b;
            r--;
        }
        scr += 16;
    }
}

// 0x020e4e28
/* Relocates the BG entries of strip `index` to its characters and palette. */
void SconMap_RelocateStrip(u16 *scr, int index) {
    u16 add = (index * 0x70 + 0xb0) * 32 / 64 + (index << 13);
    int y;
    int x;

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 32; x++) {
            scr[x] += add;
        }
        scr += 32;
    }
}

// 0x020e4e8c
/* Picture of an id: entity / map ids and farm animals (by kind and state). */
int SconMap_GetPictureId(int id) {
    if (id < 0x37) {
        switch (id) {
        case 1: {
            int a = Child_GetStage();
            id = a + (Child_GetVariant() * 3 + 0x61);
            break;
        }
        case 0xb:
            id = Child_Exists() ? 0x71 : 0x70;
            break;
        case 0xc:
            id = Child_Exists() ? 0x73 : 0x72;
            break;
        }
    } else if (id < 0x53) {
        SconAnimal a;
        int pic;
        AnimalRef_Init(&a, id);
        switch (AnimalRef_GetKind(&a)) {
        case 1:
            switch (a.Data()->vfunc0C()) {
            case 2:
                pic = 0;
                break;
            case 1:
                pic = 1;
                break;
            case 0:
                pic = 2;
                break;
            case 3:
                pic = 3;
                break;
            }
            pic += a.Data()->vfunc48() << 2;
            break;
        case 2:
            pic = 0xc;
            if (a.Data()->vfunc0C() == 0) {
                if (a.Data()->vfunc14()) {
                    pic = 0x10;
                } else if (a.Data()->vfunc34()) {
                    pic = 0xd;
                } else {
                    pic = a.Data()->vfunc38() ? 0xf : 0xe;
                }
            }
            break;
        case 3:
            pic = a.Data()->vfunc0C() == 0 ? 0x12 : 0x11;
            break;
        case 4:
            pic = a.Data()->vfunc0C() == 0 ? 0x14 : 0x13;
            break;
        }
        id = pic + 0x37;
        AnimalRef_Destroy(&a);
    } else if (id < 0xa7) {
        int n = id - 0x53;
        int q = n / 12;
        if (n % 12 == 0) {
            id = q + 0x4c;
        } else {
            id = q + 0x53;
        }
    } else if (id < 0xaf) {
        id = id - 0x4d;
    } else {
        id = 0;
    }
    return id;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void _ZN2vt12ClosingFileBD1Ev(void);
void _ZN2vt12ClosingFileBD0Ev(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
extern char s_Path_SconMap_Init_EN[];
extern char s_Txt_SconMap_LoadStrip_0_FR[];
extern char s_Txt_SconMap_LoadStrip_0_DE[];
extern char s_Txt_SconMap_LoadStrip_0_IT[];
extern char s_Txt_SconMap_LoadStrip_0_ES[];
#pragma explicit_zero_data on
extern const char s_Txt_SconMap_Init_0[] = " P\x80";
u32 data_0218b400[] = {
    0xffff0000, 0x00000004, 0x00000052, 0x00000037, 0x00000033, 0x00000002, 0x00000001, 0x00000000,
};
const char *s_SconMap_LoadStrip_0[] = {
                    s_Path_SconMap_Init_EN,           s_Txt_SconMap_LoadStrip_0_FR,
              s_Txt_SconMap_LoadStrip_0_DE,           s_Txt_SconMap_LoadStrip_0_IT,
              s_Txt_SconMap_LoadStrip_0_ES,                                   NULL,
                                      NULL, (const char *)_ZN2vt12ClosingFileBD1Ev,
    (const char *)_ZN2vt12ClosingFileBD0Ev,                                   NULL,
                                      NULL,     (const char *)_ZN11ClosingFileD1Ev,
        (const char *)_ZN11ClosingFileD0Ev,
};
char s_Path_SconMap_Init_EN[] = "/sconmap/sconmap_E.bin";
char s_Path_SconMap_Init_1_EN[] = "/sconmap/sconmap.bin";
char s_Txt_SconMap_LoadStrip_0_FR[] = "/sconmap/sconmap_F.bin";
char s_Txt_SconMap_LoadStrip_0_DE[] = "/sconmap/sconmap_G.bin";
char s_Txt_SconMap_LoadStrip_0_IT[] = "/sconmap/sconmap_I.bin";
char s_Txt_SconMap_LoadStrip_0_ES[] = "/sconmap/sconmap_S.bin";
u32 g_SconMap[8];
u32 g_SconMapStrips[24];
u32 g_SconMap_0[24];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
