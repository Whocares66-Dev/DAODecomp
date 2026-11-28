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

// From src/ThirdParty_libjpeg/0x009FC2E0_FUN_009FC2E0.cpp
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

struct jpeg_decompress_struct;
struct jpeg_memory_mgr
{
    void *unused[2];
    unsigned char **(__cdecl *alloc_sarray)(jpeg_decompress_struct *, int, unsigned int, unsigned int);
};
struct my_cquantizer
{
    char pad0[0x14];
    int sv_actual;
    unsigned char **colorindex;
    unsigned char is_padded;
    char pad1D[3];
    int Ncolors[4];
};
struct jpeg_decompress_struct
{
    char pad0[4];
    jpeg_memory_mgr *mem;
    char pad8[0x44];
    int dither_mode;
    char pad50[0x14];
    int out_color_components;
    char pad68[0x140];
    my_cquantizer *cquantize;
};

// Index of the largest input value mapped to output value j (jquant1.c).
// Same object file as create_colorindex (0x00A026F0): its body here gives the
// eax/ecx call convention.
static int largest_input_value(jpeg_decompress_struct *cinfo, int ci, int j, int maxj)
{
    return (int)(((long)(2 * j + 1) * 255 + maxj) / (2 * maxj));
}

// Builds the per-component color index tables (jquant1.c).
// From src/ThirdParty_libjpeg/0x00A02880_create_colorindex.cpp
// FUNCTION: 0x00A02880
void create_colorindex(jpeg_decompress_struct *cinfo)
{
    my_cquantizer *cquantize = cinfo->cquantize;
    unsigned char *indexptr;
    int i, j, k, nci, blksize, val, pad;

    if (cinfo->dither_mode == 1)
    {
        pad = 255 * 2;
        cquantize->is_padded = 1;
    }
    else
    {
        pad = 0;
        cquantize->is_padded = 0;
    }

    cquantize->colorindex =
        (*cinfo->mem->alloc_sarray)(cinfo, 1, (unsigned int)(256 + pad), (unsigned int)cinfo->out_color_components);

    blksize = cquantize->sv_actual;

    for (i = 0; i < cinfo->out_color_components; i++)
    {
        nci = cquantize->Ncolors[i];
        blksize = blksize / nci;

        if (pad)
            cquantize->colorindex[i] += 255;

        indexptr = cquantize->colorindex[i];
        val = 0;
        k = largest_input_value(cinfo, i, 0, nci - 1);
        for (j = 0; j <= 255; j++)
        {
            while (j > k)
                k = largest_input_value(cinfo, i, ++val, nci - 1);
            indexptr[j] = (unsigned char)(val * blksize);
        }
        if (pad)
            for (j = 1; j <= 255; j++)
            {
                indexptr[-j] = indexptr[0];
                indexptr[255 + j] = indexptr[255];
            }
    }
}
