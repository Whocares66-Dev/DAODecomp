// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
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
    unsigned size = arr->Size + 1;
    arr->Resize(size);
    arr->Data[size - 1] = n;
}
