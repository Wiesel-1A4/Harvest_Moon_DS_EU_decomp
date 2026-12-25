// Sprite block cache destructor/clear functions (SpriteGfxCache, game/SpriteGfx.h; vtable data_0218c848).

#include "types.h"
#include "game/SpriteGfx.h"

/*
 * Unreferenced .data words of the original TU (per-TU marker 0xFFFF0000, docs/tu_split.md); this
 * definition order gives the original layout {marker, 0, 1, 0x33} (globals_data.md [DP]).
 */
#pragma explicit_zero_data on
static int s_unk0218c840 = 1;
static int s_unk0218c83c = 0;
static int s_TuMarker = (int)0xFFFF0000;
static int s_unk0218c844 = 0x33;
#pragma explicit_zero_data reset

extern "C" {

extern void *data_0218c848[];  /* vtable {0, 0, D1, D0}, defined at the end of the file */
void _ZdlPv(void *p);
void _ZdaPv(void *p);
void SpriteGfxCache_ClearEntries(SpriteGfxCache *self);
void SpriteGfxCache_FreeAll(SpriteGfxCache *self);
void MIi_CpuClear32(u32 value, void *dest, u32 size);

// 0x02124ebc
SpriteGfxCache *SpriteGfxCache_Init(SpriteGfxCache *self) {
    *(void **)self = data_0218c848 + 2;
    SpriteGfxCache_ClearEntries(self);
    return self;
}

// 0x02124edc
SpriteGfxCache *SpriteGfxCache_Dtor(SpriteGfxCache *self) {  // D1
    *(void **)self = data_0218c848 + 2;
    SpriteGfxCache_FreeAll(self);
    return self;
}

// 0x02124efc
SpriteGfxCache *SpriteGfxCache_DeletingDtor(SpriteGfxCache *self) {  // D0
    *(void **)self = data_0218c848 + 2;
    SpriteGfxCache_FreeAll(self);
    _ZdlPv(self);
    return self;
}

// 0x02124f24
void SpriteGfxCache_ClearEntries(SpriteGfxCache *self) {
    MIi_CpuClear32(0, self->entries, sizeof(self->entries));
}

// 0x02124f3c
void SpriteGfxCache_ReleaseScreen(SpriteGfxCache *self, int flag) {
    SpriteGfxEntry *e = self->entries;
    for (int i = 0; i < 80; i++, e++) {
        if (e->data != NULL) {
            if (flag) {
                e->refsA = 0;
            } else {
                e->refsB = 0;
            }
            if (e->refsA + e->refsB == 0) {
                e->key = 0;
                _ZdaPv(e->data);
                e->data = NULL;
            }
        }
    }
}

// 0x02124fa8
void SpriteGfxCache_FreeAll(SpriteGfxCache *self) {
    for (int i = 0; i < 80; i++) {
        _ZdaPv(self->entries[i].data);
    }
    SpriteGfxCache_ClearEntries(self);
}

}  // extern "C"

extern "C" {
SpriteGfxCache *SpriteGfxCache_Dtor(SpriteGfxCache *self);
SpriteGfxCache *SpriteGfxCache_DeletingDtor(SpriteGfxCache *self);

/* Vtable of SpriteGfxCache (written out: the class is a plain struct with a hand-stored vptr). */
void *data_0218c848[] = {NULL, NULL, (void *)SpriteGfxCache_Dtor, (void *)SpriteGfxCache_DeletingDtor};
}
