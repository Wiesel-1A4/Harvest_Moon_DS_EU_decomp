/*
 * Icons from "/console/icon.bin" (0xA0 bytes each: a 16-color palette and a 16 x 16 4bpp
 * graphic) loaded into OBJ VRAM for an IconSpriteView sprite, and a variant for graphics loaded
 * by ItemIcon_Load.
 */

/* Icon_Load / Icon_Load256 take mainScreen as a byte that they read as a word (see Icon_Load); the
   header declares the int form for the callers. */
#define Icon_Load256 Icon_Load256_IntDecl
#include "game/UiScreen.h"
#undef Icon_Load256
#include "game/File.h"

extern "C" {

extern char s_Path_Icon_Load_0[];  /* "/console/icon.bin" */
int FileObj_Seek(FileObj *file, int offset, int whence);
u8 *Pal_GetObj(BOOL mainScreen);
u8 *Pal_GetObjExt(BOOL mainScreen);
void Pal_MarkObjDirty(BOOL mainScreen);
void Pal_MarkObjExtDirty(BOOL mainScreen);
u8 *Pal_GetObjBase(BOOL mainScreen);
u8 *Pal_GetObjExtBase(BOOL mainScreen);
void ItemIcon_SetOam(int a0, int a1, int a2, UiPos *pos);
void ItemIcon_Load(int a0, int a1, int a2, int a3, int a4);
void Gfx_Copy4bppOffsetPalette(const u8 *src, u16 *dst, u32 palette, u32 count);
void DC_FlushRange(const void *p, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);

/* Loads icon `index` (16 colors) into OBJ tile `tile` / palette `palette`.
   mainScreen is a byte parameter read as a word: the 4-byte load past the 1-byte stack object gets the
   worst-case alias set, so pass 1 keeps it ahead of the FileObj vptr store (first instruction, as in the
   ROM); `ms` declared after the pointer locals gives r4 (scheduling.md / regalloc.md [HX]). */
// 0x020189c8
void Icon_Load(IconSpriteView *self, int index, int tile, int palette, u8 mainScreen) {
    u8 *pltt;
    u8 *copy;
    u8 *chr;
    int ms;
    ms = *(int *)&mainScreen;
    FileObj file;
    file.Open(s_Path_Icon_Load_0);
    FileObj_Seek(&file, index * 0xA0, 0);
    pltt = Pal_GetObj(ms) + palette * 32;
    copy = Pal_GetObjBase(ms) + palette * 32;
    file.Read(0x20, pltt);
    MIi_CpuCopy32(pltt, copy, 0x20);
    Pal_MarkObjDirty(ms);
    chr = (ms ? (u8 *)0x6400000 : (u8 *)0x6600000) + tile * 0x80;
    file.Read(0x80, chr);
    DC_FlushRange(chr, 0x80);
    self->attr0 = 0xF8;
    self->attr1 = 0x41F8;
    self->attr2 = tile + (palette << 12);
}

/* Loads icon `index` as a 256-color graphic using colors palette .. palette + 15. */
// 0x02018ab8
void Icon_Load256(IconSpriteView *self, int index, int tile, int palette, u8 mainScreen) {
    u8 *pltt;
    u8 *copy;
    u8 *chr;
    int ms;
    ms = *(int *)&mainScreen;
    FileObj file;
    u8 buf[0x80];
    file.Open(s_Path_Icon_Load_0);
    FileObj_Seek(&file, index * 0xA0, 0);
    pltt = Pal_GetObjExt(ms) + palette * 32;
    copy = Pal_GetObjExtBase(ms) + palette * 32;
    file.Read(0x20, pltt);
    MIi_CpuCopy32(pltt, copy, 0x20);
    Pal_MarkObjExtDirty(ms);
    file.Read(0x80, buf);
    chr = (ms ? (u8 *)0x6400000 : (u8 *)0x6600000) + tile * 0x80;
    Gfx_Copy4bppOffsetPalette(buf, (u16 *)chr, (u16)palette, 4);
    DC_FlushRange(chr, 0x100);
    self->attr0 = 0x20F8;
    self->attr1 = 0x41F8;
    self->attr2 = tile + (((u32)palette >> 4) << 12);
}

// 0x02018bc8
void Icon_LoadGraphic(IconSpriteView *self, int index, int format, int tile, int palette, int mainScreen) {
    ItemIcon_Load(index, format, tile, palette, mainScreen);
    u8 *dst = Pal_GetObjExt(mainScreen) + palette * 32;
    MIi_CpuCopy32(Pal_GetObjExtBase(mainScreen) + palette * 32, dst, 0x20);
    Pal_MarkObjExtDirty(mainScreen);
    ItemIcon_SetOam(index, tile, palette, &self->pos);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
char s_Path_Icon_Load_0[] = "/console/icon.bin";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
