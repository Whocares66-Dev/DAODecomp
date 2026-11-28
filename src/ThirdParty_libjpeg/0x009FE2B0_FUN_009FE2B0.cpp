// libjpeg 6b jcphuff.c: progressive Huffman entropy encoding. The emit_*
// helpers are the unit's own static functions; their bodies come before their
// callers so VC8 gives their calls the exe's register conventions.
typedef int boolean;
typedef unsigned char JOCTET;
typedef long INT32;

struct jpeg_compress_struct;
typedef jpeg_compress_struct *j_compress_ptr;

struct jpeg_error_mgr
{
    void (*error_exit)(j_compress_ptr cinfo);
    int pad04[4];
    int msg_code;
};

struct jpeg_destination_mgr
{
    JOCTET *next_output_byte;
    unsigned int free_in_buffer;
    void (*init_destination)(j_compress_ptr cinfo);
    boolean (*empty_output_buffer)(j_compress_ptr cinfo);
    void (*term_destination)(j_compress_ptr cinfo);
};

struct jpeg_entropy_encoder;

struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    void *mem;
    void *progress;
    void *client_data;
    boolean is_decompressor;
    int global_state;
    jpeg_destination_mgr *dest;
    char pad1C[0x15C - 0x1C];
    jpeg_entropy_encoder *entropy;
};

struct jpeg_entropy_encoder
{
    void (*start_pass)(j_compress_ptr cinfo, boolean gather_statistics);
    boolean (*encode_mcu)(j_compress_ptr cinfo, void *MCU_data);
    void (*finish_pass)(j_compress_ptr cinfo);
};

struct c_derived_tbl
{
    unsigned int ehufco[256];
    char ehufsi[256];
};

#define MAX_COMPS_IN_SCAN 4
#define NUM_HUFF_TBLS 4
#define JERR_CANT_SUSPEND 0x18
#define JERR_HUFF_MISSING_CODE 0x28

#define ERREXIT(cinfo, code) ((cinfo)->err->msg_code = (code), (*(cinfo)->err->error_exit)((j_compress_ptr)(cinfo)))

struct phuff_entropy_encoder
{
    jpeg_entropy_encoder pub;
    boolean gather_statistics;
    JOCTET *next_output_byte;
    unsigned int free_in_buffer;
    INT32 put_buffer;
    int put_bits;
    j_compress_ptr cinfo;
    int last_dc_val[MAX_COMPS_IN_SCAN];
    int ac_tbl_no;
    unsigned int EOBRUN;
    unsigned int BE;
    char *bit_buffer;
    unsigned int restarts_to_go;
    int next_restart_num;
    c_derived_tbl *derived_tbls[NUM_HUFF_TBLS];
    long *count_ptrs[NUM_HUFF_TBLS];
};
typedef phuff_entropy_encoder *phuff_entropy_ptr;

#define emit_byte(entropy, val)                                                                                        \
    {                                                                                                                  \
        *(entropy)->next_output_byte++ = (JOCTET)(val);                                                                \
        if (--(entropy)->free_in_buffer == 0)                                                                          \
            dump_buffer(entropy);                                                                                      \
    }

static void dump_buffer(phuff_entropy_ptr entropy)
{
    jpeg_destination_mgr *dest = entropy->cinfo->dest;

    if (!(*dest->empty_output_buffer)(entropy->cinfo))
        ERREXIT(entropy->cinfo, JERR_CANT_SUSPEND);
    entropy->next_output_byte = dest->next_output_byte;
    entropy->free_in_buffer = dest->free_in_buffer;
}

static void emit_bits(phuff_entropy_ptr entropy, unsigned int code, int size)
{
    register INT32 put_buffer = (INT32)code;
    register int put_bits = entropy->put_bits;

    if (size == 0)
        ERREXIT(entropy->cinfo, JERR_HUFF_MISSING_CODE);

    if (entropy->gather_statistics)
        return;

    put_buffer &= (((INT32)1) << size) - 1;
    put_bits += size;
    put_buffer <<= 24 - put_bits;
    put_buffer |= entropy->put_buffer;

    while (put_bits >= 8)
    {
        int c = (int)((put_buffer >> 16) & 0xFF);
        emit_byte(entropy, c);
        if (c == 0xFF)
        {
            emit_byte(entropy, 0);
        }
        put_buffer <<= 8;
        put_bits -= 8;
    }

    entropy->put_buffer = put_buffer;
    entropy->put_bits = put_bits;
}

static void flush_bits(phuff_entropy_ptr entropy)
{
    emit_bits(entropy, 0x7F, 7);
    entropy->put_buffer = 0;
    entropy->put_bits = 0;
}

static void emit_symbol_Helper(phuff_entropy_ptr entropy, int tbl_no, int symbol)
{
    if (entropy->gather_statistics)
        entropy->count_ptrs[tbl_no][symbol]++;
    else
    {
        c_derived_tbl *tbl = entropy->derived_tbls[tbl_no];
        emit_bits(entropy, tbl->ehufco[symbol], tbl->ehufsi[symbol]);
    }
}

static void emit_buffered_bits(phuff_entropy_ptr entropy, char *bufstart, unsigned int nbits)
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

static void emit_eobrun(phuff_entropy_ptr entropy)
{
    register int temp, nbits;

    if (entropy->EOBRUN > 0)
    {
        temp = entropy->EOBRUN;
        nbits = 0;
        while ((temp >>= 1))
            nbits++;
        if (nbits > 14)
            ERREXIT(entropy->cinfo, JERR_HUFF_MISSING_CODE);

        emit_symbol_Helper(entropy, entropy->ac_tbl_no, nbits << 4);
        if (nbits)
            emit_bits(entropy, entropy->EOBRUN, nbits);

        entropy->EOBRUN = 0;

        emit_buffered_bits(entropy, entropy->bit_buffer, entropy->BE);
        entropy->BE = 0;
    }
}

// Flushes the pending EOB run and bit buffer at the end of a progressive scan,
// then hands the output position back to the destination manager.
// FUNCTION: 0x009FE2B0
static void finish_pass_phuff(j_compress_ptr cinfo)
{
    phuff_entropy_ptr entropy = (phuff_entropy_ptr)cinfo->entropy;

    entropy->next_output_byte = cinfo->dest->next_output_byte;
    entropy->free_in_buffer = cinfo->dest->free_in_buffer;

    emit_eobrun(entropy);
    flush_bits(entropy);

    cinfo->dest->next_output_byte = entropy->next_output_byte;
    cinfo->dest->free_in_buffer = entropy->free_in_buffer;
}

// keeps the method referenced, as start_pass_phuff stores it in pub.finish_pass
void install_finish_pass(phuff_entropy_ptr entropy)
{
    entropy->pub.finish_pass = finish_pass_phuff;
}
