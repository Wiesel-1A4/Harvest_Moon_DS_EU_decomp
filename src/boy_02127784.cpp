#include "game/CharaGfx.h"
#include "game/File.h"
#include "game/file_stream.h"

extern "C" {

extern const PackEntry s_BoyCharaPacks[];  /* sub-files of /chara/boy.bin by id */
extern CharaGfx g_CharaGfx;
extern CharaGfxSlot g_CharaGfxLoaded[3];
extern CharaGfxSlot g_CharaGfxStreamed[5];
BOOL FileObj_OpenId(FileObj *file, const FSFileID *id);
void *_Znam(u32 size);
void _ZdaPv(void *p);
u16 *Pack_ReadEntry(FSFileID file, const PackEntry *entry);
void CharaGfx_StartStream(CharaGfxSlot *s, int id);
void CharaGfx_FreeSlot(CharaGfxSlot *s);
void *CharaGfx_FinishStream(CharaGfxSlot *s);
void *CharaGfx_ReadEntry(int id);
void DC_FlushRange(const void *p, u32 size);

// 0x02127784
void CharaGfx_FreeLoaded(void) {
    for (int i = 0; i < g_CharaGfx.numLoaded; i++) {
        _ZdaPv(g_CharaGfxLoaded[i].data);
        g_CharaGfxLoaded[i].data = NULL;
        g_CharaGfxLoaded[i].id = 0;
    }
    g_CharaGfx.numLoaded = 0;
}

// 0x021277e0
void CharaGfx_FreeStreamed(void) {
    for (int i = 0; i < g_CharaGfx.numStreamed; i++) {
        _ZdaPv(g_CharaGfxStreamed[i].data);
        g_CharaGfxStreamed[i].data = NULL;
        g_CharaGfxStreamed[i].id = 0;
    }
    g_CharaGfx.numStreamed = 0;
    g_CharaGfx.pending = NULL;
}

// 0x02127840
void CharaGfx_FreeAll(void) {
    CharaGfx_FreeLoaded();
    CharaGfx_FreeStreamed();
    _ZdaPv(g_CharaGfx.slot14.data);
    g_CharaGfx.slot14.data = NULL;
    g_CharaGfx.slot14.id = 0;
    _ZdaPv(g_CharaGfx.slot2C.data);
    g_CharaGfx.slot2C.data = NULL;
    g_CharaGfx.slot2C.id = 0;
    _ZdaPv(g_CharaGfx.current);
    g_CharaGfx.current = NULL;
    g_CharaGfx.pending = NULL;
}

// 0x021278a0
void CharaGfx_Load(int id) {
CharaGfxSlot *s = &g_CharaGfxLoaded[g_CharaGfx.numLoaded];
g_CharaGfx.numLoaded++;
    s->id = id;
    s->data = CharaGfx_ReadEntry(id);
}

// 0x021278d8
void CharaGfx_Stream(int id) {
    if (g_CharaGfx.numStreamed < 5) {
        CharaGfx_StartStream(&g_CharaGfxStreamed[g_CharaGfx.numStreamed], id);
        g_CharaGfx.numStreamed++;
    }
}

// 0x0212791c
void CharaGfx_StreamSlot14(int id) {
    CharaGfx_FreeSlot(&g_CharaGfx.slot14);
    CharaGfx_StartStream(&g_CharaGfx.slot14, id);
}

// 0x02127940
void CharaGfx_StreamSlot2C(int id) {
    CharaGfx_FreeSlot(&g_CharaGfx.slot2C);
    CharaGfx_StartStream(&g_CharaGfx.slot2C, id);
}

// 0x02127964
void CharaGfx_StartStream(CharaGfxSlot *s, int id) {
    s->id = id;
    const PackEntry *e = &s_BoyCharaPacks[id];
    s->size = e->size;
    s->remaining = e->size;
    s->offset = e->offset;
    s->data = s->dst = (u8 *)_Znam(e->size);
    s->next = g_CharaGfx.pending;
    g_CharaGfx.pending = s;
}

// 0x021279bc
void CharaGfx_FreeSlot(CharaGfxSlot *s) {
    if (s->data == NULL) {
        return;
    }
    _ZdaPv(s->data);
    s->data = NULL;
    s->id = 0;
    if (s->remaining == 0) {
        return;
    }
    CharaGfxSlot *p = g_CharaGfx.pending;
    if (p == s) {
        g_CharaGfx.pending = s->next;
        return;
    }
    while (p->next != s) {
        p = p->next;
    }
    p->next = s->next;
}

// 0x02127a30
void CharaGfx_StreamStep(void) {
    if (g_CharaGfx.pending == NULL) {
        return;
    }
    u32 n = g_CharaGfx.pending->remaining;
    if (n > 0x800) {
        n = 0x800;
    }
    g_CharaGfx.pending->remaining -= n;
    u32 offset = g_CharaGfx.pending->offset;
    g_CharaGfx.pending->offset = offset + n;
    u8 *dst = g_CharaGfx.pending->dst;
    g_CharaGfx.pending->dst = dst + n;
    FileObj file;
    FileObj_OpenId(&file, &g_CharaGfx.file);
    FileObj_Seek(&file, offset, 0);
    file.Read(n, dst);
    if (g_CharaGfx.pending->remaining == 0) {
        DC_FlushRange(g_CharaGfx.pending->data, g_CharaGfx.pending->size);
        g_CharaGfx.pending = g_CharaGfx.pending->next;
    }
}

// 0x02127b18
void *CharaGfx_FinishStream(CharaGfxSlot *s) {
    FileObj file;
    FileObj_OpenId(&file, &g_CharaGfx.file);
    FileObj_Seek(&file, s->offset, 0);
    file.Read(s->remaining, s->dst);
    s->remaining = 0;
    DC_FlushRange(s->data, s->size);
    CharaGfxSlot *p = g_CharaGfx.pending;
    if (p == s) {
        g_CharaGfx.pending = p->next;
    } else {
        while (p->next != s) {
            p = p->next;
        }
        p->next = s->next;
    }
    return s->data;
}

// 0x02127bdc
void *CharaGfx_Get(int id) {
    const PackEntry *e = &s_BoyCharaPacks[id];
    if (e->size == 0) {
        return (void *)e->offset;
    }
    for (int i = 0; i < g_CharaGfx.numLoaded; i++) {
        if (id == g_CharaGfxLoaded[i].id) {
            return g_CharaGfxLoaded[i].data;
        }
    }
    for (int i = 0; i < g_CharaGfx.numStreamed; i++) {
        if (id == g_CharaGfxStreamed[i].id) {
            if (g_CharaGfxStreamed[i].remaining == 0) {
                return g_CharaGfxStreamed[i].data;
            }
            return CharaGfx_FinishStream(&g_CharaGfxStreamed[i]);
        }
    }
    if (g_CharaGfx.slot14.id == id) {
        if (g_CharaGfx.slot14.remaining == 0) {
            return g_CharaGfx.slot14.data;
        }
        return CharaGfx_FinishStream(&g_CharaGfx.slot14);
    }
    if (g_CharaGfx.slot2C.id == id) {
        if (g_CharaGfx.slot2C.remaining == 0) {
            return g_CharaGfx.slot2C.data;
        }
        return CharaGfx_FinishStream(&g_CharaGfx.slot2C);
    }
    _ZdaPv(g_CharaGfx.current);
    return g_CharaGfx.current = CharaGfx_ReadEntry(id);
}

// 0x02127d3c
void *CharaGfx_ReadEntry(int id) {
    const PackEntry *src = &s_BoyCharaPacks[id];
    PackEntry e;
    e.offset = src->offset;
    e.size = src->size;
    return Pack_ReadEntry(g_CharaGfx.file, &e);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
/*
 * PackEntry of an animation of the player. With size 0 the graphics are in the program itself (the ones
 * that must be there at once) and the first word is their address, else it is the offset in /chara/boy.bin.
 */
struct BoyPack {
    const void *data;
    u16 size;
    u8 palette;
    u8 objPalette;
};
extern "C" {
extern const u16 s_BoyGfx_00[];
extern const u16 s_BoyGfx_01[];
extern const u16 s_BoyGfx_02[];
extern const u16 s_BoyGfx_05[];
extern const u16 s_BoyGfx_06[];
extern const u16 s_BoyGfx_07[];
extern const u16 s_BoyGfx_08[];
extern const u16 s_BoyGfx_17[];
extern const u16 s_BoyGfx_18[];
extern const u16 s_BoyGfx_19[];
extern const u16 s_BoyGfx_1A[];
extern const u16 s_BoyGfx_1C[];
extern const u16 s_BoyGfx_1D[];
extern const u16 s_BoyGfx_1E[];
extern const u16 s_BoyGfx_1F[];
extern const u16 s_BoyGfx_20[];
extern const u16 s_BoyGfx_21[];
extern const u16 s_BoyGfx_22[];
extern const u16 s_BoyGfx_23[];
extern const u16 s_BoyGfx_24[];
extern const u16 s_BoyGfx_25[];
extern const u16 s_BoyGfx_29[];
extern const u16 s_BoyGfx_2B[];
extern const u16 s_BoyGfx_35[];
extern const u16 s_BoyGfx_36[];
extern const u16 s_BoyGfx_47[];
extern const u16 s_BoyGfx_48[];
#pragma explicit_zero_data on
extern const BoyPack s_BoyCharaPacks[] = {
    /* data or offset, size, palette, OBJ palette */
    { s_BoyGfx_00,             0x0000, 1, 0 },  /* 0x00 */
    { s_BoyGfx_01,             0x0000, 1, 0 },  /* 0x01 */
    { s_BoyGfx_02,             0x0000, 1, 0 },  /* 0x02 */
    { (const void *)0x00000,   0x2178, 1, 0 },  /* 0x03 */
    { (const void *)0x02178,   0x2934, 1, 0 },  /* 0x04 */
    { s_BoyGfx_05,             0x0000, 1, 0 },  /* 0x05 */
    { s_BoyGfx_06,             0x0000, 1, 0 },  /* 0x06 */
    { s_BoyGfx_07,             0x0000, 1, 0 },  /* 0x07 */
    { s_BoyGfx_08,             0x0000, 1, 0 },  /* 0x08 */
    { (const void *)0x04AAC,   0x11B4, 1, 0 },  /* 0x09 */
    { (const void *)0x05C60,   0x1414, 1, 0 },  /* 0x0A */
    { (const void *)0x07074,   0x0A30, 1, 0 },  /* 0x0B */
    { (const void *)0x07AA4,   0x13D8, 1, 0 },  /* 0x0C */
    { (const void *)0x08E7C,   0x1A84, 1, 0 },  /* 0x0D */
    { (const void *)0x0A900,   0x363C, 1, 0 },  /* 0x0E */
    { (const void *)0x0DF3C,   0x415C, 1, 0 },  /* 0x0F */
    { (const void *)0x12098,   0x255C, 1, 0 },  /* 0x10 */
    { (const void *)0x145F4,   0x176C, 1, 0 },  /* 0x11 */
    { (const void *)0x15D60,   0x166C, 1, 0 },  /* 0x12 */
    { (const void *)0x173CC,   0x07DC, 1, 0 },  /* 0x13 */
    { (const void *)0x17BA8,   0x0FF4, 1, 0 },  /* 0x14 */
    { (const void *)0x18B9C,   0x016C, 1, 0 },  /* 0x15 */
    { (const void *)0x18D08,   0x02E4, 1, 0 },  /* 0x16 */
    { s_BoyGfx_17,             0x0000, 1, 0 },  /* 0x17 */
    { s_BoyGfx_18,             0x0000, 1, 0 },  /* 0x18 */
    { s_BoyGfx_19,             0x0000, 1, 0 },  /* 0x19 */
    { s_BoyGfx_1A,             0x0000, 1, 0 },  /* 0x1A */
    { (const void *)0x18FEC,   0x050C, 1, 0 },  /* 0x1B */
    { s_BoyGfx_1C,             0x0000, 1, 0 },  /* 0x1C */
    { s_BoyGfx_1D,             0x0000, 1, 0 },  /* 0x1D */
    { s_BoyGfx_1E,             0x0000, 1, 0 },  /* 0x1E */
    { s_BoyGfx_1F,             0x0000, 1, 0 },  /* 0x1F */
    { s_BoyGfx_20,             0x0000, 1, 0 },  /* 0x20 */
    { s_BoyGfx_21,             0x0000, 1, 0 },  /* 0x21 */
    { s_BoyGfx_22,             0x0000, 1, 0 },  /* 0x22 */
    { s_BoyGfx_23,             0x0000, 1, 0 },  /* 0x23 */
    { s_BoyGfx_24,             0x0000, 1, 0 },  /* 0x24 */
    { s_BoyGfx_25,             0x0000, 1, 0 },  /* 0x25 */
    { (const void *)0x194F8,   0x5504, 1, 0 },  /* 0x26 */
    { (const void *)0x1E9FC,   0x2764, 1, 0 },  /* 0x27 */
    { (const void *)0x21160,   0x0128, 1, 0 },  /* 0x28 */
    { s_BoyGfx_29,             0x0000, 1, 0 },  /* 0x29 */
    { (const void *)0x2321C,   0x80C8, 5, 0 },  /* 0x2A */
    { s_BoyGfx_2B,             0x0000, 1, 0 },  /* 0x2B */
    { (const void *)0x2B2E4,   0x13E4, 1, 0 },  /* 0x2C */
    { (const void *)0x2C6C8,   0x1E10, 1, 0 },  /* 0x2D */
    { (const void *)0x2E4D8,   0x2448, 1, 0 },  /* 0x2E */
    { (const void *)0x30920,   0x1114, 1, 0 },  /* 0x2F */
    { (const void *)0x31A34,   0x0A30, 1, 0 },  /* 0x30 */
    { (const void *)0x32464,   0x115C, 1, 0 },  /* 0x31 */
    { (const void *)0x335C0,   0x1E84, 1, 0 },  /* 0x32 */
    { (const void *)0x35444,   0x5064, 1, 0 },  /* 0x33 */
    { (const void *)0x3A4A8,   0x355C, 1, 0 },  /* 0x34 */
    { s_BoyGfx_35,             0x0000, 1, 0 },  /* 0x35 */
    { s_BoyGfx_36,             0x0000, 1, 0 },  /* 0x36 */
    { (const void *)0x3DA04,   0x44CC, 2, 0 },  /* 0x37 */
    { (const void *)0x41ED0,   0x3F00, 2, 0 },  /* 0x38 */
    { (const void *)0x45DD0,   0x4488, 2, 0 },  /* 0x39 */
    { (const void *)0x4A258,   0x3F18, 2, 0 },  /* 0x3A */
    { (const void *)0x4E170,   0x3EC0, 2, 0 },  /* 0x3B */
    { (const void *)0x21288,   0x1F94, 5, 0 },  /* 0x3C */
    { (const void *)0x52030,   0x44CC, 2, 0 },  /* 0x3D */
    { (const void *)0x564FC,   0x0E8C, 3, 0 },  /* 0x3E */
    { (const void *)0x57388,   0x10B8, 3, 0 },  /* 0x3F */
    { (const void *)0x58440,   0x0A74, 3, 0 },  /* 0x40 */
    { (const void *)0x58EB4,   0x08DC, 3, 0 },  /* 0x41 */
    { (const void *)0x59790,   0x0B14, 3, 0 },  /* 0x42 */
    { (const void *)0x5A2A4,   0x0C28, 3, 0 },  /* 0x43 */
    { (const void *)0x5AECC,   0x0BF4, 3, 0 },  /* 0x44 */
    { (const void *)0x5BAC0,   0x0844, 3, 0 },  /* 0x45 */
    { (const void *)0x5C304,   0x0128, 3, 0 },  /* 0x46 */
    { s_BoyGfx_47,             0x0000, 3, 0 },  /* 0x47 */
    { s_BoyGfx_48,             0x0000, 3, 0 },  /* 0x48 */
    { (const void *)0x5C42C,   0x1E88, 4, 0 },  /* 0x49 */
    { (const void *)0x5E2B4,   0x1F08, 4, 0 },  /* 0x4A */
};
u32 g_CharaGfx[3];
u32 data_022bd618[2];
u32 data_022bd620[6];
u32 data_022bd638[6];
u32 g_CharaGfxLoaded[4];
u32 data_022bd660[14];
u32 g_CharaGfxStreamed[3];
u32 data_022bd6a4[1];
u32 data_022bd6a8[26];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
