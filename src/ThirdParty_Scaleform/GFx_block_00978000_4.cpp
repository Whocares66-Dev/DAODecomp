// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxResourceData/DataInterface.h"
#include <stddef.h>
#include <string.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <math.h>
#include "GFxImageFileKeyInterface.h"

static GFxImageFileKeyInterface s_imageFileKeyInterface;
struct KeyVtable
{
    void *unk0;
    void(__fastcall *unk4)(GFxImageFileInfoKeyData *, int);
};
// Creates resource data for image file information.

struct ScaleformObject
{
    char pad0[0x60];
    float unk60;
    float unk64;
    char pad68[2];
    unsigned char flags6A;
    int FUN_0097B2A0(float x, float y);
};

typedef struct
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
} Interface;

void *__fastcall FUN_0099AD70(Interface *object);
void __fastcall FUN_00983360(void *object);

// Sets the record at param_1+4 to the enclosing object's +0x18 value minus
// 0x4000 and its tag byte to 4; calls 0x983360 first when the tag is 5 or more.

struct RefObj
{
    int unk0[3];
    int unkC;
    unsigned unk10;
    void FUN_009802B0();
};
struct Handle
{
    RefObj *value;
    Handle(const Handle &);
};
struct Wrapper
{
    RefObj *object;
    Handle FUN_00980B30();
};
struct ScaleformStringRef
{
    RefObj *node;
    unsigned GetLengthCached();
};
struct Object
{
    int FUN_0097FD20(int);
};
struct RefCounted;
struct RefHolder
{
    void Assign(RefCounted **);
};
__forceinline void Release(RefObj *p)
{
    if (--p->unkC == 0)
        p->FUN_009802B0();
}
// Tests a string flag or its underscore-prefixed handle flag.

// From src/ThirdParty_Scaleform/0x0097AEE0_FUN_0097AEE0.cpp
// FUNCTION: 0x0097AEE0
GFxResourceData *FUN_0097AEE0(GFxResourceData *out, int a, int b, int c)
{
    GFxImageFileInfoKeyData *mem = (GFxImageFileInfoKeyData *)GMemory::Alloc(0x1c);
    GFxImageFileInfoKeyData *p;
    if (mem)
    {
        GRefCountBaseImpl::InitNewRefCountMem(mem);
        p = ::new (mem) GFxImageFileInfoKeyData((Ref *)a, (Ref *)b, (Ref *)c);
    }
    else
        p = 0;
    GFxResourceData::DataInterface *iface = (GFxResourceData::DataInterface *)&s_imageFileKeyInterface;
    out->GFxResourceData::GFxResourceData(iface, p);
    if (p)
        p->Release();
    return out;
}
