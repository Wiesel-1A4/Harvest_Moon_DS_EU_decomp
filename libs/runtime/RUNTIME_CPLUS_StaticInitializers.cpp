// CodeWarrior C++ runtime: static initializers and the global destructor chain
// (CPLUS_StaticInitializers / global_destructor_chain), array construction helpers and the
// default terminate/unexpected handlers (NMWException).
// Based on zeldaret/st libs/cpp/src/__register_global_object.c and libs/runtime/include/MWException.h
// __cxa_vec_ctor, __cxa_vec_cleanup and their helpers were compiled with C++ exceptions on (frame
// pointer + landing pads, exception-table data in the original data objects) and stay asm.

typedef void (*StaticInitializer)(void);

typedef struct DestructorChain {
    struct DestructorChain *next;
    void *destructor;
    void *object;
} DestructorChain;

#define DTORCALL_COMPLETE(dtor, objptr) (((void (*)(void *, short))(dtor))((objptr), -1))

namespace std {
typedef void (*terminate_handler)();
void terminate();
}

extern "C" {

extern StaticInitializer ARM9_CTOR_START[];         // .ctor section start (linker script)
extern std::terminate_handler thandler;        // terminate handler (initially dthandler)
extern DestructorChain *data_022c206c;              // __global_destructor_chain
void abort(void);
void __end__catch(void);
void __rethrow(void);
void _ZSt9terminatev(void);

// 0x02147348
void __call_static_initializers(void) {
    StaticInitializer s;
    StaticInitializer *p = ARM9_CTOR_START;

    while (p != 0 && (s = *p) != 0) {
        s();
        p++;
    }
}

// 0x02147374
void __destroy_global_chain(void) {
    DestructorChain *gdc;

    while ((gdc = data_022c206c) != 0) {
        data_022c206c = gdc->next;
        DTORCALL_COMPLETE(gdc->destructor, gdc->object);
    }
}

#pragma exceptions on
typedef void (*ConstructorDestructor)(void *);

// 0x021473b8
void __cxa_vec_ctor_cleanup(char *begin, char *end, unsigned long size, ConstructorDestructor dtor) {
    try {
        while (end > begin) {
            end -= size;
            dtor(end);
        }
    } catch (...) {
        std::terminate();
    }
}

// 0x02147414
void __cxa_vec_ctor(void *array, unsigned long count, unsigned long size, ConstructorDestructor ctor,
                    ConstructorDestructor dtor) {
    if (ctor) {
        if (dtor) {
            char *ptr = (char *)array;
            try {
                for (; count != 0; count--) {
                    ctor(ptr);
                    ptr += size;
                }
            } catch (...) {
                __cxa_vec_ctor_cleanup((char *)array, ptr, size, dtor);
                throw;
            }
        } else {
            for (; count != 0; count--) {
                ctor(array);
                array = (char *)array + size;
            }
        }
    }
}

// 0x021474c4
void __cxa_vec_cleanup(void *array, unsigned long count, unsigned long size, ConstructorDestructor dtor) {
    if (dtor) {
        char *ptr = (char *)array + count * size;
        try {
            for (; count != 0; count--) {
                ptr -= size;
                dtor(ptr);
            }
        } catch (...) {
            std::terminate();
        }
    }
}
#pragma exceptions reset


}  // extern "C"

// 0x02147520
void dthandler() {
    abort();
}

// 0x0214752c
void duhandler() {
    std::terminate();
}

// 0x02147538
void std::terminate() {
    thandler();
}

// 0x02147550
extern "C" void *__register_global_object(void *object, void *destructor, DestructorChain *link) {
    link->next = data_022c206c;
    link->destructor = destructor;
    link->object = object;
    data_022c206c = link;
    return object;
}

// .data: the default handlers (the rest of the range is the padding at the end of the section)
extern "C" {
std::terminate_handler thandler = dthandler;
std::terminate_handler uhandler = duhandler;  // unexpected handler, never called
}
