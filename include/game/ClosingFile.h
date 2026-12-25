#ifndef GAME_CLOSINGFILE_H
#define GAME_CLOSINGFILE_H

#include "types.h"

/*
 * A FileObj-derived file that closes itself (D1 0x02005820 / D0 0x020059C4 in
 * background_02005454.cpp: vptr store of the FileObj vtable + FileObj_Close). Declaration-only
 * vtable shadow (game/VtShadow.h rules) [TH]: copies of its vtable live in the data of
 * unk_02018c90 and title_0212cb6c. Included by game/UiSprite.h and game/VtShadow.h at the place
 * the vtable order of their files needs.
 */
class ClosingFile {
public:
    inline virtual ~ClosingFile();
    u8 file[0x48];
};

#endif
