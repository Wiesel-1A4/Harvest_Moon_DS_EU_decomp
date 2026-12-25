#ifndef GAME_CARTWATCH_H
#define GAME_CARTWATCH_H

#include "types.h"

/*
 * Game Pak (GBA slot) watcher (8 bytes, src/cartridge_020986f8.cpp), embedded at +0x36B8 of the
 * object built by FieldScene_Construct (destroyed by _ZN2vt10FieldSceneD1Ev / _ZN2vt10FieldSceneD0Ev, updated by
 * _ZN2vt10FieldScene7vfunc08Ev). ctor CartWatch_Init, vtable vtbl_CartWatch = {D1 CartWatch_Dtor, D0 CartWatch_DeletingDtor};
 * CartWatch_Update updates the current state.
 *
 * The state is a polymorphic 4-byte object at +4 (only a vptr) that is replaced in place: the old
 * one is destroyed through its virtual destructor, the new one placement-new'd
 * (CartWatch_SetWaitInsert / CartWatch_SetInserted / CartWatch_SetWaitRemove):
 *  - wait for a cartridge (vtable vtbl_CartWaitInsert = {D1 CartWaitInsert_Dtor, D0 CartWaitInsert_DeletingDtor,
 *    Update CartWaitInsert_Update}): CTRDG_IsExisting() -> inserted;
 *  - inserted (vtable vtbl_CartInserted = {D1 CartInserted_Dtor, D0 CartInserted_DeletingDtor, Update
 *    CartInserted_Update}): sets game variable 100 to 0 -> wait for removal;
 *  - wait for removal (vtable vtbl_CartWaitRemove = {D1 CartWaitRemove_Dtor, D0 CartWaitRemove_DeletingDtor, Update
 *    CartWaitRemove_Update}): CTRDG_IsPulledOut() -> wait for a cartridge.
 * Abstract base: vtable at 0x02188B40 (no symbol) = {D1 CartStateBase_Dtor, D0 CartStateBase_DeletingDtor, 0}.
 */
struct CartWatch;

/* Interface of the state object (virtual calls only, never defined). */
class CartState {
public:
    virtual ~CartState();
    virtual void Update(CartWatch *owner);  /* slot 2 */
};

struct CartWatch {
    void *vtable;       /* 0x0: vtbl_CartWatch */
    void *stateVtable;  /* 0x4: CartState */

    CartState *State() { return (CartState *)&stateVtable; }
};

extern "C" {
CartWatch *CartWatch_Init(CartWatch *self);
CartWatch *CartWatch_Dtor(CartWatch *self);
void CartWatch_Update(CartWatch *self);
}

#endif
