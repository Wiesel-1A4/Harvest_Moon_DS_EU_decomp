
#include "types.h"

/* Object filled by IconOam_Load (only the three halfwords at 0x12 are known). */
struct IconOamObj {
    u8 unk0[0x12];
    u16 values[3];  /* 0x12 */
};

extern "C" {

extern const u16 s_IconOam_Load_0[];  /* three halfwords per index */

// 0x021271a8
void IconOam_Load(int index, IconOamObj *obj) {
    const u16 *t = s_IconOam_Load_0 + index * 3;
    u16 c = t[2];
    u16 b = t[1];
    obj->values[0] = t[0];
    obj->values[1] = b;
    obj->values[2] = c;
}

}  // extern "C"

/* Defined after the function (keeps the source order of the .rodata objects). */
extern "C" const u16 s_IconOam_Load_0[] = {
    0x30f8, 0x41f5, 0x70e3, 0x30f8, 0x41f4, 0x70e5, 0x30f8, 0x41f3, 0x70e7,
    0x30f8, 0x41f5, 0x70e9, 0x30f8, 0x41f4, 0x70eb, 0x30f7, 0x41f3, 0x70ed,
};
/* Unreferenced .rodata words of the original TU. */
static const int s_unk02158960[] = {0x18, 8, 8};
