#ifndef GAME_FARMANIMALK34_H
#define GAME_FARMANIMALK34_H

#include "game/FarmAnimal.h"
#include "game/AnimalRef.h"
#include "game/GameClock.h"

/* Farm animal classes of kinds 3 and 4 (src/unk/unk_020c32bc.cpp); see game/FarmAnimal.h. */

/*
 * Sprite drawn as a single OAM entry (0x18 bytes, MapSprite head + MapSpriteOam; mode 1 of
 * SpriteMgr_Add). The constructors clear unk8/unkC/unkD and set unkE = 1.
 */
struct FarmAnimalIcon {
    s32 x;             /* 0x00: 24.8 */
    s32 y;             /* 0x04 */
    int unk8;          /* 0x08 */
    u8 unkC;           /* 0x0C */
    u8 unkD;           /* 0x0D */
    u8 unkE;           /* 0x0E: 1 at construction */
    u8 unkF;           /* 0x0F */
    MapSpriteOam oam;  /* 0x10 */
};

/*
 * Fields shared by kinds 3 and 4 (both constructors clear them the same way).
 * Kind 3: vtable vtbl_FarmAnimalChicken (constructor FarmAnimal_ChickenInit, 0x020d11a8..0x020d3948);
 * kind 4: vtable vtbl_FarmAnimalDuck (constructor FarmAnimal_DuckInit, 0x020d3948..0x020d6908).
 */
class FarmAnimalK34 : public FarmAnimal {
public:
    u8 walkStep;      /* 0x74: step counter of a walk (0..0x10) */
    u8 waitFrames;      /* 0x75: frames to wait */
    u8 unk76;      /* 0x76 */
    u8 unk77;      /* 0x77 */
    u8 unk78;      /* 0x78 */
    u8 unk79;      /* 0x79 */
    u8 unk7A;      /* 0x7A */
    u8 unk7B;      /* 0x7B */
    u16 unk7C;     /* 0x7C */
    u16 unk7E;     /* 0x7E: timer of state 1 (FarmAnimal_ChickenUpdate) */
    u8 unk80;      /* 0x80 */
    u8 unk81;      /* 0x81 */
    u8 unk82;      /* 0x82 */
    u8 unk83;      /* 0x83 */
    u16 unk84;     /* 0x84 */
    u16 unk86;     /* 0x86 */
};

/* Kind 3 (vtable vtbl_FarmAnimalChicken). */
class FarmAnimalK3 : public FarmAnimalK34 {
public:
    FarmAnimalIcon icon;  /* 0x88: shown on map b.values[0] while AnimalRec::b.flag0 */
    u8 unkA0[0xCC - 0xA0];
};

/* Kind 4 (vtable vtbl_FarmAnimalDuck). */
class FarmAnimalK4 : public FarmAnimalK34 {
public:
    MapSprite sprite;     /* 0x88: cell-animated, drawn while unk83 is set */
    FarmAnimalIcon icon;  /* 0xB4: shown on map b.values[0] while AnimalRec::b.flag0 */
};

#define K34_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

K34_ASSERT_OFFSET(FarmAnimalK34, walkStep, 0x74);
K34_ASSERT_OFFSET(FarmAnimalK34, unk7C, 0x7C);
K34_ASSERT_OFFSET(FarmAnimalK34, unk84, 0x84);
K34_ASSERT_OFFSET(FarmAnimalK3, icon, 0x88);
K34_ASSERT_OFFSET(FarmAnimalK4, sprite, 0x88);
K34_ASSERT_OFFSET(FarmAnimalK4, icon, 0xB4);
typedef char __check_FarmAnimalIcon_size[(sizeof(FarmAnimalIcon) == 0x18) ? 1 : -1];
typedef char __check_FarmAnimalK3_size[(sizeof(FarmAnimalK3) == 0xCC) ? 1 : -1];
typedef char __check_FarmAnimalK4_size[(sizeof(FarmAnimalK4) == 0xCC) ? 1 : -1];

#endif
