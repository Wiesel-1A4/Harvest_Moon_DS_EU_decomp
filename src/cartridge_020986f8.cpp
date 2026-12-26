#include "types.h"
#include "game/CartWatch.h"
#include "game/File.h"
#include "game/PlacementNew.h"
#include "game/TouchAnimalFx.h"

extern "C" {
extern char vtbl_CartWatch[];
extern char vtbl_CartWaitRemove[];
extern char vtbl_CartInserted[];
extern char vtbl_CartWaitInsert[];
}

/* OAM attributes 0..2 of a sprite slot. */
static inline void SetX8(FxOamSprite *spr, u32 v) { spr->x = v << 8; }
static inline void SetY8(FxOamSprite *spr, u32 v) { spr->y = v << 8; }
static inline void SetOam(FxOamSprite *spr, u16 attr0, u16 attr1, u16 attr2) {
    spr->attr0 = attr0;
    spr->attr1 = attr1;
    spr->attr2 = attr2;
}

/* Stand-ins for the CartWatch states (vptr only; built in place by placement new). */
struct CartStateObj {
    void *vtable;  /* 0x0 */
};

struct CartStateWaitInsert : CartStateObj {
    CartStateWaitInsert() { vtable = vtbl_CartWaitInsert; }
};

struct CartStateInserted : CartStateObj {
    CartStateInserted() { vtable = vtbl_CartInserted; }
};

struct CartStateWaitRemove : CartStateObj {
    CartStateWaitRemove() { vtable = vtbl_CartWaitRemove; }
};

extern "C" {

extern const s16 s_WaveTable[];  /* wave table (256 entries, bit 15 = negative) */
extern const s16 FX_SinCosTable_[];  /* FX_SinCosTable_ */
extern const char *s_TouchAnimalPathByLang[];  /* "/console/touchanimal.bin" ... by language */
extern u8 g_FileLanguage;            /* language index */
extern char g_SpriteMgr[];
void CartWatch_SetWaitInsert(CartWatch *self);
void CartWatch_SetInserted(CartWatch *self);
void CartWatch_SetWaitRemove(CartWatch *self);
void GameVar_Set(int id, int value);
void FileObj_Seek(FileObj *file, int offset, int whence);
void _ZdlPv(void *p);
int Rand_UpTo(int n);
s16 FxSM_Make16(int whole, int frac);
u32 FxSM_Make32(int whole, int frac);
u32 FxSM_Widen(s16 v);
int FxSM_ToInt(u32 v);
void SpriteMgr_Add(void *mgr, int a1, int a2, void *sprite, int a4);
void SpriteAnim_Play(MapSpriteAnim *anim, int index, int a2);
void SpriteAnim_TickOnce(MapSpriteAnim *anim);
void MIi_CpuClear16(u16 data, void *destp, u32 size);
BOOL CTRDG_IsPulledOut(void);
BOOL CTRDG_IsExisting(void);

// 0x020986f8
void TouchFx_SpritesUpdate(TouchFx02098588 *self) {
    if (self->count != 18) {
        self->tick++;
    }
    if (self->tick == 2) {
        self->count++;
        self->tick = 0;
    }
    MapSprite *spr = self->sprites;
    s16 *timer = self->timers;
    s16 i;
    for (i = 0; i < self->count; spr++, timer++, i++) {
        if (*timer == 0) {
            SpriteAnim_TickOnce(&spr->anim);
            if (spr->anim.timer == 0) {
                SpriteAnim_Play(&self->sprites[i].anim, 3, 0);
                *timer = Rand_UpTo(60);
                if (i > 12) {
                    *timer = 0;
                }
            }
        } else {
            (*timer)--;
        }
    }
    s16 n = self->count;
    MapSprite *p = self->sprites;
    for (; n != 0; p++, n--) {
        SpriteMgr_Add(g_SpriteMgr, 0, 0, p, 0);
    }
}

// 0x0209881c
TouchFx0209881c *TouchFx_ParticlesInit(TouchFx0209881c *self) {
    FxOamSprite *p = self->sprites;
    do {
        p->unk8 = 0;
        p->unkC = 0;
        p->unkD = 0;
        p->unkE = 1;
        p++;
    } while (p < self->sprites + 127);
    const char *path = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b6a8, 0);
    file.Read(0xbe, self->data);
    return self;
}

