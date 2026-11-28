#include "gfx/GRefCount.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxResourceData/DataInterface.h"
#include <stddef.h>
#include <string.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
#include <math.h>

extern char DAT_00C19848;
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

struct RefData;
void __fastcall FUN_0090FC30(RefData **);
int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);
class RCPtr
{
  public:
    void FUN_0090F970(const char *);
    void FUN_0090F6E0(const char *);
};
struct GInput
{
    virtual void vf0();
    virtual void vf1();
    virtual int vf2();
};
// Sprite layout agrees with GFxSprite::OnButtonEvent (parent +0x24, level
// +0x1A8).
class GFxSprite
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual const char ***vf2();
    char pad04[0x20];
    GFxSprite *unk24;
    char pad28[0x44];
    GInput unk6C;
    char pad70[0x138];
    int unk1A8;
    void FUN_0097B3D0(RCPtr *);
};
// Builds a character path or a level name in the supplied string.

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
    GFxResourceData::DataInterface *iface = (GFxResourceData::DataInterface *)&DAT_00C19848;
    out->GFxResourceData::GFxResourceData(iface, p);
    if (p)
        p->Release();
    return out;
}

// From src/ThirdParty_Scaleform/0x0097B2A0_FUN_0097B2A0.cpp
// FUNCTION: 0x0097B2A0
int ScaleformObject::FUN_0097B2A0(float x, float y)
{
    if ((flags6A & 0x0c) != 0 && x == unk60 && y == unk64)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0097B3D0_FUN_0097B3D0.cpp
// FUNCTION: 0x0097B3D0
void GFxSprite::FUN_0097B3D0(RCPtr *out)
{
    if (unk24)
    {
        unk24->FUN_0097B3D0(out);
        out->FUN_0090F970(".");
        out->FUN_0090F970(**vf2());
    }
    else if (unk6C.vf2() == 2)
    {
        char buf[64] = {0};
        FUN_0090B0D0(buf, 64, "_level%d", unk1A8);
        out->FUN_0090F6E0(buf);
    }
    else
    {
        FUN_0090FC30((RefData **)out);
    }
}

// From src/ThirdParty_Scaleform/0x0097B4E0_FUN_0097B4E0.cpp
// FUNCTION: 0x0097B4E0
void FUN_0097B4E0(float *m, float x, float y, float angle)
{
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    float a = m[0], b = m[1], d = m[3], e = m[4];
    m[0] = x * (c * a - s * d);
    m[1] = y * (c * b - s * e);
    m[3] = x * (s * a + c * d);
    m[4] = y * (s * b + c * e);
}

// From src/ThirdParty_Scaleform/0x0097B6A0_FUN_0097B6A0.cpp
// FUNCTION: 0x0097B6A0
unsigned FUN_0097B6A0(unsigned value)
{
    unsigned x = ((value >> 1) & 0x55555555) + (value & 0x55555555);
    x = ((x >> 2) & 0x33333333) + (x & 0x33333333);
    x = ((x >> 4) & 0x0f0f0f0f) + (x & 0x0f0f0f0f);
    return x % 255;
}

// From src/ThirdParty_Scaleform/0x0097BA20_FUN_0097BA20.cpp
// FUNCTION: 0x0097BA20
bool FUN_0097BA20(ScaleformStringRef *str, RefHolder *out)
{
    if ((unsigned char)(str->node->unk10 >> 29) & 1)
        return true;
    if (str->GetLengthCached() > 0 && ((Object *)str)->FUN_0097FD20(0) == 95)
    {
        Handle h = ((Wrapper *)str)->FUN_00980B30();

        if ((unsigned char)(h.value->unk10 >> 28) & 1)
        {
            if (out)
                out->Assign((RefCounted **)&h.value);

            Release(h.value);
            return true;
        }
        Release(h.value);
    }
    return false;
}
