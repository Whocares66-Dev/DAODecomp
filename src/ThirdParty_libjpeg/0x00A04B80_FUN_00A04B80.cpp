struct Component
{
    char pad[12];
    int unkC;
    char pad10[12];
    int unk1C;
    char pad20[0x34];
};
struct State
{
    char pad[8];
    unsigned char **unk8[10];
    int unk30;
    int unk34;
};
struct Context;
struct Converter
{
    void *unk0;
    void(__cdecl *convert)(Context *, unsigned char **, unsigned char ***, int, unsigned);
};
struct Downsampler
{
    void *unk0;
    void(__cdecl *downsample)(Context *, unsigned char ***, int, unsigned char ***, unsigned);
};
struct Context
{
    char pad[0x1c];
    int unk1C;
    char pad20[0x1c];
    int unk3C;
    char pad40[4];
    Component *unk44;
    char pad48[0x94];
    int unkDC;
    char padE0[0x64];
    State *unk144;
    char pad148[8];
    Converter *unk150;
    Downsampler *unk154;
};
void jcopy_sample_rows(unsigned char **, int, unsigned char **, int, int, unsigned);
static void expand_bottom_edge(unsigned char **rows, unsigned width, int current, int target)
{
    for (int i = current; i < target; ++i)
        jcopy_sample_rows(rows, current - 1, rows, i, 1, width);
}
// Processes input rows and pads incomplete output rows.
// FUNCTION: 0x00A04B80
void FUN_00A04B80(Context *c, unsigned char **input, unsigned *inrow, unsigned inend, unsigned char ***output,
                  unsigned *outrow, unsigned outend)
{
    State *s = c->unk144;
    while (*inrow < inend && *outrow < outend)
    {
        unsigned n = c->unkDC - s->unk34;
        unsigned left = inend - *inrow;
        if (n >= left)
            n = left;
        c->unk150->convert(c, input + *inrow, s->unk8, s->unk34, n);
        *inrow += n;
        s->unk34 += n;
        s->unk30 -= n;
        if (s->unk30 == 0 && s->unk34 < c->unkDC)
        {
            for (int i = 0; i < c->unk3C; ++i)
                expand_bottom_edge(s->unk8[i], c->unk1C, s->unk34, c->unkDC);
            s->unk34 = c->unkDC;
        }
        if (s->unk34 == c->unkDC)
        {
            c->unk154->downsample(c, s->unk8, 0, output, *outrow);
            s->unk34 = 0;
            ++*outrow;
        }
        if (s->unk30 == 0 && *outrow < outend)
        {
            Component *comp = c->unk44;
            for (int i = 0; i < c->unk3C; ++i, ++comp)
                expand_bottom_edge(output[i], comp->unk1C * 8, *outrow * comp->unkC, outend * comp->unkC);
            *outrow = outend;
            return;
        }
    }
}
