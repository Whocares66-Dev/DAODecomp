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
void jzero_far(void *, int);
void __fastcall start_iMCU_row(Context *);
// Processes decoded MCU rows into component output buffers.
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
