#ifndef GAME_FONT_H
#define GAME_FONT_H

#include "types.h"
#include "game/Archive.h"

/*
 * The game font, /font/font.bin (code in src/sys/font_020bdfd4.cpp, 0x020BDFD4..0x020BEA98): a
 * MemArchive with four sections: 0 = code map of the 8-dot (one byte) characters, 1 = code map
 * of the 16-dot (two byte, Shift-JIS style) characters, 2 = 1bpp 8x16 glyphs (16 bytes each),
 * 3 = 1bpp 16x16 glyphs (32 bytes each). The 1bpp glyphs are stored as 8x8 tiles (8 bytes
 * each, row by row; bit 0 = leftmost pixel); drawing expands them to 4bpp tiles (one u32 per
 * tile row) with a two-pixel drop shadow to the right and below.
 */

/* Code map section: header, `count` ranges, then the glyph index table (u8 or u16 by `type`). */
struct CodeMapHeader {
    u8 type;   /* 0x0: 1 = u8 indices, 2 = u16 indices */
    u8 pad1;
    u16 count; /* 0x2: number of ranges */
};

struct CodeRange {
    u16 first;  /* 0x0 */
    u16 last;   /* 0x2 */
    u32 offset; /* 0x4: index of `first` in the table */
};

/* View of a code map section (vtable vtbl_CodeMap = {D1 CodeMap_Dtor (empty), D0 CodeMap_DeletingDtor}). */
struct CodeMap {
    void *vtable;                /* 0x0 */
    const CodeMapHeader *header; /* 0x4 */
    const CodeRange *ranges;     /* 0x8 */
    const void *table;           /* 0xC */
};

/* Polymorphic base used to delete a Font through its vtable (D0 = slot 1). */
class FontBase {
public:
    virtual ~FontBase();
};

/*
 * Font (0x34 bytes, vtable vtbl_Font = {D1 Font_Dtor, D0 Font_DeletingDtor}), constructed by
 * Font_Init(self, language) (the language is not used).
 */
struct Font {
    void *vtable;      /* 0x00 */
    MemArchive file;   /* 0x04: /font/font.bin */
    CodeMap map8;      /* 0x14: section 0 */
    CodeMap map16;     /* 0x24: section 1 */
};

/*
 * Owner of the font (8 bytes, vtable vtbl_FontManager = {D1 FontManager_Dtor, D0 FontManager_DeletingDtor}), created
 * once by the title screen (`new FontManager(language)`) and deleted by main(). Its base class
 * registers the instance in g_FontManager (vtable vtbl_FontManagerBase, ctor FontManagerBase_Construct, base
 * destructor FontManagerBase_BaseDtor, D1/D0 FontManagerBase_Dtor/FontManagerBase_DeletingDtor).
 */
struct FontManager {
    void *vtable;  /* 0x0 */
    Font *font;    /* 0x4 */
};

/* Shadow colors of a glyph: TextStyleColors (game/TextPrinter.h) = {text, background, shadow 1, shadow 2}. */
struct TextStyleColors;

extern "C" {
extern FontManager *g_FontManager;  /* the FontManager instance */

const CodeRange *CodeMap_FindRange(const CodeMap *map, u16 code);  /* range containing code, NULL if none */
int CodeMap_GetIndex(const CodeMap *map, u16 code);                /* glyph index, -1 if none */
Font *Font_Init(Font *self, int language);                         /* ctor */
FontManager *FontManager_Init(FontManager *self, int language);    /* ctor */
const CodeMap *FontManager_GetMap8(const FontManager *self);
const CodeMap *FontManager_GetMap16(const FontManager *self);
const u8 *FontManager_GetGlyph8(const FontManager *self, int index);  /* 8x16 glyph bits, NULL for -1 */
const u8 *Font_GetGlyph8(Font *self, int index);
const u8 *FontManager_GetGlyph16(const FontManager *self, int index); /* 16x16 glyph bits, NULL for -1 */
const u8 *Font_GetGlyph16(Font *self, int index);
BOOL Font_HasChar8(int c);                                           /* (u8)c has an 8-dot glyph */
BOOL Font_HasChar16(u16 code);                                       /* code has a 16-dot glyph */
/* Draw a character as 4bpp tiles (2 tiles for 8-dot, 4 for 16-dot); FALSE if it has no glyph. */
BOOL Font_DrawChar8(u32 *tiles, int c, const TextStyleColors *colors);
void Font_DrawGlyph8(u32 *tiles, const u8 *bits, const TextStyleColors *colors);
BOOL Font_DrawChar16(u32 *tiles, u16 code, const TextStyleColors *colors);
void Font_DrawGlyph16(u32 *tiles, const u8 *bits, const TextStyleColors *colors);
}

#endif
