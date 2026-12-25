#include "game/UiScreen.h"

extern "C" {

extern const u8 s_SpriteInfoChannel_SelectSprite_0[];
extern const u8 s_SpriteInfoChannel_SelectSprite_1[];

/* SpriteInfoChannel: selects item `index` (texts and indices for the message lines). */
// 0x0204d3bc
void SpriteInfoChannel_SelectSprite(SpriteInfoChannel *self, int index) {
    self->unk1F64 = index;
    self->unk1F6C = index * 7 + 0xc;
    self->unk1F6E = s_SpriteInfoChannel_SelectSprite_1[index] * 2 + 0x258;
    if (index < 7) {
        self->unk1F68 = index;
        self->rank = 0;
    } else {
        self->unk1F68 = (index - 7) / 11;
        self->rank = (index - 7) % 11 + 1;
    }
    self->nameId = s_SpriteInfoChannel_SelectSprite_0[self->unk1F68] + self->rank;
}

}  // extern "C"

/* .rodata of the TU, defined after the functions (an initialiser seen before a use is folded). */
extern "C" const u8 s_SpriteInfoChannel_SelectSprite_0[] = {
    0x9b, 0x77, 0x5f, 0x8f, 0x6b, 0x53, 0x83,
};
extern "C" const u8 s_SpriteInfoChannel_SelectSprite_1[] = {
    0, 4, 9, 0x10, 0x14, 0x18, 0x1c, 1, 1, 1, 1, 1,
    1, 0, 2, 3, 0, 0, 5, 5, 5, 5, 5, 6,
    6, 7, 7, 7, 8, 0xa, 0xb, 0xc, 0xc, 0xc, 0xa, 0xa,
    0xd, 0xd, 0xe, 0xf, 0x11, 0x11, 0x11, 0x11, 0x12, 0x12, 0x12, 0x13,
    0x13, 0x10, 0x10, 0x15, 0x15, 0x15, 0x16, 0x16, 0x16, 0x16, 0x17, 0x17,
    0x17, 0x17, 0x19, 0x19, 0x19, 0x1a, 0x1a, 0x1a, 0x1b, 0x1b, 0x1b, 0x18,
    0x18, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1f, 0x1e, 0x1d, 0x1c, 0x1c, 0x1c,
};
