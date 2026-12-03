// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"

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

// Appends a record and updates coordinate totals and bit width.
// From src/ThirdParty_Scaleform/0x0094C030_FUN_0094C030.cpp
// FUNCTION: 0x0094C030
void GFxPathPacker::AddCurve(SInt cx, SInt cy, SInt ax, SInt ay, UInt n)
{
    Edge e(cx, cy, ax, ay);
    if (EdgesIndex < Edges.size())
    {
        Edges[EdgesIndex] = e;
    }
    else
    {
        Edges.push_back(e);
    }
    ++EdgesIndex;
    ++CurvesNum;
    if (n > EdgesNumBits)
        EdgesNumBits = (UByte)n;
    else if (n == 0)
    {
        unsigned aa = SignedMagnitude(cx), bb = SignedMagnitude(cy), cc = SignedMagnitude(ax), dd = SignedMagnitude(ay);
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
        n = MaxByte(EdgesNumBits, (unsigned char)n);
        EdgesNumBits = (UByte)n;
    }
    Ex += cx + ax;
    Ey += cy + ay;
}
