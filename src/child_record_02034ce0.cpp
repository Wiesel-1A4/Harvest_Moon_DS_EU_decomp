/* List menu: child status (ChildRecordMenu) - stage text and destructors; range check. */

#include "game/ListMenu.h"
#include "game/data_table.h"

extern "C" {

extern const int s_ChildStageTextIds[][3];  /* text id per [Child_GetVariant()][Child_GetStage()] */
u16 Child_GetVariant(void);
int Child_GetStage(void);
void _ZdlPv(void *p);

/* Text id of the child's current stage. */
// 0x02034ce0
int Child_GetStageTextId(void) {
    return s_ChildStageTextIds[Child_GetVariant()][Child_GetStage()];
}

// 0x02034d08
ChildRecordMenu *ChildRecordMenu_Dtor(ChildRecordMenu *self) {
    ListMenuBase_DtorBody(self);
    return self;
}

// 0x02034d1c
ChildRecordMenu *ChildRecordMenu_DeletingDtor(ChildRecordMenu *self) {
    ListMenuBase_DtorBody(self);
    _ZdlPv(self);
    return self;
}

/* lo <= v <= hi */
// 0x02034d38
BOOL InRange_IntE(const int &v, const int &lo, const int &hi) {
    BOOL res = FALSE;
    if (lo <= v && v <= hi) {
        res = TRUE;
    }
    return res;
}

}  // extern "C"

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
/* Text id, indexed [Child_GetVariant()][Child_GetStage()]. */
extern const int s_ChildStageTextIds[][3] = {
    { 58, 63, 68 },
    { 59, 64, 69 },
    { 60, 65, 70 },
    { 61, 66, 71 },
    { 62, 67, 72 },
};
extern const MenuTemplates s_MenuTemplates_0214ac0c = { { { 0, 3 }, { 0, 2 }, { 0, 4 } }, { { 6 }, { 5 }, { 4 }, { 3 }, { 2 } } };
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
