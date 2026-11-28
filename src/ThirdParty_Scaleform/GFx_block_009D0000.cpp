#include "GFxResource.h"
#include "GRefCountBaseImpl.h"
#include <math.h>
#include <string.h>

class GMatrix2D
{
  public:
    float a, b, c, d, e, f;
    void SetIdentity();
    void SetInverse(const GMatrix2D &);
    GMatrix2D &Append(const GMatrix2D &);
    GMatrix2D &Prepend(const GMatrix2D &);
};
class GFxResourceLib;
class Factory;
class SlotOwner
{
  public:
    void FUN_0090D660(GFxResource **, unsigned);
    GFxResource *FUN_00960910(int *);
};
class RefHolder
{
  public:
    int type;
    GFxResource *value;
    void *FUN_0095BAC0(GRefCountBaseImpl *);
};
GRefCountBaseImpl *__fastcall FUN_009D0190(void *, void *, GFxResourceLib *, int, Factory *, int, int, char);
class Image
{
  public:
    virtual void f0();
    virtual unsigned f1();
    virtual void f2();
    virtual void *f3(int);
};
struct Resource
{
    char pad[12];
    Image *image;
};
struct Context
{
    int *p0;
    int p4;
    int p8;
    Factory *factory;
    int p10;
    int p14;
    GFxResourceLib *lib;
    SlotOwner *owner;
};
struct Result
{
    void *image;
    GMatrix2D matrix;
    int x, y;
};
class FUN_009D0350_Class
{
  public:
    unsigned char type;
    char pad[3];
    void *source;
    RefHolder holder;
    GMatrix2D matrix;
    bool FUN_009D0350(Result *, Context *, float, GMatrix2D *);
};
__forceinline GFxResource *ResolveResource(RefHolder *h, SlotOwner *owner)
{
    if (!h->type)
        return h->value;
    GFxResource *local[2] = {0, 0};
    owner->FUN_0090D660(local, (unsigned)h->value);
    GFxResource *res = local[0];
    if (res)
        res->Release();
    return res;
}
// Resolves an image resource and computes its texture transform.

struct FUN_009D0730
{
    void Set(unsigned a, unsigned b, unsigned c, unsigned d);
};

// Copies four 32-bit values into the destination object.

extern const float DAT_00B55020;
struct ScaleformState
{
    char pad[12];
    volatile float scale;
    float inverse;
};
__forceinline float absval(float x)
{
    return x >= 0.0f ? x : -x;
}
__forceinline float maxval(float x, float y)
{
    return x < y ? y : x;
}
// Computes scale and inverse from four magnitudes and a margin.

struct Data009D1350
{
    float f0;
    float v0[8];
    int i0;
    float v1[8];
    int i1;
    float v2[8];
    int i2;
    float v3[8];
    int i3;
    float v4[8];
    int i4;
    float v5[8];
    int i5;
    float v6[8];
    int i6;
    float v7[8];
    int i7;
    float v8[8];
    int i8;
    int tail[2];
    Data009D1350 &FUN_009D1350(const Data009D1350 &);
};

// Copies the floating point groups and integer fields.

struct Data
{
    char pad[0x1b4];
    unsigned count;
    char pad2[8];
    int *pages;
};
struct Buffer
{
    unsigned short *data;
    void FUN_009D1820(int n);
};
struct Obj
{
    int state;
    int param;
    char pad[0x0c];
    Buffer buffer;
    int count;
    void FUN_009D1A40(int a, Data *data);
};
// Appends three 16-bit values from each paged record to the buffer.

template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size;
    void Resize(unsigned);
};
struct GFxVertex
{
    float x, y;
};
struct GFxSource
{
    char pad0[0x14];
    GFxVertex **blocks;
};
struct GFxEntry
{
    GFxSource *source;
    unsigned count;
    unsigned start;
    char padC[8];
    int unk14;
};
struct GFxMesh
{
    char pad0[0x28];
    GFxEntry **blocks;
};
struct GFxOutput
{
    int unk0;
    struct Buffer
    {
        short *data;
        unsigned size;
        void FUN_009D1820(unsigned);
    } buffer;
    char padC[0xc];
    GArrayDataBase<unsigned> indices;
    void FUN_009D1B50(GFxMesh *, unsigned, float);
};
// Appends scaled coordinate pairs and records their count.

