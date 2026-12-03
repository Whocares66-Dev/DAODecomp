// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"
#include "gfx/GMatrix2D.h"
#include <math.h>
#include <string.h>

void __cdecl FUN_009E15D0(int, int, int, int, int, int, int, int, int);
struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject *);
void __fastcall FUN_009E16E0(int *);
typedef void(__thiscall *Call3)(void *, void *, float, int);
typedef char(__thiscall *Call0)(void *);
typedef void(__thiscall *CallRow)(void *, unsigned, int, int);
void __fastcall FUN_009E2710(void *, int, void *, float, int);
char __fastcall FUN_009E22D0(void *);
void __fastcall FUN_009E1720(void *, int, unsigned, int, int);
typedef void *(__thiscall *GetImage)(void *, int, int);
typedef void(__thiscall *Setup)(void *, void *, float);

__declspec(noinline) void GMatrix2D::Transform(GPoint<float> *out, const GPoint<float> &v) const
{
    out->x = v.x * M_[0][0] + M_[0][1] * v.y + M_[0][2];
    out->y = M_[1][0] * v.x + M_[1][1] * v.y + M_[1][2];
}
template <class T> __forceinline T minval(T a, T b)
{
    return a < b ? a : b;
}
template <class T> __forceinline T maxval(T a, T b)
{
    return a < b ? b : a;
}

struct Unknown
{
    float m0;
    float m1;
    float m2;
    float m3;
    float m4;
    float m5;
    float m6;
    float m7;
    void Update(float *p);
};

// Updates the paired float fields using the supplied eight-float values.

int __cdecl FUN_0090B0D0(char *dst, unsigned int size, const char *format, ...);

struct MatrixLike
{
    float values[8];
    void FUN_00979020(char *dst);
};

// Formats the eight stored floats as a four by two matrix.

struct FourValues
{
    int a, b, c, d;
};
// Function uses a four-value record, defaulting its first value to 0x30.

struct GFxArrayData
{
    void *data;
    unsigned unk4;
    unsigned capacity;
    void FUN_00979560(unsigned);
};
// Resizes the allocation according to the capacity flags.

struct VecLike
{
    unsigned a, b, c, d;
    float x, y, z, w, q, r;
    VecLike &FUN_00979600(const VecLike &other);
};
// Copies ten components from another value.

typedef struct
{
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void **unkC;
    unsigned int unk10;
    void FUN_00979670(unsigned int index);
} Unnamed;
// Allocates a block at the specified index, growing the pointer array as
// needed.

struct Elem
{
    int flag;
    unsigned a;
    int b;
    unsigned c;
    int d;
};
struct Data
{
    unsigned unk0;
    unsigned count;
    Elem elems[1];
};
struct Holder
{
    Data *data;
    void FUN_00979750(unsigned n);
    void FUN_00979F50(unsigned *p, unsigned hash);
};
__forceinline unsigned Hash(unsigned *p)
{
    return (p[0] >> 6) ^ p[2] ^ p[0];
}
void __fastcall FUN_009D78F0(Holder *);
// Resizes the table and reinserts its occupied entries.

struct Value12
{
    int a, b, c;
};
class FUN_00979F00_Class
{
  public:
    unsigned index;
    unsigned capacity;
    int unk8;
    Value12 **blocks;
    void FUN_00979670(unsigned);
    void FUN_00979F00(const Value12 &value);
};

// From src/ThirdParty_Scaleform/0x009793E0_FUN_009793E0.cpp
// FUNCTION: 0x009793E0
void __fastcall FUN_009793E0(char *self, int, char *volatile rows, int *arg)
{
    int id = arg[1];
    void *image = (*(GetImage **)*(void **)(*(char **)arg + 12))[6](*(void **)(*(char **)arg + 12), id, 0);
    if (image)
    {
        float scale = (float)((1536.0 / *(int *)(self + 4)) * 0.5);
        (*(Setup **)image)[6](image, self + 0x10c, scale);
        int *p = (int *)(self + 0x9c);
        FUN_009E16E0(p);
        float factor = (float)(*(int *)(self + 4) / 1536.0);
        ((Call3)FUN_009E2710)(p, self + 0x10c, factor, -1);
        if (FUN_009E22D0(p))
        {
            unsigned count = *(int *)(self + 0xf8) - *(int *)(self + 0xf0) + 1;
            int offset = *(int *)(self + 8);
            int x = (int)(float)floor((double)*(float *)(arg + 4)) + offset;
            int y = (int)(float)floor((double)*(float *)(arg + 5)) + offset;
            for (unsigned i = 0; i < count; ++i)
            {
                char *row = rows;
                ((CallRow)FUN_009E1720)((int *)(int *volatile &)p, i,
                                        (i + y) * *(int *)(row + 0x1c) + *(int *)(row + 0x20) + x, 1);
            }
        }
        FUN_00948990((RefCountedObject *)image);
    }
}

// From src/ThirdParty_Scaleform/0x00979510_FUN_00979510.cpp
// FUNCTION: 0x00979510
float __stdcall FUN_00979510(int param_1)
{
    FourValues value;
    value.a = 0x30;
    FourValues *p = *(FourValues **)(param_1 + 0x10);
    if (p != 0)
        value = *(FourValues *)((char *)p + 0x10);
    return (float)value.a * 0.6666666666666666;
}
