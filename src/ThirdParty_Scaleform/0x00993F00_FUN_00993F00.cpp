#include <intrin.h>
struct Packed
{
    unsigned flag : 31;
    unsigned high : 1;
    int unk4;
    unsigned value : 24;
    unsigned other : 8;
};
struct State
{
    int data[43];
};
struct Data
{
    int data[43];
    Data *FUN_009922D0(const Data *);
};
struct GFxTextFormat
{
    int unk0;
    unsigned unk4;
};
struct ScaleformUnknown
{
    GFxTextFormat **FUN_00993D90();
};
struct FUN_00990AE0
{
    void Init();
};
struct FUN_009B0470_type
{
    unsigned a, b, c, d, e;
    void operator=(const FUN_009B0470_type &);
};
volatile void *__fastcall FUN_00992100(volatile int *);
void __fastcall FUN_00992280(State *);

bool __fastcall FUN_00992F70(void *);
void __fastcall FUN_00992A50(void *);
// Updates the current state and resets its associated data when needed.
// FUNCTION: 0x00993F00
bool __fastcall FUN_00993F00(char *p)
{
    do
    {
        const int &mode = *(int *)(p + 0x2e4);
        if (!(mode == 1 && (*(unsigned char *)(*(char **)p + 0x14d) & 8) && !p[0x524] &&
              (float)(*(int *)(p + 0x51c) + *(int *)(p + 0x518) + *(int *)(p + 0x8c) + *(int *)(p + 0x88)) >
                  *(float *)(p + 0x2d4) - (float)*(int *)(p + 0x90)))
        {
            if (mode != 2 || *(int *)(p + 0xb8) != *(int *)(p + 0x2ec))
                break;
        }
        if (!FUN_00992F70(p))
        {
            *(int *)(p + 0x51c) = 0;
            _ReadWriteBarrier();
            bool changed = false;
            if (*(int *)(p + 0x28c) && *(unsigned *)(p + 0x290) < *(unsigned *)(*(char **)(p + 0x28c) + 4))
            {
                FUN_009B0470_type temp = *(FUN_009B0470_type *)(p + 0x2ac);
                *(FUN_009B0470_type *)(p + 0x94) = temp;
                ((Data *)(p + 0x10))->FUN_009922D0((Data *)(p + 0x228));
                p[0x524] = 0;
                changed = true;
                *(int *)(p + 0x2e0) = 0;
            }
            State temp;
            ((Data *)(p + 0x228))->FUN_009922D0((Data *)FUN_00992100(temp.data));
            FUN_00992280(&temp);
            unsigned base = *(unsigned *)(*(char **)(p + 4) + 0x1c);
            unsigned n = ((unsigned *)((ScaleformUnknown *)(p + 0x10))->FUN_00993D90())[1];
            n += base;
            if (*(char **)(p + 0x10))
                *(unsigned short *)(*(char **)(p + 0x10) + 6) |= 8;
            FUN_00992A50(p);
            ((FUN_00990AE0 *)(p + 0x10))->Init();
            Packed *ptr = *(Packed **)(p + 0xc);
            *(int *)(p + 0x2dc) = 0;
            unsigned char high = (unsigned char)ptr->high;
            if (high & 1)
                ptr->value = n;
            else
                *(unsigned *)((char *)ptr + 8) = n;
            if (changed)
            {
                *(int *)(p + 0x44) = 0;
            }
            else
                break;
        }
        return true;
    } while (false);
    return false;
}
