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
