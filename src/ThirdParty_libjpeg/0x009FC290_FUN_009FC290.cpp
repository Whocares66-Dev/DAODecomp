// libjpeg 6b jcmarker.c: emit_marker (0xFF, then the marker code).
// emit_byte is the unit's own static function; its body comes before
// emit_marker so VC8 gives its calls the exe's register convention.
struct jpeg_compress_struct;

struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_compress_struct *);
    int pad4[4];
    int msg_code;
    int msg_parm;
};

struct jpeg_destination_mgr
{
    unsigned char *next_output_byte;
    unsigned int free_in_buffer;
    void (*init_destination)(jpeg_compress_struct *);
    int (*empty_output_buffer)(jpeg_compress_struct *);
    void (*term_destination)(jpeg_compress_struct *);
};

struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad4[0x14];
    jpeg_destination_mgr *dest;
};

static void emit_byte(jpeg_compress_struct *cinfo, int val)
{
    jpeg_destination_mgr *dest = cinfo->dest;
    *(dest->next_output_byte)++ = (unsigned char)val;
    if (--dest->free_in_buffer == 0)
    {
        if (!(*dest->empty_output_buffer)(cinfo))
        {
            cinfo->err->msg_code = 25;
            (*cinfo->err->error_exit)(cinfo);
        }
    }
}

// FUNCTION: 0x009FC290
static void emit_marker(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

void write_file_trailer(jpeg_compress_struct *cinfo)
{
    emit_marker(cinfo, 0xD9);
}

static void write_tables_only(jpeg_compress_struct *cinfo)
{
    emit_marker(cinfo, 0xD8);
    emit_marker(cinfo, 0xD9);
}
