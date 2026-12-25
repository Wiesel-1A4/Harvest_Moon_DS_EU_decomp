// Game variables: id ranges of the four variable banks.

#include "types.h"

static BOOL IsBetween(const int &v, const int &lo, const int &hi);

/*
 * The unreferenced .data words at the start of the TU (per-TU marker 0xFFFF0000, 0, 1, 0x33;
 * docs/tu_split.md) are const-ref temporaries of an unused static function: mwcc drops its code but
 * keeps the temporaries, emitted ahead of the first function's (docs/idioms/globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(1);
    TuRef(0);
    TuRef((int)0xFFFF0000);
    TuRef(0x33);
}

extern "C" {

// Bank id ranges (inclusive): [0x00,0x67], [0x68,0x95], [0x96,0xBF], [0xC0,0xC3].
// The same ranges again (used for the index within the bank).

}  // extern "C"

static BOOL IsBetween(const int &v, const int &lo, const int &hi);

// 0x020a0db4
int GameVar_GetType(int id) {
    if (IsBetween(id, 0, 0x67)) {
        return 0;
    }
    if (IsBetween(id, 0x68, 0x95)) {
        return 1;
    }
    if (IsBetween(id, 0x96, 0xbf)) {
        return 2;
    }
    if (IsBetween(id, 0xc0, 0xc3)) {
        return 3;
    }
    return -1;
}

// 0x020a0e70
static BOOL IsBetween(const int &v, const int &lo, const int &hi) {
    return lo <= v && v <= hi;
}

// 0x020a0e90
int GameVar_GetIndex(int id) {
    if (IsBetween(id, 0, 0x67)) {
        return id;
    }
    if (IsBetween(id, 0x68, 0x95)) {
        return id - 0x68;
    }
    if (IsBetween(id, 0x96, 0xbf)) {
        return id - 0x96;
    }
    if (IsBetween(id, 0xc0, 0xc3)) {
        return id - 0xC0;
    }
    return -1;
}
