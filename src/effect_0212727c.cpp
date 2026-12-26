#include "game/File.h"
#include "game/FileLoad.h"
#include "game/file_stream.h"

extern "C" {

extern const u16 s_ObjTileCounts[];  /* OBJ tile count by (attr0 >> 13) * 4 + (attr1 >> 14) */
extern const char s_PathEffectBin2[];
extern char g_SpriteGfxCache[];
BOOL FileObj_OpenId(FileObj *file, const FSFileID *id);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void *SpriteGfx_ExtractCharacter(void *self, int index, int arg);
void *SpriteGfx_ExtractAnimal(void *self, int index, int arg);
void SpriteAnim_Init(void *obj, void *data);
void GX_LoadOBJ(const void *src, u32 offset, u32 size);
void GXS_LoadOBJ(const void *src, u32 offset, u32 size);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);

// 0x0212727c
void ObjGfx_LoadCommon(BOOL mainScreen) {
    u32 start;
    u32 end;
    void *buf;
    u32 size;
    FileObj file;
    file.Open(s_PathEffectBin2);
    file.Read(4, &start);
    file.Read(4, &end);
    size = end - start;
    buf = _Znam(size);
    FileObj_Seek(&file, start, 0);
    file.Read(size, buf);
    DC_FlushRange(buf, size);
    if (mainScreen) {
        GX_LoadOBJ(buf, 0x1400, size);
    } else {
        GXS_LoadOBJ(buf, 0x1400, size);
    }
    _ZdaPv(buf);
}

// 0x02127350
u16 *Pack_ReadEntry(FSFileID id, const PackEntry *entry) {
    u16 size = entry->size;
    u32 offset = entry->offset;
    u16 *buf = (u16 *)_Znam(size);
    FileObj file;
    FileObj_OpenId(&file, &id);
    FileObj_Seek(&file, offset, 0);
    file.Read(size, buf);
    DC_FlushRange(buf, size);
    return buf;
}

// 0x021273e0
void Gfx_Copy4bppOffsetPalette(const u8 *src, u16 *dst, u32 palette, u32 count) {
    u8 offset = (u8)(palette << 28 >> 24);
    for (u32 i = 0; i < count; i++) {
        for (int j = 0; j < 32; j++) {
            u8 b = *src++;
            u8 lo = b & 0xF;
            if (lo) {
                lo += offset;
            }
            u8 hi = (int)b >> 4;
            if (hi) {
                hi += offset;
            }
            *dst++ = lo + (hi << 8);
        }
    }
}

// 0x0212744c
void Cells_ApplyTileOffset(void *cells, int tileSlot, int palSlot) {
    u16 *p;
    int i;
    int j;
    int n;
    int cnt;
    u16 delta = tileSlot + (palSlot << 12);
    u16 *base = (u16 *)((u8 *)cells + 4);
    n = (u32)(*base << 15) >> 16;
    p = base + n;
    for (i = 0; i < n; i++) {
        cnt = *p;
        for (j = 0; j < cnt; j++) {
            p += 3;
            *p += delta;
        }
        p++;
    }
}

// 0x021274b8
void SpriteAnim_InitExtractedCharacter(int index, void *obj, int arg, int unused) {
    SpriteAnim_Init(obj, SpriteGfx_ExtractCharacter(g_SpriteGfxCache, index, arg));
}

// 0x021274e4
void SpriteAnim_InitExtractedAnimal(int index, void *obj, int arg, int unused) {
    SpriteAnim_Init(obj, SpriteGfx_ExtractAnimal(g_SpriteGfxCache, index, arg));
}

// 0x02127510
/* MATCH [FX]: the shift assigned twice before the o[2] store (`sh = a2 << 22; sh = (u32)(int)sh;`) keeps a2
   live across it, so a2 interferes with the shift and takes r2 as in the ROM; spill slots: `x = *p; p++;`,
   locals in ROM slot order [DR3]. */
u32 SpriteGfx_RepackCells(void *data, int index, void *buf) {
    u8 *out;
    int seen;
    int tile;
    u16 *o;
    int k;
    u32 size;
    int cnt;
    u8 *gfx;
    u16 *p;
    int n;
    int i;
    u8 *w;
    u8 *cells;
    u8 ids[20];
    u8 *src = (u8 *)data;
    u8 *dst = (u8 *)buf;
    u32 hdr = *(u16 *)(src + 2);
    MIi_CpuCopy32(src, dst, hdr);
    u8 *tbl = dst + *(u16 *)dst;
    u16 *anim = (u16 *)(tbl + *(u16 *)(tbl + index * 2));
    seen = 0;
    tile = 0;
    i = 0;
    cells = dst + 4;
    n = *anim & 0xff;
    out = dst + hdr;
    gfx = src + hdr;
    p = anim + 1;
    if (n > 0) {
        w = ids;
        do {
            int cell = *p >> 8;
            p++;
            int j = 0;
            for (; j < seen; j++) {
                if (ids[j] == cell) {
                    goto next;
                }
            }
            seen++;
            *w = cell;
            w++;
            {
                u16 *c = (u16 *)(cells + ((u16 *)cells)[cell]);
                cnt = *c;
                o = c + 1;
                for (k = 0; k < cnt; k++) {
                    size = s_ObjTileCounts[((u32)o[0] >> 13 << 2) + ((u32)o[1] >> 14)];
                    u16 a2 = o[2];
                    u32 sh = a2 << 22;
                    sh = (u32)(int)sh;
                    o[2] = (a2 & ~0x3ff) + tile;
                    o += 3;
                    MIi_CpuCopyFast(gfx + (sh >> 17), out, size << 5);
                    out += size << 5;
                    tile += size;
                }
            }
        next:
            i++;
        } while (i < n);
    }
    return out - dst;
}

// 0x0212769c
int EggItem_GetSpriteIndex(int id) {
    if (id != 0x178) {
        if (id != 0x177) {
            if (id != 0x176) {
                if (id != 0x174) {
                    return id == 0x173;
                }
                return 2;
            }
            return 3;
        }
        return 4;
    }
    return 5;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char s_PathEffectBin2[] = "/effect/effect.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
