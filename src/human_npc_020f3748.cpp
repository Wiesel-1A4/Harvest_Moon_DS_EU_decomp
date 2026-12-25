#include "game/human_npc.h"

/*
 * HumanNpc destructors (vtable vtbl_HumanNpc). The base destructor Entity_DtorBase is empty; until
 * the vtable is owned by a source file the destructors are written as plain functions.
 */

/*
 * Unreferenced .data words at the start of the TU, {(int)0xFFFF0000, 1, 0, 2, 4, 0x33}: const-ref
 * temporaries of an unused static function (code dropped by mwcc, globals_data.md [DP]).
 */
static void TuRef(const int &v);
static void Unused() {
    TuRef(4);
    TuRef(2);
    TuRef(0);
    TuRef(1);
    TuRef((int)0xFFFF0000);
    TuRef(0x33);
}

extern "C" {

void _ZdlPv(void *p);
void Entity_DtorBase(Entity *self);

// 0x020f3748
HumanNpc *HumanNpc_Dtor(HumanNpc *self) {  // HumanNpc::~HumanNpc()
    Entity_DtorBase(self);
    return self;
}

// 0x020f375c
HumanNpc *HumanNpc_DeletingDtor(HumanNpc *self) {  // HumanNpc::~HumanNpc() (deleting)
    Entity_DtorBase(self);
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void HumanNpc_Dtor(void);
extern "C" void HumanNpc_DeletingDtor(void);
extern "C" void FarmAnimal_BaseUpdate(void);
extern "C" void FarmAnimal_BaseAnimate(void);
extern "C" void MineCreature_DrawBase(void);
extern "C" void MovingEntity_ShowIcon(void);
extern "C" void MovingEntity_HideIcon(void);
extern "C" void _ZN2vt15PureVirtualBaseD1Ev(void);
extern "C" void _ZN2vt15PureVirtualBaseD0Ev(void);
}
#pragma explicit_zero_data on
static void *s_unk0218c010[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *vtbl_HumanNpc[] = {
    (void *)vtfn::HumanNpc_Dtor, (void *)vtfn::HumanNpc_DeletingDtor, (void *)vtfn::FarmAnimal_BaseUpdate,
    (void *)vtfn::FarmAnimal_BaseAnimate, (void *)vtfn::MineCreature_DrawBase, (void *)vtfn::MovingEntity_ShowIcon,
    (void *)vtfn::MovingEntity_HideIcon,
};
#pragma explicit_zero_data on
static void *s_unk0218c034[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0218c03c[] = {
    (void *)vtfn::_ZN2vt15PureVirtualBaseD1Ev, (void *)vtfn::_ZN2vt15PureVirtualBaseD0Ev, NULL,
    NULL,
};  /* unreferenced copy */
