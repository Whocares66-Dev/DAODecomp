// libjpeg jcmarker.c: emit_dri (writes the DRI marker with the restart
// interval).
struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_compress_struct *);
    int pad[4];
    int msg_code;
};
struct jpeg_destination_mgr
{
    unsigned char *next_output_byte;
    unsigned int free_in_buffer;
    void (*init_destination)(jpeg_compress_struct *);
    int (*empty_output_buffer)(jpeg_compress_struct *);
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad[0x14];
    jpeg_destination_mgr *dest;
    char pad2[0xa0];
    unsigned int restart_interval;
};

// libjpeg jcmarker.c emit_byte (0x009FC250): stores one byte to the destination
// buffer.
static void emit_byte(jpeg_compress_struct *cinfo, int val)
{
    jpeg_destination_mgr *dest = cinfo->dest;
    *(dest->next_output_byte)++ = (unsigned char)val;
    if (--dest->free_in_buffer == 0)
    {
        if (!(*dest->empty_output_buffer)(cinfo))
        {
            cinfo->err->msg_code = 24;
            (*cinfo->err->error_exit)(cinfo);
        }
    }
}

// libjpeg emit_marker (0x009FC290).
static void emit_marker_Helper(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

// libjpeg emit_2bytes (0x009FC2B0).
static void emit_2bytes_Helper(jpeg_compress_struct *cinfo, int value)
{
    emit_byte(cinfo, (value >> 8) & 0xFF);
    emit_byte(cinfo, value & 0xFF);
}

// Emits a DRI marker: length 4, then the restart interval (libjpeg jcmarker.c
// emit_dri).
// FUNCTION: 0x009FC4D0
static void emit_dri(jpeg_compress_struct *cinfo)
{
    emit_marker_Helper(cinfo, 0xDD);
    emit_2bytes_Helper(cinfo, 4);
    emit_2bytes_Helper(cinfo, cinfo->restart_interval);
}

// Caller placeholder so the static gets its register convention.
void emit_dri_caller_placeholder(jpeg_compress_struct *cinfo)
{
    emit_dri(cinfo);
}
