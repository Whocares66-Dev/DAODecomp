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
