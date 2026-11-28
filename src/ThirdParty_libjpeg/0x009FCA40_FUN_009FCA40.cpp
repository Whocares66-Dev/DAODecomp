// best attempt, score 0 (matched) but refused on landing:
// src/ThirdParty_libjpeg/0x009FCA40_FUN_009FCA40.cpp defines its own
// jpeg_error_mgr, jpeg_destination_mgr, JQUANT_TBL, JHUFF_TBL,
// jpeg_compress_struct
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

struct JQUANT_TBL
{
    unsigned short quantval[64];
    int sent_table;
};

struct JHUFF_TBL
{
    unsigned char bits[17];
    unsigned char huffval[256];
    int sent_table;
};

struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad4[0x14];
    jpeg_destination_mgr *dest;
    char pad1C[0x48 - 0x1C];
    JQUANT_TBL *quant_tbl_ptrs[4];
    JHUFF_TBL *dc_huff_tbl_ptrs[4];
    JHUFF_TBL *ac_huff_tbl_ptrs[4];
    char pad78[0xB1 - 0x78];
    unsigned char arith_code;
};

extern const int jpeg_natural_order[];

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

static void emit_2bytes_Helper(jpeg_compress_struct *cinfo, int value)
{
    emit_byte(cinfo, (value >> 8) & 0xFF);
    emit_byte(cinfo, value & 0xFF);
}

static void emit_marker_Helper(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

static int emit_dqt_Helper(jpeg_compress_struct *cinfo, int index)
{
    JQUANT_TBL *qtbl = cinfo->quant_tbl_ptrs[index];
    int prec;
    int i;

    if (qtbl == 0)
    {
        cinfo->err->msg_code = 52;
        cinfo->err->msg_parm = index;
        (*cinfo->err->error_exit)(cinfo);
    }
    prec = 0;
    for (i = 0; i < 64; i++)
    {
        if (qtbl->quantval[i] > 255)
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
                emit_byte(cinfo, qval >> 8);
            emit_byte(cinfo, qval & 0xFF);
        }
        qtbl->sent_table = 1;
    }
    return prec;
}

static void emit_dht(jpeg_compress_struct *cinfo, int index, int is_ac)
{
    JHUFF_TBL *htbl;
    int length;
    int i;

    if (is_ac)
    {
        htbl = cinfo->ac_huff_tbl_ptrs[index];
        index += 0x10;
    }
    else
    {
        htbl = cinfo->dc_huff_tbl_ptrs[index];
    }
    if (htbl == 0)
    {
        cinfo->err->msg_code = 40;
        cinfo->err->msg_parm = index;
        (*cinfo->err->error_exit)(cinfo);
    }
    if (!htbl->sent_table)
    {
        emit_marker_Helper(cinfo, 0xC4);
        length = 0;
        for (i = 1; i <= 16; i++)
            length += htbl->bits[i];
        emit_2bytes_Helper(cinfo, length + 2 + 1 + 16);
        emit_byte(cinfo, index);
        for (i = 1; i <= 16; i++)
            emit_byte(cinfo, htbl->bits[i]);
        for (i = 0; i < length; i++)
            emit_byte(cinfo, htbl->huffval[i]);
        htbl->sent_table = 1;
    }
}

// Writes an abbreviated table-only datastream: SOI, quantization and Huffman
// tables, EOI (libjpeg write_tables_only).
// FUNCTION: 0x009FCA40
void FUN_009FCA40(jpeg_compress_struct *cinfo)
{
    int i;

    emit_marker_Helper(cinfo, 0xD8);
    for (i = 0; i < 4; i++)
    {
        if (cinfo->quant_tbl_ptrs[i] != 0)
            emit_dqt_Helper(cinfo, i);
    }
    if (!cinfo->arith_code)
    {
        for (i = 0; i < 4; i++)
        {
            if (cinfo->dc_huff_tbl_ptrs[i] != 0)
                emit_dht(cinfo, i, 0);
            if (cinfo->ac_huff_tbl_ptrs[i] != 0)
                emit_dht(cinfo, i, 1);
        }
    }
    emit_marker_Helper(cinfo, 0xD9);
}
