#ifndef GAME_FARMANIMALK12_H
#define GAME_FARMANIMALK12_H

#include "game/FarmAnimal.h"
#include "game/AnimalRef.h"
#include "game/GameClock.h"

/* Farm animal classes of kinds 1 and 2 (src/unk/unk_020c32bc.cpp); see game/FarmAnimal.h. */

/*
 * Fields shared by kinds 1 and 2 (same layout; constructors FarmAnimal_CowInit / FarmAnimal_SheepInit zero
 * 0x74..0x83 except 0x7A).
 */
class FarmAnimalK12 : public FarmAnimal {
public:
    u8 state;      /* 0x74: state */
    u8 timer;      /* 0x75: timer */
    u8 unk76;      /* 0x76 */
    u8 unk77;      /* 0x77 */
    u8 unk78;      /* 0x78 */
    u8 unk79;      /* 0x79 */
    u8 unk7A;      /* 0x7A */
    u8 unk7B;      /* 0x7B */
    u16 unk7C;     /* 0x7C */
    u16 unk7E;     /* 0x7E */
    u8 unk80;      /* 0x80 */
    u8 unk81;      /* 0x81 */
    u8 unk82;      /* 0x82 */
    u8 unk83;      /* 0x83 */
    u16 unk84;     /* 0x84 */
    u16 unk86;     /* 0x86 */
    u8 unk88;      /* 0x88 */
};

/* Kind 1: vtable vtbl_FarmAnimalCow, constructor FarmAnimal_CowInit. */
class FarmAnimalK1 : public FarmAnimalK12 {
};

/* Kind 2: vtable vtbl_FarmAnimalSheep, constructor FarmAnimal_SheepInit. */
class FarmAnimalK2 : public FarmAnimalK12 {
};

/*
 * AnimalRec::a (record + 0x10, kinds 1 and 2) as a named type: the reset functions write it
 * through a pointer (`AnimalRecK12 *t = (AnimalRecK12 *)&rec->a;`), which keeps mwcc's
 * store-to-load forwarding of the bitfield byte like the ROM (direct `rec->a.x` stores reload it).
 */
struct AnimalRecK12 {
    u8 flag0 : 1;             /* 0x10 bit 0 */
    u8 flag1 : 1;             /* 0x10 bit 1 */
    u8 flag2 : 1;             /* 0x10 bit 2 */
    u8 value : 5;             /* 0x10 bits 3-7 */
    union {
        struct {              /* kind 1 */
            u8 unk0 : 2;      /* 0x11 bits 0-1 */
            u8 flag2 : 1;     /* 0x11 bit 2 */
            u8 unk3 : 5;
        } k1;
        struct {              /* kind 2 */
            u8 mask : 6;      /* 0x11 bits 0-5 */
            u8 unk6 : 2;
        } k2;
    };
    struct {
        u8 lo : 3;
        u8 hi : 3;
        u8 pad : 2;
    } counters[3];            /* 0x12 (kind 2) */
    u8 unk15[3];
};

/* Animation set + sprite priority returned in r0 by FarmAnimal_CowGetAnim (kind 1) / FarmAnimal_SheepGetAnim (kind 2). */
struct FarmAnimalAnim {
    s16 anim;      /* 0x0 */
    s16 prio;      /* 0x2 */
};

#define K12_ASSERT_OFFSET(type, field, off) \
    typedef char __check_##type##_##field[((unsigned long)&((type *)0)->field == (off)) ? 1 : -1]

K12_ASSERT_OFFSET(FarmAnimalK12, state, 0x74);
K12_ASSERT_OFFSET(FarmAnimalK12, unk7C, 0x7C);
K12_ASSERT_OFFSET(FarmAnimalK12, unk84, 0x84);
K12_ASSERT_OFFSET(FarmAnimalK12, unk88, 0x88);

#endif
