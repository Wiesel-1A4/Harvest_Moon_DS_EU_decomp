#include "game/GameData.h"

extern "C" {

extern const s16 s_Marriage_FindBestCandidate_0[];
extern char vtbl_BitRef[];
extern GameData *g_GameData;
int Marriage_FindBestCandidate(void);
void _ZN6BitRefC1EP8BitArrayj(BitRef *ref, IBitArray *array, u32 index);
void GameVar_Set(int, int);
int Rand_UpTo(int);

/*
 * Marriage candidate with the highest friendship (entity 2, then the 13 others of
 * s_Marriage_FindBestCandidate_0; ties keep the earlier one), as 8 * (table index + 1), 0 for entity 2.
 * The ROM computes `npc[best - 1]` with best = 2 and `entity - 1` in the loop at run time:
 * mwcc only does that with constant propagation, strength reduction and loop-invariant code
 * motion disabled (no plain source form found; the pragmas are scoped to this function).
 */
#pragma push
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
// 0x020a0b54
int Marriage_FindBestCandidate(void) {
    GameData *gd = g_GameData;
    int best = 2;
    u8 bestFriendship = gd->npc[best - 1].friendship;
    u32 i = 0;
    do {
        int entity = s_Marriage_FindBestCandidate_0[i];
        u8 friendship = gd->npc[entity - 1].friendship;
        if (bestFriendship < friendship) {
            best = entity;
            bestFriendship = friendship;
        }
        i++;
    } while (i < 13);
    switch (best) {
    case 0x3:
        return 0x8;
    case 0x4:
        return 0x10;
    case 0x7:
        return 0x18;
    case 0xE:
        return 0x20;
    case 0x23:
        return 0x28;
    case 0x24:
        return 0x30;
    case 0x25:
        return 0x38;
    case 0x26:
        return 0x40;
    case 0x27:
        return 0x48;
    case 0x2D:
        return 0x50;
    case 0x31:
        return 0x58;
    case 0x32:
        return 0x60;
    case 0x33:
        return 0x68;
    }
    return 0;
}
#pragma pop

}  // extern "C"

// 0x020a0cc8
void GameVar86_Roll() {
    int base = Marriage_FindBestCandidate();
    GameVar_Set(0x86, base + Rand_UpTo(8));
}

// 0x020a0cec
BOOL GetEventFlag(u32 id) {
    const IBitArray &flags = g_GameData->vars.flags;
    return flags.Get(id);
}

// 0x020a0d30
void SetEventFlag(u32 id, bool value) {
    BitRef ref;
    _ZN6BitRefC1EP8BitArrayj(&ref, &g_GameData->vars.flags, id);
    ref = value;
    ref.Destroy();
}

extern "C" {

}  // extern "C"

/* Marriage candidates after entity 2 (defined after the function). */
extern "C" const s16 s_Marriage_FindBestCandidate_0[] = {3, 4, 7, 0xe, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2d, 0x31, 0x32, 0x33};