// 0x020988d4
TouchFx0209881c *TouchFx_ParticlesDestroy(TouchFx0209881c *self) {
    return self;
}

// 0x020988d8
void TouchFx_ParticlesClear(TouchFx0209881c *self) {
    MIi_CpuClear16(0, self->states, sizeof(self->states));
}

// 0x020988f4
void TouchFx_ParticlesUpdate(TouchFx0209881c *self) {
    FxOamSprite *spr = self->sprites;
    FxMotion *m = self->motion;
    s16 *state = self->states;
    s16 i;
    for (i = 0; i < 124; i++, m++, spr++, state++) {
        if (*state == 1) {
            if (self->timers[i] != 0) {
                self->timers[i]--;
            }
            if (self->timers[i] == 0) {
                m->y += FxSM_Widen(m->sin) & 0xfff;
                m->vy += FxSM_Widen(m->accel);
                m->y += m->vy;
                if (FxSM_ToInt(m->y) > 200) {
                    *state = 0;
                }
            }
            spr->x = FxSM_ToInt(m->x) << 8;
            spr->y = FxSM_ToInt(m->y) << 8;
            SpriteMgr_Add(g_SpriteMgr, 0, 0, spr, 1);
        }
    }
}

// 0x02098a00
/* Spawn: `long i` (no typcon temp for the index, regalloc.md [DR3]); x/y set through an inline taking the FxSM_Make32 result first. */
void TouchFx_ParticlesSpawn(TouchFx0209881c *self, int x, int y, int type) {
    long i;
    for (i = 0; i < 124; i++) {
        if (self->states[i] == 0) {
            self->motion[i].x = FxSM_Make32(x, 0);
            self->motion[i].y = FxSM_Make32(y, 0);
            self->motion[i].vy = FxSM_Make32(0, 15);
            self->motion[i].cos = FX_SinCosTable_[((u16)Rand_UpTo(0x10000) >> 4) * 2 + 1];
            self->motion[i].sin = FX_SinCosTable_[((u16)Rand_UpTo(0x10000) >> 4) * 2];
            self->motion[i].accel = FxSM_Make16(0, 30);
            SetX8(&self->sprites[(u32)i], FxSM_Make32(x, 0));
            SetY8(&self->sprites[(u32)i], FxSM_Make32(y, 0));
            self->sprites[(u32)i].unkC = 1;
            if (type == 1) {
                SetOam(&self->sprites[(u32)i], 0xf8, 0x41f8, 0x624c);
            }
            if (type == 2) {
                SetOam(&self->sprites[(u32)i], 0xf8, 0x41f8, 0x6250);
            }
            if (type == 3) {
                SetOam(&self->sprites[(u32)i], 0xf8, 0x81f8, 0x6312);
            }
            self->states[i] = 1;
            self->timers[i] = 10;
            return;
        }
    }
}

// 0x02098bcc
TouchFx02098bcc *TouchFx_RisingInit(TouchFx02098bcc *self) {
    FxOamSprite *p = self->sprites;
    do {
        p->unk8 = 0;
        p->unkC = 0;
        p->unkD = 0;
        p->unkE = 1;
        p++;
    } while (p < self->sprites + 127);
    const char *path = s_TouchAnimalPathByLang[g_FileLanguage];
    FileObj file;
    file.Open(path);
    FileObj_Seek(&file, 0x18b6a8, 0);
    file.Read(0xbe, self->data);
    return self;
}

// 0x02098c84
TouchFx02098bcc *TouchFx_RisingDestroy(TouchFx02098bcc *self) {
    return self;
}

// 0x02098c88
void TouchFx_RisingClear(TouchFx02098bcc *self) {
    MIi_CpuClear16(0, self->states, sizeof(self->states));
}

