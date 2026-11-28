#include <windows.h>

void __stdcall FUN_0094A5E0(int a, float b);
extern "C" long __cdecl strtol(const char *, char **, int);
typedef void(__thiscall *Callback)(void *, int);

__forceinline unsigned SignedMagnitude(int v)
{
    if (v == 0)
        return 0;
    return (v < 0 ? -v : v) * 2;
}
__forceinline unsigned char MaxByte(unsigned char a, unsigned char b)
{
    return a >= b ? a : b;
}
struct Record
{
    int a, b, c, d;
    unsigned char flag;
};
struct Array
{
    Record *data;
    unsigned capacity, unk24, size;
    void FUN_00947A50(unsigned);
};
struct
{
    char pad[0x14];
    int x, y;
    Array array;
    int count;
    char pad30[4];
    unsigned char bits;
    // Appends a record and updates coordinate totals and bit width.

    // From src/ThirdParty_Scaleform/0x0094C030_FUN_0094C030.cpp
    // FUNCTION: 0x0094C030
    __declspec(noinline) void FUN_0094C030(int a, int b, int c, int d, unsigned n)
    {
        Record r;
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
            Array *arr = &array;
            unsigned s = (const volatile unsigned &)arr->capacity + 1;
            arr->FUN_00947A50(s);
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
    done:
        x += a + c;
        y += b + d;
    }
} scaleformObject;
void Emit(int a, int b, int c, int d, unsigned n)
{
    scaleformObject.FUN_0094C030(a, b, c, d, n);
}

// From src/ThirdParty_Scaleform/0x0094C330_FUN_0094C330.cpp
// FUNCTION: 0x0094C330
void __stdcall FUN_0094C330(int a, float b)
{
    FUN_0094A5E0(a, b);
}

// From src/ThirdParty_Scaleform/0x0094EB40_FUN_0094EB40.cpp
// FUNCTION: 0x0094EB40
void __fastcall FUN_0094EB40(void *self, void *, int arg)
{
    unsigned count = *(unsigned *)((char *)self + 0xa84);
    for (unsigned i = 0; i < count; ++i)
    {
        void *entry = (*(void ***)((char *)self + 0xa80))[i];
        (*(Callback **)entry)[24](entry, arg);
    }
}
