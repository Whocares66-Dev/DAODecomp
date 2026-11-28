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
void __cdecl jcopy_sample_rows(unsigned char **, int, unsigned char **, int, int, unsigned);
static __declspec(noinline) void expand_bottom_edge(unsigned char **rows, unsigned width, int first, int end)
{
    for (int row = first; row < end; ++row)
        jcopy_sample_rows(rows, first - 1, rows, row, 1, width);
}
// Copies input rows into context buffers and passes complete row groups to the
// compressor.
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
