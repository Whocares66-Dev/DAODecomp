#include <stdio.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jconfig.vc>
#ifndef JCONFIG_INCLUDED
#define JCONFIG_INCLUDED
#endif
#include <../third_party/src/libjpeg-6b/jpeg-6b/jpeglib.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jpegint.h>
#include <../third_party/src/libjpeg-6b/jpeg-6b/jerror.h>

// libjpeg 6b jcmarker.c: emit_sos (SOS marker: the scan's
// component table, then Ss, Se and Ah/Al). The emit_* helpers are the unit's
// own static functions; their bodies come before emit_sos so VC8 gives their
// calls the exe's register conventions.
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

// From src/ThirdParty_libjpeg/0x009FC5B0_FUN_009FC5B0.cpp
// FUNCTION: 0x009FC5B0
static void emit_sos(jpeg_compress_struct *cinfo)
{
    int i, td, ta;
    jpeg_component_info *compptr;

    emit_marker(cinfo, 0xDA);
    emit_2bytes(cinfo, 2 * cinfo->comps_in_scan + 6);
    emit_byte(cinfo, cinfo->comps_in_scan);
    for (i = 0; i < cinfo->comps_in_scan; i++)
    {
        compptr = cinfo->cur_comp_info[i];
        emit_byte(cinfo, compptr->component_id);
        td = compptr->dc_tbl_no;
        ta = compptr->ac_tbl_no;
        if (cinfo->progressive_mode)
        {
            if (cinfo->Ss == 0)
            {
                ta = 0;
                if (cinfo->Ah != 0 && !cinfo->arith_code)
                    td = 0;
            }
            else
            {
                td = 0;
            }
        }
        emit_byte(cinfo, (td << 4) + ta);
    }
    emit_byte(cinfo, cinfo->Ss);
    emit_byte(cinfo, cinfo->Se);
    emit_byte(cinfo, (cinfo->Ah << 4) + cinfo->Al);
}

void write_scan_header(jpeg_compress_struct *cinfo)
{
    emit_sos(cinfo);
}

// Writes one byte of marker data through the compressor's destination manager.
// From src/ThirdParty_libjpeg/0x009FC7F0_FUN_009FC7F0.cpp
// FUNCTION: 0x009FC7F0
void write_marker_byte(j_compress_ptr cinfo, int value)
{
    emit_byte(cinfo, value);
}

extern const int jpeg_natural_order[];

