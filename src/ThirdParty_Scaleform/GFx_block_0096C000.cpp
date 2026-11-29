#include "GFxResource.h" // verified class header (tools/adopt.py)
#include "GFxStream.h"   // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <string.h>
#include "GRenderer.h" // verified class header (tools/adopt.py)
#include "gfx/GMatrix2D.h"
#include <stddef.h>
#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

struct Context
{
    char pad[0x78];
    struct Settings *settings;
    unsigned char version;
};
struct Settings
{
    char pad[0x294];
    char flag;
};
struct Node
{
    virtual void f0();
    virtual void f1();
    virtual int f2();
};
struct ValueObject
{
    char pad[0x10];
    Node node;
    void FUN_009A6860(Context *, double *);
};
struct Clip
{
    char pad[0x6c];
    Node node;
};
struct Value
{
    char FUN_00982F20(Context *);
    Clip *FUN_00982CA0(Context *);
    ValueObject *FUN_00983120(Context *);
};
float FUN_00920110(float);
struct GFxASCharacter
{
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual Context *vfunction23();
    bool SetStandardMember(int, Value *, int);
};
struct GFxSprite : GFxASCharacter
{
    char pad[0x1c5];
    unsigned char unk1C9, unk1CA;
    void FUN_00964E00(char);
    void FUN_0092A680(char);
    void FUN_0096BB70(Clip *);
    void FUN_00965500(float *);
    bool SetStandardMember(int, Value *, int);
};
// Sets sprite properties from a value.

class GFxSpriteDef
{
  public:
    GFxResource resource;
    int unkC;
    int unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    unsigned char unk30;
    static int vftable;
    GFxSpriteDef(int parameter);
};

namespace Renderer
{
class ScaleformRenderer
{
  public:
    int pad0[0x48 / 4];
    float values[6];
    void FUN_0096EB80(const float *source);
};
} // namespace Renderer

struct Data
{
    int words[8];
};
struct Object
{
    void(__thiscall **vtable)(Object *);
    int unk04[9];
    Data unk28;
};
// Copies eight words and invokes the second virtual function.

struct FUN_0096EBD0_Target
{
    int pad[0x23];
    unsigned short flags;
    void FUN_0096EBD0(char value);
};

// Sets or clears flag bit 13 at offset 0x8c.

struct Element
{
    GMatrix2D matrix;
    GRenderer::Cxform color;
    unsigned n;
    char pad[8];
    char unk44;
    char pad45[3];
};
class FUN_0096EE80_Context
{
  public:
    Element *data;
    unsigned size;
    unsigned capacity;
    void FUN_0096EE80(unsigned);
    void FUN_0096F3B0(unsigned);
    __forceinline void Reserve(unsigned n, unsigned value, unsigned cap)
    {
        unsigned flags = value >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (n < cap)
                    return;
            }
            if ((flags & 1) && !n)
                return;
        }
        *(volatile unsigned *)&capacity = (value & 0xc0000000) | n;
        if (!n)
        {
            Element *p = *(Element *volatile *)&data;
            if (p)
                GMemory::Free(p);
            data = 0;
        }
        else if (data)
            data = (Element *)GMemory::Realloc(data, n * 72);
        else
        {
            unsigned bytes = n * 72;
            data = (Element *)GMemory::Alloc(bytes);
            memset((void *)data, 0, bytes);
        }
    }
};
// Resizes the array and initializes newly added elements.

struct ScaleformObject
{
    int pad00[7];
    int field1C;
    int field20;
    int field24;
    int pad28[7];
    int field44;
    int field48;
    int field4C;
    int pad50[7];
    int field6C;
    int field70;
    int field74;
    int pad78[7];
    int field94;
    int field98;
    int field9C;

    ScaleformObject *FUN_0096FA80();
};

// Clears the object's pointer and state fields.

