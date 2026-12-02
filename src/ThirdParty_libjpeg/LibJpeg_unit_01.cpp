extern "C" void jpeg_destroy(void *cinfo);
// Tail-calls jpeg_destroy.
// From src/ThirdParty_libjpeg/0x009F4900_FUN_009F4900.cpp
// FUNCTION: 0x009F4900
void FUN_009F4900(void *cinfo)
{
    jpeg_destroy(cinfo);
}

struct jpeg_decompress_struct;
typedef void (*marker_fn)(jpeg_decompress_struct *);
extern void reset_marker_reader(jpeg_decompress_struct *);
extern void read_markers(jpeg_decompress_struct *);
extern void read_restart_marker(jpeg_decompress_struct *);
extern void skip_variable(jpeg_decompress_struct *);
extern void get_interesting_appn(jpeg_decompress_struct *);
struct jpeg_memory_mgr
{
    void *(__cdecl *alloc_small)(jpeg_decompress_struct *, int, unsigned);
};
struct jpeg_marker_reader
{
    marker_fn reset, read, restart;
    int pad[3];
    marker_fn process_COM;
    marker_fn process_APPn[16];
    int discarded_bytes;
    void *length_limit[16];
};
struct jpeg_decompress_struct
{
    int pad0;
    jpeg_memory_mgr *mem;
    int pad8[(0x194 - 8) / 4];
    jpeg_marker_reader *marker;
};
// From src/ThirdParty_libjpeg/0x009F6CE0_jinit_marker_reader.cpp
// FUNCTION: 0x009F6CE0
void jinit_marker_reader(jpeg_decompress_struct *cinfo)
{
    jpeg_marker_reader *marker = (jpeg_marker_reader *)cinfo->mem->alloc_small(cinfo, 0, 0xa8);
    cinfo->marker = marker;
    marker->reset = reset_marker_reader;
    marker->read = read_markers;
    marker->restart = read_restart_marker;
    marker->process_COM = skip_variable;
    marker->discarded_bytes = 0;
    for (int i = 0; i < 16; ++i)
    {
        marker->process_APPn[i] = skip_variable;
        marker->length_limit[i] = 0;
    }
    marker->process_APPn[0] = get_interesting_appn;
    marker->process_APPn[14] = get_interesting_appn;
    reset_marker_reader(cinfo);
}

struct jpeg_compress_struct;
extern "C" int jpeg_quality_scaling(int quality);
extern "C" void jpeg_set_linear_quality(jpeg_compress_struct *cinfo, int scale_factor, int force_baseline);

// Sets JPEG quality after converting the quality value to a scale factor.
// From src/ThirdParty_libjpeg/0x009F7100_FUN_009F7100.cpp
// FUNCTION: 0x009F7100
void FUN_009F7100(jpeg_compress_struct *cinfo, int quality, int force_baseline)
{
    jpeg_set_linear_quality(cinfo, jpeg_quality_scaling(quality), force_baseline);
}

struct jpeg_compress_struct;
struct jpeg_error_mgr
{
    void(__cdecl *error_exit)(jpeg_compress_struct *);
    int pad[4];
    int msg_code;
};
struct jpeg_compress_struct
{
    jpeg_error_mgr *err;
    int pad[9];
    int in_color_space;
};
extern "C" void __cdecl jpeg_set_colorspace(jpeg_compress_struct *, int);
// Selects the output color space from the input color space, or reports an
// error.
// From src/ThirdParty_libjpeg/0x009F7530_FUN_009F7530.cpp
// FUNCTION: 0x009F7530
void __cdecl FUN_009F7530(jpeg_compress_struct *cinfo)
{
    switch (cinfo->in_color_space)
    {
    case 1:
        jpeg_set_colorspace(cinfo, 1);
        return;
    case 2:
    case 3:
        jpeg_set_colorspace(cinfo, 3);
        return;
    case 4:
        jpeg_set_colorspace(cinfo, 4);
        return;
    case 5:
        jpeg_set_colorspace(cinfo, 5);
        return;
    case 0:
        jpeg_set_colorspace(cinfo, 0);
        return;
    default:
        cinfo->err->msg_code = 9;
        (*cinfo->err->error_exit)(cinfo);
        return;
    }
}

