/* List menu: one farm animal (AnimalRecordMenu) - commands. */

#include "game/ListMenu.h"

/* (slot, text id) of a command. */
struct ListCmdDef {
    int slot;
    int textId;
};

extern "C" {

extern const ListCmdDef s_AnimalRecordMenu_InitCommands_0[];  /* per animal kind - 1 */

// 0x02038298
void AnimalRecordMenu_InitCommands(AnimalRecordMenu *self) {
    ListMenuBase_LoadCommandCells(self, 9);
    ListMenuBase_AddCommand(self, 4, 5);
    ListMenuBase_AddCommand(self, s_AnimalRecordMenu_InitCommands_0[self->kind - 1].slot, s_AnimalRecordMenu_InitCommands_0[self->kind - 1].textId);
    if (self->count >= 2) {
        ListMenuBase_AddCommand(self, 6, 0x11);
        ListMenuBase_AddCommand(self, 5, 0x12);
    }
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
extern const u32 s_AnimalRecordMenu_InitCommands_0[] = {
    0x00000002,
};
extern const u32 data_0214b2b8[] = {
    0x0000000f, 0x00000003, 0x00000010, 0x00000000, 0x0000000d, 0x00000001, 0x0000000e, 0x00000000,
    0x00000004, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
