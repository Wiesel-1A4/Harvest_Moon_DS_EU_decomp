#include "game/data_table.h"

/*
 * .rodata of the script commands (ScriptRunner_CallNative in src/scriptvm_021280a0.cpp, struct ScriptRodata
 * there): the menu templates of a header and the initializers of the Item objects the commands 0x7D..0x82 build
 * (the command fills in id and variant).
 */
struct ItemTemplate {
    s16 id;
    s8 variant;
    s8 count;
};
struct ScriptTemplates {
    MenuTemplates menus;
    ItemTemplate items[6];
};

extern const ScriptTemplates s_ScriptRunner_CallNative_0 = {
    { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } },
    { { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 99 }, { 0, 0, 1 } },
};
