// Candidate for 0x009FDB20: libjpeg jchuff.c flush_bits (emit_bits 0x009FDA60
// and dump_buffer 0x009FDA20 share its file).

struct jpeg_error_mgr
{
    void (*error_exit)(struct jpeg_common_struct *cinfo);
    int unk4, unk8, unkC, unk10;
    int msg_code;
};
struct jpeg_destination_mgr
{
    unsigned char *next_output_byte;
    int free_in_buffer;
    int init_destination;
    unsigned char (*empty_output_buffer)(struct jpeg_common_struct *cinfo);
};
struct jpeg_common_struct
{
    jpeg_error_mgr *err;
    char pad4[0x14];
    jpeg_destination_mgr *dest;
};
struct working_state
{
    int unk0, unk4, unk8;
    char gather_statistics;
    unsigned char *next_output_byte;
    int free_in_buffer;
    int put_buffer;
    int put_bits;
    jpeg_common_struct *cinfo;
};

// libjpeg dump_buffer (0x009FDA20), here only so its partners compile with the
// original's register conventions.
static void dump_buffer(working_state *state)
{
    jpeg_destination_mgr *dest = state->cinfo->dest;
    if (!(*dest->empty_output_buffer)(state->cinfo))
    {
        state->cinfo->err->msg_code = 0x18;
        (*state->cinfo->err->error_exit)(state->cinfo);
    }
    state->next_output_byte = dest->next_output_byte;
    state->free_in_buffer = dest->free_in_buffer;
}

// libjpeg emit_bits (0x009FDA60), here only so flush_bits compiles with the
// original's register convention.
static void emit_bits(working_state *state, unsigned int code, int size)
{
    int put_buffer = code;
    int put_bits = state->put_bits;
    if (size == 0)
    {
        state->cinfo->err->msg_code = 0x28;
        (*state->cinfo->err->error_exit)(state->cinfo);
    }
    if (state->gather_statistics)
        return;
    put_buffer &= (((int)1) << size) - 1;
    put_bits += size;
    put_buffer <<= 24 - put_bits;
    put_buffer |= state->put_buffer;
    while (put_bits >= 8)
    {
        int c = (put_buffer >> 16) & 0xFF;
        *state->next_output_byte++ = (unsigned char)c;
        if (--state->free_in_buffer == 0)
            dump_buffer(state);
        if (c == 0xFF)
        {
            *state->next_output_byte++ = 0;
            if (--state->free_in_buffer == 0)
                dump_buffer(state);
        }
        put_buffer <<= 8;
        put_bits -= 8;
    }
    state->put_buffer = put_buffer;
    state->put_bits = put_bits;
}

// Pads the bit buffer out with 1 bits and empties it (libjpeg flush_bits).
// From src/ThirdParty_libjpeg/0x009FDB20_FUN_009FDB20.cpp
// FUNCTION: 0x009FDB20
static void flush_bits(working_state *state)
{
    emit_bits(state, 0x7F, 7);
    state->put_buffer = 0;
    state->put_bits = 0;
}

// Placeholder for flush_bits's real callers in this object (jcphuff's
// emit_restart 0x009FDC20 and the pass-finishing function; neither is
// decompiled yet): a static function called inside the unit gets the register
// convention. Not annotated: replace by the real callers when they are
// decompiled.
void flush_bits_caller_placeholder(working_state *state)
{
    flush_bits(state);
    *state->next_output_byte++ = 0xFF;
}

struct c_derived_tbl
{
    unsigned int ehufco[256];
    char ehufsi[256];
};
struct phuff_entropy_encoder
{
    int unk0, unk4, unk8;
    char gather_statistics;
    unsigned char *next_output_byte;
    int free_in_buffer;
    int put_buffer;
    int put_bits;
    jpeg_common_struct *cinfo;
    char pad24[0x4c - 0x24];
    c_derived_tbl *derived_tbls[4];
    long *count_ptrs[4];
};

static void dump_buffer(phuff_entropy_encoder *state)
{
    jpeg_destination_mgr *dest = state->cinfo->dest;
    if (!(*dest->empty_output_buffer)(state->cinfo))
    {
        state->cinfo->err->msg_code = 0x18;
        (*state->cinfo->err->error_exit)(state->cinfo);
    }
    state->next_output_byte = dest->next_output_byte;
    state->free_in_buffer = dest->free_in_buffer;
}

static void emit_bits(phuff_entropy_encoder *state, unsigned int code, int size)
{
    int put_buffer = code;
    int put_bits = state->put_bits;
    if (size == 0)
    {
        state->cinfo->err->msg_code = 0x28;
        (*state->cinfo->err->error_exit)(state->cinfo);
    }
    if (state->gather_statistics)
        return;
    put_buffer &= (((int)1) << size) - 1;
    put_bits += size;
    put_buffer <<= 24 - put_bits;
    put_buffer |= state->put_buffer;
    while (put_bits >= 8)
    {
        int c = (put_buffer >> 16) & 0xFF;
        *state->next_output_byte++ = (unsigned char)c;
        if (--state->free_in_buffer == 0)
            dump_buffer(state);
        if (c == 0xFF)
        {
            *state->next_output_byte++ = 0;
            if (--state->free_in_buffer == 0)
                dump_buffer(state);
        }
        put_buffer <<= 8;
        put_bits -= 8;
    }
    state->put_buffer = put_buffer;
    state->put_bits = put_bits;
}

// From src/ThirdParty_libjpeg/0x009FDB40_FUN_009FDB40.cpp
// FUNCTION: 0x009FDB40
static void emit_symbol(phuff_entropy_encoder *entropy, int tbl_no, int symbol)
{
    if (entropy->gather_statistics)
        entropy->count_ptrs[tbl_no][symbol]++;
    else
    {
        c_derived_tbl *tbl = entropy->derived_tbls[tbl_no];
        emit_bits(entropy, tbl->ehufco[symbol], tbl->ehufsi[symbol]);
    }
}

void emit_symbol_caller_placeholder(phuff_entropy_encoder *entropy)
{
    emit_symbol(entropy, 0, 1);
    emit_symbol(entropy, 1, 2);
}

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
// From src/ThirdParty_libjpeg/0x00A033E0_FUN_00A033E0.cpp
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
