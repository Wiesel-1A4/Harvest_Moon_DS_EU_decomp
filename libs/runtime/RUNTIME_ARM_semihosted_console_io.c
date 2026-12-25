// CodeWarrior runtime: console I/O through ARM semihosting (`swi 0x123456`, used by debuggers).
// The sys_* stubs are inline asm in the original library too.

typedef unsigned int size_t;
typedef unsigned long __file_handle;
typedef void (*__idle_proc)(void);

// 0x02145e28
asm void sys_writec(const char *c)
{
    str lr, [sp, #-4]!
    mov r1, r0
    mov r0, #3
    swi 0x123456
    ldr pc, [sp], #4
}

// 0x02145e3c
asm unsigned char sys_readc(void)
{
    str lr, [sp, #-4]!
    mov r1, #0
    mov r0, #7
    swi 0x123456
    ldr pc, [sp], #4
}

// 0x02145e50
asm void sys_exit(void)
{
    mov r1, #0
    mov r0, #0x18
    swi 0x123456
    mov pc, lr
}

// 0x02145e60
int __read_console(__file_handle handle, unsigned char *buffer, size_t *count, __idle_proc idle_proc) {
    size_t i = 0;
    size_t limit = *count;

    while (i < limit) {
        buffer[i] = sys_readc();
        if (buffer[i] == '\r' || buffer[i] == '\n') {
            *count = i + 1;
            break;
        }
        i++;
    }
    return 0;
}

// 0x02145eb0
int __write_console(__file_handle handle, unsigned char *buffer, size_t *count, __idle_proc idle_proc) {
    size_t i = 0;
    size_t limit = *count;

    while (i < limit) {
        sys_writec((const char *)&buffer[i]);
        i++;
    }
    return 0;
}

// 0x02145ee4
int __close_console(__file_handle handle) {
    return 0;
}
