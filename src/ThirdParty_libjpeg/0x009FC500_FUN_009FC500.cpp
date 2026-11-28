// libjpeg jcmarker.c: emit_sof (SOFn marker: image size check, then the
// component table).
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

struct jpeg_component_info
{
    int component_id;
    int component_index;
    int h_samp_factor;
    int v_samp_factor;
    int quant_tbl_no;
    char pad14[0x40];
};

struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad4[0x14];
    jpeg_destination_mgr *dest;
    int image_width;
    int image_height;
    char pad24[0x14];
    int data_precision;
    int num_components;
    int pad40;
    jpeg_component_info *comp_info;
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

static void emit_2bytes_Helper(jpeg_compress_struct *cinfo, int value)
{
    emit_byte(cinfo, (value >> 8) & 0xFF);
    emit_byte(cinfo, value & 0xFF);
}

// FUNCTION: 0x009FC500
static void emit_sof(jpeg_compress_struct *cinfo, int code)
{
    emit_marker_Helper(cinfo, code);
    emit_2bytes_Helper(cinfo, cinfo->num_components * 3 + 2 + 5 + 1);
    if (cinfo->image_height > 65535L || cinfo->image_width > 65535L)
    {
        cinfo->err->msg_code = 41;
        cinfo->err->msg_parm = 65535;
        (*cinfo->err->error_exit)(cinfo);
    }
    emit_byte(cinfo, cinfo->data_precision);
    emit_2bytes_Helper(cinfo, (int)cinfo->image_height);
    emit_2bytes_Helper(cinfo, (int)cinfo->image_width);
    emit_byte(cinfo, cinfo->num_components);
    jpeg_component_info *compptr = cinfo->comp_info;
    for (int ci = 0; ci < cinfo->num_components; ci++, compptr++)
    {
        emit_byte(cinfo, compptr->component_id);
        emit_byte(cinfo, (compptr->h_samp_factor << 4) + compptr->v_samp_factor);
        emit_byte(cinfo, compptr->quant_tbl_no);
    }
}

void write_frame_header(jpeg_compress_struct *cinfo)
{
    emit_sof(cinfo, 0xC0);
}