// 0x02098ca4
void TouchFx_RisingUpdate(TouchFx02098bcc *self) {
    FxOamSprite *spr = self->sprites;
    s16 *state = self->states;
    s16 *phase = self->phase;
    s16 i;
    for (i = 0; i < 124; i++, spr++, state++, phase++) {
        if (*state == 1) {
            spr->y -= 0x80;
            *phase += 1;
            *phase += 1;
            *phase &= 0xff;
            s16 w = s_WaveTable[*phase];
            if ((w & 0x8000) == 0x8000) {
                spr->x += self->dx[i];
                self->dx[i] = ((w & 0xff) ^ 0xff) * 32;
                spr->x -= self->dx[i];
            } else {
                spr->x -= self->dx[i];
                self->dx[i] = (w & 0xff) * 32;
                spr->x += self->dx[i];
            }
            if ((spr->y >> 8) < -16) {
                *state = 0;
            }
            SpriteMgr_Add(g_SpriteMgr, 0, 0, spr, 1);
        }
    }
}

// 0x02098dd4
void TouchFx_RisingSpawn(TouchFx02098bcc *self, s32 x, s32 y, int type) {
    int i;
    for (i = 0; i < 124; i++) {
        if (self->states[i] == 0) {
            /* (u32): the slot offset is shared by all the sprite stores (as in the ROM) */
            if (type == 1) {
                SetOam(&self->sprites[(u32)i], 0xf8, 0x41f8, 0xb21e);
            } else {
                SetOam(&self->sprites[(u32)i], 0xf8, 0x41f8, 0x725a);
            }
            self->sprites[(u32)i].x = x;
            self->sprites[(u32)i].y = y;
            self->sprites[(u32)i].unkC = 0;
            self->sprites[(u32)i].unkE = 1;
            self->phase[i] = 0;
            self->dx[i] = 0;
            self->states[i] = 1;
            return;
        }
    }
}

/* The Game Pak watcher (game/CartWatch.h). */
// 0x02098e90
CartWatch *CartWatch_Init(CartWatch *self) {
    self->vtable = vtbl_CartWatch;
    new (&self->stateVtable) CartStateWaitInsert;
    return self;
}

// 0x02098eb0
CartWatch *CartWatch_Dtor(CartWatch *self) {
    self->vtable = vtbl_CartWatch;
    self->State()->~CartState();
    return self;
}

// 0x02098edc
CartWatch *CartWatch_DeletingDtor(CartWatch *self) {
    self->vtable = vtbl_CartWatch;
    self->State()->~CartState();
    _ZdlPv(self);
    return self;
}

/* CartState base: D1. */
// 0x02098f10
CartStateObj *CartStateBase_Dtor(CartStateObj *self) {
    return self;
}

// 0x02098f14
void CartWatch_Update(CartWatch *self) {
    self->State()->Update(self);
}

/* Changes to "wait for a cartridge". */
// 0x02098f30
void CartWatch_SetWaitInsert(CartWatch *self) {
    self->State()->~CartState();
    new (&self->stateVtable) CartStateWaitInsert;
}

/* Changes to "inserted". */
// 0x02098f5c
void CartWatch_SetInserted(CartWatch *self) {
    self->State()->~CartState();
    new (&self->stateVtable) CartStateInserted;
}

/* Changes to "wait for removal". */
// 0x02098f88
void CartWatch_SetWaitRemove(CartWatch *self) {
    self->State()->~CartState();
    new (&self->stateVtable) CartStateWaitRemove;
}

/* "Wait for a cartridge": Update. */
// 0x02098fb4
void CartWaitInsert_Update(CartStateObj *self, CartWatch *owner) {
    if (CTRDG_IsExisting()) {
        CartWatch_SetInserted(owner);
    }
}

/* "Inserted": Update. */
// 0x02098fd4
void CartInserted_Update(CartStateObj *self, CartWatch *owner) {
    GameVar_Set(100, 0);
    CartWatch_SetWaitRemove(owner);
}

