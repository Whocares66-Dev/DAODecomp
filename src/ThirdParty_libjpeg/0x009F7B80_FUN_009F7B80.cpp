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
