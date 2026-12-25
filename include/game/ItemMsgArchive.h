#ifndef GAME_UNK020AC9A0_H
#define GAME_UNK020AC9A0_H

#include "types.h"

/*
 * A singleton object built by _ZN2vt10TitleScene7vfunc08Ev/TitleScene_UpdateSequence: primary base at +0 (ctor IndexedArchive_Construct,
 * 0x18 bytes, polymorphic member at +0xC), CRTP Singleton<T> base at +0x18 whose ctor/dtor
 * maintain the instance pointer g_ItemMsgArchive. Vtables: _ZTVN2vt14ItemMsgArchiveE (0x0218a150; vptrs
 * +0x8 primary, +0x30 Singleton-in-T) and _ZTVN2vt9SingletonINS_14ItemMsgArchiveEEE (0x0218a1b8), emitted
 * from the vtable shadows in src/item_msg_archive_020ac9a0.cpp [TH]. Constructors/destructors set vptrs by
 * hand (mwcc would emit extra C2/D2 variants the original link dead-stripped).
 */
/*
 * Heap-allocated array of 4-byte elements (vtable vtbl_HeapArrayU32, an IArray-like interface:
 * D1 _ZN2vt12HeapArrayU32D1Ev, D0 _ZN2vt12HeapArrayU32D0Ev, Begin _ZN2vt12HeapArrayU325BeginEv/_ZNK2vt12HeapArrayU325BeginEv, End _ZN2vt12HeapArrayU323EndEv/
 * _ZNK2vt12HeapArrayU323EndEv, Size _ZNK2vt12HeapArrayU324SizeEv, At _ZN2vt12HeapArrayU322AtEi/_ZNK2vt12HeapArrayU322AtEi, IsNull _ZNK2vt12HeapArrayU326OffsetEv).
 */
class HeapArrayU32Member {  // +0xC, vptr vtbl_HeapArrayU32 after destruction
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual int vfunc6();  // +0x18
    virtual void vfunc7();
    virtual void vfunc8();
    virtual BOOL vfunc9();  // +0x24

    u32 unk4;    // +0x10 of the owner: element count
    u32 *buf;    // +0x14 of the owner: elements (new[]), NULL if none
};

class ItemMsgArchive {
public:
    virtual ~ItemMsgArchive();   // slots 0/1: _ZN2vt14ItemMsgArchiveD1Ev (0x020ac9d4), 0x020011fc
    virtual BOOL vfunc2();
    virtual int vfunc3();
    virtual void vfunc4();
    /* slot 5 (0x14): text of entry `index` into buf (at most `size` bytes; Item name 0x020AB0E0) */
    virtual void GetText(int index, int size, char *buf);

    u8 unk4[8];                // 0x04
    HeapArrayU32Member m0c;    // 0x0C
    void *singletonVtable;     // 0x18: Singleton<T> base
};

#endif
