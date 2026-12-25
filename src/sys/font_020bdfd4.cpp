// Font module: code maps, Font/FontManager, 1bpp -> 4bpp glyph drawing (data 0x0218AA8C..0x0218ABA8,
// .bss 0x021C0E90). Its weak inline copies 0x020BE9C0..0x020BEA74 end the TU.

#include "game/Archive.h"
#include "game/Font.h"
#include "game/TextPrinter.h"

extern "C" {

extern char vtbl_HeapArrayU8[];
extern const char *s_Font_Init_0;  /* "/font/font.bin" */
extern const int s_Font_DrawGlyph8_0;
extern const int s_Font_DrawGlyph8_1;
extern const int s_Font_DrawGlyph8_2;
extern const int s_Font_DrawGlyph8_3;
extern const int s_Font_DrawGlyph8_4;
extern const int s_Font_DrawGlyph8_5;
extern const int s_Font_DrawGlyph8_6;
extern const int s_Font_DrawGlyph8_7;
extern const int s_Font_DrawGlyph16_0;
extern const int s_Font_DrawGlyph16_1;
extern const int s_Font_DrawGlyph16_2;
extern const int s_Font_DrawGlyph16_3;
extern const int s_Font_DrawGlyph16_4;
extern const int s_Font_DrawGlyph16_5;
extern const int s_Font_DrawGlyph16_6;
extern const int s_Font_DrawGlyph16_7;
extern char vtbl_Font[];
extern char vtbl_CodeMap[];
extern char vtbl_FontManager[];
extern char vtbl_FontManagerBase[];
extern char vtbl_MemArchive[];
void Base_EmptyDtor(void *self);  /* IArray<u8> base destructor (empty) */
BOOL InRange_U16(const u16 *v, const u16 *min, const u16 *max);
const int &Font_MaxRef8(const int &a, const int &b);
const int &Font_MaxRef16(const int &a, const int &b);
FontManager *FontManagerBase_Construct(FontManager *self);
FontManager *FontManagerBase_BaseDtor(FontManager *self);
void MI_CpuFill8(void *dest, u8 data, u32 size);

/*
 * Font module (0x020BDFD4..0x020BEA98, one TU of its own): compiled without loop strength
 * reduction - the glyph drawers recompute their buffer indices in every iteration and only
 * match with it off (every function of the module matches either way; the sound code,
 * src/sys/sound_020c0760.cpp 0x020C07F0, needs it on). The shift and column are explicit counters.
 */
#pragma opt_strength_reduction off

// 0x020bdfd4
const CodeRange *CodeMap_FindRange(const CodeMap *map, u16 code) {
    for (u16 i = 0; i < map->header->count; i++) {
        const CodeRange *r = &map->ranges[i];
        if (InRange_U16(&code, &r->first, &r->last)) {
            return r;
        }
    }
    return NULL;
}

// 0x020be050
int CodeMap_GetIndex(const CodeMap *map, u16 code) {
    const CodeRange *r = CodeMap_FindRange(map, code);
    if (r != NULL) {
        int d = code - r->first;
        switch (map->header->type) {
        case 1:
            return ((const u8 *)map->table + r->offset)[d];
        case 2:
            return ((const u16 *)map->table)[r->offset + d];
        }
    }
    return -1;
}

/* CodeMap D1 (empty) */
// 0x020be0c0
CodeMap *CodeMap_Dtor(CodeMap *self) {
    return self;
}

/* Inline destructor of HeapArray<u8> (without the empty base destructor). */
static inline void Font_FreeArray(HeapArray<u8> *a) {
    *(void **)a = vtbl_HeapArrayU8;
    if (!a->Offset()) {
        operator delete[](a->data);
        a->count = 0;
    }
}

/* MemArchive D1 (the inline copy emitted here; MemArchive's vtable vtbl_MemArchive points to it) */
// 0x020be0c4
MemArchive *MemArchive_Dtor(MemArchive *self) {
    Font_FreeArray(&self->data);
    Base_EmptyDtor(&self->data);
    return self;
}

static inline void Font_InitArchive(MemArchive *a, const char *path) {
    *(void **)a = vtbl_MemArchive;
    *(void **)&a->data = vtbl_HeapArrayU8;
    a->data.count = 0;
    a->data.data = NULL;
    MemArchive_Load(a, path);
}

static inline void Font_InitCodeMap(CodeMap *m, const void *data) {
    m->vtable = vtbl_CodeMap;
    m->header = NULL;
    m->ranges = NULL;
    m->table = NULL;
    m->header = (const CodeMapHeader *)data;
    m->ranges = (const CodeRange *)((const u8 *)data + 4);
    m->table = (const u8 *)data + (m->header->count * 8 + 4);
}

/* Font constructor (the language is not used) */
// 0x020be110
Font *Font_Init(Font *self, int language) {
    self->vtable = vtbl_Font;
    Font_InitArchive(&self->file, s_Font_Init_0);
    Font_InitCodeMap(&self->map8, MemArchive_GetData(&self->file, 0));
    Font_InitCodeMap(&self->map16, MemArchive_GetData(&self->file, 1));
    return self;
}

/* FontManager constructor */
// 0x020be1f8
FontManager *FontManager_Init(FontManager *self, int language) {
    FontManagerBase_Construct(self);
    self->vtable = vtbl_FontManager;
    self->font = NULL;
    Font *font = (Font *)operator new(sizeof(Font));
    if (font != NULL) {
        font = Font_Init(font, language);
    }
    self->font = font;
    return self;
}

/* FontManager D1 */
// 0x020be240
FontManager *FontManager_Dtor(FontManager *self) {
    self->vtable = vtbl_FontManager;
    delete (FontBase *)self->font;
    FontManagerBase_BaseDtor(self);
    return self;
}

/* FontManager D0 */
// 0x020be27c
FontManager *FontManager_DeletingDtor(FontManager *self) {
    self->vtable = vtbl_FontManager;
    delete (FontBase *)self->font;
    FontManagerBase_BaseDtor(self);
    operator delete(self);
    return self;
}

/* Font D0 */
// 0x020be2c0
Font *Font_DeletingDtor(Font *self) {
    Font_FreeArray(&self->file.data);
    Base_EmptyDtor(&self->file.data);
    operator delete(self);
    return self;
}

// 0x020be314
const CodeMap *FontManager_GetMap8(const FontManager *self) {
    return &self->font->map8;
}

// 0x020be320
const CodeMap *FontManager_GetMap16(const FontManager *self) {
    return &self->font->map16;
}

// 0x020be32c
const u8 *FontManager_GetGlyph8(const FontManager *self, int index) {
    return Font_GetGlyph8(self->font, index);
}

// 0x020be33c
const u8 *Font_GetGlyph8(Font *self, int index) {
    if (index == -1) {
        return NULL;
    }
    return (const u8 *)MemArchive_GetData(&self->file, 2) + index * 16;
}

// 0x020be368
const u8 *FontManager_GetGlyph16(const FontManager *self, int index) {
    return Font_GetGlyph16(self->font, index);
}

// 0x020be378
const u8 *Font_GetGlyph16(Font *self, int index) {
    if (index == -1) {
        return NULL;
    }
    return (const u8 *)MemArchive_GetData(&self->file, 3) + index * 32;
}

// 0x020be3a4
BOOL Font_HasChar8(int c) {
    return CodeMap_FindRange(FontManager_GetMap8(g_FontManager), (u8)c) != NULL ? TRUE : FALSE;
}

// 0x020be3d4
BOOL Font_HasChar16(u16 code) {
    return CodeMap_FindRange(FontManager_GetMap16(g_FontManager), code) != NULL ? TRUE : FALSE;
}

// 0x020be404
BOOL Font_DrawChar8(u32 *tiles, int c, const TextStyleColors *colors) {
    FontManager *m = g_FontManager;
    const u8 *bits = FontManager_GetGlyph8(m, CodeMap_GetIndex(FontManager_GetMap8(m), (u8)c));
    if (bits == NULL) {
        return FALSE;
    }
    Font_DrawGlyph8(tiles, bits, colors);
    return TRUE;
}

// 0x020be45c
void Font_DrawGlyph8(u32 *tiles, const u8 *bits, const TextStyleColors *colors) {
    s8 level[17][9];
    u32 below;
    u32 right;
    s8 *lv;
    u32 x;
    u32 shift;
    u32 y;
    u32 row;
    u8 b;
    MI_CpuFill8(level, 0, sizeof(level));
    for (y = 0; y < 16; y++) {
        row = y % 8 + y / 8 * 8;
        b = bits[y];
        *tiles = 0;
        for (x = 0, shift = 0; x < 8; x++) {
            lv = &level[0][0];
            right = (x + 1) + row * 9;
            below = x + (row + 1) * 9;
            switch (Font_MaxRef8(b & (u8)(1 << x) ? 3 : 0, level[row][x])) {
            case 3:
                *tiles |= (colors->w0 & 0xf) << shift;
                lv[right] = Font_MaxRef8(lv[right], s_Font_DrawGlyph8_0);
                lv[below] = Font_MaxRef8(lv[below], s_Font_DrawGlyph8_1);
                break;
            case 2:
                *tiles |= (colors->w2 & 0xf) << shift;
                lv[right] = Font_MaxRef8(lv[right], s_Font_DrawGlyph8_2);
                lv[below] = Font_MaxRef8(lv[below], s_Font_DrawGlyph8_3);
                break;
            case 1:
                *tiles |= (colors->w3 & 0xf) << shift;
                lv[right] = Font_MaxRef8(lv[right], s_Font_DrawGlyph8_4);
                lv[below] = Font_MaxRef8(lv[below], s_Font_DrawGlyph8_5);
                break;
            default:
                *tiles |= (colors->w1 & 0xf) << shift;
                lv[right] = Font_MaxRef8(lv[right], s_Font_DrawGlyph8_6);
                lv[below] = Font_MaxRef8(lv[below], s_Font_DrawGlyph8_7);
                break;
            }
            shift += 4;
        }
        tiles++;
    }
}

// 0x020be6bc
const int &Font_MaxRef8(const int &a, const int &b) {
    return a > b ? a : b;
}

// 0x020be6d0
BOOL Font_DrawChar16(u32 *tiles, u16 code, const TextStyleColors *colors) {
    FontManager *m = g_FontManager;
    const u8 *bits = FontManager_GetGlyph16(m, CodeMap_GetIndex(FontManager_GetMap16(m), code));
    if (bits == NULL) {
        return FALSE;
    }
    Font_DrawGlyph16(tiles, bits, colors);
    return TRUE;
}

// 0x020be728
void Font_DrawGlyph16(u32 *tiles, const u8 *bits, const TextStyleColors *colors) {
    s8 level[17][17];
    u32 below;
    u32 right;
    s8 *lv;
    u32 x;
    u32 shift;
    u32 i;
    u32 y;
    u32 row;
    u8 b;
    MI_CpuFill8(level, 0, sizeof(level));
    for (y = 0; y < 32; y++) {
        row = y % 8 + y / 16 * 8;
        b = bits[y];
        *tiles = 0;
        for (i = 0, x = (y / 8) % 2 * 8, shift = 0; i < 8; i++) {
            lv = &level[0][0];
            right = (x + 1) + row * 17;
            below = x + (row + 1) * 17;
            switch (Font_MaxRef16(b & (u8)(1 << i) ? 3 : 0, level[row][x])) {
            case 3:
                *tiles |= (colors->w0 & 0xf) << shift;
                lv[right] = Font_MaxRef16(lv[right], s_Font_DrawGlyph16_0);
                lv[below] = Font_MaxRef16(lv[below], s_Font_DrawGlyph16_1);
                break;
            case 2:
                *tiles |= (colors->w2 & 0xf) << shift;
                lv[right] = Font_MaxRef16(lv[right], s_Font_DrawGlyph16_2);
                lv[below] = Font_MaxRef16(lv[below], s_Font_DrawGlyph16_3);
                break;
            case 1:
                *tiles |= (colors->w3 & 0xf) << shift;
                lv[right] = Font_MaxRef16(lv[right], s_Font_DrawGlyph16_4);
                lv[below] = Font_MaxRef16(lv[below], s_Font_DrawGlyph16_5);
                break;
            default:
                *tiles |= (colors->w1 & 0xf) << shift;
                lv[right] = Font_MaxRef16(lv[right], s_Font_DrawGlyph16_6);
                lv[below] = Font_MaxRef16(lv[below], s_Font_DrawGlyph16_7);
                break;
            }
            x++;
            shift += 4;
        }
        tiles++;
    }
}


// 0x020be9ac
const int &Font_MaxRef16(const int &a, const int &b) {
    return a > b ? a : b;
}

/* FontManager base: constructor (registers the instance) */
// 0x020be9c0
FontManager *FontManagerBase_Construct(FontManager *self) {
    self->vtable = vtbl_FontManagerBase;
    g_FontManager = self;
    return self;
}

/* FontManager base: base-object destructor */
// 0x020be9dc
FontManager *FontManagerBase_BaseDtor(FontManager *self) {
    g_FontManager = NULL;
    return self;
}

/* D1/D0 of an empty polymorphic class (vtable 0x0218AB78) */
// 0x020be9f0
void *Vt0218ab78_Dtor(void *self) {
    return self;
}

// 0x020be9f4
void *Vt0218ab78_DeletingDtor(void *self) {
    operator delete(self);
    return self;
}

/* CodeMap D0 */
// 0x020bea08
CodeMap *CodeMap_DeletingDtor(CodeMap *self) {
    operator delete(self);
    return self;
}

/* Font D1 */
// 0x020bea1c
Font *Font_Dtor(Font *self) {
    Font_FreeArray(&self->file.data);
    return self;
}

/* FontManager base D1 */
// 0x020bea60
FontManager *FontManagerBase_Dtor(FontManager *self) {
    g_FontManager = NULL;
    return self;
}

/* FontManager base D0 */
// 0x020bea74
FontManager *FontManagerBase_DeletingDtor(FontManager *self) {
    g_FontManager = NULL;
    operator delete(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
void Font_Dtor(void);
void Font_DeletingDtor(void);
void CodeMap_Dtor(void);
void CodeMap_DeletingDtor(void);
void FontManager_Dtor(void);
void FontManager_DeletingDtor(void);
void HeapArrayU8_Dtor(void);
void HeapArrayU8_DeletingDtor(void);
void HeapArrayU8_Begin(void);
void HeapArrayU8_BeginConst(void);
void HeapArrayU8_End(void);
void HeapArrayU8_EndConst(void);
void HeapArrayU8_Size(void);
void HeapArrayU8_At(void);
void HeapArrayU8_AtConst(void);
void HeapArrayU8_Offset(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
void Vt0218ab78_Dtor(void);
void Vt0218ab78_DeletingDtor(void);
void FontManagerBase_Dtor(void);
void FontManagerBase_DeletingDtor(void);
extern char s_Path_FontManagerBase_DeletingDtor_0[];
#pragma explicit_zero_data on
char s_Path_FontManagerBase_DeletingDtor_0[] = "/font/font.bin";
void *s_Font_Init_0[] = {
    (void *)s_Path_FontManagerBase_DeletingDtor_0,
};
u32 s_Font_DrawGlyph8_0[] = {
    0x00000002,
};
u32 s_Font_DrawGlyph8_1[] = {
    0x00000002,
};
u32 s_Font_DrawGlyph8_2[] = {
    0x00000001,
};
u32 s_Font_DrawGlyph8_3[] = {
    0x00000001,
};
u32 s_Font_DrawGlyph8_4[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph8_5[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph8_6[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph8_7[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph16_0[] = {
    0x00000002,
};
u32 s_Font_DrawGlyph16_1[] = {
    0x00000002,
};
u32 s_Font_DrawGlyph16_2[] = {
    0x00000001,
};
u32 s_Font_DrawGlyph16_3[] = {
    0x00000001,
};
u32 s_Font_DrawGlyph16_4[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph16_5[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph16_6[] = {
    0x00000000,
};
u32 s_Font_DrawGlyph16_7[] = {
    0x00000000, 0x00000000, 0x00000000,
};
void *vtbl_Font[] = {
    (void *)Font_Dtor, (void *)Font_DeletingDtor, NULL,
    NULL,
};
void *vtbl_CodeMap[] = {
    (void *)CodeMap_Dtor, (void *)CodeMap_DeletingDtor, NULL,
    NULL,
};
void *vtbl_FontManager[] = {
    (void *)FontManager_Dtor, (void *)FontManager_DeletingDtor, NULL,
    NULL, (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor,
    (void *)HeapArrayU8_Begin, (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End,
    (void *)HeapArrayU8_EndConst, (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At,
    (void *)HeapArrayU8_AtConst, (void *)HeapArrayU8_Offset, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, (void *)Vt0218ab78_Dtor, (void *)Vt0218ab78_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
void *vtbl_FontManagerBase[] = {
    (void *)FontManagerBase_Dtor, (void *)FontManagerBase_DeletingDtor,
};
u32 g_FontManager[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
