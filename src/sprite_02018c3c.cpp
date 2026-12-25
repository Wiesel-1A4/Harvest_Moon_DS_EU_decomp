
#include "game/UiScreen.h"

extern "C" {

extern const u8 s_Sprite_GetEndTile_0[4][4];  /* size of an OBJ in 8x8 4bpp tiles by shape / size */

/* First OBJ tile after the graphic of the sprite (character name + size in 32-byte units). */
// 0x02018c3c
u16 Sprite_GetEndTile(const IconSpriteView *self) {
    u16 tile = self->attr2 & 0x3FF;
    u16 n = s_Sprite_GetEndTile_0[self->attr0 >> 14][self->attr1 >> 14];
    if (self->attr0 & 0x2000) {
        n <<= 1;
    }
    return ((n + 3) >> 2) + tile;
}

}  // extern "C"

/* Defined after the function (an initialised table seen before it is folded). */
extern "C" const u8 s_Sprite_GetEndTile_0[4][4] = {{1, 4, 16, 64}, {2, 4, 8, 32}, {2, 4, 8, 32}, {32, 0, 0, 0}};
/* Unreferenced .rodata words of the original TU. */
static const int s_unk021489cc[] = {0x80, 0x20, 0x80, 0, 4, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0};
