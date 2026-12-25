// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/ansi_files.c and libs/c/src/arith.c

typedef unsigned short wchar_t;

enum __file_kinds {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file
};

typedef struct __file_modes {
    unsigned int open_mode : 2;
    unsigned int io_mode : 3;
    unsigned int buffer_mode : 2;
    unsigned int file_kind : 3;
    unsigned int file_orientation : 2;
    unsigned int binary_io : 1;
} __file_modes;

typedef struct __file_state {
    unsigned int io_state : 3;
    unsigned int free_buffer : 1;
    unsigned char eof;
    unsigned char error;
} __file_state;

typedef int (*__pos_proc)(unsigned int file, unsigned int *position, int mode, void *ref);
typedef int (*__io_proc)(unsigned int handle, unsigned char *buffer, int *count, void *ref);
typedef int (*__close_proc)(unsigned int file);

typedef struct _FILE {
    unsigned long handle;
    __file_modes mode;
    __file_state state;
    unsigned char char_buffer;
    unsigned char char_buffer_overflow;
    unsigned char ungetc_buffer[2];
    wchar_t ungetwc_buffer[2];
    unsigned int position;
    unsigned char *buffer;
    unsigned int buffer_size;
    unsigned char *buffer_ptr;
    unsigned int buffer_len;
    unsigned int buffer_alignment;
    unsigned int saved_buffer_len;
    unsigned int buffer_pos;
    __pos_proc position_proc;
    __io_proc read_proc;
    __io_proc write_proc;
    __close_proc close_proc;
    void *ref_con;
} FILE;

extern FILE data_021bf4c8[]; // __files
int fflush(FILE *file);

// 0x0214087c
int __flush_all(void) {
    int result = 0;
    FILE *file = &data_021bf4c8[0];
    int file_index = 1;

    do {
        if (file->mode.file_kind != __closed_file) {
            if (fflush(file) != 0) {
                result = -1;
            }
        }
        if (file_index < 3) {
            file = &data_021bf4c8[file_index++];
        } else {
            file = 0;
        }
    } while (file != 0);

    return result;
}

// 0x021408e4
int abs(int x) {
    return x < 0 ? -x : x;
}

// 0x021408f0
long labs(long x) {
    return x < 0 ? -x : x;
}

/* .data of the TU [DP2]: stdin, stdout, stderr (console files; the buffers are dsd's .bss objects
   data_022c1f50 / data_022c1e50 / data_022c1d50, defined in MSL_Common_signal.c's range). */
extern unsigned char data_022c1f50[];
extern unsigned char data_022c1e50[];
extern unsigned char data_022c1d50[];
int __read_console(unsigned int handle, unsigned char *buffer, int *count, void *ref);
int __write_console(unsigned int handle, unsigned char *buffer, int *count, void *ref);
int __close_console(unsigned int file);

FILE data_021bf4c8[3] = {
    {0, {0, 1, 1, __console_file, 0, 0}, {0, 0, 0, 0}, 0, 0, {0, 0}, {0, 0}, 0,
     data_022c1f50, 0x100, data_022c1f50, 0, 0, 0, 0, 0, __read_console, __write_console, __close_console, 0},
    {1, {0, 2, 1, __console_file, 0, 0}, {0, 0, 0, 0}, 0, 0, {0, 0}, {0, 0}, 0,
     data_022c1e50, 0x100, data_022c1e50, 0, 0, 0, 0, 0, __read_console, __write_console, __close_console, 0},
    {2, {0, 2, 0, __console_file, 0, 0}, {0, 0, 0, 0}, 0, 0, {0, 0}, {0, 0}, 0,
     data_022c1d50, 0x100, data_022c1d50, 0, 0, 0, 0, 0, __read_console, __write_console, __close_console, 0},
};