/* "Wait for removal": Update. */
// 0x02098ff4
void CartWaitRemove_Update(CartStateObj *self, CartWatch *owner) {
    if (CTRDG_IsPulledOut()) {
        CartWatch_SetWaitInsert(owner);
    }
}

/* "Wait for removal": D0. */
// 0x02099014
CartStateObj *CartWaitRemove_DeletingDtor(CartStateObj *self) {
    _ZdlPv(self);
    return self;
}

/* "Wait for removal": D1. */
// 0x02099028
CartStateObj *CartWaitRemove_Dtor(CartStateObj *self) {
    return self;
}

/* "Inserted": D0. */
// 0x0209902c
CartStateObj *CartInserted_DeletingDtor(CartStateObj *self) {
    _ZdlPv(self);
    return self;
}

/* "Inserted": D1. */
// 0x02099040
CartStateObj *CartInserted_Dtor(CartStateObj *self) {
    return self;
}

/* "Wait for a cartridge": D0. */
// 0x02099044
CartStateObj *CartWaitInsert_DeletingDtor(CartStateObj *self) {
    _ZdlPv(self);
    return self;
}

/* "Wait for a cartridge": D1. */
// 0x02099058
CartStateObj *CartWaitInsert_Dtor(CartStateObj *self) {
    return self;
}

/* CartState base: D0. */
// 0x0209905c
CartStateObj *CartStateBase_DeletingDtor(CartStateObj *self) {
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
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
void CartWatch_Dtor(void);
void CartWatch_DeletingDtor(void);
void CartWaitRemove_Dtor(void);
void CartWaitRemove_DeletingDtor(void);
void CartWaitRemove_Update(void);
void CartInserted_Dtor(void);
void CartInserted_DeletingDtor(void);
void CartInserted_Update(void);
void CartWaitInsert_Dtor(void);
void CartWaitInsert_DeletingDtor(void);
void CartWaitInsert_Update(void);
void CartStateBase_Dtor(void);
void CartStateBase_DeletingDtor(void);
void Vt02174868_Dtor(void);
void Vt02174868_DeletingDtor(void);
extern char data_02188b7c[];
#pragma explicit_zero_data on
void *data_02188aac[] = {
    (void *)0xffff0000, NULL, (void *)data_02188b7c,
    (void *)0xff, NULL, NULL,
    (void *)HeapArrayU8_Dtor, (void *)HeapArrayU8_DeletingDtor, (void *)HeapArrayU8_Begin,
    (void *)HeapArrayU8_BeginConst, (void *)HeapArrayU8_End, (void *)HeapArrayU8_EndConst,
    (void *)HeapArrayU8_Size, (void *)HeapArrayU8_At, (void *)HeapArrayU8_AtConst,
    (void *)HeapArrayU8_Offset, NULL, NULL,
};
void *vtbl_CartWatch[] = {
    (void *)CartWatch_Dtor, (void *)CartWatch_DeletingDtor, NULL,
    NULL,
};
void *vtbl_CartWaitRemove[] = {
    (void *)CartWaitRemove_Dtor, (void *)CartWaitRemove_DeletingDtor, (void *)CartWaitRemove_Update,
    NULL, NULL,
};
void *vtbl_CartInserted[] = {
    (void *)CartInserted_Dtor, (void *)CartInserted_DeletingDtor, (void *)CartInserted_Update,
    NULL, NULL,
};
void *vtbl_CartWaitInsert[] = {
    (void *)CartWaitInsert_Dtor, (void *)CartWaitInsert_DeletingDtor, (void *)CartWaitInsert_Update,
    NULL, NULL, (void *)CartStateBase_Dtor,
    (void *)CartStateBase_DeletingDtor, NULL, NULL,
    NULL, (void *)Vt02174868_Dtor, (void *)Vt02174868_DeletingDtor,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL, NULL,
};
char data_02188b7c[] = "GBA\x96q\x8f\xea\x95\xa8\x8c\xea\x82\xccSRAM\x83" "C\x83\x81\x81[\x83W 00000";
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
