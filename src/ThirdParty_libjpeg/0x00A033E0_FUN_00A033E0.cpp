struct jpeg_component_info
{
    char pad0[4];
    int component_index;
    char pad8[0x2c];
    int MCU_width;
    int MCU_height;
    int MCU_blocks;
    int MCU_sample_width;
    int last_col_width;
    int last_row_height;
};
struct jpeg_c_main_controller
{
    char pad0[8];
    unsigned iMCU_row_num;
    unsigned mcu_ctr;
    int MCU_vert_offset;
    int MCU_rows_per_iMCU_row;
    short *MCU_buffer[10];
};
struct jpeg_compress_struct;
struct jpeg_forward_dct
{
    void *pad;
    void(__cdecl *forward_DCT)(jpeg_compress_struct *, jpeg_component_info *, unsigned char **, short *, unsigned,
                               unsigned, unsigned);
};
struct jpeg_entropy_encoder
{
    void *pad;
    char(__cdecl *encode_mcu)(jpeg_compress_struct *, short **);
};
struct jpeg_compress_struct
{
    char pad0[0xe0];
    unsigned total_iMCU_rows;
    int num_components;
    jpeg_component_info *comp_info[4];
    char padf8[0x50];
    jpeg_c_main_controller *main;
    char pad14c[0xc];
    jpeg_forward_dct *fdct;
    jpeg_entropy_encoder *entropy;
};
void __fastcall start_iMCU_row(jpeg_compress_struct *);
void __cdecl jzero_far(void *, unsigned);
// Encodes the current iMCU row, padding incomplete blocks as needed.
// FUNCTION: 0x00A033E0
char FUN_00A033E0(jpeg_compress_struct *cinfo, unsigned char ***input_buf)
{
    unsigned last_iMCU_row = cinfo->total_iMCU_rows - 1;
    jpeg_c_main_controller *coef = cinfo->main;
    unsigned last_MCU_col = *(unsigned *)((char *)cinfo + 0xf8) - 1;
    int yoffset = coef->MCU_vert_offset;
    for (; yoffset < coef->MCU_rows_per_iMCU_row; yoffset++)
    {
        for (unsigned MCU_col_num = coef->mcu_ctr; MCU_col_num <= last_MCU_col; MCU_col_num++)
        {
            int blkn = 0;
            for (int ci = 0; ci < cinfo->num_components; ci++)
            {
                jpeg_component_info *compptr = cinfo->comp_info[ci];
                int blockcnt = MCU_col_num < last_MCU_col ? compptr->MCU_width : compptr->last_col_width;
                int xpos = compptr->MCU_sample_width * MCU_col_num;
                int start_row = yoffset * 8;
                for (int yindex = 0; yindex < compptr->MCU_height; yindex++)
                {
                    if (coef->iMCU_row_num < last_iMCU_row || yindex + yoffset < compptr->last_row_height)
                    {
                        (*cinfo->fdct->forward_DCT)(cinfo, compptr, input_buf[compptr->component_index],
                                                    coef->MCU_buffer[blkn], start_row, xpos, blockcnt);
                        if (blockcnt < compptr->MCU_width)
                        {
                            jzero_far(coef->MCU_buffer[blkn + blockcnt], (compptr->MCU_width - blockcnt) * 128);
                            for (int bi = blockcnt; bi < compptr->MCU_width; bi++)
                                *coef->MCU_buffer[blkn + bi] = *coef->MCU_buffer[blkn + bi - 1];
                        }
                    }
                    else
                    {
                        jzero_far(coef->MCU_buffer[blkn], compptr->MCU_width * 128);
                        for (int bi = 0; bi < compptr->MCU_width; bi++)
                            *coef->MCU_buffer[blkn + bi] = *coef->MCU_buffer[blkn - 1];
                    }
                    start_row += 8;
                    blkn += compptr->MCU_width;
                }
            }
            if (!(*cinfo->entropy->encode_mcu)(cinfo, coef->MCU_buffer))
            {
                coef->mcu_ctr = MCU_col_num;
                coef->MCU_vert_offset = yoffset;
                return 0;
            }
        }
        coef->mcu_ctr = 0;
    }
    coef->iMCU_row_num++;
    start_iMCU_row(cinfo);
    return 1;
}
