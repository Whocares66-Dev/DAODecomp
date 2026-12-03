#include "gfx/GMemory.h"
#include "gfx/GThreads.h"
#include <string.h>
#include <windows.h>

extern const double g_gfxDefaultScale;
struct Curve
{
    float x0, y0, x1, y1, x2, y2;
};
extern bool FUN_00944630(float, float, float, float, float, float, float, float);
// Splits a quadratic curve at the given interpolation parameter.

void FUN_00945EC0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float *a, float *b)
{
    float y1copy = y1;
    float ax = x0 + t * (x1 - x0);
    float ay = y0 + t * (y1copy - y0);
    x1 = (x2 - x1) * t + x1;
    y1copy = (y2 - y1copy) * t + y1copy;
    float bx = ax + t * (x1 - ax);
    float by = ay + (y1copy - ay) * t;
    a[0] = x0;
    a[1] = y0;
    a[2] = ax;
    a[3] = ay;
    a[4] = bx;
    a[5] = by;
    b[0] = bx;
    b[1] = by;
    b[2] = x1;
    b[3] = y1copy;
    b[4] = x2;
    b[5] = y2;
}

// Splits a quadratic curve at its vertical extremum and compares the two
// crossings.

struct ScaleformObject
{
    int unk0;
    int unk4;
    int pad[6];
    unsigned char state;
    void FUN_00946A30();
    ScaleformObject *FUN_00946A50(ScaleformObject *object);
};

// Stores a Scaleform object and conditionally invokes its wrapped operation.

struct Data
{
    int pad0[8];
    unsigned char unk20;
};

struct Context
{
    Data *unk0;
    int unk4;
    void FUN_009459B0(int *out);
    int FUN_00946A80();
};

__forceinline int ShouldProcessStatus(unsigned char status)
{
    if (status == 1)
        return 0;
    if (status & 0x80)
        return 1;
    return 0;
}

// Processes negative status values and returns the stored result.

typedef struct
{
    int first, last;
    int *data;
    int single;
    int *FUN_00946E50(int index);
} Storage;
// Expands the indexed storage and returns the requested slot.

struct GFxArrayData
{
    void *data;
    unsigned unk4;
    unsigned capacity;
    void FUN_00946FD0(unsigned);
};
// Resizes the allocation according to the capacity flags.

typedef struct
{
    int unk0;
    unsigned unk4;
    unsigned unk8;
    void **unkC;
    unsigned unk10;
} ArrayData;
// Allocates an indexed block, growing the pointer array when needed.

struct Logger
{
    virtual void vf0();
    virtual void Log(int level, int msg, void *args);
};

// Forwards a message and its arguments through the object at offset 4 when
// enabled.

class GRefCountedObject
{
  public:
    void AddRef();
    char pad0[0x18];
    volatile LONG refCount;
};

struct Object
{
    virtual ~Object();
};
struct Array
{
    int first, last;
    Object **FUN_00946E50(int);
};
struct State
{
    int pad[5];
    int unk14;
    int unk18;
    Array unk1C;
};
// Releases the objects in the indexed range and resets the limit.

// From src/ThirdParty_Scaleform/0x009471D0_FUN_009471D0.cpp
// FUNCTION: 0x009471D0
void __fastcall FUN_009471D0(State *state)
{
    int i = state->unk1C.first;
    Array *array = &state->unk1C;
    for (; i <= state->unk1C.last; ++i)
    {
        Object *p = *array->FUN_00946E50(i);
        if (p)
            delete p;
        *array->FUN_00946E50(i) = 0;
    }
    state->unk14 = 0x7fffffff;
}
