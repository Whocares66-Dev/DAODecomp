#include "GASFnCall.h"        // verified class header (tools/adopt.py)
#include "GASGlobalContext.h" // verified class header (tools/adopt.py)
#define State EnvironmentState
#define GFxLogConstants EnvironmentLogConstants
#define GFxLogBase EnvironmentLogBase
#include "GASEnvironment.h"
#undef GFxLogBase
#undef GFxLogConstants
#undef State
struct GASObject;
struct GASEnvironment;
struct GASArrayObject;
struct GASString
{
    void *node;
};

struct Dispatch
{
    void *retain;
    void(__fastcall *release)(GASArrayObject *, int);
};
struct GASArrayObject
{
    int unk0, unk4;
    Dispatch *unk8;
    void FUN_009B6E70(GASEnvironment *, struct GASValue *);
};
struct ArrayValue : GASValue
{
    int extra;
    GASValue *FUN_00982B90(GASArrayObject *);
    void FUN_00983360();
    void FUN_00984200(GASArrayObject *);
};
struct ArrayCall : GASFnCall
{
    bool FUN_00982E20(int);
    void FUN_00982E40(const char *, int, int);
    GASValue *FUN_00983430(unsigned);
};

GASArrayObject *__fastcall FUN_0093ACF0(GASEnvironment *, void *, GASObject *, const GASString &, int, int);

__forceinline GASObject *GetConstructor(GASEnvironment *env)
{
    return reinterpret_cast<GASObject *>(reinterpret_cast<GASGlobalContext *>(env->unk78)->o290);
}
__forceinline GASArrayObject *MakeArray(GASEnvironment *e, const GASString &name)
{
    GASObject *constructor = GetConstructor(e);
    return FUN_0093ACF0(e, constructor, constructor, name, 0, -1);
}
class GASArrayProto
{
  public:
    static void concat(GASFnCall *);
};

// From src/ThirdParty_Scaleform/0x009B6FD0_GASArrayProto_concat.cpp
// FUNCTION: 0x009B6FD0
void GASArrayProto::concat(GASFnCall *fn)
{
    if (!static_cast<ArrayCall *>(fn)->FUN_00982E20(7))
    {
        static_cast<ArrayCall *>(fn)->FUN_00982E40("Array", 0, 0);
        return;
    }

    GASArrayObject *array = fn->unk08 ? (GASArrayObject *)((char *)fn->unk08 - 0x10) : 0;
    GASGlobalContext *c = reinterpret_cast<GASGlobalContext *>(reinterpret_cast<GASEnvironment *>(fn->unk18)->unk78);
    GASArrayObject *result = MakeArray(reinterpret_cast<GASEnvironment *>(fn->unk18),
                                       *reinterpret_cast<GASString *>(reinterpret_cast<char *>(c) + 0x18));
    if (result)
    {
        int valueStorage[4];
        ArrayValue &value = *reinterpret_cast<ArrayValue *>(valueStorage);
        value.FUN_00982B90(array);
        result->FUN_009B6E70(reinterpret_cast<GASEnvironment *>(fn->unk18), &value);
        if (value.type >= 5)
            value.FUN_00983360();
        for (int i = 0; i < fn->unk1C; ++i)
            result->FUN_009B6E70(reinterpret_cast<GASEnvironment *>(fn->unk18),
                                 static_cast<ArrayCall *>(fn)->FUN_00983430(i));
    }
    reinterpret_cast<ArrayValue *>(fn->unk04)->FUN_00984200(result);
    if (result)
        result->unk8->release(result, 0);
}