struct Component
{
    int unk0;
    int unk4;
    char pad8[0x1c];
    int unk24;
    char pad28[8];
    char unk30;
    char pad31[3];
    int unk34, unk38, unk3C, unk40, unk44, unk48;
};
struct State
{
    char pad0[0x14];
    unsigned unk14;
    int unk18, unk1C;
    void *unk20[1];
};
struct Context;
struct Entropy
{
    void *unk0;
    char (*decode)(Context *, void **);
};
typedef void (*OutputFn)(Context *, Component *, void *, void *, int);
struct Master
{
    char pad0[12];
    void (*finish)(Context *);
};
struct Context
{
    char pad0[0x80];
    unsigned unk80;
    char pad84[4];
    int unk88;
    char pad8C[0x90];
    unsigned unk11C;
    char pad120[4];
    int unk124;
    Component *unk128[4];
    unsigned unk138;
    char pad13C[4];
    int unk140;
    char pad144[0x44];
    State *unk188;
    char pad18C[4];
    Master *unk190;
    char pad194[4];
    Entropy *unk198;
    OutputFn *unk19C;
};
extern "C" void jzero_far(void *, int);
void __fastcall start_iMCU_row(Context *);
// Processes decoded MCU rows into component output buffers.
// From src/ThirdParty_libjpeg/0x009F9990_FUN_009F9990.cpp
// FUNCTION: 0x009F9990
int FUN_009F9990(Context *c, void ***output)
{
    unsigned lastrow = c->unk11C - 1;
    State *s = c->unk188;
    unsigned lastcol = c->unk138 - 1;
    int row = s->unk18;
    for (; row < s->unk1C; ++row)
    {
        for (unsigned col = s->unk14; col <= lastcol; ++col)
        {
            jzero_far(s->unk20[0], c->unk140 << 7);
            if (!c->unk198->decode(c, s->unk20))
            {
                s->unk14 = col;
                s->unk18 = row;
                return 0;
            }
            int block = 0;
            for (int ci = 0; ci < c->unk124; ++ci)
            {
                Component *comp = c->unk128[ci];
                if (!comp->unk30)
                {
                    block += comp->unk3C;
                    continue;
                }
                void (*fn)(Context *, Component *, void *, void *, int) = c->unk19C[comp->unk4 + 1];
                int width = col < lastcol ? comp->unk34 : comp->unk44;
                void **dest = output[comp->unk4] + comp->unk24 * row;
                int pos = comp->unk40 * col;
                for (int y = 0; y < comp->unk38; ++y)
                {
                    if ((c->unk80 < lastrow || row + y < comp->unk48) && width > 0)
                    {
                        void **src = s->unk20 + block;
                        int x = pos;
                        int n = width;
                        do
                        {
                            fn(c, comp, *src, dest, x);
                            ++src;
                            x += comp->unk24;
                        } while (--n != 0);
                    }
                    block += comp->unk34;
                    dest += comp->unk24;
                }
            }
        }
        s->unk14 = 0;
    }
    ++c->unk80;
    ++c->unk88;
    if (c->unk80 < c->unk11C)
    {
        start_iMCU_row(c);
        return 3;
    }
    c->unk190->finish(c);
    return 4;
}

#include <stdlib.h>

// From src/ThirdParty_libjpeg/0x009FF130_FUN_009FF130.cpp
// FUNCTION: 0x009FF130
void FUN_009FF130(void *param_1, void *param_2)
{
    free(param_2);
}

#include <stddef.h>

extern "C" void *__cdecl malloc(size_t size);

// From src/ThirdParty_libjpeg/0x009FF140_jpeg_get_small.cpp
// FUNCTION: 0x009FF140
void *__cdecl jpeg_get_small(void *cinfo, size_t size)
{
    return malloc(size);
}

