#include <new>
struct Element
{
    int x, y, x2, y2;
    unsigned char flag;
    Element(int a, int b) : x(a), y(b), x2(a), y2(b), flag(1)
    {
    }
};
static struct
{
    int pad0[5];
    int unk14, unk18;
    struct
    {
        Element *data;
        unsigned size, capacity;
        void FUN_00947A50(unsigned);
        __forceinline void Append(const Element &e)
        {
            unsigned n = size + 1;
            FUN_00947A50(n);
            data[n - 1] = e;
        }
    } array;
    unsigned unk28, unk2c, unk30;
    unsigned char unk34;
    // Appends a coordinate pair and updates the bit width and totals.
    // FUNCTION: 0x0094BE20
    void FUN_0094BE20(int x, int y, unsigned bits)
    {
        Element e(x, y);
        if (unk28 < array.size)
        {
            Element *p = &array.data[unk28];
            *p = e;
        }
        else
        {
            array.Append(e);
        }
        unsigned char old = unk34;
        ++unk28;
        ++unk30;
        unsigned char result = (unsigned char)bits;
        if (bits > old)
            unk34 = result;
        else if (bits == 0)
        {
            unsigned a, b;
            if (x == 0)
                a = 0;
            else
                a = (x < 0 ? -x : x) * 2;
            if (y == 0)
                b = 0;
            else
                b = (y < 0 ? -y : y) * 2;
            unsigned v = a | b;
            if (v < 0x8000)
            {
                if (v < 0x80)
                {
                    if (v < 8)
                    {
                        if (v < 2)
                            bits = v < 1 ? 0 : 1;
                        else
                            bits = v < 4 ? 2 : 3;
                    }
                    else if (v < 0x20)
                        bits = v < 0x10 ? 4 : 5;
                    else
                        bits = v < 0x40 ? 6 : 7;
                }
                else if (v < 0x800)
                {
                    if (v < 0x200)
                        bits = v < 0x100 ? 8 : 9;
                    else
                        bits = v < 0x400 ? 10 : 11;
                }
                else if (v < 0x2000)
                    bits = v < 0x1000 ? 12 : 13;
                else
                    bits = v < 0x4000 ? 14 : 15;
            }
            else if (v < 0x800000)
            {
                if (v < 0x80000)
                {
                    if (v < 0x20000)
                        bits = v < 0x10000 ? 16 : 17;
                    else
                        bits = v < 0x40000 ? 18 : 19;
                }
                else if (v < 0x200000)
                    bits = v < 0x100000 ? 20 : 21;
                else
                    bits = v < 0x400000 ? 22 : 23;
            }
            else if (v < 0x8000000)
            {
                if (v < 0x2000000)
                    bits = v < 0x1000000 ? 24 : 25;
                else
                    bits = v < 0x4000000 ? 26 : 27;
            }
            else if (v < 0x20000000)
                bits = v < 0x10000000 ? 28 : 29;
            else if (v < 0x40000000)
                bits = 30;
            else
                bits = v < 0x80000000 ? 31 : 32;
            result = (unsigned char)bits;
            if (old >= result)
                result = old;
            unk34 = result;
        }
        unk14 += x;
        unk18 += y;
    }
} instance;
void Emit(int x, int y, unsigned b)
{
    instance.FUN_0094BE20(x, y, b);
}