// From src/ThirdParty_Scaleform/0x0096C290_FUN_0096C290.cpp
// FUNCTION: 0x0096C290
bool GFxSprite::SetStandardMember(int id, Value *value, int flags)
{
    if (GFxASCharacter::SetStandardMember(id, value, flags))
        return true;
    switch (id)
    {
    case 4:
    case 5:
    case 12:
        return true;
    case 0x1c:
        FUN_00964E00(value->FUN_00982F20(vfunction23()));
        return true;
    case 0x21:
        unk1C9 = value->FUN_00982F20(vfunction23()) ? 1 : 2;
        return true;
    case 0x22:
        unk1CA = value->FUN_00982F20(vfunction23()) ? 1 : 2;
        return true;
    case 0x45:
        if (vfunction23()->settings->flag == 1)
        {
            FUN_0092A680(value->FUN_00982F20(vfunction23()));
            return true;
        }
        break;
    case 0x25: {
        Clip *p = value->FUN_00982CA0(vfunction23());
        if (p && p->node.f2() == 2)
        {
            FUN_0096BB70(p);
            return true;
        }
        FUN_0096BB70(0);
        return false;
    }
    case 0x24:
        if (vfunction23()->version >= 8)
        {
            Context *c = vfunction23();
            ValueObject *p = value->FUN_00983120(c);
            if (p && p->node.f2() == 0x11)
            {
                double d[4];
                p->FUN_009A6860(c, d);
                float f[4];
                f[0] = FUN_00920110((float)d[0]);
                f[1] = FUN_00920110((float)d[1]);
                f[2] = FUN_00920110((float)(d[2] - d[0]));
                f[3] = FUN_00920110((float)(d[3] - d[1]));
                FUN_00965500(f);
            }
            else
                FUN_00965500(0);
            return true;
        }
        break;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0096C670_FUN_0096C670.cpp
// FUNCTION: 0x0096C670
GFxSpriteDef::GFxSpriteDef(int parameter) : resource()
{
    unkC = 0x40000;
    *(volatile int *)this = (int)&GFxSpriteDef::vftable;
    unk10 = parameter;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
}

// From src/ThirdParty_Scaleform/0x0096EB80_FUN_0096EB80.cpp
// FUNCTION: 0x0096EB80
void Renderer::ScaleformRenderer::FUN_0096EB80(const float *source)
{
    values[0] = source[0];
    values[1] = source[1];
    values[2] = source[2];
    values[3] = source[3];
    values[4] = source[4];
    values[5] = source[5];
}

// From src/ThirdParty_Scaleform/0x0096EBB0_FUN_0096EBB0.cpp
// FUNCTION: 0x0096EBB0
void __fastcall FUN_0096EBB0(Object *object, void *, const Data &data)
{
    void(__thiscall * *vtable)(Object *) = object->vtable;
    object->unk28 = data;
    vtable[1](object);
}

// From src/ThirdParty_Scaleform/0x0096EBD0_FUN_0096EBD0.cpp
// FUNCTION: 0x0096EBD0
void FUN_0096EBD0_Target::FUN_0096EBD0(char value)
{
    if (value)
        flags |= 0x2000;
    else
        flags &= 0xdfff;
}

// From src/ThirdParty_Scaleform/0x0096F3B0_FUN_0096F3B0.cpp
// FUNCTION: 0x0096F3B0
void FUN_0096EE80_Context::FUN_0096F3B0(unsigned n)
{
    unsigned newSize = *(volatile unsigned *)&n;
    unsigned oldCapacity = capacity;
    unsigned oldSize = size;
    unsigned cap = oldCapacity & 0x3fffffff;
    size = newSize;
    if (!n)
    {
        Reserve(0, oldCapacity, cap);
    }
    else if (newSize > (oldCapacity & 0x3fffffff) || newSize <= (cap >> 1))
        FUN_0096EE80((newSize >> 2) + newSize);
    if (oldSize < newSize)
    {
        unsigned offset = oldSize * 72;
        unsigned count = newSize - oldSize;
        do
        {
            Element *e = (Element *)((char *)data + offset);
            if (e)
            {
                e->matrix.SetIdentity();
                e->color.GRenderer::Cxform::Cxform();
                e->n = 0x40000;
                e->unk44 = 0;
            }
            offset += 72;
        } while (--count);
    }
}

// From src/ThirdParty_Scaleform/0x0096FA80_FUN_0096FA80.cpp
// FUNCTION: 0x0096FA80
ScaleformObject *ScaleformObject::FUN_0096FA80()
{
    int zero = 0;
    ScaleformObject *self = this;
    self->field1C = zero;
    self->field44 = zero;
    self->field20 = zero;
    self->field24 = zero;
    self->field48 = zero;
    self->field4C = zero;
    self->field6C = zero;
    self->field70 = zero;
    self->field74 = zero;
    self->field94 = zero;
    self->field98 = zero;
    self->field9C = zero;
    return self;
}
