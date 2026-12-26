#include "game/TouchRect.h"
#include "game/data_table.h"

/* Top-left corners of the 21 touch cells (24x24) tested by StorageMenu_RucksackCellAt. */
struct U16Point {
    u16 x;
    u16 y;
};


extern "C" {

extern const U16Point s_StorageRucksackCellPos[];

/* Index (+3) of the 24x24 cell of s_StorageRucksackCellPos that contains (x, y), -1 if none. */
// 0x0201f46c
int StorageMenu_RucksackCellAt(void *self, u16 x, u16 y) {
    for (u32 i = 0; i < 21; i++) {
        if (TouchRect(s_StorageRucksackCellPos[i].x, s_StorageRucksackCellPos[i].y, 0x18, 0x18).Contains(x, y)) {
            return i + 3;
        }
    }
    return -1;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* Top-left corners in pixels; StorageMenu_RucksackCellAt reads the first 21 (the rucksack touch cells). */
extern const U16Point s_StorageRucksackCellPos[] = {
    {  52,  92 },
    {  52, 124 },
    {  52, 156 },
    {  92,  92 },
    {  92, 124 },
    {  92, 156 },
    { 116,  92 },
    { 116, 124 },
    { 116, 156 },
    { 140,  92 },
    { 140, 124 },
    { 140, 156 },
    { 164,  92 },
    { 164, 124 },
    { 164, 156 },
    { 188,  92 },
    { 188, 124 },
    { 188, 156 },
    { 212,  92 },
    { 212, 124 },
    { 212, 156 },
    {  32,  24 },
    {  24,  24 },
    {  92,  92 },
    {  52,  16 },
    {   8,  16 },
    {  16,  96 },
    {  96,  56 },
    {   4,   4 },
};
extern const U8Table<4> s_StoreMenu61_StoreMenu61_3 = { {
    0, 0, 0, 0,
} };
extern const MenuTemplates s_MenuTemplates_02149d10 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
