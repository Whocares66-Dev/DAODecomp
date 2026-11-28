// libjpeg 6b jcmarker.c: emit_2bytes (a 16-bit value, high byte first).
// emit_byte is the unit's own static function; its body comes before
// emit_2bytes so VC8 gives its calls the exe's register convention.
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
    char pad1C[0x120];
    unsigned int restart_interval;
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

static void emit_marker_Helper(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

// FUNCTION: 0x009FC2B0
static void emit_2bytes(jpeg_compress_struct *cinfo, int value)
{
    emit_byte(cinfo, (value >> 8) & 0xFF);
    emit_byte(cinfo, value & 0xFF);
}

void emit_dri_Helper(jpeg_compress_struct *cinfo)
{
    emit_marker_Helper(cinfo, 0xDD);
    emit_2bytes(cinfo, 4);
    emit_2bytes(cinfo, cinfo->restart_interval);
}
