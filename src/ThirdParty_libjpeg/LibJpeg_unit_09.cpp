// libjpeg jcphuff.c encode_mcu_AC_first: progressive AC first scan, one block.
// The helpers below are the same file's static functions
// (0x009FDA20..0x009FDC20), defined before the caller so the register
// convention applies (AGENTS.md: SAMEUNIT).

typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK *JBLOCKROW;

extern const int DAT_00B56F20[]; // jpeg_natural_order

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
    char pad1c[0xbc - 0x1c];
    int restart_interval;
    char padc0[0x12c - 0xc0];
    int Ss;
    int Se;
    char pad134[4];
    int Al;
    char pad13c[0x15c - 0x13c];
    struct phuff_entropy_encoder *entropy;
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
    char pad24[0x34 - 0x24];
    int ac_tbl_no;
    unsigned int EOBRUN;
    unsigned int BE;
    char *bit_buffer;
    int restarts_to_go;
    int next_restart_num;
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

static void emit_symbol_Helper(phuff_entropy_encoder *entropy, int tbl_no, int symbol)
{
    if (entropy->gather_statistics)
        entropy->count_ptrs[tbl_no][symbol]++;
    else
    {
        c_derived_tbl *tbl = entropy->derived_tbls[tbl_no];
        emit_bits(entropy, tbl->ehufco[symbol], tbl->ehufsi[symbol]);
    }
}

static void emit_buffered_bits(phuff_entropy_encoder *entropy, char *bufstart, unsigned int nbits)
{
    if (entropy->gather_statistics)
        return;
    while (nbits > 0)
    {
        emit_bits(entropy, (unsigned int)(*bufstart), 1);
        bufstart++;
        nbits--;
    }
}

static void emit_eobrun(phuff_entropy_encoder *entropy)
{
    int temp, nbits;
    if (entropy->EOBRUN > 0)
    {
        temp = entropy->EOBRUN;
        nbits = 0;
        while ((temp >>= 1))
            nbits++;
        if (nbits > 14)
        {
            entropy->cinfo->err->msg_code = 0x28;
            (*entropy->cinfo->err->error_exit)(entropy->cinfo);
        }
        emit_symbol_Helper(entropy, entropy->ac_tbl_no, nbits << 4);
        if (nbits)
            emit_bits(entropy, entropy->EOBRUN, nbits);
        entropy->EOBRUN = 0;
        emit_buffered_bits(entropy, entropy->bit_buffer, entropy->BE);
        entropy->BE = 0;
    }
}

static void flush_bits(phuff_entropy_encoder *entropy)
{
    emit_bits(entropy, 0x7F, 7);
    entropy->put_buffer = 0;
    entropy->put_bits = 0;
}

static void emit_restart(phuff_entropy_encoder *entropy, int restart_num)
{
    emit_eobrun(entropy);
    if (!entropy->gather_statistics)
    {
        flush_bits(entropy);
        *entropy->next_output_byte++ = 0xFF;
        if (--entropy->free_in_buffer == 0)
            dump_buffer(entropy);
        *entropy->next_output_byte++ = (unsigned char)(0xD0 + restart_num);
        if (--entropy->free_in_buffer == 0)
            dump_buffer(entropy);
    }
    entropy->put_buffer = 0;
    entropy->put_bits = 0;
}

