struct jpeg_error_mgr
{
    void (*error_exit)(struct jpeg_common *cinfo);
    int unk4, unk8, unkC, unk10;
    int msg_code;
};
struct jpeg_common
{
    jpeg_error_mgr *err;
};
struct my_coef_controller
{
    int unk0, unk4;
    int iMCU_row_num;
};
struct jpeg_decompress_struct
{
    jpeg_error_mgr *err;
    char pad[0x144];
    my_coef_controller *coef;
};

void __fastcall start_iMCU_row(jpeg_decompress_struct *cinfo);

// Starts a coefficient-controller pass (libjpeg start_pass_coef).
// From src/ThirdParty_libjpeg/0x009F7B40_FUN_009F7B40.cpp
// FUNCTION: 0x009F7B40
void FUN_009F7B40(jpeg_decompress_struct *cinfo, int pass_mode)
{
    my_coef_controller *coef = cinfo->coef;
    if (pass_mode != 2)
    {
        cinfo->err->msg_code = 4;
        cinfo->err->error_exit((jpeg_common *)cinfo);
    }
    coef->iMCU_row_num = 0;
    start_iMCU_row(cinfo);
}

struct jpeg_compress_struct;
struct jpeg_component_info
{
    int unk0;
    int component_index;
    int unk8;
    int v_samp_factor;
    char pad10[0x24];
    int MCU_width;
    int MCU_height;
    char pad3c[8];
    int last_col_width;
    int last_row_height;
};
typedef short JBLOCK[64];
struct jpeg_memory_mgr
{
    char pad0[0x20];
    JBLOCK **(__cdecl *access_virt_barray)(jpeg_compress_struct *, void *, unsigned, unsigned, int);
};
struct jpeg_entropy_encoder
{
    void *unk0;
    unsigned char(__cdecl *encode_mcu)(jpeg_compress_struct *, JBLOCK **);
};
struct jpeg_c_coef_controller
{
    char pad0[8];
    unsigned iMCU_row_num;
    unsigned MCU_ctr;
    int MCU_vert_offset;
    int MCU_rows_per_iMCU_row;
    void **whole_image;
    JBLOCK *dummy_buffer[10];
};
struct jpeg_compress_struct
{
    char pad0[4];
    jpeg_memory_mgr *mem;
    char pad8[0xd8];
    unsigned total_iMCU_rows;
    int comps_in_scan;
    jpeg_component_info *cur_comp_info[4];
    unsigned MCUs_per_row;
    char padfc[0x4c];
    jpeg_c_coef_controller *coef;
    char pad14c[0x10];
    jpeg_entropy_encoder *entropy;
};
void __fastcall start_iMCU_row(jpeg_compress_struct *);
// Encodes the current iMCU row, padding partial MCU blocks as needed.
// From src/ThirdParty_libjpeg/0x009F7B80_FUN_009F7B80.cpp
// FUNCTION: 0x009F7B80
unsigned char FUN_009F7B80(jpeg_compress_struct *cinfo)
{
    unsigned last_MCU_col = cinfo->MCUs_per_row - 1;
    jpeg_c_coef_controller *coef = cinfo->coef;
    unsigned last_iMCU_row = cinfo->total_iMCU_rows - 1;
    JBLOCK **buffer[4];
    for (int ci = 0; ci < cinfo->comps_in_scan; ci++)
    {
        jpeg_component_info *compptr = cinfo->cur_comp_info[ci];
        buffer[ci] =
            cinfo->mem->access_virt_barray(cinfo, coef->whole_image[compptr->component_index],
                                           coef->iMCU_row_num * compptr->v_samp_factor, compptr->v_samp_factor, 0);
    }
    JBLOCK *MCU_buffer[10];
    for (int yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row; yoffset++)
    {
        for (unsigned MCU_col_num = coef->MCU_ctr; MCU_col_num < cinfo->MCUs_per_row; MCU_col_num++)
        {
            int blkn = 0;
            for (int ci = 0; ci < cinfo->comps_in_scan; ci++)
            {
                jpeg_component_info *compptr = cinfo->cur_comp_info[ci];
                int start_col = compptr->MCU_width * MCU_col_num;
                int blockcnt = MCU_col_num < last_MCU_col ? compptr->MCU_width : compptr->last_col_width;
                for (int yindex = 0; yindex < compptr->MCU_height; yindex++)
                {
                    int xindex;
                    if (coef->iMCU_row_num >= last_iMCU_row && yoffset + yindex >= compptr->last_row_height)
                    {
                        xindex = 0;
                    }
                    else
                    {
                        JBLOCK *buffer_ptr = buffer[ci][yoffset + yindex] + start_col;
                        for (xindex = 0; xindex < blockcnt; xindex++)
                            MCU_buffer[blkn++] = buffer_ptr++;
                    }
                    for (; xindex < compptr->MCU_width; xindex++)
                    {
                        MCU_buffer[blkn] = coef->dummy_buffer[blkn];
                        (*MCU_buffer[blkn])[0] = (*MCU_buffer[blkn - 1])[0];
                        blkn++;
                    }
                }
            }
            if (!cinfo->entropy->encode_mcu(cinfo, MCU_buffer))
            {
                coef->MCU_ctr = MCU_col_num;
                coef->MCU_vert_offset = yoffset;
                return 0;
            }
        }
        coef->MCU_ctr = 0;
    }
    coef->iMCU_row_num++;
    start_iMCU_row(cinfo);
    return 1;
}

