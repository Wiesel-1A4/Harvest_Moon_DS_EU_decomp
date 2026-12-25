/* List menu: one farm animal (AnimalRecordMenu) - commands. */

#include "game/ListMenu.h"
#include "game/data_table.h"

/* (slot, text id) of a command. */
struct ListCmdDef {
    int slot;
    int textId;
};

extern "C" {

extern const ListCmdDef s_AnimalRecordCommands[];  /* per animal kind - 1 */

// 0x02038298
void AnimalRecordMenu_InitCommands(AnimalRecordMenu *self) {
    ListMenuBase_LoadCommandCells(self, 9);
    ListMenuBase_AddCommand(self, 4, 5);
    ListMenuBase_AddCommand(self, s_AnimalRecordCommands[self->kind - 1].slot, s_AnimalRecordCommands[self->kind - 1].textId);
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
/* Per animal kind - 1: the command {slot, text id} added to the record menu. */
extern const ListCmdDef s_AnimalRecordCommands[] = {
    { 2, 0x0F },
    { 3, 0x10 },
    { 0, 0x0D },
    { 1, 0x0E },
};
extern const MenuTemplates s_MenuTemplates_0214b2d4 = { { { 0, 4 }, { 0, 3 }, { 0, 2 } }, { { 5 }, { 4 }, { 3 }, { 6 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
