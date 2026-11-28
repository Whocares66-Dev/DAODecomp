struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_compress_struct *);
    int pad[4];
    int msg_code;
    int msg_parm;
};
struct jpeg_memory_mgr
{
    void *(*alloc_small)(jpeg_compress_struct *, int, unsigned);
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    jpeg_memory_mgr *mem;
    char pad8[12];
    int global_state;
    char pad18[32];
    int data_precision;
    char pad3c[8];
    void *comp_info;
    char pad48[48];
    unsigned char arith_dc_L[16], arith_dc_U[16], arith_ac_K[16];
    int num_scans, scan_info;
    unsigned char raw_data_in, arith_code, optimize_coding, CCIR601_sampling;
    int smoothing_factor, dct_method, restart_interval, restart_in_rows;
    unsigned char write_JFIF_header, JFIF_major_version, JFIF_minor_version, density_unit;
    short X_density, Y_density;
};
void FUN_009F7100(jpeg_compress_struct *, int, int);
void std_huff_tables();
void FUN_009F7530(jpeg_compress_struct *);
// From src/ThirdParty_libjpeg/0x009F75B0_jpeg_set_defaults.cpp
// FUNCTION: 0x009F75B0
void jpeg_set_defaults(jpeg_compress_struct *cinfo)
{
    if (cinfo->global_state != 100)
    {
        cinfo->err->msg_code = 20;
        cinfo->err->msg_parm = cinfo->global_state;
        (*cinfo->err->error_exit)(cinfo);
    }
    if (!cinfo->comp_info)
        cinfo->comp_info = (*cinfo->mem->alloc_small)(cinfo, 0, 0x348);
    cinfo->data_precision = 8;
    FUN_009F7100(cinfo, 75, 1);
    std_huff_tables();
    for (int i = 0; i < 16; i++)
    {
        cinfo->arith_dc_L[i] = 0;
        cinfo->arith_dc_U[i] = 1;
        cinfo->arith_ac_K[i] = 5;
    }
    cinfo->scan_info = 0;
    cinfo->num_scans = 0;
    cinfo->raw_data_in = 0;
    cinfo->arith_code = 0;
    cinfo->optimize_coding = 0;
    if (cinfo->data_precision > 8)
        cinfo->optimize_coding = 1;
    cinfo->CCIR601_sampling = 0;
    cinfo->smoothing_factor = 0;
    cinfo->dct_method = 0;
    cinfo->restart_interval = 0;
    cinfo->restart_in_rows = 0;
    cinfo->JFIF_major_version = 1;
    cinfo->JFIF_minor_version = 1;
    cinfo->density_unit = 0;
    cinfo->X_density = 1;
    cinfo->Y_density = 1;
    FUN_009F7530(cinfo);
}

struct jpeg_decompress_struct
{
    int pad[32];
    int unk80;
};
void __fastcall start_iMCU_row(jpeg_decompress_struct *);
// Initializes the row counter and starts the first iMCU row.
// From src/ThirdParty_libjpeg/0x009F9970_FUN_009F9970.cpp
// FUNCTION: 0x009F9970
void FUN_009F9970(jpeg_decompress_struct *p)
{
    p->unk80 = 0;
    start_iMCU_row(p);
}

struct Component
{
    int pad0;
    int index;
    int pad8;
    int rows;
    char pad10[0x24];
    int width;
    int height;
};
struct Compressor;
struct Memory
{
    char pad[0x20];
    void *(__cdecl *access)(Compressor *, void *, int, int, int);
};
struct Encoder
{
    int pad;
    char(__cdecl *encode)(Compressor *, void **);
};
struct State
{
    int pad0[2];
    int row;
    unsigned col;
    int y;
    int limit;
    void *blocks[10];
    void *arrays[4];
};
struct Compressor
{
    int pad0;
    Memory *mem;
    char pad8[0xdc];
    int count;
    Component *comps[4];
    unsigned cols;
    char padfc[0x4c];
    State *state;
    char pad14c[0x10];
    Encoder *encoder;
};
void __fastcall start_iMCU_row(Compressor *);
// From src/ThirdParty_libjpeg/0x00A03630_compress_output.cpp
// FUNCTION: 0x00A03630
char __cdecl compress_output(Compressor *c)
{
    State *s = c->state;
    void **buffers[4];
    int i;
    for (i = 0; i < c->count; ++i)
    {
        Component *p = c->comps[i];
        buffers[i] = (void **)c->mem->access(c, s->arrays[p->index], s->row * p->rows, p->rows, 0);
    }
    for (int y = s->y; y < s->limit; ++y)
    {
        for (unsigned x = s->col; x < c->cols; ++x)
        {
            int n = 0;
            for (i = 0; i < c->count; ++i)
            {
                Component *p = c->comps[i];
                int offset = p->width * x;
                for (int j = 0; j < p->height; ++j)
                {
                    char *b = (char *)buffers[i][y + j] + offset * 128;
                    for (int k = 0; k < p->width; ++k)
                    {
                        s->blocks[n++] = b;
                        b += 128;
                    }
                }
            }
            if (!c->encoder->encode(c, s->blocks))
            {
                s->y = y;
                s->col = x;
                return 0;
            }
        }
        s->col = 0;
    }
    ++s->row;
    start_iMCU_row(c);
    return 1;
}
