// best attempt, score 0 (matched) but refused on landing:
// src/ThirdParty_libjpeg/0x009FC7B0_FUN_009FC7B0.cpp defines its own
// jpeg_error_mgr, jpeg_destination_mgr, jpeg_compress_struct libjpeg
// jcmarker.c: write_marker_header.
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

// Writes a marker and its length field, reporting a length over 65533 (libjpeg
// jcmarker.c write_marker_header).
// FUNCTION: 0x009FC7B0
void write_marker_header(jpeg_compress_struct *cinfo, int marker, unsigned int datalen)
{
    if (datalen > 65533)
    {
        cinfo->err->msg_code = 11;
        (*cinfo->err->error_exit)(cinfo);
    }
    emit_marker_Helper(cinfo, marker);
    emit_2bytes_Helper(cinfo, (int)(datalen + 2));
}
