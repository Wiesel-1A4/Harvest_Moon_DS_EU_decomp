// mwcc: 2.0/base
// Based on zeldaret/st libs/c/src/buffer_io.c

typedef unsigned int size_t;
typedef unsigned short wchar_t;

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

void __convert_from_newlines(unsigned char *p, size_t *n);
void __prep_buffer(FILE *file);

// 0x021408fc
void __convert_from_newlines(unsigned char *p, size_t *n) {
}

// 0x02140900
void __prep_buffer(FILE *file) {
    file->buffer_ptr = file->buffer;
    file->buffer_len = file->buffer_size;
    file->buffer_len = file->buffer_len - (file->position & file->buffer_alignment);
    file->buffer_pos = file->position;
}

// 0x02140930
int __flush_buffer(FILE *file, size_t *length) {
    size_t bufferLen;
    int writeCode;

    bufferLen = file->buffer_ptr - file->buffer;
    if (bufferLen) {
        file->buffer_len = bufferLen;

        if (file->mode.binary_io == 0) {
            __convert_from_newlines(file->buffer, &file->buffer_len);
        }

        writeCode = file->write_proc(file->handle, file->buffer, &file->buffer_len, file->ref_con);

        if (length) {
            *length = file->buffer_len;
        }

        if (writeCode) {
            return writeCode;
        }

        file->position += file->buffer_len;
    }

    __prep_buffer(file);
    return 0;
}
