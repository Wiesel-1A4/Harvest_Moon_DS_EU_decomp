#include "types.h"

/* OBJ VRAM block allocator (0x18 bytes, ObjCharSlots_Alloc allocates `size` bytes in 8-byte units). */
struct ObjVramAlloc {
    u32 bits[4];  /* 0x00 */
    u16 first;    /* 0x10: first word to search, in bits */
    u16 unk12;
    u16 count;    /* 0x14: counter, used as the palette slot by ItemSprite_Load */
    u16 unk16;
};

/* g_ObjVram (contains the main/sub screen allocators). */
struct ObjVramAllocators {
    u8 unk0[0x90];
    ObjVramAlloc main;  /* 0x90 */
    ObjVramAlloc sub;   /* 0xA8 */
};

extern "C" {

extern ObjVramAllocators g_ObjVram;
int ObjCharSlots_Alloc(ObjVramAlloc *alloc, int size);
void ItemIcon_SetOam(int index, int tile, int palette, void *obj);
void ItemIcon_Load(int index, int variant, int tile, int palette, BOOL mainScreen);

// 0x021271d8
void ItemSprite_Load(int index, int variant, void *obj, BOOL mainScreen) {
    int tile;
    u16 palette;
    if (mainScreen) {
        tile = ObjCharSlots_Alloc(&g_ObjVram.main, 2);
    } else {
        tile = ObjCharSlots_Alloc(&g_ObjVram.sub, 2);
    }
    if (mainScreen) {
        g_ObjVram.main.count++;
        palette = g_ObjVram.main.count;
    } else {
        g_ObjVram.sub.count++;
        palette = g_ObjVram.sub.count;
    }
    ItemIcon_Load(index, variant, tile, palette, mainScreen);
    ItemIcon_SetOam(index, tile, palette, obj);
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
u32 g_ObjVram[36];
u32 g_ObjCharSlotsMain[6];
u32 g_ObjCharSlotsSub[6];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
