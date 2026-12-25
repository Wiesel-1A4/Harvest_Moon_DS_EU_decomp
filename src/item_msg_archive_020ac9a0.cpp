#include "game/ItemMsgArchive.h"
#include "game/PlacementNew.h"

/*
 * Vtable shadows of this file (game/VtShadow.h rules) [TH]: the item message archive
 * vt::ItemMsgArchive = an archive (vt::ItemArchive, ctor IndexedArchive_Construct) + the CRTP
 * vt::Singleton<T> at +0x18. mwcc emits the three vtables of the TU's .data (T with its
 * Singleton-in-T part, the vt::HeapArrayU32 copy, vt::Singleton<T>) and the two thunks
 * (a template secondary base gives the D1 thunk first). The code uses the ItemMsgArchive view.
 */
namespace vt {

template <class T> class Singleton {
public:
    inline virtual ~Singleton();
};

/* Instantiated here, before vt::HeapArrayU32: its vtable comes last in the TU's .data. */
class ItemMsgArchive;
typedef char __check_Singleton_size[(sizeof(Singleton<ItemMsgArchive>) == 4) ? 1 : -1];

}  // namespace vt

#include "game/VtShadow.h"

namespace vt {

class Archive {
public:
    inline virtual ~Archive();
    inline virtual BOOL vfunc2();
    inline virtual int vfunc3();
    inline virtual void vfunc4();
    inline virtual int Read(int index, u32 size, void *buf);  /* slot 5 (shared with ScriptArchive) */
    inline virtual void vfunc6();
    inline virtual void vfunc7();
};

class ItemArchive : public Archive {
public:
    inline virtual ~ItemArchive();
    inline virtual void vfunc4();
    inline virtual void vfunc6();
    inline virtual void vfunc7();
    u8 m04[0x14];
};

class ItemMsgArchive : public ItemArchive, public Singleton<ItemMsgArchive> {
public:
    inline virtual ~ItemMsgArchive();
    virtual BOOL vfunc2();  /* key function 0x020ACA48 */
    virtual int vfunc3();
};

}  // namespace vt

extern "C" {

extern void *vtbl_HeapArrayU32[];
extern char _ZTVN2vt14ItemMsgArchiveE[];
extern char _ZTVN2vt9SingletonINS_14ItemMsgArchiveEEE[];
extern ItemMsgArchive *g_ItemMsgArchive;  // Singleton<T>::s_instance
ItemMsgArchive *_ZN2vt14ItemMsgArchiveD0Ev(ItemMsgArchive *self);  // deleting destructor (D0)
void _ZdlPv(void *p);  // operator delete
void _ZdaPv(void *p);  // free
ItemMsgArchive *IndexedArchive_Construct(ItemMsgArchive *self);  // primary base constructor
void **ItemMsgArchive_InitSingleton(void **self);

/* constructor */
// 0x020ac9a0
ItemMsgArchive *ItemMsgArchive_Construct(ItemMsgArchive *self) {
    IndexedArchive_Construct(self);
    ItemMsgArchive_InitSingleton(&self->singletonVtable);
    *(void **)self = _ZTVN2vt14ItemMsgArchiveE + 8;
    self->singletonVtable = _ZTVN2vt14ItemMsgArchiveE + 0x30;
    return self;
}

/* destructor (D1): ~Singleton<T>, then the member's destructor inlined */
// 0x020ac9d4
ItemMsgArchive *_ZN2vt14ItemMsgArchiveD1Ev(ItemMsgArchive *self) {
    g_ItemMsgArchive = 0;
    *(void **)&self->m0c = vtbl_HeapArrayU32;
    if (!self->m0c.vfunc9()) {
        _ZdaPv(self->m0c.buf);
        self->m0c.unk4 = 0;
    }
    return self;
}

/* Singleton<T>::Singleton() */
// 0x020aca28
void **ItemMsgArchive_InitSingleton(void **self) {
    *self = _ZTVN2vt9SingletonINS_14ItemMsgArchiveEEE + 8;
    g_ItemMsgArchive = (ItemMsgArchive *)((u8 *)self - 0x18);
    return self;
}

}  // extern "C"

/* vtable slot 2 (key function: emits the vtables and thunks) */
// 0x020aca48
BOOL vt::ItemMsgArchive::vfunc2() {
    ::ItemMsgArchive *self = (::ItemMsgArchive *)this;
    return self->m0c.vfunc9();
}

/* vtable slot 3 */
// 0x020aca5c
int vt::ItemMsgArchive::vfunc3() {
    ::ItemMsgArchive *self = (::ItemMsgArchive *)this;
    if (self->vfunc2()) {
        return 0;
    }
    return self->m0c.vfunc6() - 1;
}

extern "C" {

/* Singleton<T>::~Singleton() (D1) */
// 0x020aca94
void *_ZN2vt9SingletonINS_14ItemMsgArchiveEED1Ev(void *self) {
    g_ItemMsgArchive = 0;
    return self;
}

/* Singleton<T>::~Singleton() (D0, deleting) */
// 0x020acaa8
void *_ZN2vt9SingletonINS_14ItemMsgArchiveEED0Ev(void *self) {
    g_ItemMsgArchive = 0;
    _ZdlPv(self);
    return self;
}

}  // extern "C"

/*
 * Never called (dead-stripped at link): emits the vtable copies without a key function here
 * [TH]. The this-adjusting thunks (-0x18) of the Singleton-in-T vtable (0x020ACACC D1,
 * 0x020ACADC D0) are compiler-generated at the end of the file.
 */
static void EmitVtables(void *p) {
    new (p) vt::HeapArrayU32;
    new (p) vt::Singleton<vt::ItemMsgArchive>;
}

/*
 * Data of the TU [DP2]: every dsd object in address order, written out by tools/datapass/autoall.py.
 * A namespace view: the code above keeps its own declarations of these names.
 */
namespace dp_def {
extern "C" {
#pragma explicit_zero_data on
u32 g_ItemMsgArchive[1];
#pragma explicit_zero_data reset
}  // extern "C"
}  // namespace dp_def
