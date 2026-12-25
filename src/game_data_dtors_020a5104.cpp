#include "game/GameData.h"

/*
 * Out-of-line destructors referenced from vtables 0x02189FC0.. (D1 = complete, D0 = deleting).
 * 0x020A5138/0x020A5160 belong to Singleton<GameData>: they clear the instance pointer.
 */

extern "C" {

extern GameData *g_GameData;
void _ZdlPv(void *p);  // operator delete

// 0x020a5104
void *ArrayItemx162_Dtor(void *self) {
    return self;
}

// 0x020a5108
void *ArrayItemx162_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a511c
void *ArrayItemx54_Dtor(void *self) {
    return self;
}

// 0x020a5120
void *ArrayItemx54_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a5134
void *Vt0218a038_Dtor(void *self) {
    return self;
}

// 0x020a5138
void *GameDataSingleton_Dtor(void *self) {
    g_GameData = 0;
    return self;
}

// 0x020a514c
void *Vt0218a038_DeletingDtor(void *self) {
    _ZdlPv(self);
    return self;
}

// 0x020a5160
void *GameDataSingleton_DeletingDtor(void *self) {
    g_GameData = 0;
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/* Vtables of the TU ({0, 0} header, then the slots), written out. */
namespace vtfn {
extern "C" void ArrayItemx162_Dtor(void);
extern "C" void ArrayItemx162_DeletingDtor(void);
extern "C" void _ZN5ArrayI4ItemLi162EE5BeginEv(void);
extern "C" void _ZNK5ArrayI4ItemLi162EE5BeginEv(void);
extern "C" void _ZN5ArrayI4ItemLi162EE3EndEv(void);
extern "C" void _ZNK5ArrayI4ItemLi162EE3EndEv(void);
extern "C" void _ZNK5ArrayI4ItemLi162EE4SizeEv(void);
extern "C" void ItemArray162_At(void);
extern "C" void _ZNK5ArrayI4ItemLi162EE2AtEi(void);
extern "C" void _ZNK5ArrayI4ItemLi162EE6OffsetEv(void);
extern "C" void GameDataSingleton_Dtor(void);
extern "C" void GameDataSingleton_DeletingDtor(void);
extern "C" void ArrayItemx54_Dtor(void);
extern "C" void ArrayItemx54_DeletingDtor(void);
extern "C" void _ZN5ArrayI4ItemLi54EE5BeginEv(void);
extern "C" void _ZNK5ArrayI4ItemLi54EE5BeginEv(void);
extern "C" void _ZN5ArrayI4ItemLi54EE3EndEv(void);
extern "C" void _ZNK5ArrayI4ItemLi54EE3EndEv(void);
extern "C" void _ZNK5ArrayI4ItemLi54EE4SizeEv(void);
extern "C" void ItemArray54_At(void);
extern "C" void _ZNK5ArrayI4ItemLi54EE2AtEi(void);
extern "C" void _ZNK5ArrayI4ItemLi54EE6OffsetEv(void);
extern "C" void Vt0218a038_Dtor(void);
extern "C" void Vt0218a038_DeletingDtor(void);
}
#pragma explicit_zero_data on
static void *s_unk02189fc0[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_02189fc8[] = {
    (void *)vtfn::ArrayItemx162_Dtor, (void *)vtfn::ArrayItemx162_DeletingDtor, (void *)vtfn::_ZN5ArrayI4ItemLi162EE5BeginEv,
    (void *)vtfn::_ZNK5ArrayI4ItemLi162EE5BeginEv, (void *)vtfn::_ZN5ArrayI4ItemLi162EE3EndEv, (void *)vtfn::_ZNK5ArrayI4ItemLi162EE3EndEv,
    (void *)vtfn::_ZNK5ArrayI4ItemLi162EE4SizeEv, (void *)vtfn::ItemArray162_At, (void *)vtfn::_ZNK5ArrayI4ItemLi162EE2AtEi,
    (void *)vtfn::_ZNK5ArrayI4ItemLi162EE6OffsetEv,
};
#pragma explicit_zero_data on
static void *s_unk02189ff0[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_02189ff8[] = {
    (void *)vtfn::GameDataSingleton_Dtor, (void *)vtfn::GameDataSingleton_DeletingDtor,
};
#pragma explicit_zero_data on
static void *s_unk0218a000[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
extern "C" void *data_0218a008[] = {
    (void *)vtfn::ArrayItemx54_Dtor, (void *)vtfn::ArrayItemx54_DeletingDtor, (void *)vtfn::_ZN5ArrayI4ItemLi54EE5BeginEv,
    (void *)vtfn::_ZNK5ArrayI4ItemLi54EE5BeginEv, (void *)vtfn::_ZN5ArrayI4ItemLi54EE3EndEv, (void *)vtfn::_ZNK5ArrayI4ItemLi54EE3EndEv,
    (void *)vtfn::_ZNK5ArrayI4ItemLi54EE4SizeEv, (void *)vtfn::ItemArray54_At, (void *)vtfn::_ZNK5ArrayI4ItemLi54EE2AtEi,
    (void *)vtfn::_ZNK5ArrayI4ItemLi54EE6OffsetEv,
};
#pragma explicit_zero_data on
static void *s_unk0218a030[] = {NULL, NULL};  /* vtable header */
#pragma explicit_zero_data reset
static void *s_unk0218a038[] = {
    (void *)vtfn::Vt0218a038_Dtor, (void *)vtfn::Vt0218a038_DeletingDtor, NULL,
    NULL, NULL, NULL,
    NULL, NULL, NULL,
    NULL,
};  /* unreferenced copy */