// From src/ThirdParty_libjpeg/0x009FDE00_FUN_009FDE00.cpp
// FUNCTION: 0x009FDE00
bool encode_mcu_AC_first(jpeg_common_struct *cinfo, JBLOCKROW *MCU_data)
{
    phuff_entropy_encoder *entropy = cinfo->entropy;
    JBLOCKROW block;
    int Se = cinfo->Se;
    int Al = cinfo->Al;
    int k, temp, temp2, nbits, r;

    entropy->next_output_byte = cinfo->dest->next_output_byte;
    entropy->free_in_buffer = cinfo->dest->free_in_buffer;
    if (cinfo->restart_interval)
    {
        if (entropy->restarts_to_go == 0)
            emit_restart(entropy, entropy->next_restart_num);
    }

    block = MCU_data[0];
    r = 0;
    for (k = cinfo->Ss; k <= Se; k++)
    {
        if ((temp = (*block)[DAT_00B56F20[k]]) == 0)
        {
            r++;
            continue;
        }
        if (temp < 0)
        {
            temp = -temp;
            temp >>= Al;
            temp2 = ~temp;
        }
        else
        {
            temp >>= Al;
            temp2 = temp;
        }
        if (temp == 0)
        {
            r++;
            continue;
        }
        if (entropy->EOBRUN > 0)
            emit_eobrun(entropy);
        while (r > 15)
        {
            emit_symbol_Helper(entropy, entropy->ac_tbl_no, 0xF0);
            r -= 16;
        }
        nbits = 1;
        while ((temp >>= 1))
            nbits++;
        if (nbits > 10)
        {
            cinfo->err->msg_code = 6;
            (*cinfo->err->error_exit)(cinfo);
        }
        emit_symbol_Helper(entropy, entropy->ac_tbl_no, (r << 4) + nbits);
        emit_bits(entropy, (unsigned int)temp2, nbits);
        r = 0;
    }

    if (r > 0)
    {
        entropy->EOBRUN++;
        if (entropy->EOBRUN == 0x7FFF)
            emit_eobrun(entropy);
    }

    cinfo->dest->next_output_byte = entropy->next_output_byte;
    cinfo->dest->free_in_buffer = entropy->free_in_buffer;
    if (cinfo->restart_interval)
    {
        if (entropy->restarts_to_go == 0)
        {
            entropy->restarts_to_go = cinfo->restart_interval;
            entropy->next_restart_num = (entropy->next_restart_num + 1) & 7;
        }
        entropy->restarts_to_go--;
    }
    return true;
}

// From src/ThirdParty_libjpeg/0x009FE080_FUN_009FE080.cpp
// FUNCTION: 0x009FE080
bool encode_mcu_AC_refine(jpeg_common_struct *cinfo, JBLOCKROW *MCU_data)
{
    phuff_entropy_encoder *entropy = cinfo->entropy;
    int Se = cinfo->Se;
    int Al = cinfo->Al;
    int absvalues[64];
    int k, temp, r, EOB;
    unsigned int BR;
    char *BR_buffer;
    JBLOCKROW block;

    entropy->next_output_byte = cinfo->dest->next_output_byte;
    entropy->free_in_buffer = cinfo->dest->free_in_buffer;
    if (cinfo->restart_interval)
    {
        if (entropy->restarts_to_go == 0)
            emit_restart(entropy, entropy->next_restart_num);
    }

    block = MCU_data[0];
    EOB = 0;
    for (k = cinfo->Ss; k <= Se; k++)
    {
        temp = (*block)[DAT_00B56F20[k]];
        if (temp < 0)
            temp = -temp;
        temp >>= Al;
        absvalues[k] = temp;
        if (temp == 1)
            EOB = k;
    }

    r = 0;
    BR = 0;
    BR_buffer = entropy->bit_buffer + entropy->BE;

    for (k = cinfo->Ss; k <= Se; k++)
    {
        if ((temp = absvalues[k]) == 0)
        {
            r++;
            continue;
        }
        while (r > 15 && k <= EOB)
        {
            emit_eobrun(entropy);
            emit_symbol_Helper(entropy, entropy->ac_tbl_no, 0xF0);
            r -= 16;
            emit_buffered_bits(entropy, BR_buffer, BR);
            BR_buffer = entropy->bit_buffer;
            BR = 0;
        }
        if (temp > 1)
        {
            BR_buffer[BR++] = (char)(temp & 1);
            continue;
        }
        emit_eobrun(entropy);
        emit_symbol_Helper(entropy, entropy->ac_tbl_no, (r << 4) + 1);
        temp = ((*block)[DAT_00B56F20[k]] < 0) ? 0 : 1;
        emit_bits(entropy, (unsigned int)temp, 1);
        emit_buffered_bits(entropy, BR_buffer, BR);
        BR_buffer = entropy->bit_buffer;
        BR = 0;
        r = 0;
    }

    if (r > 0 || BR > 0)
    {
        entropy->EOBRUN++;
        entropy->BE += BR;
        if (entropy->EOBRUN == 0x7FFF || entropy->BE > (1000 - 64 + 1))
            emit_eobrun(entropy);
    }

    cinfo->dest->next_output_byte = entropy->next_output_byte;
    cinfo->dest->free_in_buffer = entropy->free_in_buffer;
    if (cinfo->restart_interval)
    {
        if (entropy->restarts_to_go == 0)
        {
            entropy->restarts_to_go = cinfo->restart_interval;
            entropy->next_restart_num = (entropy->next_restart_num + 1) & 7;
        }
        entropy->restarts_to_go--;
    }
    return true;
}
