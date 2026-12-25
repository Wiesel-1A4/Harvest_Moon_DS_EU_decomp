#ifndef GAME_DATA_TABLE_H
#define GAME_DATA_TABLE_H

#include "types.h"

/*
 * Byte tables. mwcc puts every array of char type (also u8 and s8) into a section of its own; inside a
 * struct it stays with the other tables, where the original has it.
 */
template <int N>
struct U8Table {
    u8 v[N];
};
template <int A, int B>
struct U8Table2 {
    u8 v[A][B];
};
template <int A, int B, int C>
struct U8Table3 {
    u8 v[A][B][C];
};
template <int N>
struct S8Table {
    s8 v[N];
};
template <int N>
struct CharTable {
    char v[N];
};

/*
 * Initializer templates of the inline menu functions in a header of the original (windows with 2..4
 * choices, script menus with 2..6 choices). mwcc writes them into every file that includes the header;
 * no code of these files uses them.
 */
struct MenuTemplates {
    struct { u32 text; u32 count; u32 rest[5]; } window[3];
    struct { u32 count; u32 rest[7]; } script[5];
};

#endif
