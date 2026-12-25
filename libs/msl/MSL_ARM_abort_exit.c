// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/abort_exit_arm_eabi.c
#include "nitro/OS_mutex.h"

extern OSThreadInfo OSi_ThreadInfo;
void exit(int status);
void __exit(int status);
int fflush(void *file);
int raise(int sig);
void __destroy_global_chain(void);
void _ExitProcess(void);

/* .bss of the TU [DP2]. The explicitly zero-initialised variables (`= 0`, as in MSL) are one .bss
   group that mwcc addresses relative to its start (one pool word, dsd data_022c1b20, fields +0..+0xc);
   separate objects (not a struct view) let __exit load __atexit_funcs[i] before storing
   __atexit_curr_func. Definition order permuted so that mwcc emits them in address order:
   __console_exit, __stdio_exit, __atexit_curr_func, __aborting, __atexit_funcs, __cs_id, __cs_ref, __cs. */
static int __atexit_curr_func = 0;
void (*__stdio_exit)(void) = 0;
void (*__console_exit)(void) = 0;
int __aborting = 0;
OSMutex __cs[9];                    // __cs[num_critical_regions]
int __cs_ref[9];                        // __cs_ref[num_critical_regions]
int __cs_id[9];                        // __cs_id[num_critical_regions]
static void (*__atexit_funcs[64])(void);

#define atexit_funcs_access 0

static inline u32 OS_GetThreadId(const OSThread *thread) {
    return thread->id;
}

static inline void __begin_critical_region(int region) {
    OSThread *currentThread;

    if (OS_TryLockMutex(&__cs[region]) == 0) {
        currentThread = OS_GetCurrentThread();
        __cs_id[region] = OS_GetThreadId(currentThread);
        __cs_ref[region] = 1;
    } else {
        currentThread = OS_GetCurrentThread();
        if (OS_GetThreadId(currentThread) == __cs_id[region]) {
            __cs_ref[region]++;
        } else {
            OS_LockMutex(&__cs[region]);
            currentThread = OS_GetCurrentThread();
            __cs_id[region] = OS_GetThreadId(currentThread);
            __cs_ref[region] = 1;
        }
    }
}

static inline void __end_critical_region(int region) {
    if (--__cs_ref[region] == 0) {
        OS_UnlockMutex(&__cs[region]);
    }
}

// 0x021406e4
void abort(void) {
    raise(1);
    __aborting = 1;
    exit(1);
}

// 0x02140708
void exit(int status) {
    if (__aborting == 0) {
        __destroy_global_chain();

        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }

    __exit(status);
}

// 0x02140754
void __exit(int status) {
    __begin_critical_region(atexit_funcs_access);

    while (__atexit_curr_func > 0) {
        __atexit_funcs[--__atexit_curr_func]();
    }

    __end_critical_region(atexit_funcs_access);

    if (__console_exit != 0) {
        __console_exit();
        __console_exit = 0;
    }

    fflush(0);

    _ExitProcess();
}


