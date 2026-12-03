#include <windows.h>

static __forceinline unsigned SignedMagnitude(int v)
{
    if (v == 0)
        return 0;
    return (v < 0 ? -v : v) * 2;
}
static __forceinline unsigned char MaxByte(unsigned char a, unsigned char b)
{
    return a >= b ? a : b;
}

void FUN_00947A50();

struct GFxPathEdgeRecord
{
    int a, b, c, d;
    unsigned char flag;
};

struct GFxPathEdgeArray
{
    GFxPathEdgeRecord *data;
    unsigned capacity, unk24, size;
};

struct GFxPathEdgeBuilder
{
    char pad[0x14];
    int x, y;
    GFxPathEdgeArray array;
    int count;
    char pad30[4];
    unsigned char bits;

    // Appends a record and updates coordinate totals and bit width.
    // From src/ThirdParty_Scaleform/0x0094C030_FUN_0094C030.cpp
    // FUNCTION: 0x0094C030
    void AppendCurve(int a, int b, int c, int d, unsigned n);
};

void GFxPathEdgeBuilder::AppendCurve(int a, int b, int c, int d, unsigned n)
{
    GFxPathEdgeRecord r;
    r.a = a;
    r.c = c;
    r.d = d;
    r.b = b;
    r.flag = 0;
    if (array.size < array.capacity)
    {
        array.data[array.size] = r;
    }
    else
    {
        GFxPathEdgeArray *arr = &array;
        unsigned s = (const volatile unsigned &)arr->capacity + 1;
        ((void(__thiscall *)(GFxPathEdgeArray *, unsigned))FUN_00947A50)(arr, s);
        arr->data[s - 1] = r;
    }
    ++array.size;
    ++count;
    if (n > bits)
        bits = (unsigned char)n;
    else if (n == 0)
    {
        unsigned aa = SignedMagnitude(a), bb = SignedMagnitude(b), cc = SignedMagnitude(c), dd = SignedMagnitude(d);
        unsigned v = dd | cc | bb | aa;
        if (v < 0x8000)
        {
            if (v < 0x80)
            {
                if (v < 8)
                {
                    if (v < 2)
                        n = (v < 1 ? 0 : 1);
                    else
                        n = (v < 4 ? 2 : 3);
                }
                else if (v < 0x20)
                    n = (v < 0x10 ? 4 : 5);
                else
                    n = (v < 0x40 ? 6 : 7);
            }
            else if (v < 0x800)
            {
                if (v < 0x200)
                    n = (v < 0x100 ? 8 : 9);
                else
                    n = (v < 0x400 ? 10 : 11);
            }
            else if (v < 0x2000)
                n = (v < 0x1000 ? 12 : 13);
            else
                n = (v < 0x4000 ? 14 : 15);
        }
        else if (v < 0x800000)
        {
            if (v < 0x80000)
            {
                if (v < 0x20000)
                    n = (v < 0x10000 ? 16 : 17);
                else
                    n = (v < 0x40000 ? 18 : 19);
            }
            else if (v < 0x200000)
                n = (v < 0x100000 ? 20 : 21);
            else
                n = (v < 0x400000 ? 22 : 23);
        }
        else if (v < 0x8000000)
        {
            if (v < 0x2000000)
                n = (v < 0x1000000 ? 24 : 25);
            else
                n = (v < 0x4000000 ? 26 : 27);
        }
        else if (v < 0x20000000)
            n = (v < 0x10000000 ? 28 : 29);
        else if (v < 0x40000000)
            n = 30;
        else
            n = (v < 0x80000000u ? 31 : 32);
        n = MaxByte(bits, (unsigned char)n);
        bits = (unsigned char)n;
    }
    x += a + c;
    y += b + d;
}
