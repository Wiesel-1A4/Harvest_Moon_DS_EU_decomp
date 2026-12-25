#ifndef GAME_CONSOBJ_H
#define GAME_CONSOBJ_H

#include "types.h"

/*
 * OBJ graphics holder (0xC bytes, ctor 0x02025D1C, vtable vtbl_ConsObj, dtor body 0x02025D3C
 * frees `data`): the cell data of an entry loaded into OBJ VRAM by the loaders below
 * (src/cons_bg_020255cc.cpp, src/face_020264f8.cpp). `tileSlot` is the first OBJ VRAM slot
 * (128-byte units) and `tileBlocks` the number of slots used, so the next free slot is
 * tileSlot + tileBlocks. The real class has an inline virtual destructor; the vtable is
 * still original data, so it is written without virtual functions (Destroy()).
 */
struct ConsObj;

extern "C" {

extern char vtbl_ConsObj[];  /* vtable */

void ConsObj_Construct(ConsObj *self);  /* constructor */
void ConsObj_Free(ConsObj *self);  /* frees the cell data */
/* cons_obj entry `index`: cells, palette into OBJ palette slot `palSlot`, tiles at `tileSlot` */
void ConsObj_Load(ConsObj *self, int index, int tileSlot, int palSlot, BOOL mainScreen);
/* farm building `building` (variant) from /console/farm_build.bin (sub screen) */
void ConsObj_LoadFarmBuilding(ConsObj *self, int building, int variant, u16 tileSlot, int palSlot);
/* cons_obj entry `index` (sub screen) with its 16-colour palette number `palEntry` */
void ConsObj_LoadSub(ConsObj *self, int index, int palEntry, u16 tileSlot, int palSlot);
/* cell data of part `part` of a multi-part cons_obj entry */
void ConsObj_LoadPartCells(ConsObj *self, int index, int part, u16 tileSlot);
/* face `face` of entry `index` of /console/face.bin (portraits) */
void ConsObj_LoadFace(ConsObj *self, int index, int face, int tileSlot, int palSlot, BOOL mainScreen);

}  // extern "C"

struct ConsObj {
    void *vtable;    /* 0x0: vtbl_ConsObj */
    void *data;      /* 0x4: cell data */
    u16 tileSlot;    /* 0x8: first OBJ VRAM slot (128 bytes each) */
    u16 tileBlocks;  /* 0xA: number of slots used */

    /* First OBJ VRAM slot after this entry's tiles. */
    u16 NextTileSlot() const { return tileSlot + tileBlocks; }

    /* Inline destructor. */
    void Destroy() {
        vtable = vtbl_ConsObj;
        ConsObj_Free(this);
    }
};

#endif
