// libjpeg 6b jcmarker.c emit_dqt: writes one DQT marker for a quantization
// table. Local struct copies below are placeholders for the shared libjpeg
// header (none in include/ yet).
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
    char pad1C[0x48 - 0x1C];
    unsigned short *quant_tbl_ptrs[4];
};

struct JQUANT_TBL
{
    unsigned short quantval[64];
    unsigned char sent_table;
};

extern const int jpeg_natural_order[64];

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

// FUNCTION: 0x009FC2E0
static int emit_dqt(jpeg_compress_struct *cinfo, int index)
{
    JQUANT_TBL *qtbl = (JQUANT_TBL *)cinfo->quant_tbl_ptrs[index];
    int prec;
    int i;

    if (qtbl == 0)
    {
        cinfo->err->msg_code = 0x34;
        *(int *)((char *)cinfo->err + 0x18) = index;
        (*cinfo->err->error_exit)(cinfo);
    }

    prec = 0;
    for (i = 0; i < 64; i += 4)
    {
        if (qtbl->quantval[i] > 255)
            prec = 1;
        if (qtbl->quantval[i + 1] > 255)
            prec = 1;
        if (qtbl->quantval[i + 2] > 255)
            prec = 1;
        if (qtbl->quantval[i + 3] > 255)
            prec = 1;
    }

    if (!qtbl->sent_table)
    {
        emit_marker_Helper(cinfo, 0xDB);
        emit_2bytes_Helper(cinfo, prec ? 64 * 2 + 1 + 2 : 64 + 1 + 2);
        emit_byte(cinfo, index + (prec << 4));

        for (i = 0; i < 64; i++)
        {
            unsigned int qval = qtbl->quantval[jpeg_natural_order[i]];
            if (prec)
                emit_byte(cinfo, (int)(qval >> 8));
            emit_byte(cinfo, (int)(qval & 0xFF));
        }

        qtbl->sent_table = 1;
    }
    return prec;
}

// Caller in the same file: gives emit_dqt its register convention (index in
// eax, cinfo in ecx).
void write_tables_only(jpeg_compress_struct *cinfo)
{
    int i;
    for (i = 0; i < 4; i++)
    {
        if (cinfo->quant_tbl_ptrs[i] != 0)
            emit_dqt(cinfo, i);
    }
}
