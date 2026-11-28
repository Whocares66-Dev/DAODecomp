#include "gfx/GRefCount.h"
#include <windows.h>
#include "GFxResource.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <stddef.h>

extern double DAT_00B50E7C;
extern const double DAT_00B50E74;

class ScaleformWrapper
{
  public:
    void FUN_0099ED30(int);
};
struct Ref
{
    int unk0;
    ScaleformWrapper *unk4;
    int unk8;
    struct Shared *unkC;
    int unk10;
    GFxResource *unk14;
    GFxResource *unk18;
};
struct Shared
{
    int unk0, unk4;
    LONG unk8;
};
struct Entry
{
    short unk0, unk2, unk4;
    unsigned short flags;
};
struct Object
{
    int unk0, unk4;
    void **unk8;
};
// Releases resources described by the flag entries and advances the
// accompanying pointers.

template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned int size;
    void Resize(unsigned int newSize);
    void Insert(unsigned int index, const T *value);
};

struct DataInit
{
    char data[0x64];
    DataInit();
};
void *__fastcall FUN_009CED80(void *);
// Initializes a Scaleform data structure and its embedded blocks.

int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
struct RCPtr
{
    char *data;
    void FUN_0090F6E0(const char *);
};
// Formats an integer in the requested radix and assigns the result.

class GASNumberObject
{
  public:
    char pad0[0x30];
    double value;
    float FUN_00983A20(int value);
    void vfunction2(int a, GASNumberObject *b);
};

struct ScaleformObject
{
    int pad0[12];
    double unk30;
    void FUN_009B2FF0(int param1, int param2);
};
int FUN_009B2E20(double value, int param1, int param2);

struct State
{
    unsigned int values[8];
    unsigned int state;
    unsigned int index;
};

// Advances the ring index and updates its selected value.

struct Context
{
    void Run();
};
extern Context DAT_C3FBE4;

// From src/ThirdParty_Scaleform/0x009B06C0_FUN_009B06C0.cpp
// FUNCTION: 0x009B06C0
template <> void GArrayDataBase<int>::Insert(unsigned int index, const int *value)
{
    Resize(size + 1);
    if (index < size - 1)
    {
        memmove(data + index + 1, data + index, (size - index) * sizeof(int) - sizeof(int));
    }
    int *p = data + index;
    if (p != 0)
        *p = *value;
}

// From src/ThirdParty_Scaleform/0x009B2FF0_FUN_009B2FF0.cpp
// FUNCTION: 0x009B2FF0
void ScaleformObject::FUN_009B2FF0(int param1, int param2)
{
    FUN_009B2E20(unk30, param1, param2);
}

// From src/ThirdParty_Scaleform/0x009B3AB0_FUN_009B3AB0.cpp
// FUNCTION: 0x009B3AB0
unsigned int __fastcall FUN_009B3AB0(State *self)
{
    self->index = (self->index + 1) & 7;
    unsigned long long value = (unsigned long long)self->values[self->index] * 0x2ab5245eULL + self->state;
    unsigned int sum = (unsigned int)(value >> 32) + (unsigned int)value;
    unsigned int high = (unsigned int)(value >> 32);
    self->state = high;
    if (sum < high)
    {
        ++sum;
        ++self->state;
    }
    unsigned int result = -2 - sum;
    self->values[self->index] = result;
    return result;
}

// From src/ThirdParty_Scaleform/0x009B3B00_FUN_009B3B00.cpp
// FUNCTION: 0x009B3B00
void FUN_009B3B00()
{
    DAT_C3FBE4.Run();
}

// From src/ThirdParty_Scaleform/0x009B3B40_FUN_009B3B40.cpp
// FUNCTION: 0x009B3B40
void __fastcall FUN_009B3B40(void *object)
{
    *(int *)((char *)object + 0x640) = 0;
    *(int *)((char *)object + 0x644) = 0;
    *(int *)((char *)object + 0x648) = 0;
    memset(object, 0, 0x640);
}
