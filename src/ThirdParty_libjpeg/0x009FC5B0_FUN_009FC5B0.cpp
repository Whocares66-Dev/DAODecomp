// best attempt, score 0 (matched) but refused on landing:
// src/ThirdParty_libjpeg/0x009FC5B0_FUN_009FC5B0.cpp defines its own
// jpeg_error_mgr, jpeg_destination_mgr, jpeg_component_info,
// jpeg_compress_struct libjpeg 6b jcmarker.c: emit_sos (SOS marker: the scan's
// component table, then Ss, Se and Ah/Al). The emit_* helpers are the unit's
// own static functions; their bodies come before emit_sos so VC8 gives their
// calls the exe's register conventions.
struct jpeg_compress_struct;

struct jpeg_error_mgr
{
    void (*error_exit)(jpeg_compress_struct *);
    int pad4[4];
    int msg_code;
    int msg_parm;
};

struct jpeg_destination_mgr
{
    unsigned char *next_output_byte;
    unsigned int free_in_buffer;
    void (*init_destination)(jpeg_compress_struct *);
    int (*empty_output_buffer)(jpeg_compress_struct *);
    void (*term_destination)(jpeg_compress_struct *);
};

struct jpeg_component_info
{
    int component_id;
    int component_index;
    int h_samp_factor;
    int v_samp_factor;
    int quant_tbl_no;
    int dc_tbl_no;
    int ac_tbl_no;
};

struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad4[0x14];
    jpeg_destination_mgr *dest;
    char pad1C[0xB1 - 0x1C];
    bool arith_code;
    char padB2[0xD4 - 0xB2];
    bool progressive_mode;
    char padD5[0xE4 - 0xD5];
    int comps_in_scan;
    jpeg_component_info *cur_comp_info[4];
    char padF8[0x12C - 0xF8];
    int Ss;
    int Se;
    int Ah;
    int Al;
};

static void emit_byte(jpeg_compress_struct *cinfo, int val)
{
    jpeg_destination_mgr *dest = cinfo->dest;
    *(dest->next_output_byte)++ = (unsigned char)val;
    if (--dest->free_in_buffer == 0)
    {
        if (!(*dest->empty_output_buffer)(cinfo))
        {
            cinfo->err->msg_code = 25;
            (*cinfo->err->error_exit)(cinfo);
        }
    }
}

static void emit_marker_Helper(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

static void emit_2bytes_Helper(jpeg_compress_struct *cinfo, int value)
{
    emit_byte(cinfo, (value >> 8) & 0xFF);
    emit_byte(cinfo, value & 0xFF);
}

// FUNCTION: 0x009FC5B0
static void emit_sos(jpeg_compress_struct *cinfo)
{
    int i, td, ta;
    jpeg_component_info *compptr;

    emit_marker_Helper(cinfo, 0xDA);
    emit_2bytes_Helper(cinfo, 2 * cinfo->comps_in_scan + 6);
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
