/* List menu: child status (ChildRecordMenu) - stage text and destructors; range check. */

#include "game/ListMenu.h"

extern "C" {

extern const int s_Child_GetStageTextId_0[][3];  /* text id per child stage (Child_GetVariant) and affection level */
u16 Child_GetVariant(void);
int Child_GetStage(void);
void _ZdlPv(void *p);

/* Text id of the child's current stage. */
// 0x02034ce0
int Child_GetStageTextId(void) {
    return s_Child_GetStageTextId_0[Child_GetVariant()][Child_GetStage()];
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
extern const u32 s_Child_GetStageTextId_0[] = {
    0x0000003a, 0x0000003f, 0x00000044, 0x0000003b, 0x00000040, 0x00000045, 0x0000003c, 0x00000041,
    0x00000046, 0x0000003d, 0x00000042, 0x00000047, 0x0000003e, 0x00000043, 0x00000048, 0x00000000,
    0x00000003, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000006, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000004, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000002, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
