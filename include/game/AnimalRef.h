#ifndef GAME_ANIMALREF_H
#define GAME_ANIMALREF_H

#include "types.h"

struct Item;
struct DayStampObj;

/*
 * Farm animal accessor (entity ids 0x37..0x52): {vptr, entity id} over GameData::animals.
 * AnimalRef_Init(&obj, id) builds {vptr vtbl_AnimalRef, {class vptr, id}} on the stack and the
 * calls go through the inner per-kind vtable. Classes (vtables in the original data, so none is
 * constructed or defined; implementations in src/animal_0209e580.cpp): abstract base
 * vtbl_AnimalData (D1 AnimalData_Dtor), "no animal" vtbl_AnimalNone (kind 0), a common base
 * data_0218971c with the record accessors, data_02189608 (base of kinds 1 and 2: vtbl_AnimalCow,
 * vtbl_AnimalSheep) and data_021892cc (base of kinds 3 and 4: vtbl_AnimalChicken, vtbl_AnimalDuck). All
 * have the same 0x10C-byte vtable. Slots are named by their vtable offset (the destructor takes
 * 0x0/0x4), with the signatures of the per-kind implementations; the comments name the
 * AnimalRec field. Only declared, never defined here: no vtable is emitted.
 */
class AnimalData {
public:
    virtual ~AnimalData();
    virtual int vfunc08();
    virtual int vfunc0C();             /* age class (kinds 3/4: unk0_3 >= 7 ? 0 : 2) */
    virtual int vfunc10();             /* unk0_8 */
    virtual BOOL vfunc14();            /* a.flag2 (kinds 1/2) */
    virtual void vfunc18(BOOL b);
    virtual DayStampObj vfunc1C();     /* birthDay */
    virtual void vfunc20(int year, int season, int day);
    virtual int vfunc24();             /* unk0_21 (0..1000) */
    virtual void vfunc28(int v);
    virtual int vfunc2C();
    virtual int vfunc30();
    virtual int vfunc34();
    virtual int vfunc38();
    virtual BOOL vfunc3C();            /* kinds 3/4: b.flag0, the values at +0x12 are valid */
    virtual BOOL vfunc40();            /* unk6_0 */
    virtual BOOL vfunc44();            /* unk0_31 (Animal_IsFed) */
    virtual int vfunc48();
    virtual int vfunc4C(int i);        /* unk7[i] */
    virtual void vfunc50(int i, int v);
    virtual Item vfunc54(int v);       /* product item: cow milk / sheep wool by v (thresholds; -1 = a fixed item), chicken / duck egg by unk0_21 (v unused) */
    virtual int vfunc58();             /* product variant (unk4_9, Animal_GetProductVariant) */
    virtual int vfunc5C();             /* b.values[0] (-1 unless b.flag0) */
    virtual int vfunc60();             /* b.values[1] */
    virtual int vfunc64();             /* b.values[2] */
    virtual void vfunc68(BOOL b);      /* b.flag0 */
    virtual void vfunc6C(int v);       /* unk4_9 */
    virtual void vfunc70(int v);       /* unk0_8 */
    virtual void vfunc74(BOOL b);      /* sets unk0_31 (Animal_SetFed) */
    virtual void vfunc78(BOOL b);      /* unk6_0 */
    virtual void vfunc7C(int v);       /* kind 1: a.k1.unk0 */
    virtual int vfunc80();             /* unkE */
    virtual void vfunc84(int v);
    virtual BOOL vfunc88();            /* unk6_1 */
    virtual void vfunc8C(BOOL b);
    virtual BOOL vfunc90();
    virtual void vfunc94(BOOL b);
    virtual BOOL vfunc98();
    virtual void vfunc9C(BOOL b);
    virtual BOOL vfuncA0();
    virtual void vfuncA4(BOOL b);
    virtual int vfuncA8();             /* unk0_11 (0..1000) */
    virtual void vfuncAC(int v);
    virtual void vfuncB0();            /* unk0_3++ (up to 31) */
    virtual int vfuncB4();             /* unk4_3 (0..6) */
    virtual void vfuncB8(int v);
    virtual int vfuncBC();             /* unk4_6 (0..4) */
    virtual void vfuncC0(int v);
    virtual int vfuncC4();
    virtual void vfuncC8(int v);
    virtual int vfuncCC();             /* unk4_0 */
    virtual void vfuncD0(int v);
    virtual int vfuncD4();
    virtual BOOL vfuncD8();            /* b.flag2 */
    virtual BOOL vfuncDC();            /* b.flag1 */
    virtual void vfuncE0(BOOL b);      /* b.flag2 */
    virtual void vfuncE4(BOOL b);      /* b.flag1 */
    virtual BOOL vfuncE8();            /* unk0_3 >= 10 */
    virtual void vfuncEC(int a, int b, int c); /* b.values[0..2] */
    virtual int vfuncF0();             /* unk6_2 */
    virtual void vfuncF4(int v);
    virtual void vfuncF8(int map);     /* moves the animal out of `map` (Animal_LeaveMap) */
    virtual int vfuncFC();             /* unkB_0 */
    virtual void vfunc100(BOOL b);
    virtual int vfunc104();            /* unkB_1 (Animal_IsAway) */
    virtual void vfunc108(BOOL b);

    int id;  /* 0x4: entity id 0x37..0x52 */
};

/* Stack object built by AnimalRef_Init: {vptr vtbl_AnimalRef, AnimalData}. */
struct AnimalObj {
    void *vtable;      /* 0x0 */
    void *dataVtable;  /* 0x4 */
    int id;            /* 0x8 */

    AnimalData *Data() { return (AnimalData *)&dataVtable; }
};

extern "C" {
AnimalObj *AnimalRef_Init(AnimalObj *self, int id);
AnimalObj *AnimalRef_Destroy(AnimalObj *self);
int AnimalRef_GetKind(AnimalObj *self);
}

#endif
