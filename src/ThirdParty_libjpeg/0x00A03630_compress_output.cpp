struct Component
{
    int pad0;
    int index;
    int pad8;
    int rows;
    char pad10[0x24];
    int width;
    int height;
};
struct Compressor;
struct Memory
{
    char pad[0x20];
    void *(__cdecl *access)(Compressor *, void *, int, int, int);
};
struct Encoder
{
    int pad;
    char(__cdecl *encode)(Compressor *, void **);
};
struct State
{
    int pad0[2];
    int row;
    unsigned col;
    int y;
    int limit;
    void *blocks[10];
    void *arrays[4];
};
struct Compressor
{
    int pad0;
    Memory *mem;
    char pad8[0xdc];
    int count;
    Component *comps[4];
    unsigned cols;
    char padfc[0x4c];
    State *state;
    char pad14c[0x10];
    Encoder *encoder;
};
void __fastcall start_iMCU_row(Compressor *);
// FUNCTION: 0x00A03630
char __cdecl compress_output(Compressor *c)
{
    State *s = c->state;
    void **buffers[4];
    int i;
    for (i = 0; i < c->count; ++i)
    {
        Component *p = c->comps[i];
        buffers[i] = (void **)c->mem->access(c, s->arrays[p->index], s->row * p->rows, p->rows, 0);
    }
    for (int y = s->y; y < s->limit; ++y)
    {
        for (unsigned x = s->col; x < c->cols; ++x)
        {
            int n = 0;
            for (i = 0; i < c->count; ++i)
            {
                Component *p = c->comps[i];
                int offset = p->width * x;
                for (int j = 0; j < p->height; ++j)
                {
                    char *b = (char *)buffers[i][y + j] + offset * 128;
                    for (int k = 0; k < p->width; ++k)
                    {
                        s->blocks[n++] = b;
                        b += 128;
                    }
                }
            }
            if (!c->encoder->encode(c, s->blocks))
            {
                s->y = y;
                s->col = x;
                return 0;
            }
        }
        s->col = 0;
    }
    ++s->row;
    start_iMCU_row(c);
    return 1;
}
