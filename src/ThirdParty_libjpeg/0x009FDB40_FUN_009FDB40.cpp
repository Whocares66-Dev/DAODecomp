// libjpeg jcphuff.c emit_symbol: counts the symbol when gathering statistics,
// else emits its Huffman code. emit_bits (0x009FDA60) and dump_buffer
// (0x009FDA20) share the file, so the register convention applies.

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
