// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/file_io.c

typedef unsigned int size_t;
typedef unsigned short wchar_t;

enum __file_kinds {
    __closed_file,
    __disk_file,
    __console_file,
    __unavailable_file
};

enum __io_modes {
    __read = 1,
    __write = 2,
    __read_write = 3,
    __append = 4
};

enum __io_states {
    __neutral,
    __writing,
    __reading,
    __rereading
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

typedef int (*__pos_proc)(unsigned long file, unsigned int *position, int mode, void *ref);
typedef int (*__io_proc)(unsigned long handle, unsigned char *buffer, size_t *count, void *ref);
typedef int (*__close_proc)(unsigned long file);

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
    size_t buffer_size;
    unsigned char *buffer_ptr;
    size_t buffer_len;
    unsigned int buffer_alignment;
    size_t saved_buffer_len;
    unsigned int buffer_pos;
    __pos_proc position_proc;
    __io_proc read_proc;
    __io_proc write_proc;
    __close_proc close_proc;
    void *ref_con;
} FILE;

int __flush_all(void);
int __flush_buffer(FILE *file, size_t *length);

// 0x021409b8
int fflush(FILE *file) {
    if (file == 0) {
        return __flush_all();
    }

    if (file->state.error != 0 || file->mode.file_kind == __closed_file) {
        return -1;
    }

    if (file->mode.io_mode == __read) {
        return 0;
    }

    if (file->state.io_state >= __rereading) {
        file->state.io_state = __reading;
    }

    if (file->state.io_state == __reading) {
        file->buffer_len = 0;
    }

    if (file->state.io_state != __writing) {
        file->state.io_state = __neutral;
        return 0;
    }

    if (__flush_buffer(file, 0) != 0) {
        file->state.error = 1;
        file->buffer_len = 0;
        return -1;
    }

    file->state.io_state = __neutral;
    file->position = 0;
    file->buffer_len = 0;
    return 0;
}