struct Component
{
    char pad[12];
    int unkC;
    char pad10[12];
    int unk1C;
    char pad20[0x34];
};
struct State
{
    char pad[8];
    unsigned char **unk8[10];
    int unk30;
    int unk34;
};
struct Context;
struct Converter
{
    void *unk0;
    void(__cdecl *convert)(Context *, unsigned char **, unsigned char ***, int, unsigned);
};
struct Downsampler
{
    void *unk0;
    void(__cdecl *downsample)(Context *, unsigned char ***, int, unsigned char ***, unsigned);
};
struct Context
{
    char pad[0x1c];
    int unk1C;
    char pad20[0x1c];
    int unk3C;
    char pad40[4];
    Component *unk44;
    char pad48[0x94];
    int unkDC;
    char padE0[0x64];
    State *unk144;
    char pad148[8];
    Converter *unk150;
    Downsampler *unk154;
};
void jcopy_sample_rows(unsigned char **, int, unsigned char **, int, int, unsigned);
static void expand_bottom_edge(unsigned char **rows, unsigned width, int current, int target)
{
    for (int i = current; i < target; ++i)
        jcopy_sample_rows(rows, current - 1, rows, i, 1, width);
}
// Processes input rows and pads incomplete output rows.
// From src/ThirdParty_libjpeg/0x00A04B80_FUN_00A04B80.cpp
// FUNCTION: 0x00A04B80
void FUN_00A04B80(Context *c, unsigned char **input, unsigned *inrow, unsigned inend, unsigned char ***output,
                  unsigned *outrow, unsigned outend)
{
    State *s = c->unk144;
    while (*inrow < inend && *outrow < outend)
    {
        unsigned n = c->unkDC - s->unk34;
        unsigned left = inend - *inrow;
        if (n >= left)
            n = left;
        c->unk150->convert(c, input + *inrow, s->unk8, s->unk34, n);
        *inrow += n;
        s->unk34 += n;
        s->unk30 -= n;
        if (s->unk30 == 0 && s->unk34 < c->unkDC)
        {
            for (int i = 0; i < c->unk3C; ++i)
                expand_bottom_edge(s->unk8[i], c->unk1C, s->unk34, c->unkDC);
            s->unk34 = c->unkDC;
        }
        if (s->unk34 == c->unkDC)
        {
            c->unk154->downsample(c, s->unk8, 0, output, *outrow);
            s->unk34 = 0;
            ++*outrow;
        }
        if (s->unk30 == 0 && *outrow < outend)
        {
            Component *comp = c->unk44;
            for (int i = 0; i < c->unk3C; ++i, ++comp)
                expand_bottom_edge(output[i], comp->unk1C * 8, *outrow * comp->unkC, outend * comp->unkC);
            *outrow = outend;
            return;
        }
    }
}