// From src/ThirdParty_libjpeg/0x009FF150_jpeg_mem_available.cpp
// FUNCTION: 0x009FF150
unsigned int jpeg_mem_available(void *cinfo, unsigned int min_bytes_needed, unsigned int max_bytes_needed,
                                unsigned int already_allocated)
{
    return max_bytes_needed;
}

// Candidate for 0x00A00050 FUN_00A00050. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

// From src/ThirdParty_libjpeg/0x00A00050_FUN_00A00050.cpp
// FUNCTION: 0x00A00050
void FUN_00A00050(int, int, int value, int *out)
{
    *out = value;
}

// From src/ThirdParty_libjpeg/0x00A00060_FUN_00A00060.cpp
// FUNCTION: 0x00A00060
void FUN_00A00060(int, int, int, int *out)
{
    *out = 0;
}

struct InnerA02480
{
    int pad0[7];
    unsigned char unk1C;
};
struct OuterA02480
{
    int pad0[106];
    InnerA02480 *unk1A8;
};
// From src/ThirdParty_libjpeg/0x00A02480_FUN_00A02480.cpp
// FUNCTION: 0x00A02480
void FUN_00A02480(OuterA02480 *p)
{
    p->unk1A8->unk1C = 1;
}

struct Jpeg;
struct Main
{
    int pad[2];
    unsigned char **buffer[10];
    int remaining, next, rowgroup, end;
};
struct Prep
{
    void *pad;
    void(__cdecl *process)(Jpeg *, unsigned char **, unsigned char ***, unsigned, unsigned);
};
struct Coef
{
    void *pad;
    void(__cdecl *compress)(Jpeg *, unsigned char ***, int, void *, unsigned);
};
struct Jpeg
{
    char pad0[0x1c];
    unsigned width;
    int height;
    char pad24[0x18];
    int components;
    char pad40[0x9c];
    int vfactor;
    char pade0[0x64];
    Main *main;
    char pad148[8];
    Prep *prep;
    Coef *coef;
};
extern "C" void __cdecl jcopy_sample_rows(unsigned char **, int, unsigned char **, int, int, unsigned);
static __declspec(noinline) void expand_bottom_edge(unsigned char **rows, unsigned width, int first, int end)
{
    for (int row = first; row < end; ++row)
        jcopy_sample_rows(rows, first - 1, rows, row, 1, width);
}
// Copies input rows into context buffers and passes complete row groups to the
// compressor.
// From src/ThirdParty_libjpeg/0x00A04D10_FUN_00A04D10.cpp
// FUNCTION: 0x00A04D10
void FUN_00A04D10(Jpeg *c, unsigned char **input, unsigned *inrow, unsigned available, void *output, unsigned *outrow,
                  unsigned outavail)
{
    int i;
    int limit = c->vfactor * 3;
    Main *m = c->main;
    while (*outrow < outavail)
    {
        if (*inrow < available)
        {
            unsigned n = m->end - m->next;
            if (n >= available - *inrow)
                n = available - *inrow;
            c->prep->process(c, input + *inrow, m->buffer, m->next, n);
            if (m->remaining == c->height)
            {
                for (i = 0; i < c->components; ++i)
                {
                    for (int j = 1; j <= c->vfactor; ++j)
                        jcopy_sample_rows(m->buffer[i], 0, m->buffer[i], -j, 1, c->width);
                }
            }
            *inrow += n;
            m->next += n;
            m->remaining -= n;
        }
        else
        {
            if (m->remaining != 0)
                return;
            if (m->next < m->end)
            {
                for (i = 0; i < c->components; ++i)
                    expand_bottom_edge(m->buffer[i], c->width, m->next, m->end);
                m->next = m->end;
            }
        }
        if (m->next == m->end)
        {
            c->coef->compress(c, m->buffer, m->rowgroup, output, *outrow);
            ++*outrow;
            m->rowgroup += c->vfactor;
            if (m->rowgroup >= limit)
                m->rowgroup = 0;
            if (m->next >= limit)
                m->next = 0;
            m->end = ((volatile Jpeg *)c)->vfactor + m->next;
        }
    }
}
