struct jpeg_decompress_struct;
struct Component
{
    char pad0[4];
    int index;
    char pad8[4];
    int vfactor;
    char pad10[0x24];
    int width;
    int height;
};
struct Memory
{
    char pad[0x20];
    short ***(__cdecl *access)(jpeg_decompress_struct *, void *, unsigned, unsigned, int);
};
struct Entropy
{
    int pad;
    unsigned char(__cdecl *decode)(jpeg_decompress_struct *, short **);
};
struct Input
{
    char pad[12];
    void(__cdecl *finish)(jpeg_decompress_struct *);
};
struct Coef
{
    char pad[0x14];
    unsigned col;
    int row;
    int rows;
    short *blocks[10];
    void *arrays[4];
};
struct jpeg_decompress_struct
{
    char pad0[4];
    Memory *mem;
    char pad8[0x78];
    unsigned imcu;
    char pad84[0x98];
    unsigned total;
    char pad120[4];
    int comps;
    Component *comp[4];
    unsigned cols;
    char pad13c[0x4c];
    Coef *coef;
    char pad18c[4];
    Input *input;
    char pad194[4];
    Entropy *entropy;
};
void __fastcall start_iMCU_row(jpeg_decompress_struct *);
// Decodes coefficient blocks for the current iMCU row.
// From src/ThirdParty_libjpeg/0x009F9BD0_FUN_009F9BD0.cpp
// FUNCTION: 0x009F9BD0
int FUN_009F9BD0(jpeg_decompress_struct *c)
{
    Coef *coef = c->coef;
    short ***buffer[4];
    int ci;
    for (ci = 0; ci < c->comps; ++ci)
    {
        Component *comp = c->comp[ci];
        buffer[ci] = c->mem->access(c, coef->arrays[comp->index], c->imcu * comp->vfactor, comp->vfactor, 1);
    }
    for (int row = coef->row; row < coef->rows; ++row)
    {
        for (unsigned col = coef->col; col < c->cols; ++col)
        {
            int block = 0;
            for (ci = 0; ci < c->comps; ++ci)
            {
                Component *comp = c->comp[ci];
                int offset = comp->width * col;
                for (int y = 0; y < comp->height; ++y)
                {
                    short *p = (short *)((char *)buffer[ci][row + y] + offset * 128);
                    for (int x = 0; x < comp->width; ++x)
                    {
                        coef->blocks[block++] = p;
                        p += 64;
                    }
                }
            }
            if (!c->entropy->decode(c, coef->blocks))
            {
                coef->row = row;
                coef->col = col;
                return 0;
            }
        }
        coef->col = 0;
    }
    ++c->imcu;
    if (c->imcu < c->total)
    {
        start_iMCU_row(c);
        return 3;
    }
    c->input->finish(c);
    return 4;
}

// libjpeg 6b jcmarker.c: emit_marker (0xFF, then the marker code).
// emit_byte is the unit's own static function; its body comes before
// emit_marker so VC8 gives its calls the exe's register convention.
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

struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    char pad4[0x14];
    jpeg_destination_mgr *dest;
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

// From src/ThirdParty_libjpeg/0x009FC290_FUN_009FC290.cpp
// FUNCTION: 0x009FC290
static void emit_marker(jpeg_compress_struct *cinfo, int mark)
{
    emit_byte(cinfo, 0xFF);
    emit_byte(cinfo, mark);
}

void write_file_trailer(jpeg_compress_struct *cinfo)
{
    emit_marker(cinfo, 0xD9);
}

static void write_tables_only(jpeg_compress_struct *cinfo)
{
    emit_marker(cinfo, 0xD8);
    emit_marker(cinfo, 0xD9);
}
