typedef unsigned char boolean;
struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_compress_struct *);
    int pad[4];
    int msg_code;
};
struct jpeg_destination_mgr
{
    unsigned char *next_output_byte;
    unsigned int free_in_buffer;
    void (*init_destination)(jpeg_compress_struct *);
    boolean (*empty_output_buffer)(jpeg_compress_struct *);
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad[0x14];
    jpeg_destination_mgr *dest;
};
struct savable_state
{
    long put_buffer;
    int put_bits;
    int last_dc_val[4];
};
struct working_state
{
    unsigned char *next_output_byte;
    unsigned int free_in_buffer;
    savable_state cur;
    jpeg_compress_struct *cinfo;
};

// libjpeg jchuff.c dump_buffer: hands the full output buffer to the destination
// manager.
static boolean dump_buffer(working_state *state)
{
    jpeg_destination_mgr *dest = state->cinfo->dest;
    if (!(*dest->empty_output_buffer)(state->cinfo))
        return 0;
    state->next_output_byte = dest->next_output_byte;
    state->free_in_buffer = dest->free_in_buffer;
    return 1;
}

// libjpeg jchuff.c emit_bits: appends size bits of code to the output.
static boolean emit_bits(working_state *state, unsigned int code, int size)
{
    long put_buffer = (long)code;
    int put_bits = state->cur.put_bits;

    if (size == 0)
    {
        state->cinfo->err->msg_code = 40;
        (*state->cinfo->err->error_exit)(state->cinfo);
    }
    put_buffer &= (((long)1) << size) - 1;
    put_bits += size;
    put_buffer <<= 24 - put_bits;
    put_buffer |= state->cur.put_buffer;

    while (put_bits >= 8)
    {
        int c = (int)((put_buffer >> 16) & 0xFF);
        *state->next_output_byte++ = (unsigned char)c;
        if (--state->free_in_buffer == 0)
            if (!dump_buffer(state))
                return 0;
        if (c == 0xFF)
        {
            *state->next_output_byte++ = 0;
            if (--state->free_in_buffer == 0)
                if (!dump_buffer(state))
                    return 0;
        }
        put_buffer <<= 8;
        put_bits -= 8;
    }
    state->cur.put_buffer = put_buffer;
    state->cur.put_bits = put_bits;
    return 1;
}

// libjpeg jchuff.c flush_bits: pads the last byte with 1-bits and resets the
// bit buffer.
// FUNCTION: 0x009FCE30
static boolean flush_bits(working_state *state)
{
    if (!emit_bits(state, 0x7F, 7))
        return 0;
    state->cur.put_buffer = 0;
    state->cur.put_bits = 0;
    return 1;
}

// Finishes a Huffman pass: flushes the pending bits.
void finish_pass(jpeg_compress_struct *cinfo)
{
    working_state state;
    jpeg_destination_mgr *dest = cinfo->dest;
    state.next_output_byte = dest->next_output_byte;
    state.free_in_buffer = dest->free_in_buffer;
    state.cur.put_buffer = 0;
    state.cur.put_bits = 0;
    state.cinfo = cinfo;
    if (!flush_bits(&state))
    {
        cinfo->err->msg_code = 24;
        (*cinfo->err->error_exit)(cinfo);
    }
    dest->next_output_byte = state.next_output_byte;
    dest->free_in_buffer = state.free_in_buffer;
}
