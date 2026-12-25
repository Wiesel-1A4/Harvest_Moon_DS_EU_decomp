#ifndef GAME_TOUCHRECT_H
#define GAME_TOUCHRECT_H

#include "types.h"

extern "C" {
extern char vtbl_TouchRect[];  /* TouchRect vtable {D1 TouchRect_Dtor (empty), D0 TouchRect_DeletingDtor} */

/* min <= v <= max (u16), in src/map_area_view_02004070.cpp */
BOOL InRange_U16(const u16 *v, const u16 *min, const u16 *max);
}

/*
 * Screen rectangle {x, y, w, h} in pixels with a virtual (empty) destructor, built on the stack
 * for touch hit tests (0xC bytes, vtable vtbl_TouchRect).
 */
struct TouchRect {
    void *vtable;  /* 0x0: vtbl_TouchRect */
    u16 x;         /* 0x4 */
    u16 y;         /* 0x6 */
    u16 w;         /* 0x8 */
    u16 h;         /* 0xA */

    TouchRect(u16 x, u16 y, u16 w, u16 h) : vtable(vtbl_TouchRect), x(x), y(y), w(w), h(h) {}

    /* x <= px < x + w */
    BOOL ContainsX(const u16 &px) {
        u16 right = x + w - 1;
        return InRange_U16(&px, &x, &right);
    }

    /* y <= py < y + h */
    BOOL ContainsY(const u16 &py) {
        u16 bottom = y + h - 1;
        return InRange_U16(&py, &y, &bottom);
    }

    BOOL Contains(const u16 &px, const u16 &py) {
        return ContainsX(px) && ContainsY(py);
    }
};

#endif
