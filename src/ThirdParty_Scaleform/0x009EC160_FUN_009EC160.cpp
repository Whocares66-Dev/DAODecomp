#include <math.h>
template <class T> struct GPoint
{
    T x, y;
};
struct GMatrix2D
{
    void Transform(GPoint<float> *, const GPoint<float> &) const;
};
struct Sink
{
    virtual void v0();
    virtual void v1(int, float, float, int);
    virtual void v2();
    virtual void v3();
    virtual void v4(int, unsigned);
    virtual void v5(int, unsigned);
};
struct Descriptor
{
    int unk0;
    int unk4;
    Sink *unk8;
};
struct ArrayData
{
    unsigned unk0, unk4;
    int unk8;
    Descriptor *unkC;
    void FUN_009E33E0(unsigned);
};
void __fastcall FUN_009E33E0(ArrayData *, void *, unsigned);
struct Dest;
struct Entry
{
    float x, y;
    unsigned color;
};
struct Style
{
    char type;
    char pad[3];
    unsigned color;
    char rest[32];
};
class Owner
{
  public:
    unsigned count;
    char pad4[8];
    Entry **chunks;
    char pad10[0x74];
    Style *styles;
    int styleCount;
    char pad8c[4];
    unsigned color;
    void Fill(void *, Dest *);
    bool FUN_009EC160(ArrayData *, Dest *, GMatrix2D *);
};
// Transforms vertices and writes their colors to the destination.
// FUNCTION: 0x009EC160
bool Owner::FUN_009EC160(ArrayData *out, Dest *dest, GMatrix2D *matrix)
{
    out->FUN_009E33E0(count);
    int n = styles ? styleCount : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        Entry *e = &chunks[i >> 6][i & 63];
        GPoint<float> src, p;
        src.x = e->x;
        int index = out->unkC->unk4 * i + out->unk8;
        src.y = e->y;
        Sink *sink = out->unkC->unk8;
        matrix->Transform(&p, src);
        if (fabs(p.x) > 32767.0)
        {
            if (p.x > 32767.0)
                p.x = 32767.0f;
            else
                p.x = -32768.0f;
        }
        if (fabs(p.y) > 32767.0)
        {
            if (p.y > 32767.0)
                p.y = 32767.0f;
            else
                p.y = -32768.0f;
        }
        sink->v1(index, p.x, p.y, 0);
        unsigned c = e->color;
        if (c == 0xffffffff)
            sink->v5(index, color);
        else
        {
            int k = c & 0xbfffffff;
            if (k >= n)
                sink->v4(index, 0xffffffff);
            else if (!styles[k].type)
            {
                unsigned orig = styles[k].color;
                unsigned v = orig;
                unsigned char *b = (unsigned char *)&v;
                b[0] = (unsigned char)(orig >> 16);
                b[2] = (unsigned char)orig;
                sink->v4(index, v);
            }
            sink->v5(index, color | 0xff000000);
        }
    }
    Fill(out, dest);
    return true;
}
