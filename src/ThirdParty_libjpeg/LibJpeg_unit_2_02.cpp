#include <stdio.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jconfig.vc>
#ifndef JCONFIG_INCLUDED
#define JCONFIG_INCLUDED
#endif
#include <../third_party/src/libjpeg-6b/jpeg-6b/jpeglib.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jpegint.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jerror.h>

// libjpeg jcmarker.c: emit_sof (SOFn marker: image size check, then the
// component table).
static void emit_byte(jpeg_compress_struct *cinfo, int val)
{
    jpeg_destination_mgr *dest = cinfo->dest;
    *(dest->next_output_byte)++ = (unsigned char)val;
    if (--dest->free_in_buffer == 0)
    {
        if (!(*dest->empty_output_buffer)(cinfo))
        {
            cinfo->err->msg_code = JERR_CANT_SUSPEND;
            (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
        }
    }
}

static void emit_marker(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

static void emit_2bytes(jpeg_compress_struct *cinfo, int value)
{
    emit_byte(cinfo, (value >> 8) & 0xFF);
    emit_byte(cinfo, value & 0xFF);
}

// From src/ThirdParty_libjpeg/0x009FC500_FUN_009FC500.cpp
// FUNCTION: 0x009FC500
static void emit_sof(jpeg_compress_struct *cinfo, int code)
{
    emit_marker(cinfo, code);
    emit_2bytes(cinfo, cinfo->num_components * 3 + 2 + 5 + 1);
    if (static_cast<int>(cinfo->image_height) > 65535L || static_cast<int>(cinfo->image_width) > 65535L)
    {
        cinfo->err->msg_code = 41;
        cinfo->err->msg_parm.i[0] = 65535;
        (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
    }
    emit_byte(cinfo, cinfo->data_precision);
    emit_2bytes(cinfo, (int)cinfo->image_height);
    emit_2bytes(cinfo, (int)cinfo->image_width);
    emit_byte(cinfo, cinfo->num_components);
    jpeg_component_info *compptr = cinfo->comp_info;
    for (int ci = 0; ci < cinfo->num_components; ci++, compptr++)
    {
        emit_byte(cinfo, compptr->component_id);
        emit_byte(cinfo, (compptr->h_samp_factor << 4) + compptr->v_samp_factor);
        emit_byte(cinfo, compptr->quant_tbl_no);
    }
}

void write_frame_header(jpeg_compress_struct *cinfo)
{
    emit_sof(cinfo, 0xC0);
}

// libjpeg 6b jcphuff.c: progressive Huffman entropy encoding. The emit_*
// helpers are the unit's own static functions; their bodies come before their
// callers so VC8 gives their calls the exe's register conventions.

struct jpeg_compress_struct;
typedef jpeg_compress_struct *j_compress_ptr;

struct jpeg_entropy_encoder;

struct c_derived_tbl
{
    unsigned int ehufco[256];
    char ehufsi[256];
};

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
// From src/ThirdParty_libjpeg/0x009FE2B0_FUN_009FE2B0.cpp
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
#undef emit_byte