static int emit_dqt_Helper(jpeg_compress_struct *cinfo, int index)
{
    JQUANT_TBL *qtbl = cinfo->quant_tbl_ptrs[index];
    int prec;
    int i;

    if (qtbl == 0)
    {
        cinfo->err->msg_code = 52;
        cinfo->err->msg_parm.i[0] = index;
        (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
    }
    prec = 0;
    for (i = 0; i < 64; i++)
    {
        if (qtbl->quantval[i] > 255)
            prec = 1;
    }
    if (!qtbl->sent_table)
    {
        emit_marker(cinfo, 0xDB);
        emit_2bytes(cinfo, prec ? 64 * 2 + 1 + 2 : 64 + 1 + 2);
        emit_byte(cinfo, index + (prec << 4));
        for (i = 0; i < 64; i++)
        {
            unsigned int qval = qtbl->quantval[jpeg_natural_order[i]];
            if (prec)
                emit_byte(cinfo, qval >> 8);
            emit_byte(cinfo, qval & 0xFF);
        }
        qtbl->sent_table = 1;
    }
    return prec;
}

static void emit_dht(jpeg_compress_struct *cinfo, int index, bool is_ac)
{
    JHUFF_TBL *htbl;
    int length;
    int i;

    if (is_ac)
    {
        htbl = cinfo->ac_huff_tbl_ptrs[index];
        index += 0x10;
    }
    else
    {
        htbl = cinfo->dc_huff_tbl_ptrs[index];
    }
    if (htbl == 0)
    {
        cinfo->err->msg_code = JERR_NO_HUFF_TABLE;
        cinfo->err->msg_parm.i[0] = index;
        (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
    }
    if (!htbl->sent_table)
    {
        emit_marker(cinfo, 0xC4);
        length = 0;
        for (i = 1; i <= 16; i++)
            length += htbl->bits[i];
        emit_2bytes(cinfo, length + 2 + 1 + 16);
        emit_byte(cinfo, index);
        for (i = 1; i <= 16; i++)
            emit_byte(cinfo, htbl->bits[i]);
        for (i = 0; i < length; i++)
            emit_byte(cinfo, htbl->huffval[i]);
        htbl->sent_table = 1;
    }
}

// Writes an abbreviated table-only datastream: SOI, quantization and Huffman
// tables, EOI (libjpeg write_tables_only).
// From src/ThirdParty_libjpeg/0x009FCA40_FUN_009FCA40.cpp
// FUNCTION: 0x009FCA40
void FUN_009FCA40(jpeg_compress_struct *cinfo)
{
    int i;

    emit_marker(cinfo, 0xD8);
    for (i = 0; i < 4; i++)
    {
        if (cinfo->quant_tbl_ptrs[i] != 0)
            emit_dqt_Helper(cinfo, i);
    }
    if (!cinfo->arith_code)
    {
        for (i = 0; i < 4; i++)
        {
            if (cinfo->dc_huff_tbl_ptrs[i] != 0)
                emit_dht(cinfo, i, false);
            if (cinfo->ac_huff_tbl_ptrs[i] != 0)
                emit_dht(cinfo, i, true);
        }
    }
    emit_marker(cinfo, 0xD9);
}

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
        (*state->cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(state->cinfo));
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
// From src/ThirdParty_libjpeg/0x009FCE30_FUN_009FCE30.cpp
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
        (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
    }
    dest->next_output_byte = state.next_output_byte;
    dest->free_in_buffer = state.free_in_buffer;
}

// libjpeg 6b jcphuff.c: progressive Huffman entropy encoding. The emit_*
// helpers are the unit's own static functions; their bodies come before
// emit_eobrun so VC8 gives their calls the exe's register conventions.

struct jpeg_compress_struct;
typedef jpeg_compress_struct *j_compress_ptr;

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

// Emits any pending EOBRUN symbol, then the buffered correction bits.
// From src/ThirdParty_libjpeg/0x009FDBA0_emit_eobrun.cpp
// FUNCTION: 0x009FDBA0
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

// the tail of finish_pass_phuff: a direct caller, as the unit's encoders call
// them
void finish_pass_tail(phuff_entropy_ptr entropy)
{
    emit_eobrun(entropy);
    flush_bits(entropy);
}
#undef emit_byte

namespace
{
typedef int FSERROR;
typedef FSERROR *FSERRPTR;
typedef int ODITHER_MATRIX[16][16];
typedef ODITHER_MATRIX *ODITHER_MATRIX_PTR;
static const int MAX_Q_COMPS = 4;
typedef struct
{
    struct jpeg_color_quantizer pub;
    JSAMPARRAY sv_colormap;
    int sv_actual;
    JSAMPARRAY colorindex;
    boolean is_padded;
    int Ncolors[MAX_Q_COMPS];
    int row_index;
    ODITHER_MATRIX_PTR odither[MAX_Q_COMPS];
    FSERRPTR fserrors[MAX_Q_COMPS];
    boolean on_odd_row;
} my_cquantizer;
} // namespace
// libjpeg jquant1.c: create_colormap builds the fixed colormap for one-pass
// quantization.
int select_ncolors(jpeg_decompress_struct *cinfo, int Ncolors[]);

static int output_value(jpeg_decompress_struct *cinfo, int ci, int j, int maxj)
{
    return (int)(((long)j * 255 + maxj / 2) / maxj);
}

// From src/ThirdParty_libjpeg/0x00A02710_create_colormap.cpp
// FUNCTION: 0x00A02710
void create_colormap(jpeg_decompress_struct *cinfo)
{
    my_cquantizer *cquantize = reinterpret_cast<my_cquantizer *>(cinfo->cquantize);
    unsigned char **colormap;
    int total_colors;
    int i, j, k, nci, blksize, blkdist, val, ptr;

    total_colors = select_ncolors(cinfo, cquantize->Ncolors);
    if (cinfo->out_color_components == 3)
    {
        int *mp = cinfo->err->msg_parm.i;
        mp[0] = total_colors;
        mp[1] = cquantize->Ncolors[0];
        mp[2] = cquantize->Ncolors[1];
        mp[3] = cquantize->Ncolors[2];
        cinfo->err->msg_code = 0x5e;
        cinfo->err->emit_message(reinterpret_cast<j_common_ptr>(cinfo), 1);
    }
    else
    {
        (cinfo->err->msg_code = 0x5f, cinfo->err->msg_parm.i[0] = total_colors,
         cinfo->err->emit_message(reinterpret_cast<j_common_ptr>(cinfo), 1));
    }

    colormap = cinfo->mem->alloc_sarray(reinterpret_cast<j_common_ptr>(cinfo), 1, (unsigned int)total_colors,
                                        (unsigned int)cinfo->out_color_components);
    blkdist = total_colors;
    for (i = 0; i < cinfo->out_color_components; i++)
    {
        nci = cquantize->Ncolors[i];
        blksize = blkdist / nci;
        for (j = 0; j < nci; j++)
        {
            val = output_value(cinfo, i, j, nci - 1);
            for (ptr = j * blksize; ptr < total_colors; ptr += blkdist)
            {
                for (k = 0; k < blksize; k++)
                {
                    colormap[i][ptr + k] = (unsigned char)val;
                }
            }
        }
        blkdist = blksize;
    }
    cquantize->sv_colormap = colormap;
    cquantize->sv_actual = total_colors;
}

namespace
{
typedef struct
{
    struct jpeg_c_coef_controller pub;
    JDIMENSION iMCU_row_num;
    JDIMENSION mcu_ctr;
    int MCU_vert_offset;
    int MCU_rows_per_iMCU_row;
    JBLOCKROW MCU_buffer[C_MAX_BLOCKS_IN_MCU];
    jvirt_barray_ptr whole_image[MAX_COMPONENTS];
} my_coef_controller;
} // namespace
void __fastcall start_iMCU_row(jpeg_compress_struct *);
boolean __cdecl compress_first_pass(j_compress_ptr, JSAMPIMAGE);
boolean __cdecl compress_output(j_compress_ptr, JSAMPIMAGE);
boolean __cdecl FUN_00A033E0(j_compress_ptr, JSAMPIMAGE);
// Selects the coefficient compression pass and initializes the iMCU row.
// From src/ThirdParty_libjpeg/0x00A03A10_FUN_00A03A10.cpp
// FUNCTION: 0x00A03A10
void __cdecl FUN_00A03A10(jpeg_compress_struct *cinfo, int pass)
{
    my_coef_controller *coef = reinterpret_cast<my_coef_controller *>(cinfo->coef);
    coef->iMCU_row_num = 0;
    start_iMCU_row(cinfo);
    switch (pass)
    {
    case 0:
        if (coef->whole_image[0])
        {
            cinfo->err->msg_code = 4;
            (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
        }
        coef->pub.compress_data = FUN_00A033E0;
        break;
    case 2:
        if (!coef->whole_image[0])
        {
            cinfo->err->msg_code = 4;
            (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
        }
        coef->pub.compress_data = compress_output;
        break;
    case 3:
        if (!coef->whole_image[0])
        {
            cinfo->err->msg_code = 4;
            (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
        }
        coef->pub.compress_data = compress_first_pass;
        break;
    default:
        cinfo->err->msg_code = 4;
        (*cinfo->err->error_exit)(reinterpret_cast<j_common_ptr>(cinfo));
    }
}
