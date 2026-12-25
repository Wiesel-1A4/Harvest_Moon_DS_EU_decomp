#include "game/map.h"

extern "C" {
void Map_Unload(Map *self);
}

/* Destructor: frees the loaded map, then the members (MapAnimList, MapObj68 x2, MapObj1C). */
// 0x020ec5b4
Map::~Map() {
    Map_Unload(this);
}

/*
 * Data of the TU [DP2]: the TU marker and the vt::PureVirtualBase vtable copy come before the
 * compiler-emitted _ZTV3Map (key function ~Map above, end of the default .data section); the
 * ClosingFileB / ClosingFile vtable copies after it go into a second .data section [T2].
 */
#pragma define_section map_tail ".data" ".bss" abs32 RW
namespace dp_def {
extern "C" {
void _ZN2vt15PureVirtualBaseD1Ev(void);
void _ZN2vt15PureVirtualBaseD0Ev(void);
void _ZN2vt12ClosingFileBD1Ev(void);
void _ZN2vt12ClosingFileBD0Ev(void);
void _ZN11ClosingFileD1Ev(void);
void _ZN11ClosingFileD0Ev(void);
#pragma explicit_zero_data on
void *data_0218bf5c[] = {
    (void *)0xffff0000, NULL, NULL,
    NULL, (void *)_ZN2vt15PureVirtualBaseD1Ev, (void *)_ZN2vt15PureVirtualBaseD0Ev,
    NULL, NULL,
};
#pragma section map_tail begin
void *data_0218bf8c[] = {
    NULL, NULL, (void *)_ZN2vt12ClosingFileBD1Ev, (void *)_ZN2vt12ClosingFileBD0Ev,
    NULL, NULL, (void *)_ZN11ClosingFileD1Ev, (void *)_ZN11ClosingFileD0Ev,
};
#pragma section map_tail end
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
