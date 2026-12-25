#ifndef GAME_UNK020015DC_H
#define GAME_UNK020015DC_H

#include "types.h"

/*
 * Sub-screen OBJ graphic chosen by an id (PictureIcon_Load dispatches on id ranges to loaders that
 * copy cell data into `cells` and character/palette data to sub OBJ VRAM 0x06600000).
 * Vtable _ZTV11PictureIcon (+8 = {D1 _ZN11PictureIconD1Ev, D0 _ZN11PictureIconD0Ev}, src/unk/unk_02001fcc.cpp); constructor PictureIcon_Construct.
 */
struct PictureIcon {
    void *vtable;       /* 0x000 */
    u16 cells[0x400];   /* 0x004: cell bank data (header, then OAM attribute triples) */
    u16 unk804;         /* 0x804 */
    u16 unk806;         /* 0x806 */
    int unk808;         /* 0x808 */
    int unk80c;         /* 0x80C */
};

#endif