#include "gfx/GMemory.h"
#include <math.h>
class FUN_009DD370_Object
{
  public:
    unsigned count, capacity;
    float *data;
    void Resize(unsigned, int);
};
struct Image
{
    int pad0[4];
    struct Plane
    {
        int pad0[3];
        int pitch;
        unsigned char *data;
        __forceinline unsigned char *Row(int y)
        {
            return data + pitch * y;
        }
    } plane;
    __forceinline Plane *GetPlane()
    {
        return &plane;
    }
};
struct Region
{
    Image *image;
    int x, y, width, height;
};
struct Buffer
{
    unsigned count, capacity;
    unsigned char *data;
    __forceinline void Resize(unsigned requested, int extra)
    {
        count = 0;
        if (requested > capacity)
        {
            if (data)
                GMemory::Free(data);
            int total = extra + requested;
            capacity = total;
            data = total ? (unsigned char *)GMemory::Alloc(total) : 0;
        }
        count = requested;
    }
};
__forceinline float BlurQ(float radius)
{
    double q;
    if (radius < 2.5f)
        q = 3.97156f - (float)sqrt((float)(1.0 - radius * 0.26891f)) * 4.14554f;
    else
        q = radius * 0.98711f - 0.9633f;
    return (float)q;
}
// Applies a recursive blur to the columns of an image region.
// From src/ThirdParty_Scaleform/0x009DE520_FUN_009DE520.cpp
// FUNCTION: 0x009DE520
void FUN_009DE520(Region *r, float radius, FUN_009DD370_Object *scratch, Buffer *output)
{
    if (radius < 0.62f)
        radius = 0.62f;
    int height = r->height, width = r->width;
    int size = (int)(float)ceil(radius) + height;
    if (size < 3)
        return;
    radius = (float)(radius * 0.5);
    float q = BlurQ(radius);
    float q2 = q * q, q3 = q2 * q;
    float b0 = 1.0 / (1.57825f + q * 2.44413f + q2 * 1.4281f + q3 * 0.422205f);
    float b1 = q * 2.44413f + q2 * 2.85619f + q3 * 1.26661f;
    float b2 = q2 * -1.4281f - q3 * 1.26661f;
    float b3 = q3 * 0.422205f;
    float a = 1.0 - b0 * (b1 + b2 + b3);
    b1 *= b0;
    b2 *= b0;
    b3 *= b0;
    scratch->Resize(size * 2, 0);
    output->Resize(size, 0);
    float *p = scratch->data;
    float *back = p + size;
    for (int x = 0; x < width; ++x)
    {
        unsigned char v = r->image->GetPlane()->Row(r->y)[r->x + x];
        p[0] = a * v + b1 * v + b2 * v + b3 * v;
        p[1] = (float)r->image->GetPlane()->Row(r->y + 1)[r->x + x] * a + b1 * p[0] + p[0] * b2 + p[0] * b3;
        p[2] = (float)r->image->GetPlane()->Row(r->y + 2)[r->x + x] * a + b1 * p[1] + p[0] * b2 + p[0] * b3;
        int i = 3;
        for (; i < size; ++i)
        {
            unsigned char v0 = i < height ? r->image->GetPlane()->Row(r->y + i)[r->x + x] : 0;
            p[i] = a * (float)v0 + b1 * p[i - 1] + b2 * p[i - 2] + b3 * p[i - 3];
        }
        back[size - 1] = p[size - 1] * a + b1 * p[size - 1] + b2 * p[size - 1] + b3 * p[size - 1];
        back[size - 2] = p[size - 2] * a + b1 * back[size - 1] + b2 * back[size - 1] + b3 * back[size - 1];
        back[size - 3] = a * p[size - 3] + b1 * back[size - 2] + b2 * back[size - 1] + b3 * back[size - 1];
        output->data[size - 1] = (unsigned char)(int)(back[size - 1] + 0.5);
        output->data[size - 2] = (unsigned char)(int)(back[size - 2] + 0.5);
        output->data[size - 3] = (unsigned char)(int)(back[size - 3] + 0.5);
        for (i = size - 4; i >= 0; i--)
        {
            back[i] = p[i] * a + b1 * back[i + 1] + b2 * back[i + 2] + b3 * back[i + 3];
            output->data[i] = (unsigned char)(int)(back[i] + 0.5);
        }
        unsigned char *src = output->data;
        i = height;
        unsigned char *dst = r->image->GetPlane()->Row(r->y) + r->x + x;
        do
        {
            *dst = *src++;
            dst += r->image->plane.pitch;
        } while (--i);
    }
}
