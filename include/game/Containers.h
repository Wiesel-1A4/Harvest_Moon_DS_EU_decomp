#ifndef GAME_CONTAINERS_H
#define GAME_CONTAINERS_H

#include "types.h"

/*
 * Small polymorphic container templates embedded in GameData (and elsewhere).
 * Names are descriptive guesses; layouts and vtable slot orders are verified against the
 * vtables at 0x02189C08..0x0218A030 and GameData's constructor/destructor (0x020A257C/0x020A2F60).
 *
 * The virtual functions are only declared here: their instances are defined by explicit
 * specialization in the source file that owns them, so that no vtable is emitted (the
 * original vtables are still data_XXXXXXXX objects). mwcc vtable layout: {0, 0, D1, D0, ...};
 * the vptr points at D1.
 */

/* Item stack/slot (4 bytes): id, variant (tool level / size / quality ...), extra byte. */
struct Item {
    s16 id;      /* 0x0 */
    s8 variant;  /* 0x2 */
    s8 unk3;     /* 0x3 */
};

/* Abstract fixed-size array interface; vtable slots after D1/D0 are pure. */
template <class T> class IArray {
public:
    virtual ~IArray();
    virtual T *Begin() = 0;                 /* slot 2 (0x08) */
    virtual const T *Begin() const = 0;     /* slot 3 (0x0C) */
    virtual T *End() = 0;                   /* slot 4 (0x10) */
    virtual const T *End() const = 0;       /* slot 5 (0x14) */
    virtual int Size() const = 0;           /* slot 6 (0x18) */
    virtual T &At(int i) = 0;               /* slot 7 (0x1C) */
    virtual const T &At(int i) const = 0;   /* slot 8 (0x20) */
    virtual int Offset() const = 0;         /* slot 9 (0x24): always 0 */
};

template <class T, int N> class Array : public IArray<T> {
public:
    virtual T *Begin();
    virtual const T *Begin() const;
    virtual T *End();
    virtual const T *End() const;
    virtual int Size() const;
    virtual T &At(int i);
    virtual const T &At(int i) const;
    virtual int Offset() const;

    T m[N];  /* 0x4 */
};

/* Array of Items whose constructor fills every slot with the "empty item" (s_EmptyItem). */
template <int N> class ItemArray : public Array<Item, N> {
};

/* Bit set interface (used through BitRef by code that handles any BitArray<N>). */
class IBitArray {
public:
    virtual ~IBitArray();
    virtual int Offset() const = 0;         /* slot 2 (0x08): always 0 */
    virtual int Count() const = 0;          /* slot 3 (0x0C): N */
    virtual const u32 *Data() const = 0;    /* slot 4 (0x10) */
    virtual u32 *Data() = 0;                /* slot 5 (0x14) */
    virtual int WordCount() const = 0;      /* slot 6 (0x18): (N + 31) / 32 */

    bool Get(u32 i) const { const u32 *d = Data(); u32 w = d[i >> 5]; return (w & (1 << (i & 0x1F))) != 0; }
    void Set(u32 i, bool b) {
        u32 *d = Data();
        u32 w = i >> 5;
        u32 mask = 1 << (i & 0x1F);
        if (b) {
            d[w] |= mask;
        } else {
            d[w] &= ~mask;
        }
    }
    void Clear() {
        int n = WordCount();
        u32 *p = Data();
        for (; n != 0; n--) {
            *p++ = 0;
        }
    }
};

/* Fixed-size bit set of N bits stored in 32-bit words. */
template <int N> class BitArray : public IBitArray {
public:
    virtual int Offset() const;
    virtual int Count() const;
    virtual const u32 *Data() const;
    virtual u32 *Data();
    virtual int WordCount() const;

    u32 m[(N + 31) / 32];  /* 0x4 */
};

extern "C" char vtbl_BitRef[];  /* BitRef vtable */

/*
 * Reference to one bit of a bit set (16 bytes, vtable vtbl_BitRef with only a destructor).
 * Construct with _ZN6BitRefC1EP8BitArrayj(&ref, array, index) (caches the current value);
 * constructor and D1/D0 are written out in src/entity_0209917c.cpp (0x0209D448, 0x0209D3EC,
 * 0x0209D67C).
 */
struct BitRef {
    void *vtable;      /* 0x0 */
    IBitArray *array;  /* 0x4 */
    u32 index;         /* 0x8 */
    bool value;        /* 0xC */

    /*
     * The inline destructor (D1 = _ZN6BitRefD1Ev): writes the (possibly assigned) value back.
     * (A real class with this inline virtual destructor would emit _ZTV6BitRef/_ZN6BitRefD1Ev
     * weak copies, which mwld rejects as "Multiply-defined" next to the strong originals.)
     * Called explicitly at the end of the scope: a real destructor would make mwcc emit an
     * out-of-line copy into every object using it (the original linker dropped those copies).
     */
    void Destroy() {
        vtable = vtbl_BitRef;
        array->Set(index, value);
    }
    BitRef &operator=(bool b) {
        value = b;
        return *this;
    }
    /* Reading through a const member keeps the separate value load seen in Stats_GetFlag. */
    operator bool() const { return value; }
};

#endif
