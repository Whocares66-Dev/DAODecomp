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
// From src/ThirdParty_libjpeg/0x009FC4D0_FUN_009FC4D0.cpp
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

// Writes the Adobe APP14 marker: "Adobe", version 100, transform flag from the
// color space (libjpeg jcmarker.c write_adobe_marker).
// From src/ThirdParty_libjpeg/0x009FC720_FUN_009FC720.cpp
// FUNCTION: 0x009FC720
static void write_adobe_marker(jpeg_compress_struct *cinfo)
{
    emit_marker_Helper(cinfo, 0xEE);
    emit_2bytes_Helper(cinfo, 0xE);
    emit_byte(cinfo, 0x41);
    emit_byte(cinfo, 0x64);
    emit_byte(cinfo, 0x6F);
    emit_byte(cinfo, 0x62);
    emit_byte(cinfo, 0x65);
    emit_2bytes_Helper(cinfo, 100);
    emit_2bytes_Helper(cinfo, 0);
    emit_2bytes_Helper(cinfo, 0);
    // jpeg_color_space at +0x40 (not in the sibling's layout): 3 = YCbCr, 5 =
    // YCCK.
    int colorSpace = *(int *)((char *)cinfo + 0x40);
    switch (colorSpace)
    {
    case 3:
        emit_byte(cinfo, 1);
        return;
    case 5:
        emit_byte(cinfo, 2);
        return;
    default:
        emit_byte(cinfo, 0);
        return;
    }
}

// Caller placeholder so the static gets its register convention.
void write_adobe_marker_caller_placeholder(jpeg_compress_struct *cinfo)
{
    write_adobe_marker(cinfo);
}

// Writes a marker and its length field, reporting a length over 65533 (libjpeg
// jcmarker.c write_marker_header).
// From src/ThirdParty_libjpeg/0x009FC7B0_FUN_009FC7B0.cpp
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