struct FUN_009D1C40_Data
{
    volatile int unk00, unk04, unk08;
    int unk0C, unk10;
    volatile int unk14, unk18, unk1C, unk20, unk24;
};
// Initializes the object fields to zero and sentinel values.

// From src/ThirdParty_Scaleform/0x009D0350_FUN_009D0350.cpp
// FUNCTION: 0x009D0350
bool FUN_009D0350_Class::FUN_009D0350(Result *out, Context *ctx, float scale, GMatrix2D *extra)
{
    int value = ctx->p0[5];
    GMatrix2D m;
    m.SetIdentity();
    GMatrix2D tmp;
    if (type & 0x10)
    {
        RefHolder *h = &holder;
        GFxResource *res = ResolveResource(h, ctx->owner);
        if (!res)
        {
            if (h->type == 1)
                return false;
            int e = ctx->p14;
            int d = (int)ctx->p0;
            Factory *c = ctx->factory;
            int a = ctx->p8;
            GFxResourceLib *b = ctx->lib;
            res =
                (GFxResource *)((GRefCountBaseImpl * (__thiscall *)(void *, GFxResourceLib *, int, Factory *, int, int,
                                                                    char)) FUN_009D0190)(source, b, a, c, d, e, 0);
            if (!res)
                return false;
            h->FUN_0095BAC0((GRefCountBaseImpl *)res);
            res->Release();
        }
        Image *image = ((Resource *)res)->image;
        if (!image)
            return false;
        out->image = image->f3(value);
        out->x = 1;
        out->y = 1;
        GMatrix2D *dest = &out->matrix;
        dest->SetIdentity();
        if (type == 0x10)
        {
            ((volatile GMatrix2D *)dest)->a *= 0.0078125;
            ((volatile GMatrix2D *)dest)->b *= 0.0078125;
            ((volatile GMatrix2D *)dest)->c *= 0.0078125;
            ((volatile GMatrix2D *)dest)->d *= 0.0078125;
            ((volatile GMatrix2D *)dest)->e *= 0.0078125;
            ((volatile GMatrix2D *)dest)->f *= 0.0078125;
            dest->c += 128.0;
            dest->f += 0.0;
        }
        else
        {
            unsigned n = image->f1();
            float half = (float)n * 0.5;
            float factor = 1.0f / (float)(0x8000u / (n - 2));
            ((volatile GMatrix2D *)dest)->a *= factor;
            ((volatile GMatrix2D *)dest)->b *= factor;
            ((volatile GMatrix2D *)dest)->c *= factor;
            ((volatile GMatrix2D *)dest)->d *= factor;
            ((volatile GMatrix2D *)dest)->e *= factor;
            ((volatile GMatrix2D *)dest)->f *= factor;
            dest->c += half;
            dest->f += half;
        }
        m.a = matrix.a;
        m.b = matrix.b;
        m.c = matrix.c;
        m.d = matrix.d;
        m.e = matrix.e;
        m.f = matrix.f;
        if (extra)
            m.Append(*extra);
        tmp.SetIdentity();
        tmp.SetInverse(m);
        dest->Prepend(tmp);
        tmp.a = scale;
        tmp.b = 0;
        tmp.c = 0;
        tmp.d = 0;
        tmp.f = 0;
        tmp.e = scale;
        dest->Prepend(tmp);
        return true;
    }
    if (type & 0x40)
    {
        GFxResource *resource = ctx->owner->FUN_00960910((int *)&holder);
        if (!resource)
            return false;
        Image *image = ((Resource *)resource)->image;
        if (!image)
            return false;
        void *p = image->f3(value);
        if (!p)
            return false;
        int x = 0, y = 1;
        switch (type)
        {
        case 0x40:
            x = 0;
            y = 1;
            break;
        case 0x41:
            x = 1;
            y = 1;
            break;
        case 0x42:
            x = 0;
            y = 0;
            break;
        case 0x43:
            x = 1;
            y = 0;
            break;
        }
        m.a = matrix.a;
        m.b = matrix.b;
        m.c = matrix.c;
        m.d = matrix.d;
        m.e = matrix.e;
        m.f = matrix.f;
        if (extra)
            m.Append(*extra);
        out->image = p;
        GMatrix2D *dest = &out->matrix;
        dest->SetInverse(m);
        tmp.a = scale;
        tmp.b = 0;
        tmp.c = 0;
        tmp.d = 0;
        tmp.f = 0;
        tmp.e = scale;
        dest->Prepend(tmp);
        out->x = x;
        out->y = y;
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009D0730_FUN_009D0730.cpp
// FUNCTION: 0x009D0730
void FUN_009D0730::Set(unsigned a, unsigned b, unsigned c, unsigned d)
{
    *reinterpret_cast<unsigned *>(this) = a;
    *reinterpret_cast<unsigned *>(reinterpret_cast<char *>(this) + 4) = b;
    *reinterpret_cast<unsigned *>(reinterpret_cast<char *>(this) + 8) = c;
    *reinterpret_cast<unsigned *>(reinterpret_cast<char *>(this) + 12) = d;
}

// From src/ThirdParty_Scaleform/0x009D0750_FUN_009D0750.cpp
// FUNCTION: 0x009D0750
void __stdcall FUN_009D0750(float *p, int unused1, int unused2)
{
    if (fabs(*p) > 32767.0)
        *p = *p > 32767.0f ? 32767.0f : -32768.0f;
    if (fabs(p[1]) > 32767.0)
        p[1] = p[1] > 32767.0f ? 32767.0f : -32768.0f;
}

// From src/ThirdParty_Scaleform/0x009D0900_FUN_009D0900.cpp
// FUNCTION: 0x009D0900
bool __fastcall FUN_009D0900(void *self, void *, const void *value)
{
    if (!((const void **)self)[0x58 / sizeof(void *)])
        return false;
    return memcmp(((const void **)self)[0x58 / sizeof(void *)], value, 0x4c) == 0;
}

// From src/ThirdParty_Scaleform/0x009D0B40_FUN_009D0B40.cpp
// FUNCTION: 0x009D0B40
void __fastcall FUN_009D0B40(ScaleformState *self, void *, float *p, float margin)
{
    float a = absval(p[3]);
    float b = absval(p[1]);
    float c = maxval(a, b);
    float d = absval(p[2]);
    float e = absval(p[0]);
    float f = maxval(d, e);
    float z = maxval(c, f);
    if (z < 0.01f)
    {
        self->scale = 1.0f;
        self->inverse = 1.0f / self->scale;
        return;
    }
    float m = (float)(margin + margin + 50.0 + 20.0);
    m = (float)(m < 2000.0 ? (double)DAT_00B55020 : (double)m);
    z += m;
    self->scale = (float)(32766.0 / z);
    self->inverse = 1.0f / self->scale;
}

// From src/ThirdParty_Scaleform/0x009D0F00_FUN_009D0F00.cpp
// FUNCTION: 0x009D0F00
void *__fastcall FUN_009D0F00(void *object)
{
    volatile char *p = (volatile char *)object;
    *(volatile int *)(p + 0x0) = 0;
    *(volatile char *)(p + 0x8) = 0;
    *(volatile char *)(p + 0x4) = 1;
    *(volatile char *)(p + 0x5) = 1;
    *(volatile char *)(p + 0x6) = 1;
    *(volatile char *)(p + 0x7) = 1;
    *(volatile int *)(p + 0xc) = 0;
    *(volatile int *)(p + 0x10) = 0;
    *(volatile int *)(p + 0x14) = 0;
    *(volatile int *)(p + 0x18) = 0;
    *(volatile int *)(p + 0x1c) = 0;
    *(volatile int *)(p + 0x20) = 0;
    *(volatile int *)(p + 0x24) = 0;
    *(volatile int *)(p + 0x28) = 0;
    *(volatile int *)(p + 0x2c) = 0;
    *(volatile int *)(p + 0x30) = 0;
    *(volatile int *)(p + 0x34) = 0;
    *(volatile int *)(p + 0x38) = 0;
    *(volatile int *)(p + 0x3c) = 0;
    *(volatile int *)(p + 0x40) = 256;
    *(volatile int *)(p + 0x44) = 0;
    *(volatile int *)(p + 0x48) = 0;
    *(volatile int *)(p + 0x4c) = 0;
    *(volatile int *)(p + 0x50) = 0;
    *(volatile int *)(p + 0x54) = 64;
    *(volatile int *)(p + 0x58) = 0;
    *(volatile int *)(p + 0x5c) = 0;
    *(volatile int *)(p + 0x60) = 0;
    *(volatile int *)(p + 0x64) = 0;
    *(volatile int *)(p + 0x68) = 256;
    *(volatile int *)(p + 0x6c) = 0;
    *(volatile int *)(p + 0x70) = 0;
    *(volatile int *)(p + 0x74) = 0;
    *(volatile int *)(p + 0x78) = 0;
    *(volatile int *)(p + 0x7c) = 64;
    *(volatile int *)(p + 0x80) = 0;
    *(volatile int *)(p + 0x84) = 0;
    *(volatile int *)(p + 0x88) = 0;
    *(volatile int *)(p + 0x8c) = 0;
    *(volatile int *)(p + 0x90) = 0;
    *(volatile int *)(p + 0x94) = 0;
    *(volatile int *)(p + 0x98) = 0;
    *(volatile int *)(p + 0x9c) = 1024;
    *(volatile int *)(p + 0xa0) = 0;
    *(volatile int *)(p + 0xa4) = 0;
    *(volatile int *)(p + 0xa8) = 0;
    *(volatile int *)(p + 0xac) = 0;
    *(volatile int *)(p + 0xb0) = 0;
    *(volatile int *)(p + 0xb4) = 0;
    *(volatile int *)(p + 0xb8) = 0;
    *(volatile int *)(p + 0xbc) = 0;
    *(volatile int *)(p + 0xc0) = 0;
    *(volatile int *)(p + 0xc4) = 0;
    *(volatile int *)(p + 0xc8) = 0;
    *(volatile int *)(p + 0xcc) = 0;
    *(volatile int *)(p + 0xd0) = 0;
    *(volatile int *)(p + 0xd4) = 0;
    *(volatile int *)(p + 0xd8) = 0;
    *(volatile int *)(p + 0xdc) = 0;
    *(volatile int *)(p + 0xe0) = 64;
    *(volatile int *)(p + 0xe4) = 0;
    *(volatile int *)(p + 0xe8) = 0;
    *(volatile int *)(p + 0xec) = 0;
    *(volatile float *)(p + 0xf8) = 1.0000000150474662e+30f;
    *(volatile float *)(p + 0xfc) = 1.0000000150474662e+30f;
    *(volatile int *)(p + 0xf0) = 1073741823;
    *(volatile int *)(p + 0xf4) = 0;
    *(volatile float *)(p + 0x100) = -1.0000000150474662e+30f;
    *(volatile float *)(p + 0x104) = -1.0000000150474662e+30f;
    *(volatile float *)(p + 0x108) = 0.0;
    *(volatile float *)(p + 0x10c) = 0.0;
    *(volatile int *)(p + 0x110) = 0;
    *(volatile int *)(p + 0x114) = 0;
    *(volatile int *)(p + 0x118) = 0;
    *(volatile int *)(p + 0x11c) = 0;
    *(volatile int *)(p + 0x120) = 0;
    *(volatile int *)(p + 0x124) = 0;
    *(volatile int *)(p + 0x128) = 0;
    *(volatile int *)(p + 0x12c) = 256;
    *(volatile int *)(p + 0x138) = 0;
    *(volatile int *)(p + 0x13c) = 0;
    *(volatile int *)(p + 0x140) = 0;
    *(volatile int *)(p + 0x144) = 0;
    *(volatile int *)(p + 0x148) = 0;
    *(volatile int *)(p + 0x14c) = 0;
    *(volatile int *)(p + 0x150) = 0;
    *(volatile int *)(p + 0x154) = 0;
    *(volatile int *)(p + 0x158) = 0;
    *(volatile int *)(p + 0x15c) = 0;
    *(volatile int *)(p + 0x160) = 16;
    *(volatile int *)(p + 0x174) = 64;
    *(volatile int *)(p + 0x164) = 0;
    *(volatile int *)(p + 0x168) = 0;
    *(volatile int *)(p + 0x16c) = 0;
    *(volatile int *)(p + 0x170) = 0;
    *(volatile int *)(p + 0x188) = 64;
    *(volatile int *)(p + 0x178) = 0;
    *(volatile int *)(p + 0x17c) = 0;
    *(volatile int *)(p + 0x180) = 0;
    *(volatile int *)(p + 0x184) = 0;
    *(volatile int *)(p + 0x18c) = 0;
    *(volatile int *)(p + 0x190) = 0;
    *(volatile int *)(p + 0x194) = 0;
    *(volatile int *)(p + 0x198) = 0;
    *(volatile int *)(p + 0x19c) = 256;
    *(volatile int *)(p + 0x1a0) = 0;
    *(volatile int *)(p + 0x1a4) = 0;
    *(volatile int *)(p + 0x1a8) = 0;
    *(volatile int *)(p + 0x1ac) = 0;
    *(volatile int *)(p + 0x1b0) = 256;
    *(volatile int *)(p + 0x1b4) = 0;
    *(volatile int *)(p + 0x1b8) = 0;
    *(volatile int *)(p + 0x1bc) = 0;
    *(volatile int *)(p + 0x1c0) = 0;
    *(volatile int *)(p + 0x1c4) = 256;
    *(volatile int *)(p + 0x1c8) = 0;
    *(volatile int *)(p + 0x1cc) = 0;
    *(volatile int *)(p + 0x1d0) = 0;
    *(volatile int *)(p + 0x1d4) = 0;
    *(volatile int *)(p + 0x1d8) = 256;
    *(volatile int *)(p + 0x1dc) = 0;
    *(volatile int *)(p + 0x1e0) = 0;
    *(volatile int *)(p + 0x1e4) = 0;
    *(volatile int *)(p + 0x1e8) = 0;
    *(volatile int *)(p + 0x1ec) = 256;
    *(volatile int *)(p + 0x1f0) = 0;
    *(volatile int *)(p + 0x1f4) = 0;
    *(volatile int *)(p + 0x1f8) = 0;
    *(volatile int *)(p + 0x1fc) = 0;
    *(volatile int *)(p + 0x200) = 256;
    *(volatile int *)(p + 0x204) = 0;
    *(volatile int *)(p + 0x208) = 0;
    *(volatile int *)(p + 0x20c) = 0;
    *(volatile int *)(p + 0x210) = 0;
    return object;
}

// From src/ThirdParty_Scaleform/0x009D1350_FUN_009D1350.cpp
// FUNCTION: 0x009D1350
Data009D1350 &Data009D1350::FUN_009D1350(const Data009D1350 &src)
{
    float x, y, z;
    f0 = src.f0;
    {
        x = src.v0[1];
        y = src.v0[2];
        z = src.v0[3];
        v0[0] = src.v0[0];
        v0[1] = x;
        v0[2] = y;
        v0[3] = z;
    }
    {
        float a = src.v0[5], b = src.v0[6], c = src.v0[7];
        v0[4] = src.v0[4];
        v0[5] = a;
        v0[6] = b;
        v0[7] = c;
    }
    i0 = src.i0;
    {
        x = src.v1[1];
        y = src.v1[2];
        z = src.v1[3];
        v1[0] = src.v1[0];
        v1[1] = x;
        v1[2] = y;
        v1[3] = z;
    }
    {
        float a = src.v1[5], b = src.v1[6], c = src.v1[7];
        v1[4] = src.v1[4];
        v1[5] = a;
        v1[6] = b;
        v1[7] = c;
    }
    i1 = src.i1;
    {
        x = src.v2[1];
        y = src.v2[2];
        z = src.v2[3];
        v2[0] = src.v2[0];
        v2[1] = x;
        v2[2] = y;
        v2[3] = z;
    }
    {
        float a = src.v2[5], b = src.v2[6], c = src.v2[7];
        v2[4] = src.v2[4];
        v2[5] = a;
        v2[6] = b;
        v2[7] = c;
    }
    i2 = src.i2;
    {
        x = src.v3[1];
        y = src.v3[2];
        z = src.v3[3];
        v3[0] = src.v3[0];
        v3[1] = x;
        v3[2] = y;
        v3[3] = z;
    }
    {
        float a = src.v3[5], b = src.v3[6], c = src.v3[7];
        v3[4] = src.v3[4];
        v3[5] = a;
        v3[6] = b;
        v3[7] = c;
    }
    i3 = src.i3;
    {
        x = src.v4[1];
        y = src.v4[2];
        z = src.v4[3];
        v4[0] = src.v4[0];
        v4[1] = x;
        v4[2] = y;
        v4[3] = z;
    }
    {
        float a = src.v4[5], b = src.v4[6], c = src.v4[7];
        v4[4] = src.v4[4];
        v4[5] = a;
        v4[6] = b;
        v4[7] = c;
    }
    i4 = src.i4;
    {
        x = src.v5[1];
        y = src.v5[2];
        z = src.v5[3];
        v5[0] = src.v5[0];
        v5[1] = x;
        v5[2] = y;
        v5[3] = z;
    }
    {
        float a = src.v5[5], b = src.v5[6], c = src.v5[7];
        v5[4] = src.v5[4];
        v5[5] = a;
        v5[6] = b;
        v5[7] = c;
    }
    i5 = src.i5;
    {
        x = src.v6[1];
        y = src.v6[2];
        z = src.v6[3];
        v6[0] = src.v6[0];
        v6[1] = x;
        v6[2] = y;
        v6[3] = z;
    }
    {
        float a = src.v6[5], b = src.v6[6], c = src.v6[7];
        v6[4] = src.v6[4];
        v6[5] = a;
        v6[6] = b;
        v6[7] = c;
    }
    i6 = src.i6;
    {
        x = src.v7[1];
        y = src.v7[2];
        z = src.v7[3];
        v7[0] = src.v7[0];
        v7[1] = x;
        v7[2] = y;
        v7[3] = z;
    }
    {
        float a = src.v7[5], b = src.v7[6], c = src.v7[7];
        v7[4] = src.v7[4];
        v7[5] = a;
        v7[6] = b;
        v7[7] = c;
    }
    i7 = src.i7;
    {
        x = src.v8[1];
        y = src.v8[2];
        z = src.v8[3];
        v8[0] = src.v8[0];
        v8[1] = x;
        v8[2] = y;
        v8[3] = z;
    }
    {
        float a = src.v8[5], b = src.v8[6], c = src.v8[7];
        v8[4] = src.v8[4];
        v8[5] = a;
        v8[6] = b;
        v8[7] = c;
    }
    i8 = src.i8;
    tail[0] = src.tail[0];
    tail[1] = src.tail[1];
    return *this;
}

// From src/ThirdParty_Scaleform/0x009D1A40_FUN_009D1A40.cpp
// FUNCTION: 0x009D1A40
void Obj::FUN_009D1A40(int a, Data *data)
{
    int pos = count;
    if (pos == 0)
    {
        param = a;
        state = 1;
    }
    unsigned n = data->count;
    buffer.FUN_009D1820(pos + n * 3);
    unsigned i = 0;
    if (n > 0)
    {
        do
        {
            int record = data->pages[i >> 10] + (i & 0x3ff) * 12;
            buffer.data[pos++] = *(unsigned short *)record;
            buffer.data[pos++] = *(unsigned short *)(record + 4);
            buffer.data[pos++] = *(unsigned short *)(record + 8);
            ++i;
        } while (i < n);
    }
}

// From src/ThirdParty_Scaleform/0x009D1B50_FUN_009D1B50.cpp
// FUNCTION: 0x009D1B50
void GFxOutput::FUN_009D1B50(GFxMesh *mesh, unsigned index, float scale)
{
    GFxEntry *entry = &mesh->blocks[index >> 6][index & 63];
    unsigned old = buffer.size;
    if (!old)
        unk0 = entry->unk14;
    unsigned count = entry->count;
    unsigned n = count * 2;
    buffer.FUN_009D1820(n + old);
    for (unsigned i = 0; i < count; ++i)
    {
        buffer.data[old + i * 2] =
            (short)(entry->source->blocks[(entry->start + i) >> 8][(entry->start + i) & 255].x * scale);
        buffer.data[old + i * 2 + 1] =
            (short)(entry->source->blocks[(entry->start + i) >> 8][(entry->start + i) & 255].y * scale);
    }
    GArrayDataBase<unsigned> *arr = &indices;
    unsigned size = arr->size + 1;
    arr->Resize(size);
    arr->data[size - 1] = n;
}

// From src/ThirdParty_Scaleform/0x009D1C40_FUN_009D1C40.cpp
// FUNCTION: 0x009D1C40
FUN_009D1C40_Data *__fastcall FUN_009D1C40(FUN_009D1C40_Data *p)
{
    p->unk14 = 0;
    p->unk18 = 0;
    p->unk1C = 0;
    p->unk20 = 0;
    p->unk24 = 0;
    p->unk00 = 0;
    p->unk04 = -1;
    p->unk08 = -1;
    p->unk0C = -1;
    p->unk10 = 0;
    return p;
}
