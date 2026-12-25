// Random numbers (LCG, seed .data 0x0218AC88).

#include "types.h"

extern "C" {

u32 Rand_Seed = 0xdeadbeef;  /* random seed (LCG) */
void Swap_U32(u32 *a, u32 *b);

// 0x020c066c
u16 Rand_Next16(void) {
    Rand_Seed = Rand_Seed * 0x41c64e6d + 0x3039;
    return Rand_Seed >> 16;
}

// 0x020c06a0
void Rand_SetSeed(u32 seed) {
    Rand_Seed = seed;
}

// 0x020c06b0
u32 Rand_Next32(void) {
    u32 hi = Rand_Next16();
    return Rand_Next16() | (hi << 16);
}

// 0x020c06c8
u32 Rand_UpTo(u32 max) {
    return Rand_Next32() % (max + 1);
}

// 0x020c06e4
u32 Rand_Range(u32 min, u32 max) {
    if (min > max) {
        Swap_U32(&min, &max);
    }
    return min + Rand_UpTo(max - min);
}

// 0x020c072c
void Swap_U32(u32 *a, u32 *b) {
    u32 t = *a;
    *a = *b;
    *b = t;
}

// 0x020c0740
BOOL Rand_Chance(u32 percent) {
    return percent > Rand_UpTo(99);
}

}  // extern "C"
